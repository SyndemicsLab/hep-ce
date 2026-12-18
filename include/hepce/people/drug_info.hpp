////////////////////////////////////////////////////////////////////////////////
// File: drug_info.hpp                                                        //
// Project: hep-ce                                                            //
// Created Date: 2026-12-18                                                   //
// Author: Matthew Carroll                                                    //
// -----                                                                      //
// Last Modified: 2026-12-18                                                  //
// Modified By: Matthew Carroll                                               //
// -----                                                                      //
// Copyright (c) 2026 Syndemics Lab at Boston Medical Center                  //
////////////////////////////////////////////////////////////////////////////////
#ifndef HEPCE_PEOPLE_DRUGINFO_HPP_
#define HEPCE_PEOPLE_DRUGINFO_HPP_

#include <cstdint>

namespace hepce::people {
class DrugInfo {
public:
    /// Sets the person's drug-use behavior.
    void ChangeBehavior(int timestep, int behavior);
    void Overdose(int timestep);

private:
    bool _current_overdose;
    uint16_t _overdose_count;
    int _time_of_last_usage;
};
} // namespace hepce::people

#endif