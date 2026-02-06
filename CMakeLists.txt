cmake_minimum_required(VERSION 3.10)
project(LogicFormulaCalculator)

set(CMAKE_CXX_STANDARD 17)

if(MSVC)
    add_compile_options("/MTd")
endif()

# 1. Основная программа
add_executable(main_app 
    src/main.cpp
    src/logic_formula.cpp
)

# 2. Тесты
add_executable(test_app
    tests/test.cpp
    src/logic_formula.cpp
    tests/pch.cpp
)

set(gtest_force_shared_crt OFF)

include(FetchContent)
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)
FetchContent_MakeAvailable(googletest)

target_link_libraries(test_app gtest gtest_main)

# 3. Покрытие кода через batch-файл
add_custom_target(coverage_html
    COMMAND ${CMAKE_SOURCE_DIR}/run_coverage.bat
    WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
    COMMENT "Генерация отчета покрытия через batch-файл"
    DEPENDS test_app
)