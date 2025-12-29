cmake_minimum_required(VERSION 3.18.4)

project(larissa VERSION 1.0
    DESCRIPTION "a sample project for my daughter Larissa"
    LANGUAGES C CXX ASM)

add_library(${PROJECT_NAME} INTERFACE)
add_library(larissa::${PROJECT_NAME} ALIAS ${PROJECT_NAME})

add_library(project_warnings INTERFACE)
add_library(project_options INTERFACE)

include(cmake/TargetLinkSystem.cmake)
include(cmake/BuidType.cmake)
setBuildType()

if(CMAKE_CROSSCOMPILING)
    include(cmake/CrossCompiling.cmake)
    set_crosscompiling(project_options)
    include(cmake/GenerateElf.cmake)
    set(PROCESSOR_FAMILY "f0" CACHE STRING
        "Select a processor family (e.g. f0)")
    set_property(CACHE PROCESSOR_FAMILY PROPERTY STRINGS
        "f0" "f0" "f0")
    set(PROCESSOR_TYPE "30x8" CACHE STRING
        "Select the processor type (e.g. 30x8)")
    set_property(CACHE PROCESSOR_TYPE PROPERTY STRINGS
        "30x8" "30x8" "30x8")
    set(PROCESSOR_FAMILY_UP STM32${PROCESSOR_FAMILY})
    string(TOUPPER ${PROCESSOR_FAMILY_UP} PROCESSOR_FAMILY_UP)
    #add_definitions(-DSTM32${PROCESSOR_FAMILY}${PROCESSOR_TYPE})
    add_definitions(-D${PROCESSOR_FAMILY_UP}${PROCESSOR_TYPE} -DUSE_HAL_DRIVER -DUSE_FULL_LL_DRIVER)

    #set(LINKER_SCRIPT
    #"${CMAKE_CURRENT_SOURCE_DIR}/STM32L476RGTx_FLASH.ld")
endif()


include(cmake/Dependencies.cmake)
fetch_dependencies()

include(cmake/CompilerWarnings.cmake)
set_project_warnings(project_warnings)

include(cmake/StaticAnalyzers.cmake)

option(ENABLE_TESTING "Enable Test Builds" OFF)
option(DISABLE_WATCHDOGS "Enable compile commands for clang refactoring tool" OFF)

if(DISABLE_WATCHDOGS)
    target_compile_definitions(project_options INTERFACE DISABLE_WATCHDOG)
endif()

include(cmake/Sanitizers.cmake)
enable_sanitizers(project_options)

# always generate compile commands
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
include(cmake/compile_commands.cmake)

target_link_libraries(${PROJECT_NAME} INTERFACE
    This::ApplicationEZ
    project_warnings
    project_options
)


if(ENABLE_TESTING)

    enable_testing()

    include(CTest)

    add_subdirectory(Test.Application.EZ)
    # add_subdirectory(Test.Application.Pedal)

endif()






add_subdirectory(src)

