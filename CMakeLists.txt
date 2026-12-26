cmake_minimum_required(VERSION 3.14)

project(studentu_programa LANGUAGES CXX)

find_package(ICU REQUIRED COMPONENTS uc i18n)

add_executable(studentu_programa
    pradinis.cpp
    funkcijos.cpp
    mediana.cpp
    studentas.cpp
    teksto_analize.cpp
)

target_link_libraries(studentu_programa PRIVATE ICU::uc ICU::i18n)

set_target_properties(studentu_programa PROPERTIES
    CXX_STANDARD 11
    CXX_STANDARD_REQUIRED ON
    CXX_EXTENSIONS OFF
)

include(CTest)

if(BUILD_TESTING)
    include(FetchContent)

    FetchContent_Declare(
        Catch2
        GIT_REPOSITORY https://github.com/catchorg/Catch2.git
        GIT_TAG v2.13.10
        GIT_SHALLOW TRUE
    )
    FetchContent_MakeAvailable(Catch2)

    add_executable(studentas_testai
        studentas_testai.cpp
        studentas.cpp
        mediana.cpp
    )

    target_include_directories(studentas_testai PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
    target_link_libraries(studentas_testai PRIVATE Catch2::Catch2)

    set_target_properties(studentas_testai PROPERTIES
        CXX_STANDARD 11
        CXX_STANDARD_REQUIRED ON
        CXX_EXTENSIONS OFF
    )

    add_test(NAME studentas_testai COMMAND studentas_testai)
endif()
