cmake_minimum_required(VERSION 3.27)
set(PRIVATE_MODULE_PATH ${CMAKE_CURRENT_SOURCE_DIR}/cmake)
include(${PRIVATE_MODULE_PATH}/utils.cmake)
hepce_extract_version()

#-------------------------------------------------------------------------------
# Compiler config
#-------------------------------------------------------------------------------
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

#-------------------------------------------------------------------------------
# Project Setup
#-------------------------------------------------------------------------------
project(hepce VERSION ${HEPCE_VERSION} LANGUAGES CXX)
message(STATUS "Build hepce: ${HEPCE_VERSION}")

#-------------------------------------------------------------------------------
# Make all targets build to top level folders in build directory
#-------------------------------------------------------------------------------
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

#-------------------------------------------------------------------------------
# Set default build to release
#-------------------------------------------------------------------------------
# This is a standard recipe for setting a default build type
set(_default_build_type "Release")
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    message(STATUS "Setting build type to '${_default_build_type}' as none was specified.")
    set(CMAKE_BUILD_TYPE
        "${_default_build_type}"
        CACHE STRING "Choose the type of build." FORCE)
    # Set the possible values of build type for cmake-gui
    set_property(CACHE CMAKE_BUILD_TYPE PROPERTY STRINGS "Debug" "Release")
endif()

#-------------------------------------------------------------------------------
# Windows CXX Extensions
#-------------------------------------------------------------------------------
set(CMAKE_CXX_EXTENSIONS OFF)
if(CMAKE_SYSTEM_NAME MATCHES "CYGWIN" OR CMAKE_SYSTEM_NAME MATCHES "MSYS" OR CMAKE_SYSTEM_NAME MATCHES "MINGW")
    set(CMAKE_CXX_EXTENSIONS ON)
endif()


# ------------------------------------------------------------------------------
# Set HEPCE_MASTER_PROJECT to ON if we are building hepce directly
# ------------------------------------------------------------------------------
if(NOT DEFINED HEPCE_MASTER_PROJECT)
    if(CMAKE_CURRENT_SOURCE_DIR STREQUAL CMAKE_SOURCE_DIR)
        set(HEPCE_MASTER_PROJECT ON)
    else()
        set(HEPCE_MASTER_PROJECT OFF)
    endif()
endif()

#-------------------------------------------------------------------------------
# Set all default options
#-------------------------------------------------------------------------------
include(${PRIVATE_MODULE_PATH}/options.cmake)

# ------------------------------------------------------------------------------
# Set position independent code
# ------------------------------------------------------------------------------
if(HEPCE_BUILD_PIC)
    set(CMAKE_POSITION_INDEPENDENT_CODE ON)
endif()

# ------------------------------------------------------------------------------
# Set if the program stops execution on a warning
# ------------------------------------------------------------------------------
if(HEPCE_STOP_ON_WARNINGS)
    add_compile_definitions(EXIT_ON_WARNING)
endif()

#-------------------------------------------------------------------------------
# Building the Library
#-------------------------------------------------------------------------------
add_library(hepce_model)
add_library(hepce::hepce_model ALIAS hepce_model)

set(HEPCE_HEADERS
    include/hepce/hepce.hpp
    include/hepce/version.hpp
    include/hepce/data/care.hpp
    include/hepce/data/costing.hpp
    include/hepce/data/drug.hpp
    include/hepce/data/infectious_diseases.hpp
    include/hepce/data/inputs.hpp
    include/hepce/data/life.hpp
    include/hepce/data/liver.hpp
    include/hepce/data/person.hpp
    include/hepce/data/pregnancy.hpp
    include/hepce/data/population.hpp
    include/hepce/data/population_reader.hpp
    include/hepce/data/writer.hpp

    include/hepce/event/event_factory.hpp
    include/hepce/event/event.hpp

    include/hepce/model/sampler.hpp
    include/hepce/model/simulation.hpp

    include/hepce/people/care_info.hpp
    include/hepce/people/costing_info.hpp
    include/hepce/people/drug_info.hpp
    include/hepce/people/hcv_info.hpp
    include/hepce/people/hiv_info.hpp
    include/hepce/people/life_info.hpp
    include/hepce/people/liver_info.hpp
    include/hepce/people/person.hpp
    include/hepce/people/pregnancy_info.hpp
    include/hepce/people/treatment_info.hpp

    include/hepce/utils/config.hpp
    include/hepce/utils/formatting.hpp
    include/hepce/utils/logging.hpp
    include/hepce/utils/math.hpp
    include/hepce/utils/pair_hashing.hpp

    include/hepce/hepce.hpp
)

