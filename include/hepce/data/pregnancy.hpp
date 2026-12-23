////////////////////////////////////////////////////////////////////////////////
// File: pregnancy.hpp                                                        //
// Project: hep-ce                                                            //
// Created Date: 2026-12-21                                                   //
// Author: Matthew Carroll                                                    //
// -----                                                                      //
// Last Modified: 2026-12-23                                                  //
// Modified By: Matthew Carroll                                               //
// -----                                                                      //
// Copyright (c) 2026 Syndemics Lab at Boston Medical Center                  //
////////////////////////////////////////////////////////////////////////////////
#ifndef HEPCE_DATA_PREGNANCY_HPP_
#define HEPCE_DATA_PREGNANCY_HPP_

#include <ostream>
#include <string>

#include <hepce/data/infectious_diseases.hpp>

namespace hepce::data {
/// @brief Pregnancy Classification
/// @details There are three possible pregnancy states.
enum class PregnancyState : int8_t {
    kNa = -1,                  ///< Pregnancy is not active
    kNone = 0,                 ///< Never pregnant
    kPregnant = 1,             ///< Actively pregnant
    kRestrictedPostpartum = 2, ///< Unable to get Pregnant Period
    kYearOnePostpartum = 3,    ///< Remaining Year 1 Postpartum
    kYearTwoPostpartum = 4,    ///< Year 2 Postpartum
    kCount = 5                 ///< Count of `PregnancyState` Enum
};
/// Writes a pregnancy state to a stream.
std::ostream &operator<<(std::ostream &os, const PregnancyState &inst);
/// Parses a pregnancy state from a string.
PregnancyState &operator<<(PregnancyState &inst, const std::string &str);

/// @brief Attributes describing pregnancy
struct Child {
    HCV hcv = HCV::kNone;
    bool tested = false;
};
/// Writes child details to a stream.
std::ostream &operator<<(std::ostream &os, Child const &inst);

} // namespace hepce::data

#endif