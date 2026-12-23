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