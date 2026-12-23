////////////////////////////////////////////////////////////////////////////////
// File: treatment_info.cpp                                                   //
// Project: hep-ce                                                            //
// Created Date: 2026-12-22                                                   //
// Author: Matthew Carroll                                                    //
// -----                                                                      //
// Last Modified: 2026-12-22                                                  //
// Modified By: Matthew Carroll                                               //
// -----                                                                      //
// Copyright (c) 2026 Syndemics Lab at Boston Medical Center                  //
////////////////////////////////////////////////////////////////////////////////

#include <hepce/people/treatment_info.hpp>

namespace hepce::people {
TreatmentInfo::TreatmentInfo(uint16_t starts_count,
                             uint16_t withdrawals_count,
                             uint16_t toxic_reactions_count,
                             uint16_t completions_count,
                             uint16_t salvages_count,
                             int16_t treatment_time_start, bool in_treatment,
                             bool in_salvage_treatment) {
    _starts_count = starts_count;
    _withdrawals_count = withdrawals_count;
    _toxic_reactions_count = toxic_reactions_count;
    _completions_count = completions_count;
    _salvages_count = salvages_count;
    _treatment_time_start = treatment_time_start;
    _in_treatment = in_treatment;
    _in_salvage_treatment = in_salvage_treatment;
}

void TreatmentInfo::Start(int timestep, bool salvage) {
    // Can't start treatment if we're already on it
    if (_in_treatment || _in_salvage_treatment) {
        return;
    }

    _in_treatment = true;
    _treatment_time_start = timestep;

    if (salvage) {
        _in_salvage_treatment = true;
        _salvages_count++;
    } else {
        _starts_count++;
    }
}

void TreatmentInfo::React() {
    if (!_in_treatment && !_in_salvage_treatment) {
        return;
    }
    _toxic_reactions_count++;
}

// There are 3 options once treatment is started:
// 1. The person withdraws early/LTFU
// 2. The person completes the treatment
// 3. The person completes but fails to achieve SVR
void TreatmentInfo::Withdrawal() {
    if (!_in_treatment && !_in_salvage_treatment) {
        return;
    }
    _withdrawals_count++;
    EndTreatment();
}
void TreatmentInfo::Complete() {
    if (!_in_treatment && !_in_salvage_treatment) {
        return;
    }
    _completions_count++;
    EndTreatment();
}
void TreatmentInfo::Fail() {
    if (!_in_treatment && !_in_salvage_treatment) {
        return;
    }
    EndTreatment();
}

void TreatmentInfo::EndTreatment() {
    _in_treatment = false;
    _in_salvage_treatment = false;
}
} // namespace hepce::people