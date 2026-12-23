////////////////////////////////////////////////////////////////////////////////
// File: hcv_info.cpp                                                         //
// Project: hep-ce                                                            //
// Created Date: 2026-12-18                                                   //
// Author: Matthew Carroll                                                    //
// -----                                                                      //
// Last Modified: 2026-12-18                                                  //
// Modified By: Matthew Carroll                                               //
// -----                                                                      //
// Copyright (c) 2026 Syndemics Lab at Boston Medical Center                  //
////////////////////////////////////////////////////////////////////////////////

#include <hepce/people/hcv_info.hpp>

namespace hepce::people {
HCVInfo::HCVInfo(data::HCV hcv_status, bool seropositive, bool genotype_three,
                 uint16_t infection_count, uint16_t acute_clearance_count,
                 uint16_t svr_count, int time_changed) {
    _hcv_status = hcv_status;
    _seropositive = seropositive;
    _geno_three = genotype_three;
    _infection_count = infection_count;
    _acute_clearance_count = acute_clearance_count;
    _svr_count = svr_count;
    _time_changed = time_changed;
}

void HCVInfo::Clear(int timestep, bool acute) {
    _hcv_status = data::HCV::kNone;
    _time_changed = timestep;
    if (acute) {
        _acute_clearance_count++;
    } else {
        _svr_count++;
    }
}

void HCVInfo::Infect(int timestep, bool genotype_three) {
    if (_hcv_status != data::HCV::kNone) {
        return;
    }
    _hcv_status = data::HCV::kAcute;
    _time_changed = timestep;
    _seropositive = true;
    _infection_count++;
    if (genotype_three) {
        _geno_three = true;
    }
}

void HCVInfo::ProgressInfection(int timestep) {
    if (_hcv_status == data::HCV::kNone) {
        // warn not accute, revert to normal infect
        Infect(timestep);
    } else if (_hcv_status == data::HCV::kChronic) {
        // quick exit, no place to progress to
        return;
    }
    _time_changed = timestep;
    _hcv_status = data::HCV::kChronic;
}

} // namespace hepce::people