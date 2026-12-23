////////////////////////////////////////////////////////////////////////////////
// File: writer.cpp                                                           //
// Project: hep-ce                                                            //
// Created Date: 2025-04-17                                                   //
// Author: Matthew Carroll                                                    //
// -----                                                                      //
// Last Modified: 2026-12-23                                                  //
// Modified By: Matthew Carroll                                               //
// -----                                                                      //
// Copyright (c) 2025-2026 Syndemics Lab at Boston Medical Center             //
////////////////////////////////////////////////////////////////////////////////

#include <hepce/data/writer.hpp>

#include <filesystem>
#include <fstream>
#include <numeric>

#include <hepce/people/person.hpp>
#include <hepce/utils/logging.hpp>

namespace hepce::data {

Writer::Writer(const std::string &directory, const std::string &log_name)
    : _log_name(log_name) {
    if (!std::filesystem::exists(directory)) {
        std::filesystem::create_directory(directory);
    }
}

std::string Writer::WritePopulation(const people::People &population,
                                    const std::string &filename,
                                    const OutputType output_type,
                                    std::vector<int> ids) {
    if (ids.empty()) {
        ids.resize(population.size());
        std::iota(ids.begin(), ids.end(), 1);
    }
    std::filesystem::path path = filename;
    std::ofstream csvStream;
    csvStream.open(path, std::ofstream::out);
    if (!csvStream) {
        hepce::utils::LogError(_log_name,
                               "Unable to open CSV Stream to write!");
        return "";
    }
    csvStream << "id," << POPULATION_HEADERS(true, true, true, true, true)
              << ",cost,discount_cost" << std::endl;
    for (int i = 0; i < population.size(); ++i) {
        csvStream << ids[i] << "," << population.at(i) //->MakePopulationRow()
                  << std::endl;
    }
    csvStream.close();
    return "success";
}

std::string Writer::WriteCostsByCategory(const people::People &population,
                                         const std::string &filename,
                                         const OutputType output_type,
                                         std::vector<int> ids) {
    if (ids.empty()) {
        ids.resize(population.size());
        std::iota(ids.begin(), ids.end(), 1);
    }
    std::filesystem::path path = filename;
    std::ofstream csvStream;
    csvStream.open(path, std::ofstream::out);
    if (!csvStream) {
        hepce::utils::LogError(_log_name,
                               "Unable to open CSV Stream to write!");
        return "";
    }
    csvStream << "id,"
              << "misc,discount_misc,behavior,discount_behavior,screening,"
              << "discount_screening,linking,discount_linking,staging,"
              << "discount_staging,liver,discount_liver,treatment,"
              << "discount_treatment,background,discount_background,"
              << "hiv,discount_hiv" << std::endl;
    for (int i = 0; i < population.size(); ++i) {
        csvStream << ids[i] << ",";
        const auto &person_costs =
            population[i].CostingInfo().GetCostsByCategory();
        for (int j = 0; j < static_cast<int>(hepce::data::CostCategory::kCount);
             ++j) {
            const auto &category_cost =
                person_costs.at(static_cast<hepce::data::CostCategory>(j));
            csvStream << category_cost.cost << "," << category_cost.discount;
            if (static_cast<hepce::data::CostCategory>(j + 1) ==
                hepce::data::CostCategory::kCount) {
                break;
            }
            csvStream << ",";
        }
        csvStream << std::endl;
    }
    csvStream.close();
    return "success";
}
} // namespace hepce::data