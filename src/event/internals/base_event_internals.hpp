////////////////////////////////////////////////////////////////////////////////
// File: base_event_internals.hpp                                             //
// Project: hep-ce                                                            //
// Created Date: 2025-04-18                                                   //
// Author: Matthew Carroll                                                    //
// -----                                                                      //
// Last Modified: 2026-12-23                                                  //
// Modified By: Matthew Carroll                                               //
// -----                                                                      //
// Copyright (c) 2025-2026 Syndemics Lab at Boston Medical Center             //
////////////////////////////////////////////////////////////////////////////////
#ifndef HEPCE_EVENT_INTERNALS_BASEEVENTINTERNALS_HPP_
#define HEPCE_EVENT_INTERNALS_BASEEVENTINTERNALS_HPP_

// File Header
#include <hepce/event/event.hpp>

// Library Includes
#include <hepce/data/costing.hpp>
#include <hepce/data/inputs.hpp>
#include <hepce/data/types.hpp>
#include <hepce/utils/config.hpp>
#include <hepce/utils/math.hpp>

namespace hepce::event {
class EventBase : public virtual Event {
public:
    EventBase(const std::string &name, const data::Inputs &inputs,
              const std::string &log_name)
        : _name(name), _inputs(inputs), _log_name(log_name) {
        SetDiscount(
            utils::GetDoubleFromConfig("cost.discounting_rate", _inputs));
        SetCostCategory(data::CostCategory::kMisc);
        SetUtilityCategory(data::UtilityCategory::kBackground);
    }
    virtual ~EventBase() = default;

    // Getters
    const std::string &GetName() const { return _name; }
    const data::Inputs &GetInputs() const { return _inputs; }
    const std::string &GetLogName() const { return _log_name; }
    const double &GetDiscount() const { return _discount; }
    const data::UtilityCategory &GetUtilityCategory() const {
        return _event_utility_category;
    }
    const data::CostCategory &GetCostCategory() const {
        return _event_cost_category;
    }

    // Setters
    void SetDiscount(const double &d) { _discount = d; }
    void SetCostCategory(const data::CostCategory &cc) {
        _event_cost_category = cc;
    }
    void SetUtilityCategory(const data::UtilityCategory &uc) {
        _event_utility_category = uc;
    }

    // Common Event Utilities
    bool ValidExecute(const people::Person &person) const override {
        return person.LifeInfo().IsAlive();
    }

    void AddEventCost(people::Person &person, const double &cost,
                      const bool &annual = false) const {
        double discounted = utils::Discount(
            cost, GetDiscount(), person.GetCurrentTimestep(), annual);
        person.CostingInfo().AddCost(GetCostCategory(), cost, discounted);
    }

    void AddEventUtility(people::Person &person, double event_utility) const {
        person.CostingInfo().AddUtility(GetUtilityCategory(), event_utility);
    }

    inline int GetTimeSince(const people::Person &person, int time) const {
        return person.GetCurrentTimestep() - time;
    }

private:
    const std::string _name;
    const data::Inputs _inputs;
    const std::string _log_name;
    double _discount = 0.0;
    data::UtilityCategory _event_utility_category =
        data::UtilityCategory::kBackground;
    data::CostCategory _event_cost_category = data::CostCategory::kBackground;
};
} // namespace hepce::event

#endif // HEPCE_EVENT_EVENTINTERNALS_HPP_