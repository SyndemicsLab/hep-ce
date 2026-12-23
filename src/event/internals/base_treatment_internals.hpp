////////////////////////////////////////////////////////////////////////////////
// File: base_treatment_internals.hpp                                         //
// Project: hep-ce                                                            //
// Created Date: 2025-04-18                                                   //
// Author: Matthew Carroll                                                    //
// -----                                                                      //
// Last Modified: 2026-12-22                                                  //
// Modified By: Matthew Carroll                                               //
// -----                                                                      //
// Copyright (c) 2025-2026 Syndemics Lab at Boston Medical Center             //
////////////////////////////////////////////////////////////////////////////////
#ifndef HEPCE_EVENT_TREATMENTINTERNALS_HPP_
#define HEPCE_EVENT_TREATMENTINTERNALS_HPP_

// STL Includes
#include <string>

// Library Includes
#include <hepce/data/types.hpp>
#include <hepce/utils/config.hpp>
#include <hepce/utils/formatting.hpp>
#include <hepce/utils/logging.hpp>

// Local Includes
#include "base_event_internals.hpp"

namespace hepce {
namespace event {
class TreatmentBase : public EventBase {
public:
    struct Eligibilities {
        std::vector<std::string> behavior_states = {};
        std::vector<std::string> fibrosis_states = {};
        std::vector<std::string> pregnancy_states = {};
        int time_since_linked = -2;
        int time_since_last_use = -2;
    };
    struct TreatmentCosts {
        double treatment = 0.0;
        double salvage = 0.0;
        double toxicity = 0.0;
    };
    struct TreatmentUtilities {
        double treatment = 1.0;
        double toxicity = 1.0;
    };
    using ltfu_map_t = std::unordered_map<data::PregnancyState, double>;
    ltfu_map_t _ltfu_probability;

    TreatmentBase(const std::string &name, const data::Inputs &inputs,
                  const std::string &log)
        : EventBase(name, inputs, log) {
        SetCostCategory(data::CostCategory::kTreatment);
        SetUtilityCategory(data::UtilityCategory::kTreatment);
        LoadEligibilityData();
        LoadLostToFollowUpData();
        SetTreatmentLimit(
            utils::GetIntFromConfig("treatment.treatment_limit", inputs));
        _costs.treatment =
            utils::GetDoubleFromConfig("treatment.treatment_cost", inputs);
        _utilities.treatment =
            utils::GetDoubleFromConfig("treatment.treatment_utility", inputs);
        _costs.salvage =
            utils::GetDoubleFromConfig("treatment.salvage_cost", inputs);
        _costs.toxicity =
            utils::GetDoubleFromConfig("treatment.tox_cost", inputs);
        _utilities.toxicity =
            utils::GetDoubleFromConfig("treatment.tox_utility", inputs);
    }

protected:
    inline void SetTreatmentLimit(const int &r) { _treatment_limit = r; }
    inline void SetTreatmentUtilities(const TreatmentUtilities &u) {
        _utilities = u;
    }
    inline void SetTreatmentCosts(const TreatmentCosts &c) { _costs = c; }
    inline void SetEligibilities(const Eligibilities &e) { _eligibilities = e; }

    inline bool GetTreatmentLimit() const { return _treatment_limit; }
    inline TreatmentUtilities GetTreatmentUtilities() const {
        return _utilities;
    }
    inline TreatmentCosts GetTreatmentCosts() const { return _costs; }

    void LoadEligibilityData() {
        _eligibilities.behavior_states =
            LoadEligibilityVectors("eligibility.ineligible_drug_use");
        _eligibilities.fibrosis_states =
            LoadEligibilityVectors("eligibility.ineligible_fibrosis_stages");
        _eligibilities.pregnancy_states =
            LoadEligibilityVectors("eligibility.ineligible_pregnancy_states");
        _eligibilities.time_since_linked = utils::GetIntFromConfig(
            "eligibility.ineligible_time_since_linked", GetInputs());
        _eligibilities.time_since_last_use = utils::GetIntFromConfig(
            "eligibility.ineligible_time_former_threshold", GetInputs());
    }

    inline void LoadLostToFollowUpData() {
        std::any storage = ltfu_map_t{};
        try {
            GetInputs().SelectFromDatabase(LostToFollowUpSQL(),
                                           LostToFollowUpCallback, storage, {});
        } catch (std::exception &e) {
            std::stringstream msg;
            msg << "Error getting Lost To Follow Up Data: " << e.what();
            hepce::utils::LogError(GetLogName(), msg.str());
            return;
        }
        _ltfu_probability = std::any_cast<ltfu_map_t>(storage);
        if (_ltfu_probability.empty()) {
            std::stringstream s;
            s << " Linking Data is Empty...";
            hepce::utils::LogWarning(GetLogName(), s.str());
#ifdef EXIT_ON_WARNING
            std::exit(EXIT_FAILURE);
#endif
        }
    }

