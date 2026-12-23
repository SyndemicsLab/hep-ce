////////////////////////////////////////////////////////////////////////////////
// File: population_reader.cpp                                                //
// Project: hep-ce                                                            //
// Created Date: 2026-12-23                                                   //
// Author: Matthew Carroll                                                    //
// -----                                                                      //
// Last Modified: 2026-12-23                                                  //
// Modified By: Matthew Carroll                                               //
// -----                                                                      //
// Copyright (c) 2026 Syndemics Lab at Boston Medical Center                  //
////////////////////////////////////////////////////////////////////////////////

#include <hepce/data/population_reader.hpp>

namespace hepce::data {
namespace {
int GetInt(const SQLite::Statement &stmt, const char *name,
           int default_value = 0) {
    const auto column = stmt.getColumn(name);
    return column.isNull() ? default_value : column.getInt();
}

double GetDouble(const SQLite::Statement &stmt, const char *name,
                 double default_value = 0.0) {
    const auto column = stmt.getColumn(name);
    return column.isNull() ? default_value : column.getDouble();
}
} // namespace

std::string PopulationSelectSQL() {
    return "SELECT id, sex, age, is_alive, boomer_classification, "
           "death_reason, drug_behavior, time_last_active_drug_use, hcv, "
           "fibrosis_state, is_genotype_three, seropositive, "
           "time_hcv_changed, time_fibrosis_state_changed, "
           "times_hcv_infected, times_acute_cleared, svrs, hiv, "
           "time_hiv_changed, low_cd4_months_count, hcc_state, "
           "hcc_diagnosed, currently_overdosing, num_overdoses, moud_state, "
           "time_started_moud, current_moud_state_concurrent_months, "
           "total_moud_months, pregnancy_state, time_of_pregnancy_change, "
           "pregnancy_count, num_infants, num_stillbirths, "
           "num_infant_hcv_exposures, num_infant_hcv_infections, "
           "num_infant_hcv_tests, measured_fibrosis_state, had_second_test, "
           "time_of_last_staging, hcv_link_state, time_of_hcv_link_change, "
           "hcv_link_count, hiv_link_state, time_of_hiv_link_change, "
           "hiv_link_count, time_of_last_hcv_screening, num_hcv_ab_tests, "
           "num_hcv_rna_tests, hcv_antibody_positive, hcv_identified, "
           "time_hcv_identified, num_hcv_identifications, "
           "hcv_screening_type, num_hcv_false_negatives, "
           "identifications_cleared, time_of_last_hiv_screening, "
           "num_hiv_ab_tests, num_hiv_rna_tests, hiv_antibody_positive, "
           "hiv_identified, time_hiv_identified, num_hiv_identified, "
           "hiv_screening_type, initiated_hcv_treatment, "
           "time_of_hcv_treatment_initiation, num_hcv_treatment_starts, "
           "num_hcv_treatment_withdrawals, "
           "num_hcv_treatment_toxic_reactions, "
           "num_completed_hcv_treatments, num_hcv_salvages, "
           "in_hcv_salvage_treatment, initiated_hiv_treatment, "
           "time_of_hiv_treatment_initiation, num_hiv_treatment_starts, "
           "num_hiv_treatment_withdrawals, "
           "num_hiv_treatment_toxic_reactions, behavior_utility, "
           "liver_utility, treatment_utility, background_utility, "
           "moud_utility, overdose_utility, hiv_utility, min_utility, "
           "mult_utility, discounted_min_utility, discounted_mult_utility, "
           "life_span, discounted_life_span, cost, discount_cost "
           "FROM population";
}

PopulationRecord ReadPopulationRecord(const SQLite::Statement &stmt) {
    PopulationRecord record;
    record.id = GetInt(stmt, "id");
    record.sex = static_cast<Sex>(GetInt(stmt, "sex"));
    record.age = GetInt(stmt, "age");
    record.is_alive = GetInt(stmt, "is_alive", 1);
    record.boomer_classification = GetInt(stmt, "boomer_classification") != 0;
    record.death_reason =
        static_cast<DeathReason>(GetInt(stmt, "death_reason", -1));

    record.drug_behavior = static_cast<Behavior>(GetInt(stmt, "drug_behavior"));
    record.time_last_active_drug_use =
        GetInt(stmt, "time_last_active_drug_use", -1);
    record.currently_overdosing = GetInt(stmt, "currently_overdosing") != 0;
    record.num_overdoses = GetInt(stmt, "num_overdoses");
    record.moud_state = static_cast<MOUD>(GetInt(stmt, "moud_state"));
    record.time_started_moud = GetInt(stmt, "time_started_moud", -1);
    record.current_moud_concurrent_months =
        GetInt(stmt, "current_moud_state_concurrent_months");
    record.total_moud_months = GetInt(stmt, "total_moud_months");

    record.hcv = static_cast<HCV>(GetInt(stmt, "hcv"));
    record.fibrosis_state =
        static_cast<FibrosisState>(GetInt(stmt, "fibrosis_state", -1));
    record.is_genotype_three = GetInt(stmt, "is_genotype_three") != 0;
    record.seropositive = GetInt(stmt, "seropositive") != 0;
    record.time_hcv_changed = GetInt(stmt, "time_hcv_changed", -1);
    record.time_fibrosis_state_changed =
        GetInt(stmt, "time_fibrosis_state_changed", -1);
    record.times_hcv_infected = GetInt(stmt, "times_hcv_infected");
    record.times_acute_cleared = GetInt(stmt, "times_acute_cleared");
    record.svrs = GetInt(stmt, "svrs");

    record.hiv = static_cast<HIV>(GetInt(stmt, "hiv"));
    record.time_hiv_changed = GetInt(stmt, "time_hiv_changed", -1);
    record.low_cd4_months_count = GetInt(stmt, "low_cd4_months_count");

    record.hcc_state = static_cast<HCCState>(GetInt(stmt, "hcc_state"));
    record.hcc_diagnosed = GetInt(stmt, "hcc_diagnosed") != 0;
    record.measured_fibrosis_state = static_cast<MeasuredFibrosisState>(
        GetInt(stmt, "measured_fibrosis_state", 4));
    record.had_second_test = GetInt(stmt, "had_second_test") != 0;
    record.time_of_last_staging = GetInt(stmt, "time_of_last_staging", -1);

    record.pregnancy_state =
        static_cast<PregnancyState>(GetInt(stmt, "pregnancy_state", -1));
    record.time_of_pregnancy_change =
        GetInt(stmt, "time_of_pregnancy_change", -1);
    record.pregnancy_count = GetInt(stmt, "pregnancy_count");
    record.num_infants = GetInt(stmt, "num_infants");
    record.num_stillbirths = GetInt(stmt, "num_stillbirths");
    record.num_infant_hcv_exposures = GetInt(stmt, "num_infant_hcv_exposures");
    record.num_infant_hcv_infections =
        GetInt(stmt, "num_infant_hcv_infections");
    record.num_infant_hcv_tests = GetInt(stmt, "num_infant_hcv_tests");

    record.hcv_link_state =
        static_cast<LinkageState>(GetInt(stmt, "hcv_link_state"));
    record.time_of_hcv_link_change =
        GetInt(stmt, "time_of_hcv_link_change", -1);
    record.hcv_link_count = GetInt(stmt, "hcv_link_count");
    record.hcv_link_type =
        static_cast<ScreeningType>(GetInt(stmt, "hcv_screening_type", -1));
    record.hiv_link_state =
        static_cast<LinkageState>(GetInt(stmt, "hiv_link_state"));
    record.time_of_hiv_link_change =
        GetInt(stmt, "time_of_hiv_link_change", -1);
    record.hiv_link_count = GetInt(stmt, "hiv_link_count");
    record.hiv_link_type =
        static_cast<ScreeningType>(GetInt(stmt, "hiv_screening_type", -1));

    record.time_of_last_hcv_screening =
        GetInt(stmt, "time_of_last_hcv_screening", -1);
    record.num_hcv_ab_tests = GetInt(stmt, "num_hcv_ab_tests");
    record.num_hcv_rna_tests = GetInt(stmt, "num_hcv_rna_tests");
    record.hcv_antibody_positive = GetInt(stmt, "hcv_antibody_positive") != 0;
    record.hcv_identified = GetInt(stmt, "hcv_identified") != 0;
    record.time_hcv_identified = GetInt(stmt, "time_hcv_identified", -1);
    record.num_hcv_identifications = GetInt(stmt, "num_hcv_identifications");
    record.num_hcv_false_negatives = GetInt(stmt, "num_hcv_false_negatives");
    record.hcv_identifications_cleared =
        GetInt(stmt, "identifications_cleared");

    record.time_of_last_hiv_screening =
        GetInt(stmt, "time_of_last_hiv_screening", -1);
    record.num_hiv_ab_tests = GetInt(stmt, "num_hiv_ab_tests");
    record.num_hiv_rna_tests = GetInt(stmt, "num_hiv_rna_tests");
    record.hiv_antibody_positive = GetInt(stmt, "hiv_antibody_positive") != 0;
    record.hiv_identified = GetInt(stmt, "hiv_identified") != 0;
    record.time_hiv_identified = GetInt(stmt, "time_hiv_identified", -1);
    record.num_hiv_identified = GetInt(stmt, "num_hiv_identified");

    record.initiated_hcv_treatment =
        GetInt(stmt, "initiated_hcv_treatment") != 0;
    record.time_of_hcv_treatment_initiation =
        GetInt(stmt, "time_of_hcv_treatment_initiation", -1);
    record.num_hcv_treatment_starts = GetInt(stmt, "num_hcv_treatment_starts");
    record.num_hcv_treatment_withdrawals =
        GetInt(stmt, "num_hcv_treatment_withdrawals");
    record.num_hcv_treatment_toxic_reactions =
        GetInt(stmt, "num_hcv_treatment_toxic_reactions");
    record.num_completed_hcv_treatments =
        GetInt(stmt, "num_completed_hcv_treatments");
    record.num_hcv_salvages = GetInt(stmt, "num_hcv_salvages");
    record.in_hcv_salvage = GetInt(stmt, "in_hcv_salvage_treatment") != 0;

    record.initiated_hiv_treatment =
        GetInt(stmt, "initiated_hiv_treatment") != 0;
    record.time_of_hiv_treatment_initiation =
        GetInt(stmt, "time_of_hiv_treatment_initiation", -1);
    record.num_hiv_treatment_starts = GetInt(stmt, "num_hiv_treatment_starts");
    record.num_hiv_treatment_withdrawals =
        GetInt(stmt, "num_hiv_treatment_withdrawals");
    record.num_hiv_treatment_toxic_reactions =
        GetInt(stmt, "num_hiv_treatment_toxic_reactions");

    record.behavior_utility = GetDouble(stmt, "behavior_utility", 1.0);
    record.liver_utility = GetDouble(stmt, "liver_utility", 1.0);
    record.treatment_utility = GetDouble(stmt, "treatment_utility", 1.0);
    record.background_utility = GetDouble(stmt, "background_utility", 1.0);
    record.moud_utility = GetDouble(stmt, "moud_utility", 1.0);
    record.overdose_utility = GetDouble(stmt, "overdose_utility", 1.0);
    record.hiv_utility = GetDouble(stmt, "hiv_utility", 1.0);
    record.min_utility = GetDouble(stmt, "min_utility");
    record.mult_utility = GetDouble(stmt, "mult_utility");
    record.discounted_min_utility = GetDouble(stmt, "discounted_min_utility");
    record.discounted_mult_utility = GetDouble(stmt, "discounted_mult_utility");
    record.life_span = GetDouble(stmt, "life_span");
    record.discounted_life_span = GetDouble(stmt, "discounted_life_span");
    record.cost = GetDouble(stmt, "cost");
    record.discount_cost = GetDouble(stmt, "discount_cost");

    return record;
}
} // namespace hepce::data
