////////////////////////////////////////////////////////////////////////////////
// File: liver.hpp                                                            //
// Project: hep-ce                                                            //
// Created Date: 2026-12-18                                                   //
// Author: Matthew Carroll                                                    //
// -----                                                                      //
// Last Modified: 2026-12-21                                                  //
// Modified By: Matthew Carroll                                               //
// -----                                                                      //
// Copyright (c) 2026 Syndemics Lab at Boston Medical Center                  //
////////////////////////////////////////////////////////////////////////////////
#ifndef HEPCE_DATA_LIVER_HPP_
#define HEPCE_DATA_LIVER_HPP_

#include <ostream>
#include <string>

namespace hepce::data {
/// @brief Classification of Liver Fibrosis Stage
/// @details HCV infection causes liver fibrosis and cirrhosis and increases
/// the risk of development of hepatocellular carcinoma (HCC).
/// These states strictly increase, with the possibility of progressing to
/// HCC being possible at any time from stage F3 and higher.
enum class FibrosisState : int8_t {
    kNone = -1, ///< No adverse liver effects
    kF0 = 0,    ///< No Scarring
    kF1 = 1,    ///< Mild Liver Scarring
    kF2 = 2,    ///< Scarring has occurred and extends outside the liver area
    kF3 =
        3, ///< Fibrosis spreading and forming bridges with other fibrotic liver areas
    kF4 = 4,     ///< Cirrhosis or advanced scarring
    kDecomp = 5, ///< Symptomatic cirrhosis; over complications
    kCount = 6   ///< Count of `FibrosisState` Enum
};
/// Writes a fibrosis state to a stream.
std::ostream &operator<<(std::ostream &os, const FibrosisState &inst);
/// Parses a fibrosis state from a string.
FibrosisState &operator<<(FibrosisState &inst, const std::string &str);
/// Advances a fibrosis state to its next enumerator.
FibrosisState &operator++(FibrosisState &inst);
/// Returns the previous fibrosis state before incrementing it.
FibrosisState operator++(FibrosisState &inst, int);

/// @brief Classification of hepatocellular carcinoma (HCC) state
/// @details Advanced liver fibrosis and cirrhosis significantly increase
/// risk of development of HCC, a major complication associated with HCV
/// infection that has significant mortality and morbidity rates.
/// <a
/// href="https://www.ncbi.nlm.nih.gov/pmc/articles/PMC5863002/">Reference</a>
enum class HCCState : int8_t {
    kNone = 0,  ///< No hepatocellular carcinoma
    kEarly = 1, ///< Early-stage hepatocellular carcinoma
    kLate = 2,  ///< Late-stage hepatocellular carcinoma
    kCount = 3  ///< Count of `HCCState` Enum
};
/// Writes an HCC state to a stream.
std::ostream &operator<<(std::ostream &os, const HCCState &inst);
/// Parses an HCC state from a string.
HCCState &operator<<(HCCState &inst, const std::string &str);
/// Advances a HCC state to its next enumerator.
HCCState &operator++(HCCState &inst);
/// Returns the previous HCC state before incrementing it.
HCCState operator++(HCCState &inst, int);

/// @brief Clinically staged liver fibrosis stage
enum class MeasuredFibrosisState : int8_t {
    kF01 = 0, ///< Person is measured to be either F0 or F1
    kF23 = 1, ///< Person is measured to be either F2 or F3
    kF4 = 2,  ///< Person is measured to be F4 fibrosis, compensated cirrhosis
    kDecomp = 3, ///< Person has decompensated liver cirrhosis
    kNone = 4,   ///< Person has never been staged before
    kCount = 5   ///< Count of `MeasuredFibrosisState` Enum
};
/// Writes a measured fibrosis state to a stream.
std::ostream &operator<<(std::ostream &os, const MeasuredFibrosisState &inst);
/// Parses a measured fibrosis state from a string.
MeasuredFibrosisState &operator<<(MeasuredFibrosisState &inst,
                                  const std::string &str);
/// Advances a measured fibrosis state to its next enumerator.
MeasuredFibrosisState &operator++(MeasuredFibrosisState &inst);
/// Returns the previous measured fibrosis state before incrementing it.
MeasuredFibrosisState operator++(MeasuredFibrosisState &inst, int);
} // namespace hepce::data

#endif