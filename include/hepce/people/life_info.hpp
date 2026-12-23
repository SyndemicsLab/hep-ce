////////////////////////////////////////////////////////////////////////////////
// File: life_info.hpp                                                        //
// Project: hep-ce                                                            //
// Created Date: 2026-12-18                                                   //
// Author: Matthew Carroll                                                    //
// -----                                                                      //
// Last Modified: 2026-12-23                                                  //
// Modified By: Matthew Carroll                                               //
// -----                                                                      //
// Copyright (c) 2026 Syndemics Lab at Boston Medical Center                  //
////////////////////////////////////////////////////////////////////////////////
#ifndef HEPCE_PEOPLE_DEMOGRAPHICS_HPP_
#define HEPCE_PEOPLE_DEMOGRAPHICS_HPP_

#include <cstdint>

#include <hepce/data/life.hpp>

namespace hepce::people {
class LifeInfo {
public:
    LifeInfo(uint16_t age = 0, data::Sex sex = data::Sex::kMale,
             bool alive = true, bool boomer = false,
             data::DeathReason death_reason = data::DeathReason::kNa);

    /// Advances the person's age and time-dependent state by one timestep.
    void Grow();

    /// Marks the person as dead for the supplied reason.
    /// @param death_reason Reason for death.
    void Die(data::DeathReason death_reason = data::DeathReason::kBackground);

    /// Returns the person's age in months.
    int GetAgeAsMonths() const { return static_cast<int>(_age); }

    /// Returns the person's age in years.
    float GetAgeAsYears() const { return static_cast<float>(_age) / 12.0; }

    /// Returns the person's sex.
    data::Sex GetSex() const { return _sex; }

    /// Returns whether the person is alive.
    bool IsAlive() const { return _alive; }

    /// Returns whether the person is in the boomer classification.
    bool IsBoomer() const { return _boomer; }

    /// Returns the person's death reason.
    data::DeathReason GetDeathReason() const { return _death_reason; }

private:
    uint16_t _age;
    data::Sex _sex;
    bool _alive;
    bool _boomer;
    data::DeathReason _death_reason;
};
} // namespace hepce::people

#endif