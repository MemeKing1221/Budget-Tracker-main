cmake_minimum_required(VERSION 3.15)

project(Budget-Tracker-main VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(BudgetCalculator
    include/BudCalc.h
    include/tax.h
    include/CUI.h
    src/BudCalc.cpp
    src/budgetcalculatorapp.cpp
    src/tax.cpp
    src/CUI.cpp
)

target_include_directories(BudgetCalculator PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
)
