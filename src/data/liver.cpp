////////////////////////////////////////////////////////////////////////////////
// File: liver.cpp                                                             //
// Project: hep-ce                                                             //
// Created Date: 2026-12-23                                                    //
// Author: Matthew Carroll                                                     //
// -----                                                                       //
// Last Modified: 2026-12-23                                                   //
// Modified By: Matthew Carroll                                                //
// -----                                                                       //
// Copyright (c) 2026 Syndemics Lab at Boston Medical Center                   //
////////////////////////////////////////////////////////////////////////////////

#include <hepce/data/liver.hpp>

#include <hepce/utils/formatting.hpp>

namespace hepce::data {
std::ostream &operator<<(std::ostream &os, const FibrosisState &inst) {
    switch (inst) {
    case FibrosisState::kDecomp:
        os << "decomp";
        break;
    case FibrosisState::kF0:
        os << "f0";
        break;
    case FibrosisState::kF1:
        os << "f1";
        break;
    case FibrosisState::kF2:
        os << "f2";
        break;
    case FibrosisState::kF3:
        os << "f3";
        break;
    case FibrosisState::kF4:
        os << "f4";
        break;
    default:
        os << "none";
        break;
    }
    return os;
}

FibrosisState &operator<<(FibrosisState &inst, const std::string &str) {
    const std::string temp_string = utils::ToLower(str);
    if (temp_string == "decomp") {
        inst = FibrosisState::kDecomp;
    } else if (temp_string == "f0") {
        inst = FibrosisState::kF0;
    } else if (temp_string == "f1") {
        inst = FibrosisState::kF1;
    } else if (temp_string == "f2") {
        inst = FibrosisState::kF2;
    } else if (temp_string == "f3") {
        inst = FibrosisState::kF3;
    } else if (temp_string == "f4") {
        inst = FibrosisState::kF4;
    } else {
        inst = FibrosisState::kNone;
    }
    return inst;
}

FibrosisState &operator++(FibrosisState &inst) {
    switch (inst) {
    case FibrosisState::kF0:
        inst = FibrosisState::kF1;
        break;
    case FibrosisState::kF1:
        inst = FibrosisState::kF2;
        break;
    case FibrosisState::kF2:
        inst = FibrosisState::kF3;
        break;
    case FibrosisState::kF3:
        inst = FibrosisState::kF4;
        break;
    case FibrosisState::kF4:
        inst = FibrosisState::kDecomp;
        break;
    case FibrosisState::kDecomp:
        break;
    default:
        break;
    }
    return inst;
}

FibrosisState operator++(FibrosisState &inst, int) {
    FibrosisState rValue = inst;
    ++inst;
    return rValue;
}

std::ostream &operator<<(std::ostream &os, const HCCState &inst) {
    switch (inst) {
    case HCCState::kEarly:
        os << "early";
        break;
    case HCCState::kLate:
        os << "late";
        break;
    default:
        os << "none";
        break;
    }
    return os;
}

HCCState &operator<<(HCCState &inst, const std::string &str) {
    const std::string temp_string = utils::ToLower(str);
    if (temp_string == "early") {
        inst = HCCState::kEarly;
    } else if (temp_string == "late") {
        inst = HCCState::kLate;
    } else {
        inst = HCCState::kNone;
    }
    return inst;
}

HCCState &operator++(HCCState &inst) {
    switch (inst) {
    case HCCState::kNone:
        inst = HCCState::kEarly;
        break;
    case HCCState::kEarly:
        inst = HCCState::kLate;
        break;
    case HCCState::kLate:
        break;
    }
    return inst;
}

HCCState operator++(HCCState &inst, int) {
    HCCState rValue = inst;
    ++inst;
    return rValue;
}

std::ostream &operator<<(std::ostream &os, const MeasuredFibrosisState &inst) {
    switch (inst) {
    case MeasuredFibrosisState::kDecomp:
        os << "decomp";
        break;
    case MeasuredFibrosisState::kF01:
        os << "f01";
        break;
    case MeasuredFibrosisState::kF23:
        os << "f23";
        break;
    case MeasuredFibrosisState::kF4:
        os << "f4";
        break;
    default:
        os << "none";
        break;
    }
    return os;
}

MeasuredFibrosisState &operator<<(MeasuredFibrosisState &inst,
                                  const std::string &str) {
    const std::string temp_string = utils::ToLower(str);
    if (temp_string == "decomp") {
        inst = MeasuredFibrosisState::kDecomp;
    } else if (temp_string == "f01") {
        inst = MeasuredFibrosisState::kF01;
    } else if (temp_string == "f23") {
        inst = MeasuredFibrosisState::kF23;
    } else if (temp_string == "f4") {
        inst = MeasuredFibrosisState::kF4;
    } else {
        inst = MeasuredFibrosisState::kNone;
    }
    return inst;
}

MeasuredFibrosisState &operator++(MeasuredFibrosisState &inst) {
    switch (inst) {
    case MeasuredFibrosisState::kF01:
        inst = MeasuredFibrosisState::kF23;
        break;
    case MeasuredFibrosisState::kF23:
        inst = MeasuredFibrosisState::kF4;
        break;
    case MeasuredFibrosisState::kF4:
        inst = MeasuredFibrosisState::kDecomp;
        break;
    case MeasuredFibrosisState::kDecomp:
        break;
    default:
        break;
    }
    return inst;
}

MeasuredFibrosisState operator++(MeasuredFibrosisState &inst, int) {
    MeasuredFibrosisState rValue = inst;
    ++inst;
    return rValue;
}
} // namespace hepce::data
