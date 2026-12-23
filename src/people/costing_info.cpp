////////////////////////////////////////////////////////////////////////////////
// File: costing_info.cpp                                                     //
// Project: hep-ce                                                            //
// Created Date: 2026-12-21                                                   //
// Author: Matthew Carroll                                                    //
// -----                                                                      //
// Last Modified: 2026-12-23                                                  //
// Modified By: Matthew Carroll                                               //
// -----                                                                      //
// Copyright (c) 2026 Syndemics Lab at Boston Medical Center                  //
////////////////////////////////////////////////////////////////////////////////

#include <hepce/people/costing_info.hpp>

#include <numeric>

#include <hepce/utils/math.hpp>

namespace hepce::people {
CostingInfo::CostingInfo() {
    _discount_rate = 0.0;
    _lifespan = 0;
    _discounted_lifespan = 0.0;
    for (int8_t i = 0; i < static_cast<int8_t>(data::CostCategory::kCount);
         ++i) {
        _costs[static_cast<data::CostCategory>(i)] = {0.0, 0.0};
    }
    for (int8_t i = 0; i < static_cast<int8_t>(data::UtilityCategory::kCount);
         ++i) {
        _running_utilities[static_cast<data::UtilityCategory>(i)] = 1.0;
    }
}

CostingInfo::CostingInfo(double behavior_utility, double liver_utility,
                         double treatment_utility, double background_utility,
                         double hiv_utility, double moud_utility,
                         double overdose_utility,
                         data::LifetimeUtility life_utility,
                         uint16_t lifespan, double discounted_lifespan,
                         data::LifetimeCost misc_cost)
    : CostingInfo() {
    _running_utilities[data::UtilityCategory::kBehavior] = behavior_utility;
    _running_utilities[data::UtilityCategory::kLiver] = liver_utility;
    _running_utilities[data::UtilityCategory::kTreatment] = treatment_utility;
    _running_utilities[data::UtilityCategory::kBackground] =
        background_utility;
    _running_utilities[data::UtilityCategory::kHiv] = hiv_utility;
    _running_utilities[data::UtilityCategory::kMoud] = moud_utility;
    _running_utilities[data::UtilityCategory::kOverdose] = overdose_utility;
    _life_utility = life_utility;
    _lifespan = lifespan;
    _discounted_lifespan = discounted_lifespan;
    _costs[data::CostCategory::kMisc] = misc_cost;
}

data::LifetimeCost CostingInfo::CostTotals() {
    data::LifetimeCost init = {0.0, 0.0};
    return std::accumulate(
        _costs.begin(), _costs.end(), init,
        [](data::LifetimeCost acc, const auto &c) { return acc + c.second; });
}

void CostingInfo::TimestepUtility(int timestep) {
    _life_utility.min_util = GetMinimumRunningUtility();
    _life_utility.mult_util = GetMultipliedRunningUtility();
    _life_utility.discount_min_util =
        utils::Discount(GetMinimumRunningUtility(), _discount_rate, timestep);
    _life_utility.discount_mult_util = utils::Discount(
        GetMultipliedRunningUtility(), _discount_rate, timestep);
}

double CostingInfo::GetMinimumRunningUtility() const {
    double min = 1;
    for (const auto &kv : _running_utilities) {
        if (kv.second < min) {
            min = kv.second;
        }
    }
    return min;
}

double CostingInfo::GetMultipliedRunningUtility() const {
    double mult = 1;
    for (const auto &kv : _running_utilities) {
        mult *= kv.second;
    }
    return mult;
}

void CostingInfo::AddCost(data::CostCategory category, double cost,
                          int timestep) {
    double discount = utils::Discount(cost, _discount_rate, timestep);
    data::LifetimeCost res = {cost, discount};
    _costs[category] += res;
}

void CostingInfo::AddUtility(data::UtilityCategory category, double utility) {
    _running_utilities[category] = utility;
}

void CostingInfo::AddLifespan(int timestep) {
    _lifespan++;
    _discounted_lifespan += utils::Discount(1, _discount_rate, timestep);
}

void CostingInfo::ResetUtility(data::UtilityCategory category) {
    AddUtility(category, 1.0);
}

} // namespace hepce::people