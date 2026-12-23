////////////////////////////////////////////////////////////////////////////////
// File: base_linking_internals.hpp                                           //
// Project: hep-ce                                                            //
// Created Date: 2025-04-18                                                   //
// Author: Matthew Carroll                                                    //
// -----                                                                      //
// Last Modified: 2026-12-23                                                  //
// Modified By: Matthew Carroll                                               //
// -----                                                                      //
// Copyright (c) 2025-2026 Syndemics Lab at Boston Medical Center             //
////////////////////////////////////////////////////////////////////////////////
#ifndef HEPCE_EVENT_LINKINGINTERNALS_HPP_
#define HEPCE_EVENT_LINKINGINTERNALS_HPP_

#include <tuple>

#include <hepce/utils/config.hpp>
#include <hepce/utils/formatting.hpp>
#include <hepce/utils/logging.hpp>
#include <hepce/utils/pair_hashing.hpp>

#include "base_event_internals.hpp"

namespace hepce::event {
class LinkingBase : public virtual EventBase {
public:
    using linkmap_t =
        std::unordered_map<utils::tuple_4i, std::pair<double, double>,
                           utils::key_hash_4i, utils::key_equal_4i>;

    // EventBase Constructors
    using EventBase::EventBase;

    virtual ~LinkingBase() = default;

    void Execute(people::Person &person,
                 const model::Sampler &sampler) override {
        if (!ValidExecute(person)) {
            return;
        }
        bool is_linked =
            (person.CareInfo().GetLinkState() == data::LinkageState::kLinked);
        bool is_not_identified = !person.CareInfo().CurrentlyIdentified();
        if (is_linked || is_not_identified) {
            return;
        }

        if (FalsePositive(person)) {
            return;
        }

        double prob = GetLinkProbability(person);
        int time_diff_ls =
            GetTimeSince(person, person.CareInfo().GetTimeLastScreenChange());
        if (prob < 1.0) {
            // check if the person was recently screened, for multiplier
            bool recently_screened = (time_diff_ls <= _recent_screen_cutoff);
            if (GetScalingType() == "exponential") {
                prob = ApplyExpDecay(prob, time_diff_ls);
            } else if (GetScalingType() == "sigmoidal") {
                prob = ApplySigmoidalDecay(prob, time_diff_ls);
            } else if (recently_screened && GetScalingType() == "multiplier") {
                prob = ApplyMultiplier(prob, _scaling_coefficient);
            }
        }

        // draw from link probability
        if (sampler.GetDecision({prob}) == 0) {
            data::ScreeningType st = person.CareInfo().GetScreenType();
            person.CareInfo().Link(person.GetCurrentTimestep());
            if (st == data::ScreeningType::kIntervention) {
                AddEventCost(person, GetInterventionCost());
            }
        }
    }

protected:
    inline bool GetLinkingStratifiedByPregnancy() const {
        return _stratify_by_pregnancy;
    }
    inline double GetInterventionCost() const { return _intervention_cost; }
    inline double GetFalsePositiveCost() const { return _false_positive_cost; }
    inline std::string GetScalingType() const { return _scaling_type; }

    static void CallbackLink(std::any &storage, const SQLite::Statement &stmt) {
        linkmap_t *temp = std::any_cast<linkmap_t>(&storage);
        utils::tuple_4i tup = std::make_tuple(
            stmt.getColumn(0).getInt(), stmt.getColumn(1).getInt(),
            stmt.getColumn(2).getInt(), stmt.getColumn(3).getInt());
        (*temp)[tup] = {stmt.getColumn(4).getDouble(),
                        stmt.getColumn(5).getDouble()};
    }

    inline void LoadLinkingData() {
        std::any storage = linkmap_t{};
        try {
            GetInputs().SelectFromDatabase(LinkSQL(), CallbackLink, storage,
                                           {});
        } catch (std::exception &e) {
            std::stringstream msg;
            msg << "Error getting"
                << " Linking Data: " << e.what();
            hepce::utils::LogError(GetLogName(), msg.str());
            return;
        }
        SetLinkData(std::any_cast<linkmap_t>(storage));
        if (GetLinkData().empty()) {
            std::stringstream s;
            s << "Linking Data is Empty...";
            hepce::utils::LogWarning(GetLogName(), s.str());
#ifdef EXIT_ON_WARNING
            std::exit(EXIT_FAILURE);
#endif
        }
    }

