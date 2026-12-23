////////////////////////////////////////////////////////////////////////////////
// File: moud.cpp                                                             //
// Project: hep-ce                                                            //
// Created Date: 2025-05-08                                                   //
// Author: Matthew Carroll                                                    //
// -----                                                                      //
// Last Modified: 2026-12-21                                                  //
// Modified By: Matthew Carroll                                               //
// -----                                                                      //
// Copyright (c) 2025-2026 Syndemics Lab at Boston Medical Center             //
////////////////////////////////////////////////////////////////////////////////

#include <hepce/utils/logging.hpp>

#include "internals/moud_internals.hpp"

namespace hepce {
namespace event {
// Factory
std::unique_ptr<Event> Moud::Create(const data::Inputs &inputs,
                                    const std::string &log_name) {
    return std::make_unique<Moud>(inputs, log_name);
}

void Moud::Execute(people::Person &person, const model::Sampler &sampler) {
    if (!ValidExecute(person) || !HistoryOfOud(person)) {
        return;
    }
    data::MOUD current_moud = person.GetMoudDetails().moud_state;

    // Note: We set the MOUD Stage to 0 whenever we are not in MOUD. This is
    // an arbitrary choice just to keep things consistent

    // If on Post-Treatment transition and quick stop
    if (current_moud == data::MOUD::kPost) {
        person.TransitionMOUD();
        person.SetMoudStage(0);
        CalculateCostAndUtility(person);
        return;
    }

    // Draw Transition Probability, increment months or start/stop
    int res = sampler.GetDecision(GetMoudTransitionProbability(person));

    if (current_moud == data::MOUD::kNone && res == 1) {
        person.TransitionMOUD();
        // We must update stage after `TransitionMOUD` because that sets the
        // concurrent_months_on_moud which is needed for the stage evaluation
        UpdateStage(person);
    } else if (current_moud == data::MOUD::kCurrent && res == 2) {
        person.TransitionMOUD();
        person.SetMoudStage(0);
    } else if (current_moud == data::MOUD::kCurrent) {
        UpdateStage(person);
    }
    // Insert person's behavior cost
    CalculateCostAndUtility(person);
}

void Moud::LoadStageData() {
    std::any storage = _stage_data;
    try {
        GetInputs().SelectFromDatabase(
            StageSQL(),
            [](std::any &storage, const SQLite::Statement &stmt) {
                stagemap_t *temp = std::any_cast<stagemap_t>(&storage);
                int id = stmt.getColumn(0).getInt();
                int start_time = stmt.getColumn(1).getInt();
                (*temp)[start_time] = id;
            },
            storage, {});
    } catch (std::exception &e) {
        std::stringstream msg;
        msg << "Error getting MOUD Stage Data: " << e.what();
        hepce::utils::LogError(GetLogName(), msg.str());
        return;
    }
    _stage_data = std::any_cast<stagemap_t>(storage);
    if (_stage_data.empty()) {
        hepce::utils::LogWarning(GetLogName(), "Moud Stage Data is Empty...");
#ifdef EXIT_ON_WARNING
        std::exit(EXIT_FAILURE);
#endif
    }
}

void Moud::LoadTransitionData() {
    std::any storage = _moud_data;
    try {
        GetInputs().SelectFromDatabase(
            TransitionSQL(),
            [](std::any &storage, const SQLite::Statement &stmt) {
                moudmap_t *temp = std::any_cast<moudmap_t>(&storage);
                utils::tuple_4i tup = std::make_tuple(
                    stmt.getColumn(0).getInt(), stmt.getColumn(1).getInt(),
                    stmt.getColumn(2).getInt(), stmt.getColumn(3).getInt());
                struct moud_transitions behavior = {
                    stmt.getColumn(4).getDouble(),
                    stmt.getColumn(5).getDouble(),
                    stmt.getColumn(6).getDouble()};

                (*temp)[tup] = behavior;
            },
            storage, {});
    } catch (std::exception &e) {
        std::stringstream msg;
        msg << "Error getting MOUD Transition Data: " << e.what();
        hepce::utils::LogError(GetLogName(), msg.str());
        return;
    }
    _moud_data = std::any_cast<moudmap_t>(storage);
    if (_moud_data.empty()) {
        hepce::utils::LogWarning(GetLogName(),
                                 "Moud Data Transitions Data is Empty...");
#ifdef EXIT_ON_WARNING
        std::exit(EXIT_FAILURE);
#endif
    }
}

void Moud::LoadCostData() {
    std::any storage = costmap_t{};

    try {
        GetInputs().SelectFromDatabase(
            CostSQL(),
            [](std::any &storage, const SQLite::Statement &stmt) {
                costmap_t *temp = std::any_cast<costmap_t>(&storage);
                utils::tuple_2i tup = std::make_tuple(
                    stmt.getColumn(0).getInt(), stmt.getColumn(1).getInt());
                data::CostUtil cu = {stmt.getColumn(2).getDouble(),
                                     stmt.getColumn(3).getDouble()};
                (*temp)[tup] = cu;
            },
            storage, {});
    } catch (std::exception &e) {
        std::stringstream msg;
        msg << "Error getting cost data in MOUD: " << e.what();
        hepce::utils::LogError(GetLogName(), msg.str());
        return;
    }
    _cost_data = std::any_cast<costmap_t>(storage);
    if (_cost_data.empty()) {
        hepce::utils::LogWarning(GetLogName(), "MOUD Cost Data is Empty...");
#ifdef EXIT_ON_WARNING
        std::exit(EXIT_FAILURE);
#endif
    }
}

bool Moud::HistoryOfOud(const people::Person &person) const {
    return (person.GetBehaviorDetails().behavior != data::Behavior::kNever);
}

bool Moud::ActiveOud(const people::Person &person) const {
    data::Behavior b = person.GetBehaviorDetails().behavior;
    return (b == data::Behavior::kInjection ||
            b == data::Behavior::kNoninjection);
}

std::vector<double>
Moud::GetMoudTransitionProbability(const people::Person &person) const {
    int age_years = static_cast<int>(person.GetAge() / 12.0);
    int moud = static_cast<int>(person.GetMoudDetails().moud_state);

    // Per the note in `Execute` we assume 0 if a person is not on MOUD
    int stage = 0;
    if (moud == static_cast<int>(data::MOUD::kCurrent)) {
        stage = static_cast<int>(person.GetMoudDetails().stage);
    }

    int pregnancy =
        static_cast<int>(person.GetPregnancyDetails().pregnancy_state);

    utils::tuple_4i tup = std::make_tuple(age_years, moud, stage, pregnancy);
    std::vector<double> probs;
    try {
        probs = {_moud_data.at(tup).none, _moud_data.at(tup).current,
                 _moud_data.at(tup).post};
    } catch (std::out_of_range &e) {
        std::stringstream msg;
        msg << "MOUD Transition Probabilities are not found for the person "
               "details (age, MOUD, MOUD Stage, Pregnancy): "
            << age_years << " " << person.GetSex() << " "
            << person.GetMoudDetails().moud_state << " "
            << person.GetMoudDetails().stage << " "
            << person.GetPregnancyDetails().pregnancy_state
            << "! Returning guaranteed injection use.";
        hepce::utils::LogError(GetLogName(), msg.str());
        return {0.0, 0.0, 1.0};
    }
    return probs;
}

void Moud::CalculateCostAndUtility(people::Person &person) const {
    int moud_state = static_cast<int>(person.GetMoudDetails().moud_state);
    int pregnancy =
        static_cast<int>(person.GetPregnancyDetails().pregnancy_state);
    utils::tuple_2i tup = std::make_tuple(moud_state, pregnancy);

    if (_cost_data.find(tup) == _cost_data.end()) {
        utils::LogWarning(
            GetLogName(),
            "No MOUD Cost found for MOUD: " + std::to_string(moud_state) +
                " and pregnancy status: " + std::to_string(pregnancy));
#ifdef EXIT_ON_WARNING
        std::exit(EXIT_FAILURE);
#endif
        AddEventCost(person, 0.0);
        AddEventUtility(person, 0.0);
        return;
    }
    AddEventCost(person, _cost_data.at(tup).cost);
    AddEventUtility(person, _cost_data.at(tup).util);
}

void Moud::UpdateStage(people::Person &person) const {
    int moud_duration = person.GetMoudDetails().current_state_concurrent_months;
    if (_stage_data.find(moud_duration) != _stage_data.end()) {
        person.SetMoudStage(_stage_data.at(moud_duration));
    }
}

} // namespace event
} // namespace hepce
