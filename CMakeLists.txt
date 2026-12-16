cmake_minimum_required(VERSION 3.25)

project(UINCampus
    VERSION 0.1.0
    DESCRIPTION "Systeme de gestion academique de l'UIN"
    LANGUAGES CXX
)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(UIN_ACTIVER_SANITIZERS
    "Activer AddressSanitizer et UBSan" OFF
)

add_library(uincampus_options INTERFACE)

target_compile_features(uincampus_options INTERFACE cxx_std_23)

if(MSVC)
    target_compile_options(uincampus_options INTERFACE /W4 /permissive-)
else()
    target_compile_options(uincampus_options INTERFACE
        -Wall -Wextra -Wpedantic -Wshadow -Wconversion
    )
endif()

if(UIN_ACTIVER_SANITIZERS AND NOT MSVC)
    target_compile_options(uincampus_options INTERFACE
        -fsanitize=address,undefined -fno-omit-frame-pointer
    )
    target_link_options(uincampus_options INTERFACE
        -fsanitize=address,undefined
    )
endif()
add_library(uincampus_core
    src/version.cpp
    src/regles.cpp
    src/saisie.cpp
    src/calculs.cpp
    src/etudiant.cpp
)
target_include_directories(uincampus_core PUBLIC
    ${PROJECT_SOURCE_DIR}/include
)

target_compile_definitions(uincampus_core PRIVATE
    UIN_VERSION="${PROJECT_VERSION}"
)

target_link_libraries(uincampus_core PRIVATE uincampus_options)
target_precompile_headers(uincampus_core PRIVATE
    <format>
    <print>
    <string>
    <string_view>
    <vector>
)
add_executable(uin-campus app/main.cpp)

target_link_libraries(uin-campus PRIVATE
    uincampus_core
    uincampus_options
)

add_executable(uin-campus-tp3 app/tp3.cpp)

target_link_libraries(uin-campus-tp3 PRIVATE
    uincampus_core
    uincampus_options
)

add_executable(uin-campus-releve app/releve.cpp)

target_link_libraries(uin-campus-releve PRIVATE
    uincampus_core
    uincampus_options
)
add_executable(uin-campus-carnet app/carnet.cpp)

target_link_libraries(uin-campus-carnet PRIVATE
    uincampus_core
    uincampus_options
)
add_executable(test_etudiant app/test_etudiant.cpp)

target_link_libraries(test_etudiant PRIVATE
    uincampus_core
    uincampus_options
)
