# dummy functions to disable CPM package manager for compile time init build
# we provide the dependencies by our selves!!!
function(CPMAddpackage)
endfunction()
function(cpm_parse_add_package_single_arg)
endfunction()
function(add_versioned_package)
endfunction()
function(cpmaddpackage)
endfunction()
#end of dummy functions

function(fetch_dependencies)

Include(FetchContent)

if(ENABLE_TESTING)
    set(CATCH_BUILD_STATIC_LIBRARY TRUE CACHE INTERNAL "enable Catch2WithMain target")

    FetchContent_Declare(
        Catch2
        GIT_REPOSITORY https://github.com/catchorg/Catch2.git
        GIT_TAG v2.13.7
    )

    FetchContent_MakeAvailable(Catch2)

    get_target_property(catch_ifc_incl Catch2::Catch2 INTERFACE_INCLUDE_DIRECTORIES)
    set_target_properties(Catch2WithMain PROPERTIES INTERFACE_INCLUDE_DIRECTORIES
        "${catch_ifc_incl}")

# location of catch_discover_tests for ctest
    list(APPEND CMAKE_MODULE_PATH ${catch2_SOURCE_DIR}/contrib)

    include(Catch)

    FetchContent_Declare(
        Trompeloeil
        GIT_REPOSITORY https://github.com/rollbear/trompeloeil.git
        GIT_TAG v49
    )

    FetchContent_MakeAvailable(Trompeloeil)

endif()

# use our copy of the package manager to get dependencies
include(cmake/CPM.cmake)

FetchContent_Declare(
    fmt
    GIT_REPOSITORY https://github.com/fmtlib/fmt.git
    GIT_TAG 10.1.1
)

FetchContent_MakeAvailable(fmt)

FetchContent_Declare(
    mp11
    GIT_REPOSITORY https://github.com/boostorg/mp11.git
    GIT_TAG boost-1.83.0
)

FetchContent_MakeAvailable(mp11)

FetchContent_Declare(
    concurrency
    GIT_REPOSITORY https://github.com/intel/cpp-baremetal-concurrency.git
    GIT_TAG main
)

FetchContent_MakeAvailable(concurrency)

FetchContent_Declare(
    extensions
    GIT_REPOSITORY https://github.com/intel/cpp-std-extensions.git
    GIT_TAG main
)

FetchContent_MakeAvailable(extensions)

option(SML_BUILD_BENCHMARKS OFF)
option(SML_BUILD_EXAMPLES OFF)
option(SML_BUILD_TESTS OFF)

if(CMAKE_CROSSCOMPILING)
option(SML_USE_EXCEPTIONS OFF)
else()
option(SML_USE_EXCEPTIONS ON)
endif()


if(NOT CMAKE_CROSSCOMPILING)

    FetchContent_Declare(
        cxxopts
        GIT_REPOSITORY https://github.com/jarro2783/cxxopts.git
        GIT_TAG v3.1.1
    )

    FetchContent_MakeAvailable(cxxopts)

endif()

FetchContent_Declare(
    sml
    GIT_REPOSITORY https://github.com/boost-ext/sml.git
    GIT_TAG v1.1.6
)

set(SML_BUILD_BENCHMARKS OFF)
set(SML_BUILD_EXAMPLES OFF)
set(SML_BUILD_TESTS OFF)
if(CMAKE_CROSSCOMPILING)
set(SML_USE_EXCEPTIONS OFF)
else()
set(SML_USE_EXCEPTIONS ON)
endif()

FetchContent_MakeAvailable(sml)

if(CMAKE_CROSSCOMPILING)

    FetchContent_Declare(
        startup_tmp
        GIT_REPOSITORY https://github.com/STMicroelectronics/cmsis-device-${PROCESSOR_FAMILY}.git
        GIT_TAG v2.3.7
    )

    FetchContent_MakeAvailable(startup_tmp)

    add_library(startup OBJECT)
    target_include_directories(startup PUBLIC ${startup_tmp_SOURCE_DIR}/Include)
    target_sources(startup PRIVATE
        ${startup_tmp_SOURCE_DIR}/Source/Templates/gcc/startup_stm32${PROCESSOR_FAMILY}${PROCESSOR_TYPE}.s)
    target_link_libraries(startup PRIVATE
        project_options)

    FetchContent_Declare(
        cmsis_tmp
        GIT_REPOSITORY git@github.com:STMicroelectronics/STM32Cube${PROCESSOR_FAMILY}.git
        GIT_TAG v1.11.5
    )

    FetchContent_MakeAvailable(cmsis_tmp)

    add_library(CMSIS INTERFACE)
    target_include_directories(CMSIS INTERFACE
        ${cmsis_tmp_SOURCE_DIR}/Drivers/CMSIS/Core/Include
        ${cmsis_tmp_SOURCE_DIR}/Projects/${EVAL_KIT}/Templates/Inc
        ${cmsis_tmp_SOURCE_DIR}/Projects/)
    FetchContent_Declare(
        hall_ll_tmp
        GIT_REPOSITORY https://github.com/STMicroelectronics/stm32${PROCESSOR_FAMILY}xx-hal-driver.git
        GIT_TAG v1.7.8
    )

    FetchContent_MakeAvailable(hall_ll_tmp)

    add_library(hall_ll OBJECT)
    target_include_directories(hall_ll PUBLIC ${hall_ll_tmp_SOURCE_DIR}/Inc)
    file(GLOB hall_ll_src
        ${hall_ll_tmp_SOURCE_DIR}/Src/*.c)
    file(GLOB to_remove
        ${hall_ll_tmp_SOURCE_DIR}/Src/*template.c)
    list(REMOVE_ITEM hall_ll_src ${to_remove})
    target_sources(hall_ll PRIVATE
        ${hall_ll_src})
    target_link_libraries(hall_ll PRIVATE
        CMSIS
        project_options
        startup)

    #target_sources(CMSIS PRIVATE
    #${cmsis_tmp_SOURCE_DIR}/Source/Templates/gcc/startup_stm32${PROCESSOR_FAMILY}${PROCESSOR_TYPE}.s)

endif()

#FetchContent_Declare(
#init-build
#GIT_REPOSITORY https://github.com/intel/compile-time-init-build.git
#GIT_TAG main
#)

#FetchContent_MakeAvailable(init-build)

endfunction()

