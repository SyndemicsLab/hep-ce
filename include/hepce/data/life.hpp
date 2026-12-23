////////////////////////////////////////////////////////////////////////////////
// File: life.hpp                                                             //
// Project: hep-ce                                                            //
// Created Date: 2026-12-18                                                   //
// Author: Matthew Carroll                                                    //
// -----                                                                      //
// Last Modified: 2026-12-21                                                  //
// Modified By: Matthew Carroll                                               //
// -----                                                                      //
// Copyright (c) 2026 Syndemics Lab at Boston Medical Center                  //
////////////////////////////////////////////////////////////////////////////////
#ifndef HEPCE_DATA_DEMOGRAPHICS_HPP_
#define HEPCE_DATA_DEMOGRAPHICS_HPP_

#include <ostream>
#include <string>

namespace hepce::data {
/// @brief Biological Sex
enum class Sex : int8_t {
    kMale = 0,   ///< Assigned male at birth
    kFemale = 1, ///< Assigned female at birth
    kCount = 2   ///< Count of `Sex` Enum
};
/// Writes a biological sex to a stream.
std::ostream &operator<<(std::ostream &os, const Sex &inst);
/// Parses a biological sex from a string.
Sex &operator<<(Sex &inst, const std::string &str);

/// @brief Reason a Person Dies
enum class DeathReason : int8_t {
    kNa = -1,        ///< Not Dead
    kBackground = 0, ///< Died from Background Mortality Causes
    kLiver = 1,      ///< Died from Liver Related Diseases
    kInfection = 2,  ///< Died from Infection Related Diseases
    kAge = 3,        ///< Died from Age
    kOverdose = 4,   ///< Died of Overdose
    kHiv = 5,        ///< Died of HIV Infection Effects
    kCount = 6       ///< Count of `DeathReason` Enum
};
/// Writes a death reason to a stream.
std::ostream &operator<<(std::ostream &os, const DeathReason &inst);
/// Parses a death reason from a string.
DeathReason &operator<<(DeathReason &inst, const std::string &str);

} // namespace hepce::data

#endif