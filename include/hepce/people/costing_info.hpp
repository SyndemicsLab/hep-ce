////////////////////////////////////////////////////////////////////////////////
// File: costing_info.hpp                                                     //
// Project: hep-ce                                                            //
// Created Date: 2026-12-21                                                   //
// Author: Matthew Carroll                                                    //
// -----                                                                      //
// Last Modified: 2026-12-23                                                  //
// Modified By: Matthew Carroll                                               //
// -----                                                                      //
// Copyright (c) 2026 Syndemics Lab at Boston Medical Center                  //
////////////////////////////////////////////////////////////////////////////////
#ifndef HEPCE_PEOPLE_COSTINGINFO_HPP_
#define HEPCE_PEOPLE_COSTINGINFO_HPP_

#include <cstdint>
#include <unordered_map>

#include <hepce/data/costing.hpp>

namespace hepce::people {
class CostingInfo {
public:
    CostingInfo();
    CostingInfo(double behavior_utility, double liver_utility,
                double treatment_utility, double background_utility,
                double hiv_utility, double moud_utility,
                double overdose_utility, data::LifetimeUtility life_utility,
                uint16_t lifespan, double discounted_lifespan,
                data::LifetimeCost misc_cost);

    data::LifetimeCost CostTotals();
    void TimestepUtility(int timestep);
    void AddCost(data::CostCategory category, double cost, int timestep);
    void AddUtility(data::UtilityCategory category, double utility);
    void AddLifespan(int timestep);
    void ResetUtility(data::UtilityCategory category);

    inline data::LifetimeCost
    GetCategoryTotal(data::CostCategory category) const {
        return _costs.at(category);
    }

    inline std::unordered_map<data::CostCategory, data::LifetimeCost>
    GetCostsByCategory() const {
        return _costs;
    }

private:
    double GetMinimumRunningUtility() const;
    double GetMultipliedRunningUtility() const;

    double _discount_rate;
    uint16_t _lifespan;
    double _discounted_lifespan;
    std::unordered_map<data::CostCategory, data::LifetimeCost> _costs;
    std::unordered_map<data::UtilityCategory, double> _running_utilities;
    data::LifetimeUtility _life_utility;
};
} // namespace hepce::people

#endif