////////////////////////////////////////////////////////////////////////////////
// File: drug.cpp                                                             //
// Project: hep-ce                                                            //
// Created Date: 2026-12-23                                                   //
// Author: Matthew Carroll                                                    //
// -----                                                                      //
// Last Modified: 2026-12-23                                                  //
// Modified By: Matthew Carroll                                               //
// -----                                                                      //
// Copyright (c) 2026 Syndemics Lab at Boston Medical Center                  //
////////////////////////////////////////////////////////////////////////////////

#include <hepce/data/drug.hpp>

#include <hepce/utils/formatting.hpp>

namespace hepce::data {
std::ostream &operator<<(std::ostream &os, const Behavior &inst) {
    switch (inst) {
    case Behavior::kFormerInjection:
        os << "former_injection";
        break;
    case Behavior::kFormerNoninjection:
        os << "former_noninjection";
        break;
    case Behavior::kInjection:
        os << "injection";
        break;
    case Behavior::kNoninjection:
        os << "noninjection";
        break;
    default:
        os << "never";
        break;
    }
    return os;
}

Behavior &operator<<(Behavior &inst, const std::string &str) {
    const std::string temp_string = utils::ToLower(str);
    if (temp_string == "former_injection") {
        inst = Behavior::kFormerInjection;
    } else if (temp_string == "former_noninjection") {
        inst = Behavior::kFormerNoninjection;
    } else if (temp_string == "injection") {
        inst = Behavior::kInjection;
    } else if (temp_string == "noninjection") {
        inst = Behavior::kNoninjection;
    } else {
        inst = Behavior::kNever;
    }
    return inst;
}

std::ostream &operator<<(std::ostream &os, const MOUD &inst) {
    switch (inst) {
    case MOUD::kCurrent:
        os << "current";
        break;
    case MOUD::kPost:
        os << "post";
        break;
    default:
        os << "none";
        break;
    }
    return os;
}

MOUD &operator<<(MOUD &inst, const std::string &str) {
    const std::string temp_string = utils::ToLower(str);
    if (temp_string == "current") {
        inst = MOUD::kCurrent;
    } else if (temp_string == "post") {
        inst = MOUD::kPost;
    } else {
        inst = MOUD::kNone;
    }
    return inst;
}

std::ostream &operator<<(std::ostream &os, const MOUDStage &inst) {
    switch (inst) {
    case MOUDStage::kStarting:
        os << "starting";
        break;
    case MOUDStage::kEarly:
        os << "early";
        break;
    case MOUDStage::kSustained:
        os << "sustained";
        break;
    default:
        os << "none";
        break;
    }
    return os;
}

MOUDStage &operator<<(MOUDStage &inst, const std::string &str) {
    const std::string temp_string = utils::ToLower(str);
    if (temp_string == "starting") {
        inst = MOUDStage::kStarting;
    } else if (temp_string == "early") {
        inst = MOUDStage::kEarly;
    } else if (temp_string == "sustained") {
        inst = MOUDStage::kSustained;
    } else {
        inst = MOUDStage::kNone;
    }
    return inst;
}

MOUDStage &operator++(MOUDStage &inst) {
    switch (inst) {
    case MOUDStage::kNone:
        inst = MOUDStage::kStarting;
        break;
    case MOUDStage::kStarting:
        inst = MOUDStage::kEarly;
        break;
    case MOUDStage::kEarly:
        inst = MOUDStage::kSustained;
        break;
    case MOUDStage::kSustained:
        break;
    }
    return inst;
}

MOUDStage operator++(MOUDStage &inst, int) {
    MOUDStage rValue = inst;
    ++inst;
    return rValue;
}
} // namespace hepce::data
