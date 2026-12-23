////////////////////////////////////////////////////////////////////////////////
// File: population_reader.hpp                                                //
// Project: hep-ce                                                            //
// Created Date: 2026-12-23                                                   //
// Author: Matthew Carroll                                                    //
// -----                                                                      //
// Last Modified: 2026-12-23                                                  //
// Modified By: Matthew Carroll                                               //
// -----                                                                      //
// Copyright (c) 2026 Syndemics Lab at Boston Medical Center                  //
////////////////////////////////////////////////////////////////////////////////
#ifndef HEPCE_DATA_POPULATION_READER_HPP_
#define HEPCE_DATA_POPULATION_READER_HPP_

#include <SQLiteCpp/SQLiteCpp.h>

#include <string>

#include <hepce/data/population.hpp>

namespace hepce::data {
std::string PopulationSelectSQL();
PopulationRecord ReadPopulationRecord(const SQLite::Statement &stmt);
} // namespace hepce::data

#endif
