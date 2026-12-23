////////////////////////////////////////////////////////////////////////////////
// File: drug_info.hpp                                                        //
// Project: hep-ce                                                            //
// Created Date: 2026-12-18                                                   //
// Author: Matthew Carroll                                                    //
// -----                                                                      //
// Last Modified: 2026-12-23                                                  //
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
    DrugInfo(data::Behavior behavior = data::Behavior::kNever,
             int16_t time_of_last_usage = 0, bool current_overdose = false,
             uint16_t overdose_count = 0, data::MOUD moud = data::MOUD::kNone,
             int16_t _time_started_moud = 0,
             int16_t _concurrent_moud_months = 0,
             int16_t _total_moud_months = 0,
             data::MOUDStage _stage = data::MOUDStage::kNone);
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
    void ProgressMOUDStage() {
        if (_stage < data::MOUDStage::kSustained) {
            _stage++;
        }
    }
    int ConcurrentMonths() { return static_cast<int>(_concurrent_moud_months); }

    bool OnMedication() const { return _moud == data::MOUD::kCurrent; }

    data::MOUD CurrentMOUD() const { return _moud; }
    inline data::MOUDStage CurrentMOUDStage() const {
        if (_moud != data::MOUD::kCurrent) {
            return data::MOUDStage::kNone;
        }
        return _stage;
    }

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
    data::MOUDStage _stage;
};
} // namespace hepce::people

#endif