cmake_minimum_required(VERSION 3.21)

project(
    AOWIS_MODEL
    VERSION 0.1.0
    DESCRIPTION "Shared AOWIS server data models, structs, and enums"
    LANGUAGES CXX
)

# Compatibility with the former repository name AOWIS-SERVER-MODEL: consumers
# may still read the variables of the old project() call.
set(AOWIS_SERVER_MODEL_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}" CACHE INTERNAL "Former name of AOWIS_MODEL_SOURCE_DIR")
set(AOWIS_SERVER_MODEL_BINARY_DIR "${CMAKE_CURRENT_BINARY_DIR}" CACHE INTERNAL "Former name of AOWIS_MODEL_BINARY_DIR")

find_package(Qt6 REQUIRED COMPONENTS Core)

# MODEL owns its schema manifest and checks. Every model consumer sees the
# same typed codec and value rules; no dependent repository generates them.
find_package(Python3 REQUIRED COMPONENTS Interpreter)
set(AOWIS_MODEL_GENERATED_DIR "${CMAKE_CURRENT_BINARY_DIR}/generated")
file(GLOB_RECURSE AOWIS_MODEL_SCHEMA_HEADERS
    "${CMAKE_CURRENT_SOURCE_DIR}/include/aowis/model/*.h")
set(AOWIS_MODEL_CODEC_SOURCES
    "${CMAKE_CURRENT_SOURCE_DIR}/src/core/model_codec.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/distribution/model_codec.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/drainage/model_codec.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/hydrology/model_codec.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/simulation/model_codec.cpp")
set(AOWIS_MODEL_VALUE_RULE_SOURCES
    "${CMAKE_CURRENT_SOURCE_DIR}/src/core/model_value_validation.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/distribution/model_value_validation.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/drainage/model_value_validation.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/hydrology/model_value_validation.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/simulation/model_value_validation.cpp")
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS
    ${AOWIS_MODEL_SCHEMA_HEADERS}
    "${CMAKE_CURRENT_SOURCE_DIR}/tools/check_model_codec.py"
    "${CMAKE_CURRENT_SOURCE_DIR}/docs/model_codec_fields.json"
    ${AOWIS_MODEL_CODEC_SOURCES}
    ${AOWIS_MODEL_VALUE_RULE_SOURCES})
execute_process(
    COMMAND "${Python3_EXECUTABLE}"
        "${CMAKE_CURRENT_SOURCE_DIR}/tools/check_model_codec.py"
        "${CMAKE_CURRENT_SOURCE_DIR}/include/aowis/model"
        "${CMAKE_CURRENT_SOURCE_DIR}/docs/model_codec_fields.json"
        ${AOWIS_MODEL_CODEC_SOURCES}
        --value-rules ${AOWIS_MODEL_VALUE_RULE_SOURCES}
        --emit-enums "${AOWIS_MODEL_GENERATED_DIR}/model_enum_values.inc"
    RESULT_VARIABLE AOWIS_MODEL_CODEC_SCHEMA_RESULT
    OUTPUT_VARIABLE AOWIS_MODEL_CODEC_SCHEMA_OUTPUT
    ERROR_VARIABLE AOWIS_MODEL_CODEC_SCHEMA_ERROR)
if(NOT AOWIS_MODEL_CODEC_SCHEMA_RESULT EQUAL 0)
    message(FATAL_ERROR "Model serializer schema mismatch:\n${AOWIS_MODEL_CODEC_SCHEMA_ERROR}")
endif()
message(STATUS "AOWIS MODEL codec: ${AOWIS_MODEL_CODEC_SCHEMA_OUTPUT}")
# MODEL consists of one library per engineering domain. Dependencies point
# only towards the core:
#
#   AOWIS::Model -> AOWIS::ModelDistribution -> AOWIS::ModelCore
#                -> AOWIS::ModelDrainage     ->
#                -> AOWIS::ModelHydrology    ->
#                -> AOWIS::ModelSimulation   ->
#
# AOWIS::Model is the complete model. tests/library_boundaries_test.py assigns
# every file to its library and verifies the include directions.
function(aowis_model_configure_library target export_name)
    set_target_properties(${target} PROPERTIES
        AUTOMOC ON
        EXPORT_NAME ${export_name}
        POSITION_INDEPENDENT_CODE ON
    )
    target_compile_features(${target} PUBLIC cxx_std_20)
    target_include_directories(${target}
        PUBLIC
            $<BUILD_INTERFACE:${AOWIS_MODEL_SOURCE_DIR}/include>
            $<INSTALL_INTERFACE:include>
        PRIVATE
            "${AOWIS_MODEL_GENERATED_DIR}"
    )
    add_library(AOWIS::${export_name} ALIAS ${target})
