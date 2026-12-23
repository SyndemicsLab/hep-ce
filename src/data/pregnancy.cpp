////////////////////////////////////////////////////////////////////////////////
// File: pregnancy.cpp                                                        //
// Project: hep-ce                                                            //
// Created Date: 2026-12-23                                                   //
// Author: Matthew Carroll                                                    //
// -----                                                                      //
// Last Modified: 2026-12-23                                                  //
// Modified By: Matthew Carroll                                               //
// -----                                                                      //
// Copyright (c) 2026 Syndemics Lab at Boston Medical Center                  //
////////////////////////////////////////////////////////////////////////////////

#include <hepce/data/pregnancy.hpp>

#include <hepce/utils/formatting.hpp>

namespace hepce::data {
std::ostream &operator<<(std::ostream &os, const PregnancyState &inst) {
    switch (inst) {
    case PregnancyState::kRestrictedPostpartum:
        os << "restricted-postpartum";
        break;
    case PregnancyState::kYearOnePostpartum:
        os << "year-one-postpartum";
        break;
    case PregnancyState::kYearTwoPostpartum:
        os << "year-two-postpartum";
        break;
    case PregnancyState::kPregnant:
        os << "pregnant";
        break;
    case PregnancyState::kNone:
        os << "none";
        break;
    default:
        os << "na";
        break;
    }
    return os;
}

PregnancyState &operator<<(PregnancyState &inst, const std::string &str) {
    const std::string temp_string = utils::ToLower(str);
    if (temp_string == "restricted_postpartum") {
        inst = PregnancyState::kRestrictedPostpartum;
    } else if (temp_string == "year_one_postpartum") {
        inst = PregnancyState::kYearOnePostpartum;
    } else if (temp_string == "year_two_postpartum") {
        inst = PregnancyState::kYearTwoPostpartum;
    } else if (temp_string == "pregnant") {
        inst = PregnancyState::kPregnant;
    } else if (temp_string == "none") {
        inst = PregnancyState::kNone;
    } else {
        inst = PregnancyState::kNa;
    }
    return inst;
}

std::ostream &operator<<(std::ostream &os, Child const &inst) {
    os << "HCV State: " << inst.hcv << std::endl;
    os << "Tested for HCV: " << inst.tested << std::endl;
    return os;
}
} // namespace hepce::data
