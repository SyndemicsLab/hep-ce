////////////////////////////////////////////////////////////////////////////////
// File: hiv_info.cpp                                                         //
// Project: hep-ce                                                            //
// Created Date: 2026-12-23                                                   //
// Author: Matthew Carroll                                                    //
// -----                                                                      //
// Last Modified: 2026-12-23                                                  //
// Modified By: Matthew Carroll                                               //
// -----                                                                      //
// Copyright (c) 2026 Syndemics Lab at Boston Medical Center                  //
////////////////////////////////////////////////////////////////////////////////

#include <hepce/people/hiv_info.hpp>

namespace hepce::people {
HIVInfo::HIVInfo(data::HIV state, int16_t time_changed,
                 uint16_t low_cd4_month_count) {
    _state = state;
    _time_changed = time_changed;
    _low_cd4_month_count = low_cd4_month_count;
}
} // namespace hepce::people
