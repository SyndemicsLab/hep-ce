////////////////////////////////////////////////////////////////////////////////
// File: hiv_treatment.cpp                                                    //
// Project: hep-ce                                                            //
// Created Date: 2025-04-21                                                   //
// Author: Matthew Carroll                                                    //
// -----                                                                      //
// Last Modified: 2026-12-21                                                  //
// Modified By: Matthew Carroll                                               //
// -----                                                                      //
// Copyright (c) 2025-2026 Syndemics Lab at Boston Medical Center             //
////////////////////////////////////////////////////////////////////////////////

// Library Includes
#include <hepce/utils/config.hpp>

// Local Includes
#include "internals/hiv_treatment_internals.hpp"

namespace hepce {
namespace event {
// Factory
std::unique_ptr<Event> HIVTreatment::Create(const data::Inputs &inputs,
                                            const std::string &log_name) {
    return std::make_unique<HIVTreatment>(inputs, log_name);
}

// Execute
void HIVTreatment::Execute(people::Person &person,
                           const model::Sampler &sampler) {
    if (!ValidExecute(person)) {
        return;
    }
    if (person.GetLinkageDetails(GetInfectionType()).link_state !=
        data::LinkageState::kLinked) {
        return;
    }

    if (LostToFollowUp(person, sampler)) {
        return;
    }

    AddEventCost(person, GetTreatmentCosts().treatment);

    // Determine if Person initiates treatment
    if (!person.GetTreatmentDetails(GetInfectionType()).initiated_treatment &&
        !InitiateTreatment(person, sampler)) {
        return;
    }

    AddEventCost(person, _treatment_sql_data[_course_name].course_cost);
    SetTreatmentUtility(person);

    CheckIfExperienceToxicity(person, sampler);

    if (Withdraws(person, sampler)) {
        LoseSuppression(person);
    }

    int time_since_init =
        GetTimeSince(person, person.GetTreatmentDetails(GetInfectionType())
                                 .time_of_treatment_initiation);
    // apply suppression if the person has been in treatment long enough
    // must equal suppression months so that this is only triggered at the
    // time of having been in treatment long enough
    if (time_since_init ==
        _treatment_sql_data[_course_name].suppression_months) {
        ApplySuppression(person);
    }

    // if person is has a low CD4/T-cell count and has been on treatment
    // long enough, restore their CD4 count to high
    if (IsLowCD4(person) &&
        time_since_init ==
            _treatment_sql_data[_course_name].restore_high_cd4_months) {
        RestoreHighCD4(person);
    }
}

void HIVTreatment::LoadData() {
    _course_name =
        utils::GetStringFromConfig("hiv_treatment.course", GetInputs());

    std::any storage = hivtreatmentmap_t{};
    GetInputs().SelectFromDatabase(HIVTreatmentSQL(), CallbackTreatment,
                                   storage, {});
    _treatment_sql_data = std::any_cast<hivtreatmentmap_t>(storage);

    storage = hivutilitymap_t{};
    GetInputs().SelectFromDatabase(HIVUtilitySQL(), CallbackUtility, storage,
                                   {});
    _utility_data = std::any_cast<hivutilitymap_t>(storage);
}

// Private Methods
bool HIVTreatment::InitiateTreatment(people::Person &person,
                                     const model::Sampler &sampler) {
    // do not start treatment if the individual is not eligible
    if (!IsEligible(person)) {
        return false;
    }
    // TODO We need to incorporate a treatment initialization probability for HIV
    // if (sampler.GetDecision({GetTreatmentProbabilities().initialization}) ==
    //     0) {
    //     person.InitiateTreatment(GetInfectionType());
    //     return true;
    // }
    return false;
}

void HIVTreatment::ResetUtility(people::Person &person) const {
    utils::tuple_2i key;
    switch (person.GetHIVDetails().hiv) {
    case data::HIV::kHiSu:
    case data::HIV::kHiUn:
        key = std::make_tuple(0, 1);
        person.SetUtility(_utility_data.at(key), GetUtilityCategory());
        break;
    case data::HIV::kLoSu:
    case data::HIV::kLoUn:
        key = std::make_tuple(0, 0);
        person.SetUtility(_utility_data.at(key), GetUtilityCategory());
        break;
    default:
        break;
    }
}

bool HIVTreatment::Withdraws(people::Person &person,
                             const model::Sampler &sampler) {
    if (_treatment_sql_data[_course_name].withdrawal_prob == 0) {
        // spdlog::get("main")->warn(
        //     "HIV treatment withdrawal probability is "
        //     "0. If this isn't intended, check your inputs!");
    }

    if (sampler.GetDecision(
            {_treatment_sql_data[_course_name].withdrawal_prob}) == 0) {
        person.AddWithdrawal(GetInfectionType());
        QuitEngagement(person);
        return true;
    }
    return false;
}

void HIVTreatment::CheckIfExperienceToxicity(people::Person &person,
                                             const model::Sampler &sampler) {
    if (sampler.GetDecision(
            {_treatment_sql_data[_course_name].toxicity_prob}) == 1) {
        return;
    }
    person.AddToxicReaction(GetInfectionType());
    AddEventCost(person, GetTreatmentCosts().toxicity);
    AddEventUtility(person, GetTreatmentUtilities().toxicity);
}

/// @brief Used to set person's HIV utility after engaging with treatment
/// @param
void HIVTreatment::SetTreatmentUtility(people::Person &person) {
    utils::tuple_2i key;
    switch (person.GetHIVDetails().hiv) {
    case data::HIV::kHiSu:
    case data::HIV::kHiUn:
        key = std::make_tuple(1, 1);
        AddEventUtility(person, _utility_data[key]);
        break;
    case data::HIV::kLoSu:
    case data::HIV::kLoUn:
        key = std::make_tuple(1, 0);
        AddEventUtility(person, _utility_data[key]);
        break;
    default:
        break;
    }
}

/// @brief Used to reset person's HIV utility after discontinuing treatment
/// @param
void HIVTreatment::ResetUtility(people::Person &person) {
    utils::tuple_2i key;
    switch (person.GetHIVDetails().hiv) {
    case data::HIV::kHiSu:
    case data::HIV::kHiUn:
        key = std::make_tuple(0, 1);
        AddEventUtility(person, _utility_data[key]);
        break;
    case data::HIV::kLoSu:
    case data::HIV::kLoUn:
        key = std::make_tuple(0, 0);
        AddEventUtility(person, _utility_data[key]);
        break;
    default:
        break;
    }
}

void HIVTreatment::ApplySuppression(people::Person &person) {
    switch (person.GetHIVDetails().hiv) {
    case data::HIV::kHiUn:
        person.SetHIV(data::HIV::kHiSu);
        break;
    case data::HIV::kLoUn:
        person.SetHIV(data::HIV::kLoSu);
        break;
    default:
        break;
    }
}

void HIVTreatment::LoseSuppression(people::Person &person) {
    switch (person.GetHIVDetails().hiv) {
    case data::HIV::kHiSu:
        person.SetHIV(data::HIV::kHiUn);
        break;
    case data::HIV::kLoSu:
        person.SetHIV(data::HIV::kLoUn);
        break;
    default:
        break;
    }
}

} // namespace event
} // namespace hepce