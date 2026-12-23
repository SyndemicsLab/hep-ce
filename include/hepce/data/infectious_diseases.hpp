////////////////////////////////////////////////////////////////////////////////
// File: infectious_diseases.hpp                                              //
// Project: hep-ce                                                            //
// Created Date: 2026-12-18                                                   //
// Author: Matthew Carroll                                                    //
// -----                                                                      //
// Last Modified: 2026-12-23                                                  //
// Modified By: Matthew Carroll                                               //
// -----                                                                      //
// Copyright (c) 2026 Syndemics Lab at Boston Medical Center                  //
////////////////////////////////////////////////////////////////////////////////
#ifndef HEPCE_DATA_INFECTIOUSDISEASES_HPP_
#define HEPCE_DATA_INFECTIOUSDISEASES_HPP_

#include <ostream>
#include <string>

namespace hepce::data {
enum class Disease : int8_t { kHCV = 0, kHIV = 1, kCount = 2 };

std::ostream &operator<<(std::ostream &os, const Disease &inst);
Disease &operator<<(Disease &inst, const std::string &str);

/// @brief HEP-C Infection States
enum class HCV : int8_t {
    kNone = 0,    ///< No HCV infection
    kAcute = 1,   ///< New HCV infection; sub-6 months infected
    kChronic = 2, ///< Long-term HCV infection
    kCount = 3    ///< Count of `HCV` Enum
};
/// Writes an HCV state to a stream.
std::ostream &operator<<(std::ostream &os, const HCV &inst);
/// Parses an HCV state from a string.
HCV &operator<<(HCV &inst, const std::string &str);

/// @brief HIV Infection States
enum class HIV : int8_t {
    kNone = 0, ///< No HIV infection
    kHiUn = 1, ///< High CD4 count, unsuppressed
    kHiSu = 2, ///< High CD4 count, suppressed
    kLoUn = 3, ///< Low CD4 count, unsuppressed
    kLoSu = 4, ///< Low CD4 count, suppressed
    kCount = 5 ///< Count of `HIV` Enum
};
/// Writes an HIV state to a stream.
std::ostream &operator<<(std::ostream &os, const HIV &inst);
/// Parses an HIV state from a string.
HIV &operator<<(HIV &inst, const std::string &str);
} // namespace hepce::data

#endif