////////////////////////////////////////////////////////////////////////////////
// File: drug_info.cpp                                                        //
// Project: hep-ce                                                            //
// Created Date: 2026-12-22                                                   //
// Author: Matthew Carroll                                                    //
// -----                                                                      //
// Last Modified: 2026-12-23                                                  //
// Modified By: Matthew Carroll                                               //
// -----                                                                      //
// Copyright (c) 2026 Syndemics Lab at Boston Medical Center                  //
////////////////////////////////////////////////////////////////////////////////

#include <hepce/people/drug_info.hpp>

namespace hepce::people {
DrugInfo::DrugInfo(data::Behavior behavior, int16_t time_of_last_usage,
                   bool current_overdose, uint16_t overdose_count,
                   data::MOUD moud, int16_t time_started_moud,
                   int16_t concurrent_moud_months, int16_t total_moud_months,
                   data::MOUDStage stage) {
    _behavior = behavior;
    _time_of_last_usage = time_of_last_usage;
    _current_overdose = current_overdose;
    _overdose_count = overdose_count;
    _moud = moud;
    _time_started_moud = time_started_moud;
    _concurrent_moud_months = concurrent_moud_months;
    _total_moud_months = total_moud_months;
    _stage = stage;
}

void DrugInfo::ProgressTimestep(int timestep) {
    if (_behavior == data::Behavior::kNoninjection ||
        _behavior == data::Behavior::kInjection) {
        _time_of_last_usage = static_cast<int16_t>(timestep);
    }

    if (_moud == data::MOUD::kCurrent) {
        _total_moud_months++;
    }

    _concurrent_moud_months++;
    ProgressMOUDStage();
    ResetOverdose();
}

void DrugInfo::ProgressMOUDStage() {}

void DrugInfo::Overdose() {
    if (_current_overdose) {
        // warn already overdosing
        return;
    }
    _current_overdose = true;
    _overdose_count++;
}

void DrugInfo::ChangeBehavior(int timestep, data::Behavior behavior) {
    // nothing to do -- cannot go back to kNever
    if (behavior == _behavior || behavior == data::Behavior::kNever) {
        return;
    }
    if (behavior == data::Behavior::kNoninjection ||
        behavior == data::Behavior::kInjection) {
        _time_of_last_usage = timestep;
    }
    _behavior = behavior;
}

void DrugInfo::NextMOUD(int timestep) {
    if (_behavior == data::Behavior::kNever) {
        return;
    }
    _concurrent_moud_months = 0;
    if (_moud == data::MOUD::kCurrent) {
        _stage = data::MOUDStage::kNone;
        _moud = data::MOUD::kPost;
    } else if (_moud == data::MOUD::kPost) {
        _stage = data::MOUDStage::kNone;
        _moud = data::MOUD::kNone;
    } else if (_moud == data::MOUD::kNone) {
        _stage = data::MOUDStage::kStarting;
        _moud = data::MOUD::kCurrent;
        _time_started_moud = static_cast<int16_t>(timestep);
    }
}

} // namespace hepce::people