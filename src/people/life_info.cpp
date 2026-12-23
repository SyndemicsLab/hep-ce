////////////////////////////////////////////////////////////////////////////////
// File: life_info.cpp                                                        //
// Project: hep-ce                                                            //
// Created Date: 2026-12-18                                                   //
// Author: Matthew Carroll                                                    //
// -----                                                                      //
// Last Modified: 2026-12-23                                                  //
// Modified By: Matthew Carroll                                               //
// -----                                                                      //
// Copyright (c) 2026 Syndemics Lab at Boston Medical Center                  //
////////////////////////////////////////////////////////////////////////////////

#include <hepce/people/life_info.hpp>

namespace hepce::people {
LifeInfo::LifeInfo(uint16_t age, data::Sex sex, bool alive, bool boomer,
                   data::DeathReason death_reason) {
    _age = age;
    _sex = sex;
    _alive = alive;
    _boomer = boomer;
    _death_reason = death_reason;
}

void LifeInfo::Grow() {
    // UpdateTimers() need to call this from top level?
    _age++;
}

void LifeInfo::Die(data::DeathReason death_reason) {
    _alive = false;
    _death_reason = death_reason;
}
} // namespace hepce::people