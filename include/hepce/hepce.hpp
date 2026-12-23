////////////////////////////////////////////////////////////////////////////////
// File: hepce.hpp                                                            //
// Project: hep-ce                                                            //
// Created Date: 2025-04-17                                                   //
// Author: Matthew Carroll                                                    //
// -----                                                                      //
// Last Modified: 2026-12-23                                                  //
// Modified By: Matthew Carroll                                               //
// -----                                                                      //
// Copyright (c) 2025-2026 Syndemics Lab at Boston Medical Center             //
////////////////////////////////////////////////////////////////////////////////
#ifndef HEPCE_HEPCE_HPP_
#define HEPCE_HEPCE_HPP_

#include <hepce/data/care.hpp>
#include <hepce/data/costing.hpp>
#include <hepce/data/drug.hpp>
#include <hepce/data/infectious_diseases.hpp>
#include <hepce/data/inputs.hpp>
#include <hepce/data/life.hpp>
#include <hepce/data/liver.hpp>
#include <hepce/data/pregnancy.hpp>
#include <hepce/data/types.hpp>
#include <hepce/data/writer.hpp>

#include <hepce/event/event.hpp>
#include <hepce/event/event_factory.hpp>

#include <hepce/model/sampler.hpp>
#include <hepce/model/simulation.hpp>

#include <hepce/people/care_info.hpp>
#include <hepce/people/costing_info.hpp>
#include <hepce/people/drug_info.hpp>
#include <hepce/people/hcv_info.hpp>
#include <hepce/people/hiv_info.hpp>
#include <hepce/people/life_info.hpp>
#include <hepce/people/liver_info.hpp>
#include <hepce/people/person.hpp>
#include <hepce/people/pregnancy_info.hpp>
#include <hepce/people/treatment_info.hpp>

#include <hepce/utils/config.hpp>
#include <hepce/utils/formatting.hpp>
#include <hepce/utils/logging.hpp>
#include <hepce/utils/math.hpp>
#include <hepce/utils/pair_hashing.hpp>

#endif // HEPCE_HEPCE_HPP_