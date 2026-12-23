////////////////////////////////////////////////////////////////////////////////
// File: care.cpp                                                             //
// Project: hep-ce                                                            //
// Created Date: 2026-12-23                                                   //
// Author: Matthew Carroll                                                    //
// -----                                                                      //
// Last Modified: 2026-12-23                                                  //
// Modified By: Matthew Carroll                                               //
// -----                                                                      //
// Copyright (c) 2026 Syndemics Lab at Boston Medical Center                  //
////////////////////////////////////////////////////////////////////////////////

#include <hepce/data/care.hpp>

#include <hepce/utils/formatting.hpp>

namespace hepce::data {
std::ostream &operator<<(std::ostream &os, const ScreeningTest &inst) {
    switch (inst) {
    case ScreeningTest::kAb:
        os << "antibody";
        break;
    case ScreeningTest::kRna:
        os << "rna";
        break;
    default:
        os << "na";
        break;
    }
    return os;
}
ScreeningTest &operator<<(ScreeningTest &inst, const std::string &str) {
    const std::string temp_string = utils::ToLower(str);
    if (temp_string == "antibody") {
        inst = ScreeningTest::kAb;
    } else if (temp_string == "rna") {
        inst = ScreeningTest::kRna;
    } else {
        inst = ScreeningTest::kNa;
    }
    return inst;
}

std::ostream &operator<<(std::ostream &os, const ScreeningType &inst) {
    switch (inst) {
    case ScreeningType::kBackground:
        os << "background";
        break;
    case ScreeningType::kIntervention:
        os << "intervention";
        break;
    default:
        os << "na";
        break;
    }
    return os;
}
ScreeningType &operator<<(ScreeningType &inst, const std::string &str) {
    const std::string temp_string = utils::ToLower(str);
    if (temp_string == "background") {
        inst = ScreeningType::kBackground;
    } else if (temp_string == "intervention") {
        inst = ScreeningType::kIntervention;
    } else {
        inst = ScreeningType::kNa;
    }
    return inst;
}

std::ostream &operator<<(std::ostream &os, const LinkageState &inst) {
    switch (inst) {
    case LinkageState::kLinked:
        os << "linked";
        break;
    case LinkageState::kUnlinked:
        os << "unlinked";
        break;
    default:
        os << "never";
        break;
    }
    return os;
}
LinkageState &operator<<(LinkageState &inst, const std::string &str) {
    const std::string temp_string = utils::ToLower(str);
    if (temp_string == "linked") {
        inst = LinkageState::kLinked;
    } else if (temp_string == "unlinked") {
        inst = LinkageState::kUnlinked;
    } else {
        inst = LinkageState::kNever;
    }
    return inst;
}
} // namespace hepce::data