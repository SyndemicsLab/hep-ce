////////////////////////////////////////////////////////////////////////////////
// File: pregnancy.cpp                                                        //
// Project: hep-ce                                                            //
// Created Date: 2025-04-23                                                   //
// Author: Matthew Carroll                                                    //
// -----                                                                      //
// Last Modified: 2026-12-23                                                  //
// Modified By: Matthew Carroll                                               //
// -----                                                                      //
// Copyright (c) 2025-2026 Syndemics Lab at Boston Medical Center             //
////////////////////////////////////////////////////////////////////////////////

// Library Includes
#include <hepce/utils/config.hpp>
#include <hepce/utils/formatting.hpp>
#include <hepce/utils/logging.hpp>

// Local Includes
#include "internals/pregnancy_internals.hpp"

namespace hepce {
namespace event {

// Factory
std::unique_ptr<hepce::event::Event>
Pregnancy::Create(const data::Inputs &inputs, const std::string &log_name) {
    return std::make_unique<Pregnancy>(inputs, log_name);
}

// Execute
void Pregnancy::Execute(people::Person &person, const model::Sampler &sampler) {
    if (!ValidExecute(person)) {
        return;
    }
    if (person.LifeInfo().GetSex() == data::Sex::kMale ||
        person.LifeInfo().GetAgeAsMonths() < 180 || CheckOldAge(person) ||
        CheckPostpartumTime(person)) {
        return;
    }

    ProgressPostpartum(person);

    if (person.PregnancyInfo().CurrentState() ==
        data::PregnancyState::kPregnant) {
        if (GetTimeSince(person,
                         person.PregnancyInfo().GetTimeLastPregnancyChange()) >=
            9) {
            AttemptHaveChild(person, sampler);
        }
        return;
    }

    // filter out people who are postpartum past age 45 because they cannot
    // get pregnant anymore (according to the model)
    if (person.LifeInfo().GetAgeAsMonths() > 540) {
        return;
    };

    double prob =
        _pregnancy_data[static_cast<int>(person.LifeInfo().GetAgeAsYears())]
            .pregnant;
    if (sampler.GetDecision({1 - prob, prob})) {
        person.PregnancyInfo().Impregnate(person.GetCurrentTimestep());
    }
}

void Pregnancy::LoadData() {
    std::any storage = pregnancymap_t{};

    try {
        GetInputs().SelectFromDatabase(
            PregnancySQL(),
            [](std::any &storage, const SQLite::Statement &stmt) {
                pregnancymap_t *temp = std::any_cast<pregnancymap_t>(&storage);
                struct pregnancy_probabilities d = {
                    stmt.getColumn(1).getDouble(),
                    stmt.getColumn(2).getDouble()};
                (*temp)[stmt.getColumn(0).getInt()] = d;
            },
            storage, {});
    } catch (std::exception &e) {
        std::stringstream msg;
        msg << "Error getting Pregnancy Data: " << e.what();
        hepce::utils::LogError(GetLogName(), msg.str());
        return;
    }

    _pregnancy_data = std::any_cast<pregnancymap_t>(storage);

    if (_pregnancy_data.empty()) {
        hepce::utils::LogWarning(GetLogName(), "Pregnancy Data is Empty...");
#ifdef EXIT_ON_WARNING
        std::exit(EXIT_FAILURE);
#endif
    }
}

// Private Methods
void Pregnancy::ProgressPostpartum(people::Person &person) const {
    auto state = person.PregnancyInfo().CurrentState();
    auto time = person.PregnancyInfo().GetTimeLastPregnancyChange();
    switch (state) {
    case data::PregnancyState::kRestrictedPostpartum:
        if (GetTimeSince(person, time) >= 4) {
            person.PregnancyInfo().ProgressPostpartum(
                data::PregnancyState::kYearOnePostpartum);
        }
        break;
    case data::PregnancyState::kYearOnePostpartum:
        if (GetTimeSince(person, time) >= 12) {
            person.PregnancyInfo().ProgressPostpartum(
                data::PregnancyState::kYearTwoPostpartum);
        }
        break;
    case data::PregnancyState::kYearTwoPostpartum:
        if (GetTimeSince(person, time) >= 24) {
            person.PregnancyInfo().EndPostpartum(person.GetCurrentTimestep());
        }
        break;
    default:
        break;
    }
}

void Pregnancy::AttemptHaveChild(people::Person &person,
                                 const model::Sampler &sampler) {
    if (CheckStillbirth(person, sampler)) {
        person.PregnancyInfo().Stillbirth(person.GetCurrentTimestep());
        return;
    }

    int num_births = GetNumberOfBirths(person, sampler);

    for (int child = 0; child < num_births; ++child) {
        bool tested = false;
        data::HCV hcv = data::HCV::kNone;
        if (person.HCVInfo().GetHCVStatus() == data::HCV::kChronic) {
            tested = DoChildrenGetTested(sampler);
            if (DrawChildInfection(sampler)) {
                hcv = data::HCV::kChronic;
            }
        }
        person.PregnancyInfo().Birth(person.GetCurrentTimestep(),
                                     MakeChild(hcv, tested), true);
    }
}

data::Child Pregnancy::MakeChild(data::HCV hcv, bool test) {
    data::Child child = {hcv, test};
    return child;
}
} // namespace event
} // namespace hepce
