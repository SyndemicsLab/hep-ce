////////////////////////////////////////////////////////////////////////////////
// File: hcv_info.hpp                                                         //
// Project: hep-ce                                                            //
// Created Date: 2026-12-18                                                   //
// Author: Matthew Carroll                                                    //
// -----                                                                      //
// Last Modified: 2026-12-23                                                  //
// Modified By: Matthew Carroll                                               //
// -----                                                                      //
// Copyright (c) 2026 Syndemics Lab at Boston Medical Center                  //
////////////////////////////////////////////////////////////////////////////////
#ifndef HEPCE_PEOPLE_HCVINFO_HPP_
#define HEPCE_PEOPLE_HCVINFO_HPP_

#include <cstdint>

#include <hepce/data/infectious_diseases.hpp>

namespace hepce::people {
class HCVInfo {
public:
    HCVInfo(data::HCV hcv_status = data::HCV::kNone, bool seropositive = false,
            bool genotype_three = false, uint16_t infection_count = 0,
            uint16_t acute_clearance_count = 0, uint16_t svr_count = 0,
            int time_changed = 0) {
        _hcv_status = hcv_status;
        _seropositive = seropositive;
        _geno_three = genotype_three;
        _infection_count = infection_count;
        _acute_clearance_count = acute_clearance_count;
        _svr_count = svr_count;
        _time_changed = time_changed;
    }

    void Infect(int timestep = 0, bool genotype_three = false);
    void ProgressInfection(int timestep = 0);
    void Clear(int timestep = 0, bool acute = false);

    bool IsSeropositive() const { return _seropositive; }
    bool IsGenotypeThree() const { return _geno_three; }

    data::HCV GetHCVStatus() const { return _hcv_status; }
    int GetInfectionCount() const { return static_cast<int>(_infection_count); }
    int GetAcuteClearanceCount() const {
        return static_cast<int>(_acute_clearance_count);
    }
    int GetSVRCount() const { return static_cast<int>(_svr_count); }
    int GetTimeLastHCVChange() const { return _time_changed; }

private:
    data::HCV _hcv_status;
    bool _seropositive;
    bool _geno_three;
    uint16_t _infection_count;
    uint16_t _acute_clearance_count;
    uint16_t _svr_count;
    int _time_changed;
};
} // namespace hepce::people

#endif