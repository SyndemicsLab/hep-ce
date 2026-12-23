////////////////////////////////////////////////////////////////////////////////
// File: hiv_treatment_internals.hpp                                          //
// Project: hep-ce                                                            //
// Created Date: 2025-04-21                                                   //
// Author: Matthew Carroll                                                    //
// -----                                                                      //
// Last Modified: 2026-12-21                                                  //
// Modified By: Matthew Carroll                                               //
// -----                                                                      //
// Copyright (c) 2025-2026 Syndemics Lab at Boston Medical Center             //
////////////////////////////////////////////////////////////////////////////////
#ifndef HEPCE_EVENT_HIV_TREATMENTINTERNALS_HPP_
#define HEPCE_EVENT_HIV_TREATMENTINTERNALS_HPP_

#include <hepce/utils/pair_hashing.hpp>

#include "base_treatment_internals.hpp"

namespace hepce {
namespace event {
class HIVTreatment : public virtual TreatmentBase {
public:
    struct HivTreatmentData {
        double course_cost = 0.0;
        double toxicity_prob = 0.0;
        double withdrawal_prob = 0.0;
        int suppression_months = -1;
        int restore_high_cd4_months = -1;
    };

    using hivtreatmentmap_t = std::unordered_map<std::string, HivTreatmentData>;

    using hivutilitymap_t =
        std::unordered_map<utils::tuple_2i, double, utils::key_hash_2i,
                           utils::key_equal_2i>;

    // Factory
    static std::unique_ptr<Event> Create(const data::Inputs &inputs,
                                         const std::string &log_name);

    HIVTreatment(const data::Inputs &inputs, const std::string &log)
        : TreatmentBase("hiv_treatment", inputs, log) {
        LoadData();
    }
    ~HIVTreatment() = default;

    void Execute(people::Person &person,
                 const model::Sampler &sampler) override;

    // Cloning
    std::unique_ptr<Event> clone() const override {
        return std::make_unique<HIVTreatment>(GetInputs(), GetLogName());
    }

private:
    hivutilitymap_t _utility_data;
    hivtreatmentmap_t _treatment_sql_data;
    std::string _course_name;

    void LoadData();

    inline data::InfectionType GetInfectionType() const override {
        return data::InfectionType::kHiv;
    }

    inline const std::string HIVTreatmentSQL() const {
        return "SELECT course, cost, toxicity_prob, withdrawal_prob, "
               "months_to_suppression, months_to_high_cd4 FROM hiv_treatments;";
    }

    inline const std::string HIVUtilitySQL() const {
        return "SELECT HIV_trt, CD4_count, utility FROM HIV_table;";
    }

    static void CallbackTreatment(std::any &storage,
                                  const SQLite::Statement &stmt) {
        std::any_cast<hivtreatmentmap_t &>(
            storage)[stmt.getColumn(0).getText()] = {
            stmt.getColumn(1).getDouble(), stmt.getColumn(2).getDouble(),
            stmt.getColumn(3).getDouble(), stmt.getColumn(4).getInt(),
            stmt.getColumn(5).getInt()};
    }

    static void CallbackUtility(std::any &storage,
                                const SQLite::Statement &stmt) {
        const std::string hiv_treatment_text = stmt.getColumn(0).getString();
        const std::string cd4_count_text = stmt.getColumn(1).getString();
        // either ON or OFF treatment
        int hiv_treatment = (hiv_treatment_text == "ON") ? 1 : 0;
        // either high or low CD4 count
        int cd4_count = (cd4_count_text == "high") ? 1 : 0;
        utils::tuple_2i key = std::make_tuple(hiv_treatment, cd4_count);
        std::any_cast<hivutilitymap_t &>(storage)[key] =
            stmt.getColumn(2).getDouble();
    }

    inline bool IsLowCD4(people::Person &person) {
        if ((person.GetHIVDetails().hiv == data::HIV::kLoUn) ||
            (person.GetHIVDetails().hiv == data::HIV::kLoSu)) {
            return true;
        }
        return false;
    }

    inline void RestoreHighCD4(people::Person &person) {
        if (person.GetHIVDetails().hiv == data::HIV::kLoUn) {
            person.SetHIV(data::HIV::kHiUn);
        } else if (person.GetHIVDetails().hiv == data::HIV::kLoSu) {
            person.SetHIV(data::HIV::kHiSu);
        }
    }

    void ResetUtility(people::Person &person) const override;

    bool InitiateTreatment(people::Person &person,
                           const model::Sampler &sampler);

    bool Withdraws(people::Person &person, const model::Sampler &sampler);

    void CheckIfExperienceToxicity(people::Person &person,
                                   const model::Sampler &sampler);

    /// @brief Used to set person's HIV utility after engaging with treatment
    /// @param
    void SetTreatmentUtility(people::Person &person);

    /// @brief Used to reset person's HIV utility after discontinuing treatment
    /// @param
    void ResetUtility(people::Person &person);

    void ApplySuppression(people::Person &person);

    void LoseSuppression(people::Person &person);
};
} // namespace event
} // namespace hepce

#endif // HEPCE_EVENT_HIV_TREATMENTINTERNALS_HPP_