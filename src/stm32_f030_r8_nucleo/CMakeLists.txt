cmake_minimum_required(VERSION 3.30)

project(blinky VERSION 1.0 LANGUAGES C CXX ASM)

add_executable(${PROJECT_NAME})

target_include_directories(${PROJECT_NAME}
    PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_compile_features(${PROJECT_NAME} PRIVATE cxx_std_26)


if(CMAKE_CROSSCOMPILING)
    generate_elf(${PROJECT_NAME})
endif()

target_link_libraries(${PROJECT_NAME}
    PRIVATE
    CMSIS
    project_warnings
    project_options
)

target_sources(${PROJECT_NAME}
    PRIVATE
	${CMAKE_CURRENT_SOURCE_DIR}/main.cpp
)

if(ENABLE_TESTING)

endif()

