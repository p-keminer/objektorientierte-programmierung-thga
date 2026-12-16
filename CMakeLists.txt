cmake_minimum_required(VERSION 4.2)
project(OOP_Hausaufgabe LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Kontoverwaltung

add_library(kontoverwaltung STATIC
        src/kontoverwaltung/konten/CKonto.cpp
        src/kontoverwaltung/konten/CSparbuch.cpp
        src/kontoverwaltung/konten/CGirokonto.cpp
        src/kontoverwaltung/kunden/CKunde.cpp
        src/kontoverwaltung/kunden/CBankkunde.cpp
        incl/kontoverwaltung/konten/CKonto.h
        incl/kontoverwaltung/konten/CSparbuch.h
        incl/kontoverwaltung/konten/CGirokonto.h
        incl/kontoverwaltung/kunden/CKunde.h
        incl/kontoverwaltung/kunden/CBankkunde.h)
target_include_directories(kontoverwaltung PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/incl")

add_executable(main_kontoverwaltung src/kontoverwaltung/main_kontoverwaltung.cpp)
target_link_libraries(main_kontoverwaltung PRIVATE kontoverwaltung)

enable_testing()
foreach(klasse IN ITEMS CKonto CSparbuch CGirokonto CKunde CBankkunde)
    add_executable(test_${klasse} tests/kontoverwaltung/test_${klasse}.cpp)
    target_link_libraries(test_${klasse} PRIVATE kontoverwaltung)
    add_test(NAME ${klasse} COMMAND test_${klasse})
endforeach()

# Komplexe Zahlen

add_library(komplexe_zahlen STATIC
        src/komplexe_zahlen/CComplex.cpp
        src/komplexe_zahlen/CComplexReader.cpp
        incl/komplexe_zahlen/CComplex.h
        incl/komplexe_zahlen/CComplexReader.h)
target_include_directories(komplexe_zahlen PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/incl")

add_executable(main_CComplex src/komplexe_zahlen/main_CComplex.cpp)
target_link_libraries(main_CComplex PRIVATE komplexe_zahlen)

foreach(klasse IN ITEMS CComplex CComplexReader)
    add_executable(test_${klasse} tests/komplexe_zahlen/test_${klasse}.cpp)
    target_link_libraries(test_${klasse} PRIVATE komplexe_zahlen)
    add_test(NAME ${klasse} COMMAND test_${klasse})
endforeach()


# Funktionstemplates

add_executable(main_funktionstemplates
        src/funktionstemplates/main_funktionstemplates.cpp
        incl/funktionstemplates/main_funktionstemplates.h)

target_include_directories(main_funktionstemplates PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/incl")

# widerstandsnetzwerke


# widerstandsnetzwerke/bauteile/passiv

add_library(bauteile_passiv STATIC
        src/widerstandsnetzwerke/bauteile/Bauteil.cpp
        src/widerstandsnetzwerke/bauteile/passiv/Kondensator.cpp
        src/widerstandsnetzwerke/bauteile/passiv/Spule.cpp
        src/widerstandsnetzwerke/bauteile/passiv/Widerstand.cpp
        incl/widerstandsnetzwerke/bauteile/Bauteil.h
        incl/widerstandsnetzwerke/bauteile/passiv/Kondensator.h
        incl/widerstandsnetzwerke/bauteile/passiv/Spule.h
        incl/widerstandsnetzwerke/bauteile/passiv/Widerstand.h)
target_include_directories(bauteile_passiv PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/incl")

add_executable(main_passive_bauteile src/widerstandsnetzwerke/bauteile/passiv/main_passive_bauteile.cpp)
target_link_libraries(main_passive_bauteile PRIVATE bauteile_passiv komplexe_zahlen schaltungen)

# widerstandsnetzwerke/schaltungen

add_library(schaltungen STATIC
        src/widerstandsnetzwerke/schaltungen/Schaltung.cpp
        src/widerstandsnetzwerke/schaltungen/Parallelschaltung.cpp
        src/widerstandsnetzwerke/schaltungen/Reihenschaltung.cpp
        incl/widerstandsnetzwerke/schaltungen/Schaltung.h
        incl/widerstandsnetzwerke/schaltungen/Parallelschaltung.h
        incl/widerstandsnetzwerke/schaltungen/Reihenschaltung.h)
target_include_directories(schaltungen PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/incl")

add_executable(main_schaltungen src/widerstandsnetzwerke/schaltungen/main_schaltungen.cpp)
target_link_libraries(main_schaltungen PRIVATE bauteile_passiv
                                               komplexe_zahlen
                                               schaltungen)

# widerstandsnetzwerke/bauteile/aktiv

add_library(bauteile_aktiv STATIC
        src/widerstandsnetzwerke/bauteile/aktiv/Spannungsquelle.cpp
        incl/widerstandsnetzwerke/bauteile/aktiv/Spannungsquelle.h)
target_include_directories(bauteile_aktiv PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/incl")

add_executable(main_aktive_bauteile src/widerstandsnetzwerke/bauteile/aktiv/main_aktive_bauteile.cpp)
target_link_libraries(main_aktive_bauteile PRIVATE bauteile_aktiv)

# widerstandsnetzwerke/messungen

add_library(messungen STATIC
        src/widerstandsnetzwerke/messungen/Messung.cpp
        incl/widerstandsnetzwerke/messungen/Messung.h)
target_include_directories(messungen PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/incl")

add_executable(main_messungen src/widerstandsnetzwerke/messungen/main_messungen.cpp)
target_link_libraries(main_messungen PRIVATE messungen
                                             bauteile_aktiv
                                             bauteile_passiv
                                             schaltungen
                                             komplexe_zahlen)

target_compile_definitions(messungen PRIVATE
        OOP_PROJECT_ROOT="${PROJECT_SOURCE_DIR}")

# Widerstandsnetzwerke / GUI

find_package(Qt6 QUIET COMPONENTS Widgets)
if(TARGET Qt6::Widgets)
    add_library(gui STATIC
            src/widerstandsnetzwerke/gui/Messungsfenster.cpp
            src/widerstandsnetzwerke/gui/Diagramm.cpp
            incl/widerstandsnetzwerke/gui/Messungsfenster.h
            incl/widerstandsnetzwerke/gui/Diagramm.h
            ui/widerstandsnetzwerke/Messungsfenster.ui
            )
    target_include_directories(gui PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/incl")
    set_target_properties(gui PROPERTIES
            AUTOMOC ON
            AUTOUIC ON
            AUTOUIC_SEARCH_PATHS "${CMAKE_CURRENT_SOURCE_DIR}/ui/widerstandsnetzwerke")
    target_link_libraries(gui PUBLIC Qt6::Widgets)

    add_executable(main_widerstandsnetzwerke src/widerstandsnetzwerke/main_widerstandsnetzwerke.cpp
                            assets/resources.qrc)
    set_target_properties(main_widerstandsnetzwerke PROPERTIES AUTORCC ON)
    target_link_libraries(main_widerstandsnetzwerke PRIVATE gui
                                           bauteile_passiv
                                           bauteile_aktiv
                                           schaltungen
                                           messungen
                                           komplexe_zahlen)


# schachbrettmuster

add_library(schachbrettmuster STATIC
            src/Schachbrettmuster/Schachbrett.cpp
            incl/Schachbrettmuster/Schachbrett.h)
target_include_directories(schachbrettmuster PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/incl")
target_link_libraries(schachbrettmuster PUBLIC Qt6::Widgets)

add_executable(main_schachbrett src/Schachbrettmuster/main_schachbrett.cpp)
target_link_libraries(main_schachbrett PRIVATE schachbrettmuster)

else()
message(STATUS "Qt 6 Widgets nicht gefunden. Targets main_widerstandsnetzwerke und main_schachbrett sind nicht verfuegbar.")
endif()

add_custom_target(run_all
        COMMAND "$<TARGET_FILE:main_kontoverwaltung>"
        COMMAND "$<TARGET_FILE:main_CComplex>"
        COMMAND "$<TARGET_FILE:main_funktionstemplates>"
        COMMAND "$<TARGET_FILE:main_passive_bauteile>"
        COMMAND "$<TARGET_FILE:main_schaltungen>"
        COMMAND "$<TARGET_FILE:main_aktive_bauteile>"
        COMMAND "$<TARGET_FILE:main_messungen>"
        DEPENDS main_kontoverwaltung main_CComplex main_funktionstemplates
                main_passive_bauteile main_schaltungen main_aktive_bauteile
                main_messungen
        VERBATIM
)