endfunction()

# Core: identity, metadata, coordinates, units, map annotations, and the
# serialization, validation, merge and editing basics of every domain.
add_library(aowis-model-core STATIC
    src/core/uuid.cpp
    src/core/map_annotation_validation.cpp
    src/core/model_codec.cpp
    src/core/model_edit_history.cpp
    src/core/model_edit_transaction.cpp
    src/core/model_value_validation.cpp

    src/core/model_codec_internal.h
    src/core/model_entity_validation_internal.h
    src/core/model_field_merge_internal.h
    src/core/model_value_rules_internal.h

    include/aowis/model/entity.h
    include/aowis/model/gis.h
    include/aowis/model/project.h
    include/aowis/model/revision.h
    include/aowis/model/uuid.h
    include/aowis/model/value_kind.h
    include/aowis/model/map/map_annotation.h
    include/aowis/model/units/canonical_registry.h
    include/aowis/model/units/conversion.h
    include/aowis/model/units/quantity.h
    include/aowis/model/units/unit_profile.h
    include/aowis/model/edit/model_edit_history.h
    include/aowis/model/edit/model_edit_transaction.h
    include/aowis/model/serialization/model_codec_core.h
    include/aowis/model/serialization/model_field_merge_core.h
    include/aowis/model/serialization/model_validation_core.h
)
aowis_model_configure_library(aowis-model-core ModelCore)
target_link_libraries(aowis-model-core PUBLIC Qt6::Core)

# Distribution: the pressurized water distribution network.
add_library(aowis-model-distribution STATIC
    src/distribution/hydraulic_pipe_materials.cpp
    src/distribution/model.cpp
    src/distribution/model_codec.cpp
    src/distribution/model_validation.cpp
    src/distribution/model_value_validation.cpp

    include/aowis/model/edit/hydraulic_distribution_root_edit.h
    include/aowis/model/hydraulic/hydraulic_controls.h
    include/aowis/model/hydraulic/hydraulic_curves.h
    include/aowis/model/hydraulic/hydraulic_demand_point.h
    include/aowis/model/hydraulic/hydraulic_demands.h
    include/aowis/model/hydraulic/hydraulic_links.h
    include/aowis/model/hydraulic/hydraulic_map.h
    include/aowis/model/hydraulic/hydraulic_nodes.h
    include/aowis/model/hydraulic/hydraulic_pipe_materials.h
    include/aowis/model/hydraulic/hydraulic_simulation_diagnostics.h
    include/aowis/model/hydraulic/hydraulic_simulation_options.h
    include/aowis/model/hydraulic/hydraulic_simulation_results.h
    include/aowis/model/hydraulic/hydraulic_simulation_status.h
    include/aowis/model/hydraulic/hydraulic_types.h
    include/aowis/model/hydraulic/multi_species.h
    include/aowis/model/hydraulic/multi_species_results.h
    include/aowis/model/hydraulic/network_hydraulic_distribution.h
    include/aowis/model/hydraulic/network_presentation_units.h
    include/aowis/model/hydraulic/water_quality_simulation_results.h
    include/aowis/model/measurement/water_meter.h
    include/aowis/model/serialization/model_codec_distribution.h
    include/aowis/model/serialization/model_field_merge_distribution.h
    include/aowis/model/serialization/model_validation_distribution.h
)
aowis_model_configure_library(aowis-model-distribution ModelDistribution)
target_link_libraries(aowis-model-distribution PUBLIC AOWIS::ModelCore)

