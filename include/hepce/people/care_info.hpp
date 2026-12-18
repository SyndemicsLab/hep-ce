////////////////////////////////////////////////////////////////////////////////
// File: care_info.hpp                                                        //
// Project: hep-ce                                                            //
// Created Date: 2026-12-18                                                   //
// Author: Matthew Carroll                                                    //
// -----                                                                      //
// Last Modified: 2026-12-18                                                  //
// Modified By: Matthew Carroll                                               //
// -----                                                                      //
// Copyright (c) 2026 Syndemics Lab at Boston Medical Center                  //
////////////////////////////////////////////////////////////////////////////////
#ifndef HEPCE_PEOPLE_CAREINFO_HPP_
#define HEPCE_PEOPLE_CAREINFO_HPP_

#include <cstdint>

#include <hepce/data/care.hpp>

namespace hepce::people {
class CareInfo {
public:
    CareInfo(data::ScreeningType screen_type = data::ScreeningType::kNa,
             uint16_t ab_tests = 0, uint16_t rna_tests = 0,
             uint16_t id_count = 0, int time_screened = -1,
             int time_identified = -1, bool antibodies = false,
             bool currently_id = false,
             data::LinkageState link_state = data::LinkageState::kNever,
             uint16_t link_count = 0, int time_link_changed = -1,
             uint16_t diagnoses = 0, uint16_t id_clearances = 0,
             uint16_t false_negatives = 0, uint16_t false_positives = 0) {
        _screen_type = screen_type;
        _ab_test_count = ab_tests;
        _rna_test_count = rna_tests;
        _identification_count = id_count;
        _time_screen_changed = time_screened;
        _timestep_identified = time_identified;
        _antibodies = antibodies;
        _currently_id = currently_id;

        _link_state = link_state;
        _link_count = link_count;
        _time_link_changed = time_link_changed;
        _diagnoses = diagnoses;
        _identified_clearances = id_clearances;
        _false_negatives = false_negatives;
        _false_positives = false_positives;
    }
    void Screen(int timestep = 0,
                data::ScreeningTest test = data::ScreeningTest::kAb,
                data::ScreeningType type = data::ScreeningType::kBackground);
    void Diagnose(int timestep = 0, bool false_positive = false);
    void ClearDiagnosis(int timestep = 0, bool false_negative = false);
    void Link(int timestep = 0);
    void Unlink(int timestep = 0);

    bool HasAntibodies() const { return _antibodies; }
    bool CurrentlyIdentified() const { return _currently_id; }

    data::ScreeningType GetScreenType() const { return _screen_type; }
    uint16_t GetAntibodyTestCount() const { return _ab_test_count; }
    uint16_t GetRNATestCount() const { return _rna_test_count; }
    uint16_t GetIdentificationsCount() const { return _identification_count; }
    int GetTimeLastScreenChange() const { return _time_screen_changed; }
    int GetTimestepIdentified() const { return _timestep_identified; }

    data::LinkageState GetLinkState() const { return _link_state; }
    uint16_t GetDiagnosisCount() const { return _diagnoses; }
    uint16_t GetIdentifiedClearancesCount() const {
        return _identified_clearances;
    }
    uint16_t GetFalseNegativeCount() const { return _false_negatives; }
    uint16_t GetFalsePositiveCount() const { return _false_positives; }

private:
    data::ScreeningType _screen_type;
    uint16_t _ab_test_count;
    uint16_t _rna_test_count;
    uint16_t _identification_count;
    int _time_screen_changed;
    int _timestep_identified;
    bool _antibodies;
    bool _currently_id;

    data::LinkageState _link_state;
    uint16_t _link_count;
    int _time_link_changed;
    uint16_t _diagnoses;
    uint16_t _identified_clearances;
    uint16_t _false_negatives;
    uint16_t _false_positives;
};
} // namespace hepce::people

#endif