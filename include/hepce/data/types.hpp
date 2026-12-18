////////////////////////////////////////////////////////////////////////////////
// File: types.hpp                                                            //
// Project: hep-ce                                                            //
// Created Date: 2025-04-17                                                   //
// Author: Matthew Carroll                                                    //
// -----                                                                      //
// Last Modified: 2026-12-18                                                  //
// Modified By: Matthew Carroll                                               //
// -----                                                                      //
// Copyright (c) 2025-2026 Syndemics Lab at Boston Medical Center             //
////////////////////////////////////////////////////////////////////////////////
#ifndef HEPCE_DATA_TYPES_HPP_
#define HEPCE_DATA_TYPES_HPP_

#include <ostream>
#include <sstream>
#include <string>
#include <vector>

namespace hepce {
namespace data {
/// Builds the CSV header used for population output.
/// @param pregnancy Include pregnancy columns.
/// @param hcc Include HCC columns.
/// @param overdose Include overdose columns.
/// @param hiv Include HIV columns.
/// @param moud Include MOUD columns.
/// @return A comma-separated population header.
inline static const std::string
POPULATION_HEADERS(bool pregnancy = false, bool hcc = false,
                   bool overdose = false, bool hiv = false, bool moud = false) {
    std::stringstream headers;
    // basic characteristics
    headers << "sex,age,is_alive,boomer_classification,death_reason,";
    // BehaviorDetails
    headers << "drug_behavior,time_last_active_drug_use,";
    // HCVDetails
    headers << "hcv,fibrosis_state,is_genotype_three,seropositive,time_hcv_"
               "changed,time_fibrosis_state_changed,times_hcv_infected,times_"
               "acute_cleared,svrs,";
    // HIVDetails
    std::string hiv_details =
        hiv ? "hiv,time_hiv_changed,low_cd4_months_count," : "NULL,-1,0,";
    headers << hiv_details;
    // HCCDetails
    std::string hcc_details = hcc ? "hcc_state,hcc_diagnosed," : "NULL,false,";
    headers << hcc_details;
    // overdose characteristics
    std::string overdoses =
        overdose ? "currently_overdosing,num_overdoses," : "false,0,";
    headers << overdoses;
    // MOUDDetails
    std::string moud_details =
        moud ? "moud_state,time_started_moud,current_moud_state_concurrent_"
               "months,total_moud_months,"
             : "0,-1,0,0,";
    headers << moud_details;
    // PregnancyDetails
    std::string pregnancy_details =
        pregnancy ? "pregnancy_state,time_of_pregnancy_change,pregnancy_count,"
                    "num_infants,num_stillbirths,num_infant_hcv_exposures,num_"
                    "infant_hcv_infections,num_infant_hcv_tests,"
                  : "-1,-1,0,0,0,0,0,0,";
    headers << pregnancy_details;
    // StagingDetails
    headers << "measured_fibrosis_state,had_second_test,time_of_last_staging,";
    // LinkageDetails
    headers << "hcv_link_state,time_of_hcv_link_change,hcv_link_count,";
    if (hiv) {
        headers << "hiv_link_state,time_of_hiv_link_change,hiv_link_count,";
    } else {
        headers << "0,-1,0,";
    }
    // ScreeningDetails
    headers << "time_of_last_hcv_screening,num_hcv_ab_tests,num_hcv_rna_tests,"
               "hcv_antibody_positive,hcv_identified,time_hcv_identified,num_"
               "hcv_identifications,hcv_screening_type,num_hcv_false_negatives,"
               "identifications_cleared,";
    if (hiv) {
        headers
            << "time_of_last_hiv_screening,num_hiv_ab_tests,num_hiv_rna_tests,"
               "hiv_antibody_positive,hiv_identified,time_hiv_identified,num_"
               "hiv_identified,hiv_screening_type,";
    } else {
        headers << "-1,0,0,false,false,-1,0,NULL,";
    }
    // TreatmentDetails
    headers << "initiated_hcv_treatment,time_of_hcv_treatment_initiation,num_"
               "hcv_treatment_starts,num_hcv_treatment_withdrawals,num_hcv_"
               "treatment_toxic_reactions,num_completed_hcv_treatments,num_hcv_"
               "salvages,in_hcv_salvage_treatment,";
    if (hiv) {
        headers << "initiated_hiv_treatment,time_of_hiv_treatment_initiation,"
                   "num_hiv_treatment_starts,num_hiv_treatment_withdrawals,num_"
                   "hiv_treatment_toxic_reactions,";
    } else {
        headers << "false,-1,0,0,0,";
    }
    // Utility - NOTE: While LifetimeUtility values are listed here, they cannot
    // be assigned when creating a new Person. They are effectively read-only.
    headers << "behavior_utility,liver_utility,treatment_utility,background_"
               "utility,moud_utility,overdose_utility,";
    if (hiv) {
        headers << "hiv_utility,";
    } else {
        headers << "1.0,";
    }
    headers << "min_utility,mult_utility,discounted_min_utility,discounted_"
               "mult_utility,";
    // Lifespan
    headers << "life_span,discounted_life_span";
    return headers.str();
}

/// @brief Infection types tracked for all Persons
enum class InfectionType : int {
    kHcv = 0,  ///< Hepatitis C Virus
    kHiv = 1,  ///< Human Immunodeficiency Virus
    kCount = 2 ///< Count of `InfectionType` Enum
};
/// Writes an infection type to a stream.
std::ostream &operator<<(std::ostream &os, const InfectionType &inst);
/// Parses an infection type from a string.
InfectionType &operator<<(InfectionType &inst, const std::string &str);
/// Advances an infection type to its next enumerator.
InfectionType &operator++(InfectionType &inst);

/// @brief Opioid Usage Behavior Classification
/// @details There are five possible possible usage classifications.
enum class Behavior {
    kNever = 0,              ///< No history of opioid use
    kFormerNoninjection = 1, ///< Former non-injection opioid use
    kFormerInjection = 2,    ///< Former injection opioid use
    kNoninjection = 3,       ///< Non-injection opioid use
    kInjection = 4,          ///< Injection opioid use
    kCount = 5               ///< Count of `Behavior` Enum
};
/// Writes a behavior classification to a stream.
std::ostream &operator<<(std::ostream &os, const Behavior &inst);
/// Parses a behavior classification from a string.
Behavior &operator<<(Behavior &inst, const std::string &str);

/// @brief Opioid Use Disorder Treatment States (MOUDs)
enum class MOUD {
    kNone = 0,    ///< Never in MOUD
    kCurrent = 1, ///< Currently in MOUD
    kPost = 2,    ///< Recently dropped out of MOUD
    kCount = 3    ///< Count of `MOUD` Enum
};
/// Writes a MOUD state to a stream.
std::ostream &operator<<(std::ostream &os, const MOUD &inst);
/// Parses a MOUD state from a string.
MOUD &operator<<(MOUD &inst, const std::string &str);

/// @brief Pregnancy Classification
/// @details There are three possible pregnancy states.
enum class PregnancyState {
    kNa = -1,                  ///< Pregnancy is not active
    kNone = 0,                 ///< Never pregnant
    kPregnant = 1,             ///< Actively pregnant
    kRestrictedPostpartum = 2, ///< Unable to get Pregnant Period
    kYearOnePostpartum = 3,    ///< Remaining Year 1 Postpartum
    kYearTwoPostpartum = 4,    ///< Year 2 Postpartum
    kCount = 5                 ///< Count of `PregnancyState` Enum
};
/// Writes a pregnancy state to a stream.
std::ostream &operator<<(std::ostream &os, const PregnancyState &inst);
/// Parses a pregnancy state from a string.
PregnancyState &operator<<(PregnancyState &inst, const std::string &str);

enum class UtilityType : int {
    kMin = 0,  ///< Minimum Utility
    kMult = 1, ///< Multiplicative Utility
    kCount = 2 ///< Count of elements in `UtilityType` Enum
};

struct HIVDetails {
    HIV hiv = HIV::kNone;
    int time_changed = -1;
    int low_cd4_months_count = 0;
};
/// Writes HIV details to a stream.
std::ostream &operator<<(std::ostream &os, const HIVDetails &inst);

struct HCCDetails {
    HCCState hcc_state = HCCState::kNone;
    bool hcc_diagnosed = false;
};
/// Writes HCC details to a stream.
std::ostream &operator<<(std::ostream &os, const HCCDetails &inst);

/// @brief Attributes describing drug use behavior
struct BehaviorDetails {
    Behavior behavior = Behavior::kNever;
    int time_last_active = -1;
};
/// Writes behavior details to a stream.
std::ostream &operator<<(std::ostream &os, BehaviorDetails const &behav);

/// @brief Attributes describing MOUD status
struct MOUDDetails {
    MOUD moud_state = MOUD::kNone;
    int stage = 0;
    int time_started_moud = -1;
    int current_state_concurrent_months = 0;
    int total_moud_months = 0;
};
/// Writes MOUD details to a stream.
std::ostream &operator<<(std::ostream &os, MOUDDetails const &mdet);

/// @brief Attributes describing pregnancy
struct Child {
    HCV hcv = HCV::kNone;
    bool tested = false;
};
/// Writes child details to a stream.
std::ostream &operator<<(std::ostream &os, Child const &inst);
struct PregnancyDetails {
    PregnancyState pregnancy_state = PregnancyState::kNa;
    int time_of_pregnancy_change = -1;
    int count = 0;
    int num_infants = 0;
    int num_stillbirths = 0;
    int num_hcv_exposures = 0;
    int num_hcv_infections = 0;
    int num_hcv_tests = 0;
    std::vector<Child> children = {};
};
/// Writes pregnancy details to a stream.
std::ostream &operator<<(std::ostream &os, PregnancyDetails const &pdet);

/// @brief Person attributes describing clinically assessed liver stage
struct StagingDetails {
    MeasuredFibrosisState measured_fibrosis_state =
        MeasuredFibrosisState::kNone;
    bool had_second_test = false;
    int time_of_last_staging = -1;
};
/// Writes staging details to a stream.
std::ostream &operator<<(std::ostream &os, StagingDetails const &sdet);

/// @brief Attributes describing treatment state
struct TreatmentDetails {
    bool initiated_treatment = false;
    int time_of_treatment_initiation = -1;
    int num_starts = 0;
    int num_withdrawals = 0;
    int num_toxic_reactions = 0;
    int num_completed = 0;
    int num_salvages = 0;
    bool in_salvage_treatment = false;
};
/// Writes treatment details to a stream.
std::ostream &operator<<(std::ostream &os, TreatmentDetails const &tdet);

/// @brief Attributes describing a person's quality of life across the
/// course of their life
struct LifetimeUtility {
    double mult_util = 0.0;
    double min_util = 0.0;
    double discount_min_util = 0.0;
    double discount_mult_util = 0.0;
};
/// Writes lifetime utility details to a stream.
std::ostream &operator<<(std::ostream &os, LifetimeUtility const &lu);
/// Compares two lifetime utility values.
bool operator==(LifetimeUtility const &lhs, LifetimeUtility const &rhs);

/// @brief Attributes for an associated cost and utility
struct CostUtil {
    double cost = 0.0;
    double util = 0.0;
};
/// Writes cost and utility details to a stream.
std::ostream &operator<<(std::ostream &os, CostUtil const &lu);
/// Compares two cost and utility values.
bool operator==(CostUtil const &lhs, CostUtil const &rhs);

struct PersonSelect {
    // basic characteristics
    Sex sex = Sex::kMale;
    int age = 0;
    bool is_alive = true;
    bool boomer_classification = false;
    DeathReason death_reason = DeathReason::kNa;
    // BehaviorDetails
    Behavior drug_behavior = Behavior::kNever;
    int time_last_active_drug_use = -1;
    // HCVDetails
    HCV hcv = HCV::kNone;
    FibrosisState fibrosis_state = FibrosisState::kNone;
    bool is_genotype_three = false;
    bool seropositive = false;
    int time_hcv_changed = -1;
    int time_fibrosis_state_changed = -1;
    int times_hcv_infected = 0;
    int times_acute_cleared = 0;
    int svrs = 0;
    // HIVDetails
    HIV hiv = HIV::kNone;
    int time_hiv_changed = -1;
    int low_cd4_months_count = 0;
    // HCCDetails
    HCCState hcc_state = HCCState::kNone;
    bool hcc_diagnosed = false;
    // Overdoses
    int num_overdoses = 0;
    bool currently_overdosing = false;
    // MOUDDetails
    MOUD moud_state = MOUD::kNone;
    int time_started_moud = -1;
    int current_moud_concurrent_months = 0;
    int total_moud_months = 0;
    // PregnancyDetails - NOTE: No instantiation of the children born prior to
    // this simulation run in the `children' vector.
    PregnancyState pregnancy_state = PregnancyState::kNa;
    int time_of_pregnancy_change = -1;
    int pregnancy_count = 0;
    int num_infants = 0;
    int num_stillbirths = 0;
    int num_infant_hcv_exposures = 0;
    int num_infant_hcv_infections = 0;
    int num_infant_hcv_tests = 0;
    // StagingDetails
    MeasuredFibrosisState measured_fibrosis_state =
        MeasuredFibrosisState::kNone;
    bool had_second_test = false;
    int time_of_last_staging = -1;
    // LinkageDetails
    // HCV
    LinkageState hcv_link_state = LinkageState::kNever;
    int time_of_hcv_link_change = -1;
    ScreeningType hcv_link_type = ScreeningType::kNa;
    int hcv_link_count = 0;
    // HIV
    LinkageState hiv_link_state = LinkageState::kNever;
    int time_of_hiv_link_change = -1;
    ScreeningType hiv_link_type = ScreeningType::kNa;
    int hiv_link_count = 0;
    // ScreeningDetails
    // HCV
    int time_of_last_hcv_screening = -1;
    int num_hcv_ab_tests = 0;
    int num_hcv_rna_tests = 0;
    bool hcv_antibody_positive = false;
    int hcv_identified = false;
    int time_hcv_identified = -1;
    int times_hcv_identified = 0;
    int num_hcv_false_negatives = 0;
    int hcv_identifications_cleared = 0;
    // HIV
    int time_of_last_hiv_screening = -1;
    int num_hiv_ab_tests = 0;
    int num_hiv_rna_tests = 0;
    bool hiv_antibody_positive = false;
    int hiv_identified = false;
    int time_hiv_identified = -1;
    int times_hiv_identified = 0;
    // TreatmentDetails
    // HCV
    bool initiated_hcv_treatment = false;
    int time_of_hcv_treatment_initiation = -1;
    int num_hcv_treatment_starts = 0;
    int num_hcv_treatment_withdrawals = 0;
    int num_hcv_treatment_toxic_reactions = 0;
    int num_completed_hcv_treatments = 0;
    int num_hcv_salvages = 0;
    bool in_hcv_salvage = false;
    // HIV - NOTE: No salvage analogue for HIV, so values stay default.
    // Also, there is no "completing" HIV treatment since it cannot be cured.
    bool initiated_hiv_treatment = false;
    int time_of_hiv_treatment_initiation = -1;
    int num_hiv_treatment_starts = 0;
    int num_hiv_treatment_withdrawals = 0;
    int num_hiv_treatment_toxic_reactions = 0;
    // NOTE: No CostTracker. Costs are only those accrued during the time
    // horizon of the simulation
    // UtilityTracker
    double behavior_utility = 1.0;
    double liver_utility = 1.0;
    double treatment_utility = 1.0;
    double background_utility = 1.0;
    double hiv_utility = 1.0;
    double moud_utility = 1.0;
    double overdose_utility = 1.0;
    // NOTE: Like cost, LifetimeUtility, life_span, and discounted_life_span are
    // used to track only the accumulation over the course of the simulated time
    // horizon, so they are not used when creating a new person.
};
} // namespace data
} // namespace hepce

#endif // HEPCE_DATA_TYPES_HPP_
