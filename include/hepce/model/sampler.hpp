////////////////////////////////////////////////////////////////////////////////
// File: sampler.hpp                                                          //
// Project: hep-ce                                                            //
// Created Date: 2025-04-17                                                   //
// Author: Matthew Carroll                                                    //
// -----                                                                      //
// Last Modified: 2026-12-23                                                  //
// Modified By: Matthew Carroll                                               //
// -----                                                                      //
// Copyright (c) 2025-2026 Syndemics Lab at Boston Medical Center             //
////////////////////////////////////////////////////////////////////////////////
#ifndef HEPCE_MODEL_SAMPLER_HPP_
#define HEPCE_MODEL_SAMPLER_HPP_

#include <random>
#include <vector>

namespace hepce::model {
/// Base interface for random decisions used by simulation events.
class Sampler {
public:
    Sampler(int seed = 1234);

    /// Selects an index according to the supplied probability weights.
    /// @param probs Probability weights for each decision.
    /// @return The selected decision index.
    const int GetDecision(const std::vector<double> &probs) const;

private:
    mutable std::mt19937_64 _generator;
};
} // namespace hepce::model

#endif // HEPCE_MODEL_SAMPLER_HPP_