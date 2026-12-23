////////////////////////////////////////////////////////////////////////////////
// File: pregnancy_info.hpp                                                   //
// Project: hep-ce                                                            //
// Created Date: 2026-12-18                                                   //
// Author: Matthew Carroll                                                    //
// -----                                                                      //
// Last Modified: 2026-12-23                                                  //
// Modified By: Matthew Carroll                                               //
// -----                                                                      //
// Copyright (c) 2026 Syndemics Lab at Boston Medical Center                  //
////////////////////////////////////////////////////////////////////////////////
#ifndef HEPCE_PEOPLE_PREGNANCYINFO_HPP_
#define HEPCE_PEOPLE_PREGNANCYINFO_HPP_

#include <hepce/data/pregnancy.hpp>

#include <cstdint>
#include <ostream>
#include <string>
#include <vector>

#include <hepce/data/infectious_diseases.hpp>

namespace hepce::people {
class PregnancyInfo {
public:
    PregnancyInfo(data::PregnancyState state = data::PregnancyState::kNa,
                  int16_t pregnancy_change_time = -1,
                  uint16_t pregnancy_count = 0, uint16_t infant_count = 0,
                  uint16_t stillbirth_count = 0,
                  uint16_t hcv_exposure_count = 0,
                  uint16_t hcv_infection_count = 0,
                  uint16_t hcv_test_count = 0);

    void Impregnate(int timestep);

    void Stillbirth(int timestep);
    // Pass-by-value because Child is an enum+bool (very small)
    void Birth(int timestep, const data::Child child, bool hcv_exposed = false);

    void EndPostpartum(int timestep);
    void ProgressPostpartum(data::PregnancyState state);

    inline data::PregnancyState CurrentState() const { return _state; }
    int GetTimeLastPregnancyChange() const {
        return static_cast<int>(_pregnancy_change_time);
    }

private:
    data::PregnancyState _state;
    int16_t _pregnancy_change_time;
    uint16_t _pregnancy_count;
    uint16_t _infant_count;
    uint16_t _stillbirth_count;
    uint16_t _hcv_exposure_count;
    uint16_t _hcv_infection_count;
    uint16_t _hcv_test_count;
    std::vector<data::Child> _children;
};
} // namespace hepce::people

#endif