set(HEPCE_INTERNAL_HEADERS
    src/event/internals/aging_internals.hpp
    src/event/internals/all_events.hpp
    src/event/internals/base_event_internals.hpp
    src/event/internals/base_linking_internals.hpp
    src/event/internals/base_screening_internals.hpp
    src/event/internals/base_treatment_internals.hpp
    src/event/internals/behavior_changes_internals.hpp
    src/event/internals/death_internals.hpp
    src/event/internals/hcc_internals.hpp
    src/event/internals/hcv_clearance_internals.hpp
    src/event/internals/hcv_infection_internals.hpp
    src/event/internals/hcv_linking_internals.hpp
    src/event/internals/hcv_screening_internals.hpp
    src/event/internals/hcv_treatment_internals.hpp
    src/event/internals/hcv_voluntary_relink_internals.hpp
    src/event/internals/hiv_infection_internals.hpp
    src/event/internals/hiv_linking_internals.hpp
    src/event/internals/hiv_screening_internals.hpp
    src/event/internals/hiv_treatment_internals.hpp
    src/event/internals/moud_internals.hpp
    src/event/internals/overdose_internals.hpp
    src/event/internals/pregnancy_internals.hpp
    src/event/internals/progression_internals.hpp
    src/event/internals/staging_internals.hpp
    
    src/model/internals/simulation_internals.hpp
    src/model/internals/utility_internals.hpp

    src/utils/internals/logging_internals.hpp
)

set(HEPCE_SOURCE_FILES
    src/data/care.cpp
    src/data/costing.cpp
    src/data/drug.cpp
    src/data/infectious_diseases.cpp
    src/data/life.cpp
    src/data/liver.cpp
    src/data/pregnancy.cpp
    src/data/population_reader.cpp
    src/data/writer.cpp

    src/event/aging.cpp
    src/event/behavior_changes.cpp
    src/event/death.cpp
    src/event/event_factory.cpp
    src/event/hcv_clearance.cpp
    src/event/hcv_infection.cpp
    src/event/hcv_linking.cpp
    src/event/hcv_screening.cpp
    src/event/hcv_treatment.cpp
    src/event/hcv_voluntary_relink.cpp
    src/event/hiv_infection.cpp
    src/event/hiv_linking.cpp
    src/event/hiv_screening.cpp
    src/event/hiv_treatment.cpp
    src/event/moud.cpp
    src/event/overdose.cpp
    src/event/pregnancy.cpp
    src/event/progression.cpp
    src/event/staging.cpp

    src/model/sampler.cpp
    src/model/simulation.cpp
    src/model/utility.cpp

    src/people/care_info.cpp
    src/people/costing_info.cpp
    src/people/drug_info.cpp
    src/people/hcv_info.cpp
    src/people/life_info.cpp
    src/people/liver_info.cpp
    src/people/person.cpp
    src/people/pregnancy_info.cpp
    src/people/treatment_info.cpp

    src/utils/logging.cpp
)

target_sources(hepce_model
    PRIVATE
        ${HEPCE_INTERNAL_HEADERS}
        ${HEPCE_SOURCE_FILES}
    PUBLIC
        FILE_SET HEADERS
        BASE_DIRS
            include
        FILES
            ${HEPCE_HEADERS}
    )

#-------------------------------------------------------------------------------
# Linking Libraries
#-------------------------------------------------------------------------------
include(${PRIVATE_MODULE_PATH}/MakeDependenciesAvailable.cmake)

find_package(OpenMP REQUIRED)
find_package(Boost CONFIG REQUIRED)


set(private_deps)
if (HEPCE_CALCULATE_COVERAGE)
    list(APPEND private_deps gcov)
endif()

target_link_libraries(hepce_model
PUBLIC
    Boost::headers
    "$<BUILD_LOCAL_INTERFACE:SQLiteCpp>"
    "$<INSTALL_INTERFACE:SQLiteCpp>"
PRIVATE
    "$<BUILD_LOCAL_INTERFACE:spdlog::spdlog>"
    "$<INSTALL_INTERFACE:spdlog::spdlog>"
    OpenMP::OpenMP_CXX
    ${private_deps}
)

#-------------------------------------------------------------------------------
# Setting library details
#-------------------------------------------------------------------------------
set_target_properties(hepce_model PROPERTIES VERSION ${HEPCE_VERSION} SOVERSION ${HEPCE_VERSION_MAJOR}.${HEPCE_VERSION_MINOR})

include(${PRIVATE_MODULE_PATH}/BuildBinaries.cmake)

#-------------------------------------------------------------------------------
# Install
#-------------------------------------------------------------------------------
include(GNUInstallDirs)
if(HEPCE_INSTALL)
    include(${PRIVATE_MODULE_PATH}/InstallHepce.cmake)
endif()

