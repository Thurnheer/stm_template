cmake_minimum_required(VERSION 3.30)

project(blinky VERSION 1.0 LANGUAGES C CXX ASM)

add_executable(${PROJECT_NAME})

target_include_directories(${PROJECT_NAME}
    PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_compile_features(${PROJECT_NAME} PRIVATE cxx_std_23) #TODO use C++ 26!!!


if(CMAKE_CROSSCOMPILING)
    generate_elf(${PROJECT_NAME})
endif()

target_link_libraries(${PROJECT_NAME}
    PRIVATE
    project_warnings
    project_options
)

target_link_libraries_system(${PROJECT_NAME}
    PRIVATE
    startup
    hall_ll
    CMSIS
)

target_sources(${PROJECT_NAME}
    PRIVATE
	${CMAKE_CURRENT_SOURCE_DIR}/main.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/st7789.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ili9341.c
    ${CMAKE_CURRENT_SOURCE_DIR}/Src/system_stm32f0xx.c
    ${CMAKE_CURRENT_SOURCE_DIR}/Src/stm32f0xx_it.c
)

if(ENABLE_TESTING)

endif()

