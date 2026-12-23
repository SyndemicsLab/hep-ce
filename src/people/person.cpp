////////////////////////////////////////////////////////////////////////////////
// File: person.cpp                                                           //
// Project: hep-ce                                                            //
// Created Date: 2025-04-21                                                   //
// Author: Matthew Carroll                                                    //
// -----                                                                      //
// Last Modified: 2026-12-23                                                  //
// Modified By: Matthew Carroll                                               //
// -----                                                                      //
// Copyright (c) 2025-2026 Syndemics Lab at Boston Medical Center             //
////////////////////////////////////////////////////////////////////////////////

// File Header
#include <hepce/people/person.hpp>

namespace hepce::people {
Person::Person() {
    _id = 0;
    _current_timestep = 0;
}

Person Person::FromPopulationRecord(const data::PopulationRecord &record) {
    Person person;
    person._id = record.id;
    person._life_info = people::LifeInfo(
        static_cast<uint16_t>(record.age), record.sex, record.is_alive,
        record.boomer_classification, record.death_reason);
    person._drug_info = people::DrugInfo(
        record.drug_behavior,
        static_cast<int16_t>(record.time_last_active_drug_use),
        record.currently_overdosing,
        static_cast<uint16_t>(record.num_overdoses), record.moud_state,
        static_cast<int16_t>(record.time_started_moud),
        static_cast<int16_t>(record.current_moud_concurrent_months),
        static_cast<int16_t>(record.total_moud_months));
    person._hcv_info = people::HCVInfo(
        record.hcv, record.seropositive, record.is_genotype_three,
        static_cast<uint16_t>(record.times_hcv_infected),
        static_cast<uint16_t>(record.times_acute_cleared),
        static_cast<uint16_t>(record.svrs), record.time_hcv_changed);
    person._hiv_info = people::HIVInfo(record.hiv, record.time_hiv_changed,
                                       record.low_cd4_months_count);
    person._liver_info = people::LiverInfo(
        record.fibrosis_state, record.measured_fibrosis_state, record.hcc_state,
        record.hcc_diagnosed, record.had_second_test,
        static_cast<int16_t>(record.time_fibrosis_state_changed),
        static_cast<int16_t>(record.time_of_last_staging));
    person._pregnancy_info = people::PregnancyInfo(
        record.pregnancy_state,
        static_cast<int16_t>(record.time_of_pregnancy_change),
        static_cast<uint16_t>(record.pregnancy_count),
        static_cast<uint16_t>(record.num_infants),
        static_cast<uint16_t>(record.num_stillbirths),
        static_cast<uint16_t>(record.num_infant_hcv_exposures),
        static_cast<uint16_t>(record.num_infant_hcv_infections),
        static_cast<uint16_t>(record.num_infant_hcv_tests));
    person._care_info = people::CareInfo(
        record.hcv_screening_type,
        static_cast<uint16_t>(record.num_hcv_ab_tests),
        static_cast<uint16_t>(record.num_hcv_rna_tests),
        static_cast<uint16_t>(record.num_hcv_identifications),
        record.time_of_last_hcv_screening, record.time_hcv_identified,
        record.hcv_antibody_positive || record.seropositive,
        record.hcv_identified, record.hcv_link_state,
        static_cast<uint16_t>(record.hcv_link_count),
        record.time_of_hcv_link_change,
        static_cast<uint16_t>(record.num_hcv_identifications),
        static_cast<uint16_t>(record.hcv_identifications_cleared),
        static_cast<uint16_t>(record.num_hcv_false_negatives), 0);
    person._treatment_info = people::TreatmentInfo(
        static_cast<uint16_t>(record.num_hcv_treatment_starts),
        static_cast<uint16_t>(record.num_hcv_treatment_withdrawals),
        static_cast<uint16_t>(record.num_hcv_treatment_toxic_reactions),
        static_cast<uint16_t>(record.num_completed_hcv_treatments),
        static_cast<uint16_t>(record.num_hcv_salvages),
        static_cast<int16_t>(record.time_of_hcv_treatment_initiation),
        record.initiated_hcv_treatment, record.in_hcv_salvage);
    person._costing_info = people::CostingInfo(
        record.behavior_utility, record.liver_utility, record.treatment_utility,
        record.background_utility, record.hiv_utility, record.moud_utility,
        record.overdose_utility,
        {record.mult_utility, record.min_utility, record.discounted_min_utility,
         record.discounted_mult_utility},
        static_cast<uint16_t>(record.life_span), record.discounted_life_span,
        {record.cost, record.discount_cost});
    return person;
}

void Person::ProgressTimestep() {
    _current_timestep++;
    DrugInfo().ProgressTimestep(GetCurrentTimestep());
    HIVInfo().ProgressTimestep();
}

void Person::SetStartTimestep(const int start_time) {
    if (start_time > UINT16_MAX) {
        throw std::invalid_argument("Invalid start time.");
    } else if (start_time < 0) {
        throw std::invalid_argument("Invalid start time.");
    }
    _current_timestep = static_cast<uint16_t>(start_time);
}

} // namespace hepce::people
