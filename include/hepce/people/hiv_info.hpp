////////////////////////////////////////////////////////////////////////////////
// File: hiv_info.hpp                                                         //
// Project: hep-ce                                                            //
// Created Date: 2026-12-18                                                   //
// Author: Matthew Carroll                                                    //
// -----                                                                      //
// Last Modified: 2026-12-23                                                  //
// Modified By: Matthew Carroll                                               //
// -----                                                                      //
// Copyright (c) 2026 Syndemics Lab at Boston Medical Center                  //
////////////////////////////////////////////////////////////////////////////////
#ifndef HEPCE_PEOPLE_HIVINFO_HPP_
#define HEPCE_PEOPLE_HIVINFO_HPP_

#include <cstdint>
#include <hepce/data/infectious_diseases.hpp>

namespace hepce::people {
class HIVInfo {
public:
    HIVInfo(data::HIV state = data::HIV::kNone, int16_t time_changed = -1,
            uint16_t low_cd4_month_count = 0);

    inline void Infect(int timestep) {
        if (_state != data::HIV::kNone) {
            return;
        }
        _state = data::HIV::kHiUn;
        _time_changed = static_cast<int16_t>(timestep);
    }

    inline void ProgressTimestep() {
        if (_state == data::HIV::kLoUn || _state == data::HIV::kLoSu) {
            _low_cd4_month_count++;
        }
    }

    inline data::HIV GetHIVStatus() const { return _state; }

private:
    data::HIV _state;
    int16_t _time_changed;
    uint16_t _low_cd4_month_count;
};
} // namespace hepce::people

#endif