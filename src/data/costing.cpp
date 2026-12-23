////////////////////////////////////////////////////////////////////////////////
// File: costing.cpp                                                          //
// Project: hep-ce                                                            //
// Created Date: 2026-12-23                                                   //
// Author: Matthew Carroll                                                    //
// -----                                                                      //
// Last Modified: 2026-12-23                                                  //
// Modified By: Matthew Carroll                                               //
// -----                                                                      //
// Copyright (c) 2026 Syndemics Lab at Boston Medical Center                  //
////////////////////////////////////////////////////////////////////////////////

#include <hepce/data/costing.hpp>

#include <hepce/utils/formatting.hpp>

namespace hepce::data {
std::ostream &operator<<(std::ostream &os, const CostCategory &inst) {
    switch (inst) {
    case CostCategory::kMisc:
        os << "miscellaneous";
        break;
    case CostCategory::kBehavior:
        os << "behavior";
        break;
    case CostCategory::kScreening:
        os << "screening";
        break;
    case CostCategory::kLinking:
        os << "linking";
        break;
    case CostCategory::kStaging:
        os << "staging";
        break;
    case CostCategory::kLiver:
        os << "liver";
        break;
    case CostCategory::kTreatment:
        os << "treatment";
        break;
    case CostCategory::kBackground:
        os << "background";
        break;
    case CostCategory::kHiv:
        os << "hiv";
        break;
    case CostCategory::kMoud:
        os << "moud";
        break;
    case CostCategory::kOverdose:
        os << "overdose";
        break;
    default:
        os << "na";
        break;
    }
    return os;
}

std::ostream &operator<<(std::ostream &os, const UtilityCategory &inst) {
    switch (inst) {
    case UtilityCategory::kBehavior:
        os << "behavior";
        break;
    case UtilityCategory::kLiver:
        os << "liver";
        break;
    case UtilityCategory::kTreatment:
        os << "treatment";
        break;
    case UtilityCategory::kBackground:
        os << "background";
        break;
    case UtilityCategory::kHiv:
        os << "hiv";
        break;
    case UtilityCategory::kMoud:
        os << "moud";
        break;
    case UtilityCategory::kOverdose:
        os << "overdose";
        break;
    default:
        os << "na";
        break;
    }
    return os;
}

std::ostream &operator<<(std::ostream &os, LifetimeCost const &lc) {
    os << "<Lifetime Cost: " << lc.cost << ", " << lc.discount << ">";
}

bool operator==(LifetimeCost const &lhs, LifetimeCost const &rhs) {
    return ((lhs.cost == rhs.cost) && (lhs.discount == rhs.discount));
}

bool operator!=(LifetimeCost const &lhs, LifetimeCost const &rhs) {
    return !(lhs == rhs);
}

std::ostream &operator<<(std::ostream &os, LifetimeUtility const &lu) {
    os << "<Lifetime Utility: multiplicative(" << lu.mult_util << ", "
       << lu.discount_mult_util << "); minimum(" << lu.min_util << ", "
       << lu.discount_min_util << ")>";
    return os;
}

bool operator==(LifetimeUtility const &lhs, LifetimeUtility const &rhs) {
    return (std::tie(lhs.min_util, lhs.mult_util, lhs.discount_min_util,
                     lhs.discount_mult_util) ==
            std::tie(rhs.min_util, rhs.mult_util, rhs.discount_min_util,
                     rhs.discount_mult_util));
}

bool operator!=(LifetimeUtility const &lhs, LifetimeUtility const &rhs) {
    return !(lhs == rhs);
}

std::ostream &operator<<(std::ostream &os, CostUtil const &lu) {
    os << "<CostUtil: " << lu.cost << ", " << lu.util << ">";
    return os;
}

bool operator==(CostUtil const &lhs, CostUtil const &rhs) {
    return ((lhs.cost == rhs.cost) && (lhs.util == rhs.util));
}

bool operator!=(CostUtil const &lhs, CostUtil const &rhs) {
    return !(lhs == rhs);
}
} // namespace hepce::data