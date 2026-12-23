////////////////////////////////////////////////////////////////////////////////
// File: moud_internals.hpp                                                   //
// Project: hep-ce                                                            //
// Created Date: 2025-04-18                                                   //
// Author: Matthew Carroll                                                    //
// -----                                                                      //
// Last Modified: 2026-12-22                                                  //
// Modified By: Matthew Carroll                                               //
// -----                                                                      //
// Copyright (c) 2025-2026 Syndemics Lab at Boston Medical Center             //
////////////////////////////////////////////////////////////////////////////////
#ifndef HEPCE_EVENT_BEHAVIOR_MOUD_INTERNALS_HPP_
#define HEPCE_EVENT_BEHAVIOR_MOUD_INTERNALS_HPP_

#include <map>
#include <unordered_map>

#include <hepce/utils/pair_hashing.hpp>

#include "base_event_internals.hpp"

namespace hepce {
namespace event {
class Moud : public virtual EventBase {
public:
    struct moud_transitions {
        double none = 0.33;
        double current = 0.34;
        double post = 0.33;
    };
    using stagemap_t = std::map<int, int>;
    using moudmap_t =
        std::unordered_map<utils::tuple_4i, struct moud_transitions,
                           utils::key_hash_4i, utils::key_equal_4i>;

    using costmap_t =
        std::unordered_map<utils::tuple_2i, data::CostUtil, utils::key_hash_2i,
                           utils::key_equal_2i>;

    // Factory
    static std::unique_ptr<Event> Create(const data::Inputs &inputs,
                                         const std::string &log_name);

    Moud(const data::Inputs &inputs, const std::string &log)
        : EventBase("moud", inputs, log) {
        LoadStageData();
        LoadTransitionData();
        LoadCostData();
        SetCostCategory(data::CostCategory::kMoud);
        SetUtilityCategory(data::UtilityCategory::kMoud);
    }
    ~Moud() = default;

    // Cloning
    std::unique_ptr<Event> clone() const override {
        return std::make_unique<Moud>(GetInputs(), GetLogName());
    }

    void Execute(people::Person &person,
                 const model::Sampler &sampler) override;

private:
    stagemap_t _stage_data;
    moudmap_t _moud_data;
    costmap_t _cost_data;

    inline const std::string StageSQL() const {
        return "SELECT id, start_time FROM moud_stages;";
    }

    inline const std::string TransitionSQL() const {
        return "SELECT age_years, current_moud, stage, pregnancy, "
               "none, "
               "current, post FROM moud_transitions;";
    }

    inline const std::string CostSQL() const {
        return "SELECT moud, pregnancy, cost, utility FROM moud_costs;";
    }

    void LoadCostData();
    void LoadStageData();
    void LoadTransitionData();

    bool HistoryOfOud(const people::Person &person) const;
    bool ActiveOud(const people::Person &person) const;
    std::vector<double>
    GetMoudTransitionProbability(const people::Person &person) const;
    void CalculateCostAndUtility(people::Person &person) const;
    void UpdateStage(people::Person &person) const;
};
} // namespace event
} // namespace hepce

#endif // HEPCE_EVENT_BEHAVIOR_MOUD_INTERNALS_HPP_