
# ============================================================
# Bank Management System - CMake Configuration
# ============================================================

# Minimum CMake version required.
cmake_minimum_required(VERSION 3.16)

# Define the project.
project(BankManagementSystem)

# Use C++17.
set(CMAKE_CXX_STANDARD 17)

# Make C++17 mandatory.
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Disable compiler-specific language extensions.
set(CMAKE_CXX_EXTENSIONS OFF)

# Create the executable and include all implementation files.
add_executable(BankSystem

    Src/Main.cpp

    Src/Bank.cpp
    Src/BankAdministrator.cpp
    Src/Branch.cpp

    Src/BankAccount.cpp
    Src/SavingAccount.cpp
    Src/CurrentAccount.cpp

    Src/Money.cpp
)

# Specify the directory containing header files.
target_include_directories(BankSystem PRIVATE
    ${PROJECT_SOURCE_DIR}/Include
)