# Drainage: sewers and storm drains.
add_library(aowis-model-drainage STATIC
    src/drainage/model_codec.cpp
    src/drainage/model_value_validation.cpp

    include/aowis/model/drainage/drainage_curves.h
    include/aowis/model/drainage/drainage_links.h
    include/aowis/model/drainage/drainage_nodes.h
    include/aowis/model/drainage/drainage_types.h
    include/aowis/model/drainage/network_hydraulic_drainage.h
    include/aowis/model/edit/hydraulic_drainage_root_edit.h
    include/aowis/model/serialization/model_codec_drainage.h
    include/aowis/model/serialization/model_field_merge_drainage.h
    include/aowis/model/serialization/model_validation_drainage.h
)
aowis_model_configure_library(aowis-model-drainage ModelDrainage)
target_link_libraries(aowis-model-drainage PUBLIC AOWIS::ModelCore)

# Hydrology: rain and runoff. Refers to drainage nodes by UUID only, so neither
# library needs the other.
add_library(aowis-model-hydrology STATIC
    src/hydrology/model_codec.cpp
    src/hydrology/model_value_validation.cpp

    include/aowis/model/edit/hydrology_catchment_root_edit.h
    include/aowis/model/hydrology/hydrology_catchment.h
    include/aowis/model/hydrology/hydrology_rain.h
    include/aowis/model/hydrology/hydrology_subcatchment.h
    include/aowis/model/hydrology/hydrology_types.h
    include/aowis/model/serialization/model_codec_hydrology.h
    include/aowis/model/serialization/model_field_merge_hydrology.h
    include/aowis/model/serialization/model_validation_hydrology.h
)
aowis_model_configure_library(aowis-model-hydrology ModelHydrology)
target_link_libraries(aowis-model-hydrology PUBLIC AOWIS::ModelCore)

# Simulation: setup, results and problems of rain, runoff and drainage network
# together. Refers to the simulated entities by UUID only.
add_library(aowis-model-simulation STATIC
    src/simulation/drainage_simulation_result.cpp
    src/simulation/model_codec.cpp
    src/simulation/model_value_validation.cpp

    include/aowis/model/serialization/model_codec_simulation.h
    include/aowis/model/serialization/model_field_merge_simulation.h
    include/aowis/model/serialization/model_validation_simulation.h
    include/aowis/model/simulation/drainage_simulation_result.h
    include/aowis/model/simulation/drainage_simulation_setup.h
    include/aowis/model/simulation/simulation_problem.h
)
aowis_model_configure_library(aowis-model-simulation ModelSimulation)
target_link_libraries(aowis-model-simulation PUBLIC AOWIS::ModelCore)

# The complete model, and the operations spanning every library.
add_library(aowis-model STATIC
    src/model_field_merge.cpp

    include/aowis/model/serialization/model_codec.h
    include/aowis/model/serialization/model_field_merge.h
    include/aowis/model/serialization/model_validation.h
)
aowis_model_configure_library(aowis-model Model)
target_link_libraries(aowis-model PUBLIC
    AOWIS::ModelDistribution AOWIS::ModelDrainage AOWIS::ModelHydrology
    AOWIS::ModelSimulation AOWIS::ModelCore)
# Used only by existing downstream enum-verification regression tests.
set_property(TARGET aowis-model PROPERTY
    AOWIS_MODEL_ENUM_DIR "${AOWIS_MODEL_GENERATED_DIR}")

# Former target names, kept so that existing consumers build unchanged.
add_library(AOWIS::ServerModel ALIAS aowis-model)
add_library(aowis-server-model ALIAS aowis-model)

include(GNUInstallDirs)

