////////////////////////////////////////////////////////////////////////////////
// File: care.hpp                                                             //
// Project: hep-ce                                                            //
// Created Date: 2026-12-18                                                   //
// Author: Matthew Carroll                                                    //
// -----                                                                      //
// Last Modified: 2026-12-21                                                  //
// Modified By: Matthew Carroll                                               //
// -----                                                                      //
// Copyright (c) 2026 Syndemics Lab at Boston Medical Center                  //
////////////////////////////////////////////////////////////////////////////////
#ifndef HEPCE_DATA_CARE_HPP_
#define HEPCE_DATA_CARE_HPP_

#include <cstdint>
#include <ostream>
#include <string>

namespace hepce::data {
/// @brief Screening type that led to linkage
enum class ScreeningTest : int8_t {
    kNa = -1,  ///< No Screening Test Applicable
    kAb = 0,   ///< Antibody Screening Test
    kRna = 1,  ///< RNA Screening Test
    kCount = 2 ///< Count of `ScreeningTest` Enum
};
/// Writes a screening test to a stream.
std::ostream &operator<<(std::ostream &os, const ScreeningTest &inst);
/// Parses a screening test from a string.
ScreeningTest &operator<<(ScreeningTest &inst, const std::string &str);

/// @brief Screening type that led to linkage
enum class ScreeningType : int8_t {
    kNa = -1,          ///< No Fibrosis Screening Applicable
    kBackground = 0,   ///< Background Fibrosis Screening
    kIntervention = 1, ///< Intervention Fibrosis Screening
    kCount = 2         ///< Count of `ScreeningType` Enum
};
/// Writes a screening type to a stream.
std::ostream &operator<<(std::ostream &os, const ScreeningType &inst);
/// Parses a screening type from a string.
ScreeningType &operator<<(ScreeningType &inst, const std::string &str);

/// @brief Status of Linkage
enum class LinkageState : int8_t {
    kNever = 0,    ///< Person has never been linked to care
    kLinked = 1,   ///< Person is currently linked to care
    kUnlinked = 2, ///< Person was previously linked to care, but not currently
    kCount = 3     ///< Count of `LinkageState` Enum
};
/// Writes a linkage state to a stream.
std::ostream &operator<<(std::ostream &os, const LinkageState &inst);
/// Parses a linkage state from a string.
LinkageState &operator<<(LinkageState &inst, const std::string &str);

} // namespace hepce::data

#endif