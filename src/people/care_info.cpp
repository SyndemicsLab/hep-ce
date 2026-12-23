////////////////////////////////////////////////////////////////////////////////
// File: care_info.cpp                                                        //
// Project: hep-ce                                                            //
// Created Date: 2026-12-18                                                   //
// Author: Matthew Carroll                                                    //
// -----                                                                      //
// Last Modified: 2026-12-23                                                  //
// Modified By: Matthew Carroll                                               //
// -----                                                                      //
// Copyright (c) 2026 Syndemics Lab at Boston Medical Center                  //
////////////////////////////////////////////////////////////////////////////////

#include <hepce/people/care_info.hpp>

namespace hepce::people {
void CareInfo::Screen(
    int timestep = 0, data::ScreeningTest test = data::ScreeningTest::kAb,
    data::ScreeningType type = data::ScreeningType::kBackground) {
    _time_screen_changed = timestep;
    if (test == data::ScreeningTest::kAb) {
        _ab_test_count++;
    } else {
        _rna_test_count++;
    }
    _screen_type = type;
}

void CareInfo::Diagnose(int timestep, data::Disease disease,
                        bool false_positive) {
    if (false_positive) {
        _false_positives++;
        return;
    }
    _currently_id[disease] = true;

    if (disease == data::Disease::kHCV) {
        _timestep_identified = timestep;
        _identification_count++;
        _antibodies = true;
    }
}

void CareInfo::ClearDiagnosis(int timestep, data::Disease disease,
                              bool false_negative) {
    if (disease == data::Disease::kHIV) {
        // There is no cure for HIV currently
        return;
    }
    if (_currently_id[disease]) {
        _identified_clearances++;
    }
    _time_screen_changed = timestep;
    _currently_id[disease] = false;
    if (false_negative) {
        _false_negatives++;
    }
}

void CareInfo::Link(int timestep = 0) {
    _time_link_changed = timestep;
    _link_state = data::LinkageState::kLinked;
    _link_count++;
}

void CareInfo::Unlink(int timestep = 0) {
    _time_link_changed = timestep;
    _link_state = data::LinkageState::kUnlinked;
}
} // namespace hepce::people