install(
    TARGETS aowis-model aowis-model-core aowis-model-distribution
        aowis-model-drainage aowis-model-hydrology aowis-model-simulation
    EXPORT AOWISModelTargets
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

install(
    DIRECTORY include/
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

install(
    EXPORT AOWISModelTargets
    FILE AOWISModelTargets.cmake
    NAMESPACE AOWIS::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/AOWISModel
)

# Consumers of an installed MODEL include the targets file by its path. The
# former path loads the current file and adds the former target name.
install(
    FILES cmake/AOWISServerModelTargets.cmake
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/AOWISServerModel
)

# Standalone MODEL builds must register their own tests as well.
include(CTest)

# Lightweight dependency-free unit conversion regression test.
if(BUILD_TESTING)
    add_executable(aowis-model-unit-conversion-test tests/unit_conversion_test.cpp)
    target_compile_features(aowis-model-unit-conversion-test PRIVATE cxx_std_20)
    target_include_directories(aowis-model-unit-conversion-test PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)
    add_test(NAME aowis-model-unit-conversion COMMAND aowis-model-unit-conversion-test)

    add_executable(aowis-model-edit-transaction-test tests/model_edit_transaction_test.cpp)
    target_compile_features(aowis-model-edit-transaction-test PRIVATE cxx_std_20)
    target_link_libraries(aowis-model-edit-transaction-test PRIVATE AOWIS::Model)
    add_test(NAME aowis-model-edit-transaction COMMAND aowis-model-edit-transaction-test)

    add_executable(aowis-model-edit-history-test tests/model_edit_history_test.cpp)
    target_compile_features(aowis-model-edit-history-test PRIVATE cxx_std_20)
    target_link_libraries(aowis-model-edit-history-test PRIVATE AOWIS::Model)
    add_test(NAME aowis-model-edit-history COMMAND aowis-model-edit-history-test)

    add_executable(aowis-model-map-annotation-test tests/model_map_annotation_test.cpp)
    target_compile_features(aowis-model-map-annotation-test PRIVATE cxx_std_20)
    target_link_libraries(aowis-model-map-annotation-test PRIVATE AOWIS::Model)
    add_test(NAME aowis-model-map-annotation COMMAND aowis-model-map-annotation-test)

    add_executable(aowis-model-map-annotation-merge-test tests/model_map_annotation_merge_test.cpp)
    target_compile_features(aowis-model-map-annotation-merge-test PRIVATE cxx_std_20)
    target_link_libraries(aowis-model-map-annotation-merge-test PRIVATE AOWIS::Model)
    add_test(NAME aowis-model-map-annotation-merge COMMAND aowis-model-map-annotation-merge-test)

    add_executable(aowis-model-canonical-codec-test tests/model_canonical_codec_test.cpp)
    target_compile_features(aowis-model-canonical-codec-test PRIVATE cxx_std_20)
    target_link_libraries(aowis-model-canonical-codec-test PRIVATE AOWIS::Model)
    add_test(NAME aowis-model-canonical-codec COMMAND aowis-model-canonical-codec-test)

    # Links one library only: a core that needs another library fails to link.
    add_executable(aowis-model-core-library-test tests/model_core_library_test.cpp)
    target_link_libraries(aowis-model-core-library-test PRIVATE AOWIS::ModelCore)
    add_test(NAME aowis-model-core-library COMMAND aowis-model-core-library-test)

    add_executable(aowis-model-distribution-library-test tests/model_distribution_library_test.cpp)
    target_link_libraries(aowis-model-distribution-library-test PRIVATE AOWIS::ModelDistribution)
    add_test(NAME aowis-model-distribution-library COMMAND aowis-model-distribution-library-test)

    add_executable(aowis-model-drainage-library-test tests/model_drainage_library_test.cpp)
    target_link_libraries(aowis-model-drainage-library-test PRIVATE AOWIS::ModelDrainage)
    add_test(NAME aowis-model-drainage-library COMMAND aowis-model-drainage-library-test)

    add_executable(aowis-model-hydrology-library-test tests/model_hydrology_library_test.cpp)
    target_link_libraries(aowis-model-hydrology-library-test PRIVATE AOWIS::ModelHydrology)
    add_test(NAME aowis-model-hydrology-library COMMAND aowis-model-hydrology-library-test)

    add_executable(aowis-model-simulation-library-test tests/model_simulation_library_test.cpp)
    target_link_libraries(aowis-model-simulation-library-test PRIVATE AOWIS::ModelSimulation)
    add_test(NAME aowis-model-simulation-library COMMAND aowis-model-simulation-library-test)

    add_test(NAME aowis-model-library-boundaries
        COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/library_boundaries_test.py"
            "${CMAKE_CURRENT_SOURCE_DIR}")

    add_test(NAME aowis-model-patch-tooling
        COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/model_patch_tooling_test.py"
            "${CMAKE_CURRENT_SOURCE_DIR}")

    # Skipped when PyYAML is missing, so building MODEL does not require it.
    add_test(NAME aowis-model-standard
        COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/generate_standard_test.py"
            "${CMAKE_CURRENT_SOURCE_DIR}")
    set_tests_properties(aowis-model-standard PROPERTIES SKIP_RETURN_CODE 77)

    add_test(NAME aowis-model-codec-schema-check
        COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/check_model_codec_tests.py"
            "${CMAKE_CURRENT_SOURCE_DIR}")
endif()
