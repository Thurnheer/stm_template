cmake_minimum_required(VERSION 3.18.4)

project(larissa VERSION 1.0
    DESCRIPTION "a sample project for my daughter Larissa"
                  LANGUAGES C CXX)

add_library(${PROJECT_NAME} INTERFACE)
add_library(larissa::${PROJECT_NAME} ALIAS ${PROJECT_NAME})

add_library(project_warnings_${PROJECT_NAME} INTERFACE)
add_library(project_options_${PROJECT_NAME} INTERFACE)

include(cmake/TargetLinkSystem.cmake)
include(cmake/BuidType.cmake)
setBuildType()

include(cmake/Dependencies.cmake)
fetch_dependencies()

include(cmake/CompilerWarnings.cmake)
set_project_warnings(project_warnings_${PROJECT_NAME})

include(cmake/StaticAnalyzers.cmake)

option(ENABLE_TESTING "Enable Test Builds" OFF)
option(DISABLE_WATCHDOGS "Enable compile commands for clang refactoring tool" OFF)

if(DISABLE_WATCHDOGS)
    target_compile_definitions(project_options INTERFACE DISABLE_WATCHDOG)
    target_compile_definitions(project_options_SOPHI_EZ_CATARACT INTERFACE DISABLE_WATCHDOG)
endif()

include(cmake/Sanitizers.cmake)
enable_sanitizers(project_options_${PROJECT_NAME})

if(CMAKE_CROSSCOMPILING)
    include(cmake/CrossCompiling.cmake)
    set_crosscompiling(project_options_SOPHI_EZ_CATARACT)
    set_crosscompiling(project_options)
    include(cmake/GenerateElf.cmake)
endif()


# always generate compile commands
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
include(cmake/compile_commands.cmake)

target_link_libraries(${PROJECT_NAME} INTERFACE
    This::ApplicationEZ
    project_warnings_${PROJECT_NAME}
    project_options_${PROJECT_NAME}
)


if(ENABLE_TESTING)

    enable_testing()

    include(CTest)

    add_subdirectory(Test.Application.EZ)
    # add_subdirectory(Test.Application.Pedal)

endif()






add_subdirectory(src)

