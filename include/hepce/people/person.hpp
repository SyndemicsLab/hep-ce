////////////////////////////////////////////////////////////////////////////////
// File: person.hpp                                                           //
// Project: hep-ce                                                            //
// Created Date: 2025-04-17                                                   //
// Author: Matthew Carroll                                                    //
// -----                                                                      //
// Last Modified: 2026-12-18                                                  //
// Modified By: Matthew Carroll                                               //
// -----                                                                      //
// Copyright (c) 2025-2026 Syndemics Lab at Boston Medical Center             //
////////////////////////////////////////////////////////////////////////////////
#ifndef HEPCE_PEOPLE_PERSON_HPP_
#define HEPCE_PEOPLE_PERSON_HPP_

#include <memory>
#include <string>
#include <unordered_map>

#include <hepce/data/types.hpp>
#include <hepce/model/costing.hpp>
#include <hepce/model/utility.hpp>

#include <hepce/people/care_info.hpp>
#include <hepce/people/drug_info.hpp>
#include <hepce/people/hcv_info.hpp>
#include <hepce/people/hiv_info.hpp>
#include <hepce/people/life_info.hpp>
#include <hepce/people/liver_info.hpp>

namespace hepce::people {
class Person {
public:
    /// Destroys the person.
    virtual ~Person() = default;

    /// Person cannot be copy-constructed.
    Person(const Person &) = delete;
    /// Persons cannot be copy-assigned.
    Person &operator=(const Person &) = delete;
    /// Creates an independent copy of the person.
    virtual std::unique_ptr<Person> clone() const = 0;

    /// Creates a person using the supplied logger name.
    /// @param log_name Logger name used by the person.
    static std::unique_ptr<Person>
    Create(const std::string &log_name = "console");

    virtual CareInfo &CareInfo() = 0;
    virtual DrugInfo &DrugInfo() = 0;
    virtual HCVInfo &HCVInfo() = 0;
    virtual HIVInfo &HIVInfo() = 0;
    virtual LifeInfo &LifeInfo() = 0;
    virtual LiverInfo &LiverInfo() = 0;

    /// Sets the person's starting timestep.
    /// @param start_time Starting timestep.
    virtual void SetStartTimestep(const int start_time = 0) = 0;

    /// @brief Move to the next timestep by updating all timers
    virtual void ProgressTimestep() = 0;

    virtual int GetCurrentTimestep() = 0;

    /// Sets the person's state from a selected input record.
    /// @param select Input values used to initialize the person.
    virtual void SetPersonDetails(const data::PersonSelect &select) = 0;

    /// Returns treatment details for the specified infection type.
    virtual data::TreatmentDetails
    GetTreatmentDetails(data::InfectionType it) const = 0;
    /// Records a treatment withdrawal.
    virtual void AddWithdrawal(data::InfectionType it) = 0;
    /// Records a toxic treatment reaction.
    virtual void AddToxicReaction(data::InfectionType it) = 0;
    /// Records a completed treatment course.
    virtual void AddCompletedTreatment(data::InfectionType it) = 0;
    /// Starts treatment for the specified infection type.
    virtual void InitiateTreatment(data::InfectionType it) = 0;
    /// Ends treatment for the specified infection type.
    virtual void EndTreatment(data::InfectionType it) = 0;

    /// Toggles the person's current overdose state.
    virtual void ToggleOverdose() = 0;
    /// Returns whether the person is currently overdosing.
    virtual bool GetCurrentlyOverdosing() const = 0;
    /// Returns the number of overdoses recorded for the person.
    virtual int GetNumberOfOverdoses() const = 0;

    /// Returns the person's MOUD details.
    virtual data::MOUDDetails GetMoudDetails() const = 0;
    // Sets the person's MOUD stage.
    virtual void SetMoudStage(int stage) = 0;
    /// Sets the person's MOUD state.
    virtual void SetMoudState(data::MOUD moud) = 0;
    /// Advances the person's MOUD state.
    virtual void TransitionMOUD() = 0;

    /// Adds undiscounted and discounted cost for a category.
    /// @param base_cost Undiscounted cost.
    /// @param discount_cost Discounted cost.
    /// @param category Cost category.
    virtual void AddCost(double base_cost, double discount_cost,
                         model::CostCategory category) = 0;
    /// Returns costs grouped by category as base and discounted values.
    virtual std::unordered_map<model::CostCategory, std::pair<double, double>>
    GetCosts() const = 0;
    /// Returns total base and discounted costs.
    virtual std::pair<double, double> GetCostTotals() const = 0;

    /// Returns the person's accumulated utility.
    virtual data::LifetimeUtility GetTotalUtility() const = 0;
    /// Accumulates utility using the supplied discount factor.
    virtual void AccumulateTotalUtility(double discount) = 0;
    /// Returns utility values grouped by category.
    virtual std::unordered_map<model::UtilityCategory, double>
    GetUtilities() const = 0;
    /// Sets utility for a category.
    virtual void SetUtility(double util, model::UtilityCategory category) = 0;
    /// Returns the person's undiscounted lifespan.
    virtual int GetLifeSpan() const = 0;
    /// Returns the person's discounted lifespan.
    virtual double GetDiscountedLifeSpan() const = 0;
    /// Adds a discounted lifespan value.
    virtual void AddDiscountedLifeSpan(double discounted_life) = 0;

    /// Returns the person's HIV details.
    virtual data::HIVDetails GetHIVDetails() const = 0;
    /// Sets the person's HIV state.
    virtual void SetHIV(data::HIV hiv) = 0;
    /// Infects the person with HIV.
    virtual void InfectHIV() = 0;

    /// Returns the person's pregnancy details.
    virtual data::PregnancyDetails GetPregnancyDetails() const = 0;
    /// Records a stillbirth.
    virtual void Stillbirth() = 0;
    /// Records a birth and its child details.
    virtual void Birth(const data::Child &child) = 0;
    /// Ends the person's postpartum state.
    virtual void EndPostpartum() = 0;
    /// Makes the person pregnant.
    virtual void Impregnate() = 0;
    /// Records an infant HCV exposure.
    virtual void AddInfantExposure() = 0;
    /// Sets the person's pregnancy state.
    virtual void SetPregnancyState(data::PregnancyState state) = 0;

    /// Returns the person's HCC details.
    virtual data::HCCDetails GetHCCDetails() const = 0;
    /// Sets the person's HCC state.
    virtual void DevelopHCC(data::HCCState state) = 0;
    /// Records an HCC diagnosis.
    virtual void DiagnoseHCC() = 0;

    /// Serializes the person's current state as a population row.
    virtual std::string MakePopulationRow() const = 0;

protected:
    // default constructor. Do not want public access, but need for subclasses.
    Person() = default;
};

using People = std::vector<std::unique_ptr<Person>>;
} // namespace hepce::people

#endif // HEPCE_MODEL_PERSON_HPP_
