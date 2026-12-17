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

# rlc-netzwerke


# rlc-netzwerke/bauteile/passiv

add_library(bauteile_passiv STATIC
        src/rlc-netzwerke/bauteile/Bauteil.cpp
        src/rlc-netzwerke/bauteile/passiv/Kondensator.cpp
        src/rlc-netzwerke/bauteile/passiv/Spule.cpp
        src/rlc-netzwerke/bauteile/passiv/Widerstand.cpp
        incl/rlc-netzwerke/bauteile/Bauteil.h
        incl/rlc-netzwerke/bauteile/passiv/Kondensator.h
        incl/rlc-netzwerke/bauteile/passiv/Spule.h
        incl/rlc-netzwerke/bauteile/passiv/Widerstand.h)
target_include_directories(bauteile_passiv PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/incl")

add_executable(main_passive_bauteile src/rlc-netzwerke/bauteile/passiv/main_passive_bauteile.cpp)
target_link_libraries(main_passive_bauteile PRIVATE bauteile_passiv komplexe_zahlen schaltungen)

# rlc-netzwerke/schaltungen

add_library(schaltungen STATIC
        src/rlc-netzwerke/schaltungen/Schaltung.cpp
        src/rlc-netzwerke/schaltungen/Parallelschaltung.cpp
        src/rlc-netzwerke/schaltungen/Reihenschaltung.cpp
        incl/rlc-netzwerke/schaltungen/Schaltung.h
        incl/rlc-netzwerke/schaltungen/Parallelschaltung.h
        incl/rlc-netzwerke/schaltungen/Reihenschaltung.h)
target_include_directories(schaltungen PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/incl")

add_executable(main_schaltungen src/rlc-netzwerke/schaltungen/main_schaltungen.cpp)
target_link_libraries(main_schaltungen PRIVATE bauteile_passiv
                                               komplexe_zahlen
                                               schaltungen)

# rlc-netzwerke/bauteile/aktiv

add_library(bauteile_aktiv STATIC
        src/rlc-netzwerke/bauteile/aktiv/Spannungsquelle.cpp
        incl/rlc-netzwerke/bauteile/aktiv/Spannungsquelle.h)
target_include_directories(bauteile_aktiv PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/incl")

add_executable(main_aktive_bauteile src/rlc-netzwerke/bauteile/aktiv/main_aktive_bauteile.cpp)
target_link_libraries(main_aktive_bauteile PRIVATE bauteile_aktiv)

# rlc-netzwerke/messungen

add_library(messungen STATIC
        src/rlc-netzwerke/messungen/Messung.cpp
        incl/rlc-netzwerke/messungen/Messung.h)
target_include_directories(messungen PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/incl")

add_executable(main_messungen src/rlc-netzwerke/messungen/main_messungen.cpp)
target_link_libraries(main_messungen PRIVATE messungen
                                             bauteile_aktiv
                                             bauteile_passiv
                                             schaltungen
                                             komplexe_zahlen)

target_compile_definitions(messungen PRIVATE
        OOP_PROJECT_ROOT="${PROJECT_SOURCE_DIR}")

# rlc-netzwerke / GUI

find_package(Qt6 QUIET COMPONENTS Widgets)
if(TARGET Qt6::Widgets)
    add_library(gui STATIC
            src/rlc-netzwerke/gui/Messungsfenster.cpp
            src/rlc-netzwerke/gui/Diagramm.cpp
            incl/rlc-netzwerke/gui/Messungsfenster.h
            incl/rlc-netzwerke/gui/Diagramm.h
            ui/rlc-netzwerke/Messungsfenster.ui
            )
    target_include_directories(gui PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/incl")
    set_target_properties(gui PROPERTIES
            AUTOMOC ON
            AUTOUIC ON
            AUTOUIC_SEARCH_PATHS "${CMAKE_CURRENT_SOURCE_DIR}/ui/rlc-netzwerke")
    target_link_libraries(gui PUBLIC Qt6::Widgets)

    add_executable(main_rlc_netzwerke src/rlc-netzwerke/main_rlc_netzwerke.cpp
                            assets/resources.qrc)
    set_target_properties(main_rlc_netzwerke PROPERTIES AUTORCC ON)
    target_link_libraries(main_rlc_netzwerke PRIVATE gui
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

# ThermometerSaS

    add_library(thermometerSaS STATIC
                src/temperaturdifferenzsensor/ThermometerSaS/calarm.cpp
                src/temperaturdifferenzsensor/ThermometerSaS/canzeige.cpp
                src/temperaturdifferenzsensor/ThermometerSaS/ctemperaturfuehler.cpp
                src/temperaturdifferenzsensor/ThermometerSaS/Cdifferenzalarm.cpp
                incl/temperaturdifferenzsensor/ThermometerSaS/calarm.h
                incl/temperaturdifferenzsensor/ThermometerSaS/canzeige.h
                incl/temperaturdifferenzsensor/ThermometerSaS/ctemperaturfuehler.h
                incl//temperaturdifferenzsensor/ThermometerSaS/Cdifferenzalarm.h)
    target_include_directories(thermometerSaS PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/incl")
    target_link_libraries(thermometerSaS PUBLIC Qt6::Core)
    set_target_properties(thermometerSaS PROPERTIES AUTOMOC ON)

    add_executable(main_thermometerSaS src/temperaturdifferenzsensor/ThermometerSaS/main.cpp)
    target_link_libraries(main_thermometerSaS PRIVATE thermometerSaS)

else()
message(STATUS "Qt 6 Widgets nicht gefunden. Targets main_rlc_netzwerke, main_schachbrett und main_thermometerSaS) sind nicht verfuegbar.")
endif()

# ThermometerObserver

add_library(thermometerObserver STATIC
        src/temperaturdifferenzsensor/ThermometerObserver/calarm.cpp
        src/temperaturdifferenzsensor/ThermometerObserver/canzeige.cpp
        src/temperaturdifferenzsensor/ThermometerObserver/ctemperaturfuehler.cpp
        src/temperaturdifferenzsensor/ThermometerObserver/Beobachter.cpp
        src/temperaturdifferenzsensor/ThermometerObserver/Subjekt.cpp
        src/temperaturdifferenzsensor/ThermometerObserver/CDifferenzalarm.cpp
        incl/temperaturdifferenzsensor/ThermometerObserver/calarm.h
        incl/temperaturdifferenzsensor/ThermometerObserver/canzeige.h
        incl/temperaturdifferenzsensor/ThermometerObserver/ctemperaturfuehler.h
        incl/temperaturdifferenzsensor/ThermometerObserver/Beobachter.h
        incl/temperaturdifferenzsensor/ThermometerObserver/Subjekt.h
        incl/temperaturdifferenzsensor/ThermometerObserver/CDifferenzalarm.h)
target_include_directories(thermometerObserver PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/incl")

add_executable(main_thermometerObserver src/temperaturdifferenzsensor/ThermometerObserver/main.cpp)
target_link_libraries(main_thermometerObserver PRIVATE thermometerObserver)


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