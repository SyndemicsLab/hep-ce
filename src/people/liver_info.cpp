////////////////////////////////////////////////////////////////////////////////
// File: liver_info.cpp                                                       //
// Project: hep-ce                                                            //
// Created Date: 2026-12-18                                                   //
// Author: Matthew Carroll                                                    //
// -----                                                                      //
// Last Modified: 2026-12-22                                                  //
// Modified By: Matthew Carroll                                               //
// -----                                                                      //
// Copyright (c) 2026 Syndemics Lab at Boston Medical Center                  //
////////////////////////////////////////////////////////////////////////////////

#include <hepce/people/liver_info.hpp>

namespace hepce::people {
LiverInfo::LiverInfo(data::FibrosisState fib_state,
                     data::MeasuredFibrosisState measured_fib_state,
                     data::HCCState hcc_state, bool diagnosed_hcc,
                     bool had_second_test, int16_t time_last_progression,
                     int16_t time_last_staged) {
    _fib_state = fib_state;
    _measured_fib_state = measured_fib_state;
    _hcc_state = hcc_state;
    _diagnosed_hcc = diagnosed_hcc;
    _had_second_test = had_second_test;
    _time_last_progression = time_last_progression;
    _time_last_staged = time_last_staged;
}

void LiverInfo::DiagnoseFibrosis(int timestep,
                                 data::MeasuredFibrosisState measured) {
    _time_last_staged = timestep;
    _measured_fib_state = measured;
}

void LiverInfo::DiagnoseHCC(int timestep) { _diagnosed_hcc = true; }

void LiverInfo::ProgressHCC(int timestep) {
    if (_hcc_state < data::HCCState::kLate) {
        _hcc_state++;
    } else {
        // warn
    }
}

void LiverInfo::ProgressFibrosis(int timestep) {
    if (_fib_state < data::FibrosisState::kDecomp) {
        _time_last_progression = timestep;
        _fib_state++;
    } else {
        // warn
    }
}

void LiverInfo::GiveSecondTest() { _had_second_test = true; }

bool LiverInfo::IsCirrhotic() const {
    if (_fib_state == data::FibrosisState::kF4 ||
        _fib_state == data::FibrosisState::kDecomp) {
        return true;
    }
    return false;
}
} // namespace hepce::people