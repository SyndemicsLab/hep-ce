////////////////////////////////////////////////////////////////////////////////
// File: person.hpp                                                           //
// Project: hep-ce                                                            //
// Created Date: 2025-04-17                                                   //
// Author: Matthew Carroll                                                    //
// -----                                                                      //
// Last Modified: 2026-12-22                                                  //
// Modified By: Matthew Carroll                                               //
// -----                                                                      //
// Copyright (c) 2025-2026 Syndemics Lab at Boston Medical Center             //
////////////////////////////////////////////////////////////////////////////////
#ifndef HEPCE_PEOPLE_PERSON_HPP_
#define HEPCE_PEOPLE_PERSON_HPP_

#include <hepce/people/care_info.hpp>
#include <hepce/people/costing_info.hpp>
#include <hepce/people/drug_info.hpp>
#include <hepce/people/hcv_info.hpp>
#include <hepce/people/hiv_info.hpp>
#include <hepce/people/life_info.hpp>
#include <hepce/people/liver_info.hpp>
#include <hepce/people/pregnancy_info.hpp>
#include <hepce/people/treatment_info.hpp>

#include <hepce/data/population.hpp>

namespace hepce::people {
class Person {
public:
    Person();
    static Person FromPopulationRecord(const data::PopulationRecord &record);

    int GetId() const { return _id; }

    // Getters for Read-Write Access
    people::CareInfo &CareInfo() { return _care_info; }
    people::CostingInfo &CostingInfo() { return _costing_info; }
    people::DrugInfo &DrugInfo() { return _drug_info; }
    people::HCVInfo &HCVInfo() { return _hcv_info; }
    people::HIVInfo &HIVInfo() { return _hiv_info; }
    people::LifeInfo &LifeInfo() { return _life_info; }
    people::LiverInfo &LiverInfo() { return _liver_info; }
    people::PregnancyInfo &PregnancyInfo() { return _pregnancy_info; }
    people::TreatmentInfo &TreatmentInfo() { return _treatment_info; }

    // Getters for Read-Only Access
    people::CareInfo CareInfo() const { return _care_info; }
    people::CostingInfo CostingInfo() const { return _costing_info; }
    people::DrugInfo DrugInfo() const { return _drug_info; }
    people::HCVInfo HCVInfo() const { return _hcv_info; }
    people::HIVInfo HIVInfo() const { return _hiv_info; }
    people::LifeInfo LifeInfo() const { return _life_info; }
    people::LiverInfo LiverInfo() const { return _liver_info; }
    people::PregnancyInfo PregnancyInfo() const { return _pregnancy_info; }
    people::TreatmentInfo TreatmentInfo() const { return _treatment_info; }

    /// @brief Get the current timestep a person is on.
    /// @return The current timestep
    int GetCurrentTimestep() const {
        return static_cast<int>(_current_timestep);
    }

    /// Sets the person's starting timestep.
    /// @param start_time Starting timestep.
    void SetStartTimestep(const int start_time);

    /// @brief Move to the next timestep by updating all timers
    void ProgressTimestep();

private:
    int _id;
    uint16_t _current_timestep;

    people::CareInfo _care_info;
    people::CostingInfo _costing_info;
    people::DrugInfo _drug_info;
    people::HCVInfo _hcv_info;
    people::HIVInfo _hiv_info;
    people::LifeInfo _life_info;
    people::LiverInfo _liver_info;
    people::PregnancyInfo _pregnancy_info;
    people::TreatmentInfo _treatment_info;
};

using People = std::vector<Person>;
} // namespace hepce::people

#endif // HEPCE_MODEL_PERSON_HPP_
