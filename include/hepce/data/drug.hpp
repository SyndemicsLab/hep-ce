////////////////////////////////////////////////////////////////////////////////
// File: drug.hpp                                                             //
// Project: hep-ce                                                            //
// Created Date: 2026-12-21                                                   //
// Author: Matthew Carroll                                                    //
// -----                                                                      //
// Last Modified: 2026-12-23                                                  //
// Modified By: Matthew Carroll                                               //
// -----                                                                      //
// Copyright (c) 2026 Syndemics Lab at Boston Medical Center                  //
////////////////////////////////////////////////////////////////////////////////
#ifndef HEPCE_DATA_DRUG_HPP_
#define HEPCE_DATA_DRUG_HPP_

#include <ostream>
#include <string>

namespace hepce::data {
/// @brief Opioid Usage Behavior Classification
/// @details There are five possible possible usage classifications.
enum class Behavior : int8_t {
    kNever = 0,              ///< No history of opioid use
    kFormerNoninjection = 1, ///< Former non-injection opioid use
    kFormerInjection = 2,    ///< Former injection opioid use
    kNoninjection = 3,       ///< Non-injection opioid use
    kInjection = 4,          ///< Injection opioid use
    kCount = 5               ///< Count of `Behavior` Enum
};
/// Writes a behavior classification to a stream.
std::ostream &operator<<(std::ostream &os, const Behavior &inst);
/// Parses a behavior classification from a string.
Behavior &operator<<(Behavior &inst, const std::string &str);

/// @brief Opioid Use Disorder Treatment States (MOUDs)
enum class MOUD : int8_t {
    kNone = 0,    ///< Never in MOUD
    kCurrent = 1, ///< Currently in MOUD
    kPost = 2,    ///< Recently dropped out of MOUD
    kCount = 3    ///< Count of `MOUD` Enum
};
/// Writes a MOUD state to a stream.
std::ostream &operator<<(std::ostream &os, const MOUD &inst);
/// Parses a MOUD state from a string.
MOUD &operator<<(MOUD &inst, const std::string &str);

enum class MOUDStage : int8_t {
    kNone = 0,
    kStarting = 1,
    kEarly = 2,
    kSustained = 3
};

std::ostream &operator<<(std::ostream &os, const MOUDStage &inst);
MOUDStage &operator<<(MOUDStage &inst, const std::string &str);
MOUDStage &operator++(MOUDStage &inst);
MOUDStage operator++(MOUDStage &inst, int);

} // namespace hepce::data

#endif