    /// @brief
    /// @return
    virtual data::InfectionType GetInfectionType() const = 0;
    /// @brief
    /// @param
    virtual void ResetUtility(people::Person &person) const = 0;
    /// @brief
    /// @param
    inline void QuitEngagement(people::Person &person) {
        person.EndTreatment(GetInfectionType());
        person.Unlink(GetInfectionType());
        ResetUtility(person);
    }
    /// @brief
    /// @param
    /// @return
    inline bool LostToFollowUp(people::Person &person,
                               const model::Sampler &sampler) {
        if ((sampler.GetDecision({_ltfu_probability[person.GetPregnancyDetails()
                                                        .pregnancy_state]}) ==
             0)) {
            QuitEngagement(person);
            return true;
        }
        return false;
    }
    /// @brief
    /// @param
    /// @return
    inline std::vector<std::string>
    LoadEligibilityVectors(const std::string &config_key) {
        std::string data = utils::GetStringFromConfig(config_key, GetInputs());
        if (data.empty()) {
            hepce::utils::LogWarning(GetLogName(),
                                     "Eligibility Data is Empty for key: " +
                                         config_key);
#ifdef EXIT_ON_WARNING
            std::exit(EXIT_FAILURE);
#endif
            return {};
        }
        return utils::SplitToVecT<std::string>(data, ',');
    }
    /// @brief
    /// This checks eligibility based on a set of conditions:
    /// 1. If they can start salvage or haven't started treatment before
    /// 2. If they have an eligible fibrosis state
    /// 3. If they have an eligible behavior
    /// 4. If they have an eligible pregnancy state
    /// 5. If they've been in the current behavior state long enough
    /// 6. If they've been linked long enough
    /// @param
    /// @return
    bool IsEligible(const people::Person &person) const {
        auto too_many_treatments =
            ((_treatment_limit <=
              person.GetTreatmentDetails(GetInfectionType()).num_starts) &&
             _treatment_limit > 0);

        auto on_treatment = (person.GetTreatmentDetails(GetInfectionType())
                                 .initiated_treatment);
        return (!too_many_treatments && !on_treatment &&
                IsEligibleFibrosisStage(person) && IsEligibleBehavior(person) &&
                IsEligiblePregnancy(person) &&
                IsEligibleTimeLastActive(person) &&
                IsEligibleTimeSinceLinked(person))
                   ? true
                   : false;
    }

    static void LostToFollowUpCallback(std::any &storage,
                                       const SQLite::Statement &stmt) {
        ltfu_map_t *temp = std::any_cast<ltfu_map_t>(&storage);
        data::PregnancyState state =
            static_cast<data::PregnancyState>(stmt.getColumn(0).getInt());
        (*temp)[state] = stmt.getColumn(1).getDouble();
    }

private:
    int _treatment_limit = 0;
    TreatmentUtilities _utilities;
    TreatmentCosts _costs;
    Eligibilities _eligibilities;

    inline const std::string LostToFollowUpSQL() const {
        return "SELECT pregnancy_state, probability FROM lost_to_follow_up;";
    }

    /// @brief
    /// @param
    /// @return
    bool IsEligibleFibrosisStage(const people::Person &person) const {
        std::stringstream fibrosis_state;
        fibrosis_state << person.GetHCVDetails().fibrosis_state;
        if (utils::FindInVector<std::string>(_eligibilities.fibrosis_states,
                                             {fibrosis_state.str()})) {
            return false;
        }
        return true;
    }

    bool IsEligibleTimeLastActive(const people::Person &person) const {
        auto time = person.GetBehaviorDetails().time_last_active;
        auto time_diff = person.GetCurrentTimestep() - time;
        if (time <= -1 || time_diff > _eligibilities.time_since_last_use) {
            return true;
        }
        return false;
    }

    bool IsEligibleTimeSinceLinked(const people::Person &person) const {
        return GetTimeSince(person, person.GetLinkageDetails(GetInfectionType())
                                        .time_link_change) >
               _eligibilities.time_since_linked;
    }

    /// These Eligibility Checks Smell like a Template Function Use Case?

    /// @brief
    /// @param
    /// @return
    bool IsEligibleBehavior(const people::Person &person) const {
        std::stringstream behavior;
        behavior << person.GetBehaviorDetails().behavior;
        if (utils::FindInVector<std::string>(_eligibilities.behavior_states,
                                             {behavior.str()})) {
            return false;
        }
        return true;
    }
    /// @brief
    /// @param
    /// @return
    bool IsEligiblePregnancy(const people::Person &person) const {
        std::stringstream pregnancy_state;
        pregnancy_state << person.GetPregnancyDetails().pregnancy_state;
        if (pregnancy_state.str() == "na") {
            return true; // short circuit for not running pregnancy event
        }
        if (utils::FindInVector<std::string>(_eligibilities.pregnancy_states,
                                             {pregnancy_state.str()})) {
            return false;
        }
        return true;
    }
};
} // namespace event
} // namespace hepce

#endif // HEPCE_EVENT_TREATMENTINTERNALS_HPP_