    inline void SetLinkingStratifiedByPregnancy(bool stratify) {
        _stratify_by_pregnancy = stratify;
    }
    inline void SetInterventionCost(double cost) { _intervention_cost = cost; }
    inline void SetFalsePositiveCost(double cost) {
        _false_positive_cost = cost;
    }
    inline void DetermineRecentScreenCutoff(int cutoff) {
        if (_scaling_type == "sigmoidal" && cutoff == -1) {
            // an alternate default value if one is not set
            double sig_def_val = 3.0;
            std::stringstream msg;
            msg << "linking.recent_screen_cutoff not set for sigmoidal scaling."
                << " Using default value: " << sig_def_val
                << " Linking behavior may be unexpected";
            hepce::utils::LogWarning(GetLogName(), msg.str());
            SetRecentScreenCutoff(sig_def_val);
        } else {
            SetRecentScreenCutoff(cutoff);
        }
    }

    inline void SetRecentScreenCutoff(int cutoff) {
        _recent_screen_cutoff = cutoff;
    }

    inline void SetScalingCoefficient(double sc) { _scaling_coefficient = sc; }
    inline void SetScalingType(const std::string scaling_type) {
        if (scaling_type.empty()) {
            std::stringstream msg;
            msg << "Scaling type is Empty:"
                << " linking behavior may be unexpected.";
            hepce::utils::LogWarning(GetLogName(), msg.str());
            return;
        }
        _scaling_type = scaling_type;
    }

    inline void SetLinkData(const linkmap_t &link_data) {
        _link_data = link_data;
    }

    inline linkmap_t GetLinkData() { return _link_data; }

    virtual bool FalsePositive(people::Person &person) = 0;

    virtual const std::string TableName() const = 0;

    inline const std::string LinkSQL() const {
        std::stringstream ss;
        ss << "SELECT age_years, gender, drug_behavior, "
           << ((GetLinkingStratifiedByPregnancy()) ? "pregnancy, " : "-1, ")
           << "background_link_probability, intervention_link_probability "
           << "FROM " << TableName() << ";";
        return ss.str();
    }

    inline double GetLinkProbability(people::Person &person) {
        int age_years = static_cast<int>(person.LifeInfo().GetAgeAsYears());
        int gender = static_cast<int>(person.LifeInfo().GetSex());
        int drug_behavior =
            static_cast<int>(person.DrugInfo().CurrentBehavior());
        int pregnancy = static_cast<int>(person.PregnancyInfo().CurrentState());
        utils::tuple_4i tup =
            std::make_tuple(age_years, gender, drug_behavior, pregnancy);
        auto t = person.CareInfo().GetScreenType();
        if (t == data::ScreeningType::kBackground) {
            return _link_data[tup].first;
        } else if (t == data::ScreeningType::kIntervention) {
            return _link_data[tup].second;
        }
        return 0.0;
    }

    inline void AddFalsePositiveCost(people::Person &person,
                                     const data::CostCategory &category) {
        person.CostingInfo().AddCost(category, GetFalsePositiveCost(),
                                     person.GetCurrentTimestep());
    }

    inline double ApplyMultiplier(double prob, double mult) {
        return utils::RateToProbability(utils::ProbabilityToRate(prob) * mult);
    }

    inline double ApplyExpDecay(double prob, int t) {
        return utils::RateToProbability(utils::ProbabilityToRate(prob) *
                                        exp(-t));
    }

    inline double ApplySigmoidalDecay(double prob, int t) {
        double rate = utils::ProbabilityToRate(prob);
        double scaled_rate = utils::SigmoidalDecay(
            rate, t, _recent_screen_cutoff, _scaling_coefficient);
        return utils::RateToProbability(scaled_rate);
    }

private:
    // properties
    linkmap_t _link_data;
    int _recent_screen_cutoff = -1;
    double _scaling_coefficient = 1.0;
    bool _stratify_by_pregnancy = false;
    double _intervention_cost = 0.0;
    double _false_positive_cost = 0.0;
    std::string _scaling_type;
};
} // namespace hepce::event

#endif // HEPCE_EVENT_LINKINGINTERNALS_HPP_