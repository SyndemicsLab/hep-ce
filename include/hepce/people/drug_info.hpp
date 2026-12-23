////////////////////////////////////////////////////////////////////////////////
// File: drug_info.hpp                                                        //
// Project: hep-ce                                                            //
// Created Date: 2026-12-18                                                   //
// Author: Matthew Carroll                                                    //
// -----                                                                      //
// Last Modified: 2026-12-22                                                  //
// Modified By: Matthew Carroll                                               //
// -----                                                                      //
// Copyright (c) 2026 Syndemics Lab at Boston Medical Center                  //
////////////////////////////////////////////////////////////////////////////////
#ifndef HEPCE_PEOPLE_DRUGINFO_HPP_
#define HEPCE_PEOPLE_DRUGINFO_HPP_

#include <cstdint>

#include <hepce/data/drug.hpp>

namespace hepce::people {
class DrugInfo {
public:
    /// Sets the person's drug-use behavior.
    void ChangeBehavior(int timestep, data::Behavior behavior);
    data::Behavior CurrentBehavior() const { return _behavior; }

    void Overdose();
    bool IsOverdosing() { return _current_overdose; }
    int LastActiveTimestep() const {
        return static_cast<int>(_time_of_last_usage);
    }

    void ProgressTimestep(int timestep);

    void NextMOUD(int timestep);
    data::MOUD CurrentMOUD() { return _moud; }

private:
    void ResetOverdose() { _current_overdose = false; }

    data::Behavior _behavior;
    int16_t _time_of_last_usage;

    bool _current_overdose;
    uint16_t _overdose_count;

    data::MOUD _moud;
    int16_t _time_started_moud;
    int16_t _concurrent_moud_months;
    int16_t _total_moud_months;
    int16_t _stage;
};
} // namespace hepce::people

#endif