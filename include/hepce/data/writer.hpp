////////////////////////////////////////////////////////////////////////////////
// File: writer.hpp                                                           //
// Project: hep-ce                                                            //
// Created Date: 2025-04-17                                                   //
// Author: Matthew Carroll                                                    //
// -----                                                                      //
// Last Modified: 2026-12-22                                                  //
// Modified By: Matthew Carroll                                               //
// -----                                                                      //
// Copyright (c) 2025-2026 Syndemics Lab at Boston Medical Center             //
////////////////////////////////////////////////////////////////////////////////
#ifndef HEPCE_DATA_WRITER_HPP_
#define HEPCE_DATA_WRITER_HPP_

#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include <hepce/people/person.hpp>

namespace hepce::data {
/// Selects whether output is returned as a string or written to a file.
enum class OutputType : uint8_t { kString = 0, kFile = 1, kCount = 2 };
/// Defines output operations for a simulated population.
class Writer {
public:
    /// Creates the concrete population writer.
    /// @param directory Directory used for file output.
    /// @param log_name Logger name used by the writer.
    Writer(const std::string &directory = "",
           const std::string &log_name = "console");

    /// Writes population-level person data.
    /// @param population People whose data should be written.
    /// @param filename Output filename when writing to a file.
    /// @param output_type Selects string or file output.
    /// @param ids Optional person IDs to include.
    /// @return The generated output or an operation status string.
    std::string WritePopulation(const people::People &population,
                                const std::string &filename,
                                const OutputType output_type,
                                std::vector<int> ids = {});

    /// Writes population costs grouped by cost category.
    /// @param population People whose costs should be written.
    /// @param filename Output filename when writing to a file.
    /// @param output_type Selects string or file output.
    /// @param ids Optional person IDs to include.
    /// @return The generated output or an operation status string.
    std::string WriteCostsByCategory(const people::People &population,
                                     const std::string &filename,
                                     const OutputType output_type,
                                     std::vector<int> ids = {});

private:
    const std::string _log_name;
};
} // namespace hepce::data

#endif
