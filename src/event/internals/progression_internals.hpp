////////////////////////////////////////////////////////////////////////////////
// File: progression_internals.hpp                                            //
// Project: hep-ce                                                            //
// Created Date: 2025-08-08                                                   //
// Author: Matthew Carroll                                                    //
// -----                                                                      //
// Last Modified: 2026-12-21                                                  //
// Modified By: Matthew Carroll                                               //
// -----                                                                      //
// Copyright (c) 2025-2026 Syndemics Lab at Boston Medical Center             //
////////////////////////////////////////////////////////////////////////////////
#ifndef HEPCE_EVENT_FIBROSIS_PROGRESSIONINTERNALS_HPP_
#define HEPCE_EVENT_FIBROSIS_PROGRESSIONINTERNALS_HPP_

// Library Includes
#include <hepce/utils/formatting.hpp>
#include <hepce/utils/pair_hashing.hpp>

// Local Includes
#include "base_event_internals.hpp"

namespace hepce {
namespace event {
class Progression : public virtual EventBase {
public:
    struct progression_probabilities {
        double f0_to_1 = 0.0;
        double f1_to_2 = 0.0;
        double f2_to_3 = 0.0;
        double f3_to_4 = 0.0;
        double f4_to_d = 0.0;
    };

    using costutilmap_t =
        std::unordered_map<utils::tuple_2i, data::CostUtil, utils::key_hash_2i,
                           utils::key_equal_2i>;

    // Factory
    static std::unique_ptr<Event> Create(const data::Inputs &inputs,
                                         const std::string &log_name);

    Progression(const data::Inputs &inputs, const std::string &log)
        : EventBase("progression", inputs, log) {
        LoadData();
    }
    ~Progression() = default;

    // Cloning
    std::unique_ptr<Event> clone() const override {
        return std::make_unique<Progression>(GetInputs(), GetLogName());
    }

    void Execute(people::Person &person,
                 const model::Sampler &sampler) override;

private:
    bool _add_if_identified = false;
    progression_probabilities _probabilities;
    costutilmap_t _cost_data;

    void LoadData();

    const std::vector<double>
    GetTransitionProbability(const data::FibrosisState &fs) const;

    inline const std::string ProgressionSQL() const {
        return "SELECT hcv_status, fibrosis_state, cost, utility FROM "
               "hcv_impacts;";
    }

    inline const utils::tuple_2i
    TupleBuilder(const people::Person &person) const {
        int hcv_status =
            (person.GetHCVDetails().hcv == data::HCV::kNone) ? 0 : 1;
        int fibrosis_state =
            static_cast<int>(person.GetHCVDetails().fibrosis_state);
        return std::make_tuple(hcv_status, fibrosis_state);
    }

    inline void AddProgressionCost(people::Person &person) {
        AddEventCost(person, _cost_data[TupleBuilder(person)].cost);
    }

    inline void AddProgressionUtility(people::Person &person) {
        AddEventUtility(person, _cost_data[TupleBuilder(person)].util);
    }

    /// @brief Determine if a person accrues a utility and cost.
    /// @param person The person to check if they accrue cost and utility
    inline void ResolveLiverCostAndUtility(people::Person &person) {
        AddProgressionUtility(person);
        data::FibrosisState fs = person.GetHCVDetails().fibrosis_state;

        // fibrosis stages that are clinically presenting - using resources for
        // cirrhosis care
        bool presenting_fib_stages = (fs == data::FibrosisState::kF4 ||
                                      fs == data::FibrosisState::kDecomp);

        // If the sim is set to only accrue costs for identified individuals AND
        // they are not identified AND they are not in the clinically presenting
        // fibrosis stages then do not accrue costs.
        if (_add_if_identified &&
            !person.GetScreeningDetails(data::InfectionType::kHcv).identified &&
            !presenting_fib_stages) {
            return;
        }
        AddProgressionCost(person);
    }
};
} // namespace event
} // namespace hepce

#endif
