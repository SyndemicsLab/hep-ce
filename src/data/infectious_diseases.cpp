////////////////////////////////////////////////////////////////////////////////
// File: infectious_diseases.cpp                                              //
// Project: hep-ce                                                            //
// Created Date: 2026-12-23                                                   //
// Author: Matthew Carroll                                                    //
// -----                                                                      //
// Last Modified: 2026-12-23                                                  //
// Modified By: Matthew Carroll                                               //
// -----                                                                      //
// Copyright (c) 2026 Syndemics Lab at Boston Medical Center                  //
////////////////////////////////////////////////////////////////////////////////

#include <hepce/data/infectious_diseases.hpp>

#include <hepce/utils/formatting.hpp>

namespace hepce::data {
std::ostream &operator<<(std::ostream &os, const Disease &inst) {
    switch (inst) {
    case Disease::kHCV:
        os << "hcv";
        break;
    case Disease::kHIV:
        os << "hiv";
        break;
    default:
        os << "na";
        break;
    }
    return os;
}

Disease &operator<<(Disease &inst, const std::string &str) {
    const std::string temp_string = utils::ToLower(str);
    if (temp_string == "hiv") {
        inst = Disease::kHIV;
    } else {
        inst = Disease::kHCV;
    }
    return inst;
}

std::ostream &operator<<(std::ostream &os, const HCV &inst) {
    switch (inst) {
    case HCV::kAcute:
        os << "acute";
        break;
    case HCV::kChronic:
        os << "chronic";
        break;
    default:
        os << "none";
        break;
    }
    return os;
}

HCV &operator<<(HCV &inst, const std::string &str) {
    const std::string temp_string = utils::ToLower(str);
    if (temp_string == "acute") {
        inst = HCV::kAcute;
    } else if (temp_string == "chronic") {
        inst = HCV::kChronic;
    } else {
        inst = HCV::kNone;
    }
    return inst;
}

std::ostream &operator<<(std::ostream &os, const HIV &inst) {
    switch (inst) {
    case HIV::kHiUn:
        os << "hi-un";
        break;
    case HIV::kHiSu:
        os << "hi-su";
        break;
    case HIV::kLoUn:
        os << "lo-un";
        break;
    case HIV::kLoSu:
        os << "lo-su";
        break;
    default:
        os << "none";
        break;
    }
    return os;
}

HIV &operator<<(HIV &inst, const std::string &str) {
    const std::string temp_string = utils::ToLower(str);
    if (temp_string == "hi-un") {
        inst = HIV::kHiUn;
    } else if (temp_string == "hi-su") {
        inst = HIV::kHiSu;
    } else if (temp_string == "lo-un") {
        inst = HIV::kLoUn;
    } else if (temp_string == "lo-su") {
        inst = HIV::kLoSu;
    } else {
        inst = HIV::kNone;
    }
    return inst;
}
} // namespace hepce::data
