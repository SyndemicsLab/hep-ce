////////////////////////////////////////////////////////////////////////////////
// File: treatment_info.hpp                                                   //
// Project: hep-ce                                                            //
// Created Date: 2026-12-21                                                   //
// Author: Matthew Carroll                                                    //
// -----                                                                      //
// Last Modified: 2026-12-22                                                  //
// Modified By: Matthew Carroll                                               //
// -----                                                                      //
// Copyright (c) 2026 Syndemics Lab at Boston Medical Center                  //
////////////////////////////////////////////////////////////////////////////////
#ifndef HEPCE_PEOPLE_TREATMENTINFO_HPP_
#define HEPCE_PEOPLE_TREATMENTINFO_HPP_

#include <cstdint>

namespace hepce::people {
class TreatmentInfo {
public:
    TreatmentInfo(uint16_t starts_count = 0, uint16_t withdrawals_count = 0,
                  uint16_t toxic_reactions_count = 0,
                  uint16_t completions_count = 0, uint16_t salvages_count = 0,
                  int16_t treatment_time_start = -1,
                  bool in_treatment = false,
                  bool in_salvage_treatment = false);

    void Start(int timestep, bool salvage = false);
    void React();

    int TimeStartedTreatment() const {
        return static_cast<int>(_treatment_time_start);
    }

    // There are 3 options once treatment is started:
    // 1. The person withdraws early/LTFU
    // 2. The person completes the treatment
    // 3. The person completes but fails to achieve SVR
    void Withdrawal();
    void Complete();
    void Fail();

    bool InTreatment() const { return _in_treatment || _in_salvage_treatment; }
    bool InSalvage() const { return _in_salvage_treatment; }

private:
    void EndTreatment();

    uint16_t _starts_count;
    uint16_t _withdrawals_count;
    uint16_t _toxic_reactions_count;
    uint16_t _completions_count;
    uint16_t _salvages_count;
    int16_t _treatment_time_start;
    bool _in_treatment;
    bool _in_salvage_treatment;
};
} // namespace hepce::people

#endif