////////////////////////////////////////////////////////////////////////////////
// File: liver_info.hpp                                                       //
// Project: hep-ce                                                            //
// Created Date: 2026-12-18                                                   //
// Author: Matthew Carroll                                                    //
// -----                                                                      //
// Last Modified: 2026-12-22                                                  //
// Modified By: Matthew Carroll                                               //
// -----                                                                      //
// Copyright (c) 2026 Syndemics Lab at Boston Medical Center                  //
////////////////////////////////////////////////////////////////////////////////
#ifndef HEPCE_PEOPLE_LIVERINFO_HPP_
#define HEPCE_PEOPLE_LIVERINFO_HPP_

#include <hepce/data/liver.hpp>

namespace hepce::people {
class LiverInfo {
public:
    LiverInfo(data::FibrosisState fib_state = data::FibrosisState::kNone,
              data::MeasuredFibrosisState measured_fib_state =
                  data::MeasuredFibrosisState::kNone,
              data::HCCState hcc_state = data::HCCState::kNone,
              bool diagnosed_hcc = false, bool had_second_test = false,
              int16_t time_last_progression = -1,
              int16_t time_last_staged = -1);

    void DiagnoseFibrosis(int timestep, data::MeasuredFibrosisState measured);
    void ProgressFibrosis(int timestep);
    void GiveSecondTest();
    bool IsCirrhotic() const;

    void DiagnoseHCC(int timestep);
    void ProgressHCC(int timestep);

    data::FibrosisState GetFibrosisState() const { return _fib_state; }
    data::MeasuredFibrosisState GetDiagnosedFibrosisState() const {
        return _measured_fib_state;
    }
    data::HCCState GetHCCState() const { return _hcc_state; }
    bool HadSecondTest() const { return _had_second_test; }
    int GetTimeLastProgression() const {
        return static_cast<int>(_time_last_progression);
    }
    int GetTimeLastStaged() const {
        return static_cast<int>(_time_last_staged);
    }

private:
    data::FibrosisState _fib_state;
    data::MeasuredFibrosisState _measured_fib_state;
    data::HCCState _hcc_state;
    bool _diagnosed_hcc;
    bool _had_second_test;
    int16_t _time_last_progression;
    int16_t _time_last_staged;
};
} // namespace hepce::people

#endif