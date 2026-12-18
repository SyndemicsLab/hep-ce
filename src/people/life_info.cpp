////////////////////////////////////////////////////////////////////////////////
// File: life_info.cpp                                                        //
// Project: hep-ce                                                            //
// Created Date: 2026-12-18                                                   //
// Author: Matthew Carroll                                                    //
// -----                                                                      //
// Last Modified: 2026-12-18                                                  //
// Modified By: Matthew Carroll                                               //
// -----                                                                      //
// Copyright (c) 2026 Syndemics Lab at Boston Medical Center                  //
////////////////////////////////////////////////////////////////////////////////

#include <hepce/people/life_info.hpp>

namespace hepce::people {
void LifeInfo::Grow() {
    // UpdateTimers() need to call this from top level?
    _age++;
    _lifespan++;
}

void LifeInfo::Die(data::DeathReason death_reason) {
    _alive = false;
    _death_reason = death_reason;
}
} // namespace hepce::people