////////////////////////////////////////////////////////////////////////////////
// File: life.cpp                                                             //
// Project: hep-ce                                                            //
// Created Date: 2026-12-23                                                   //
// Author: Matthew Carroll                                                    //
// -----                                                                      //
// Last Modified: 2026-12-23                                                  //
// Modified By: Matthew Carroll                                               //
// -----                                                                      //
// Copyright (c) 2026 Syndemics Lab at Boston Medical Center                  //
////////////////////////////////////////////////////////////////////////////////

#include <hepce/data/life.hpp>

#include <hepce/utils/formatting.hpp>

namespace hepce::data {
std::ostream &operator<<(std::ostream &os, const Sex &inst) {
    switch (inst) {
    case Sex::kMale:
        os << "male";
        break;
    case Sex::kFemale:
        os << "female";
        break;
    default:
        os << "";
        break;
    }
    return os;
}

Sex &operator<<(Sex &inst, const std::string &str) {
    const std::string temp_string = utils::ToLower(str);
    if (temp_string == "male") {
        inst = Sex::kMale;
    } else {
        inst = Sex::kFemale;
    }
    return inst;
}

std::ostream &operator<<(std::ostream &os, const DeathReason &inst) {
    switch (inst) {
    case DeathReason::kBackground:
        os << "background";
        break;
    case DeathReason::kLiver:
        os << "liver";
        break;
    case DeathReason::kInfection:
        os << "infection";
        break;
    case DeathReason::kAge:
        os << "age";
        break;
    case DeathReason::kOverdose:
        os << "overdose";
        break;
    default:
        os << "na";
        break;
    }
    return os;
}

DeathReason &operator<<(DeathReason &inst, const std::string &str) {
    const std::string temp_string = utils::ToLower(str);
    if (temp_string == "background") {
        inst = DeathReason::kBackground;
    } else if (temp_string == "liver") {
        inst = DeathReason::kLiver;
    } else if (temp_string == "infection") {
        inst = DeathReason::kInfection;
    } else if (temp_string == "age") {
        inst = DeathReason::kAge;
    } else if (temp_string == "overdose") {
        inst = DeathReason::kOverdose;
    } else {
        inst = DeathReason::kNa;
    }
    return inst;
}
} // namespace hepce::data
