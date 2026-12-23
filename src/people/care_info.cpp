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
CareInfo::CareInfo(data::ScreeningType screen_type, uint16_t ab_tests,
                   uint16_t rna_tests, uint16_t id_count, int time_screened,
                   int time_identified, bool antibodies, bool currently_hcv_id,
                   data::LinkageState link_state, uint16_t link_count,
                   int time_link_changed, uint16_t diagnoses,
                   uint16_t id_clearances, uint16_t false_negatives,
                   uint16_t false_positives) {
    _screen_type = screen_type;
    _ab_test_count = ab_tests;
    _rna_test_count = rna_tests;
    _identification_count = id_count;
    _time_screen_changed = time_screened;
    _timestep_identified = time_identified;
    _antibodies = antibodies;
    _currently_id[data::Disease::kHCV] = currently_hcv_id;

    _link_state = link_state;
    _link_count = link_count;
    _time_link_changed = time_link_changed;
    _diagnoses = diagnoses;
    _identified_clearances = id_clearances;
    _false_negatives = false_negatives;
    _false_positives = false_positives;
}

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