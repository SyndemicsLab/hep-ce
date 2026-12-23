////////////////////////////////////////////////////////////////////////////////
// File: costing.hpp                                                          //
// Project: hep-ce                                                            //
// Created Date: 2026-12-21                                                   //
// Author: Matthew Carroll                                                    //
// -----                                                                      //
// Last Modified: 2026-12-23                                                  //
// Modified By: Matthew Carroll                                               //
// -----                                                                      //
// Copyright (c) 2026 Syndemics Lab at Boston Medical Center                  //
////////////////////////////////////////////////////////////////////////////////
#ifndef HEPCE_DATA_COSTING_HPP_
#define HEPCE_DATA_COSTING_HPP_

#include <cstdint>
#include <ostream>
#include <string>

namespace hepce::data {
enum class CostCategory : int8_t {
    kMisc = 0,
    kBehavior = 1,
    kScreening = 2,
    kLinking = 3,
    kStaging = 4,
    kLiver = 5,
    kTreatment = 6,
    kBackground = 7,
    kHiv = 8,
    kMoud = 9,
    kOverdose = 10,
    kCount = 11
};

std::ostream &operator<<(std::ostream &os, const CostCategory &inst);

/// Categories used to group utility values.
enum class UtilityCategory : int8_t {
    kBehavior = 0,
    kLiver = 1,
    kTreatment = 2,
    kBackground = 3,
    kHiv = 4,
    kMoud = 5,
    kOverdose = 6,
    kCount = 7
};
/// Writes a utility category to a stream.
std::ostream &operator<<(std::ostream &os, const UtilityCategory &uc);

enum class UtilityType : int8_t {
    kMin = 0,  ///< Minimum Utility
    kMult = 1, ///< Multiplicative Utility
    kCount = 2 ///< Count of elements in `UtilityType` Enum
};

struct LifetimeCost {
    double cost = 0.0;
    double discount = 0.0;

    LifetimeCost operator+(const LifetimeCost &lc) const {
        return {cost + lc.cost, discount + lc.discount};
    }
    LifetimeCost &operator+=(const LifetimeCost &rhs) {
        cost += rhs.cost;
        discount += rhs.discount;
        return *this;
    }
};

std::ostream &operator<<(std::ostream &os, LifetimeCost const &lc);
bool operator==(LifetimeCost const &lhs, LifetimeCost const &rhs);
bool operator!=(LifetimeCost const &lhs, LifetimeCost const &rhs);

/// @brief Attributes describing a person's quality of life across the
/// course of their life
struct LifetimeUtility {
    double mult_util = 0.0;
    double min_util = 0.0;
    double discount_min_util = 0.0;
    double discount_mult_util = 0.0;
};
/// Writes lifetime utility details to a stream.
std::ostream &operator<<(std::ostream &os, LifetimeUtility const &lu);
/// Compares two lifetime utility values.
bool operator==(LifetimeUtility const &lhs, LifetimeUtility const &rhs);
bool operator!=(LifetimeUtility const &lhs, LifetimeUtility const &rhs);

/// @brief Attributes for an associated cost and utility
struct CostUtil {
    double cost = 0.0;
    double util = 0.0;
};
/// Writes cost and utility details to a stream.
std::ostream &operator<<(std::ostream &os, CostUtil const &lu);
/// Compares two cost and utility values.
bool operator==(CostUtil const &lhs, CostUtil const &rhs);
bool operator!=(CostUtil const &lhs, CostUtil const &rhs);
} // namespace hepce::data

#endif