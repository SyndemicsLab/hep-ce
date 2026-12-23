////////////////////////////////////////////////////////////////////////////////
// File: pregnancy_info.cpp                                                   //
// Project: hep-ce                                                            //
// Created Date: 2026-12-22                                                   //
// Author: Matthew Carroll                                                    //
// -----                                                                      //
// Last Modified: 2026-12-23                                                  //
// Modified By: Matthew Carroll                                               //
// -----                                                                      //
// Copyright (c) 2026 Syndemics Lab at Boston Medical Center                  //
////////////////////////////////////////////////////////////////////////////////

#include <hepce/people/pregnancy_info.hpp>

namespace hepce::people {
void PregnancyInfo::Impregnate(int timestep) {
    _pregnancy_count++;
    _pregnancy_change_time = static_cast<int16_t>(timestep);
    _state = data::PregnancyState::kPregnant;
}

void PregnancyInfo::Stillbirth(int timestep) {
    _stillbirth_count++;
    _pregnancy_change_time = static_cast<int16_t>(timestep);
    _state = data::PregnancyState::kRestrictedPostpartum;
}

void PregnancyInfo::ProgressPostpartum(data::PregnancyState state) {
    _state = state;
}

void PregnancyInfo::Birth(int timestep, const data::Child child,
                          bool hcv_exposed) {
    // NOTE: A person can be in postpartum state before giving birth (i.e. multiple births)
    if (hcv_exposed) {
        _hcv_exposure_count++;
    }
    if (child.hcv != data::HCV::kNone) {
        _hcv_infection_count++;
    }
    if (child.tested) {
        _hcv_test_count++;
    }
    _children.push_back(child);
    _infant_count++;
    _pregnancy_change_time = static_cast<int16_t>(timestep);
    _state = data::PregnancyState::kRestrictedPostpartum;
}

void PregnancyInfo::EndPostpartum(int timestep) {
    _pregnancy_change_time = static_cast<int16_t>(timestep);
    _state = data::PregnancyState::kNone;
}
} // namespace hepce::people