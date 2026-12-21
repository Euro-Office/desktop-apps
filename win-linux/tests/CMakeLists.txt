# SPDX-FileCopyrightText: 2026 Euro-Office contributors
# SPDX-License-Identifier: AGPL-3.0-only

# desktop-apps unit tests, registered with desktop_test() for both builds
# (see README.md):
#
# - the full build, reached from ../CMakeLists.txt when EO_BUILD_TESTS is ON,
#   links the real desktop-sdk; desktop_test() is defined below on top of
#   add_core_gtest() from core/common.cmake.
# - the unit test build in fake-sdk/ links a fake desktop-sdk and defines
#   desktop_test() itself.
#
# desktop_test(NAME <name> SOURCES <files...> [LIBS <libs...>] [GTEST_MAIN]
#              [SCOPE unit|full])
# SCOPE limits a suite to one build: "unit" for suites that drive the fake
# SDK, "full" for suites that need the real SDK. Without it, both run it.

# Shared entry point for suites that need a QApplication: it starts Qt on the
# offscreen platform, so widget code runs headless in CI.
set(DESKTOP_TEST_MAIN "${CMAKE_CURRENT_LIST_DIR}/qt_test_main.cpp")

if(NOT COMMAND desktop_test)
    # The suites run from the build tree, where Qt isn't copied next to them as
    # it is for the installed app. common.cmake sets
    # CMAKE_BUILD_WITH_INSTALL_RPATH, which gives build-tree binaries only the
    # install RPATH ($ORIGIN); turn that off so CMake adds the directories of
    # linked libraries, Qt's included.
    function(desktop_test)
        cmake_parse_arguments(T "GTEST_MAIN" "NAME;SCOPE" "SOURCES;LIBS" ${ARGN})
        if(T_SCOPE STREQUAL "unit")
            return()
        endif()
        if(T_GTEST_MAIN)
            set(_gtest_main GTEST_MAIN)
        endif()
        add_core_gtest(NAME ${T_NAME} SOURCES ${T_SOURCES} LIBS ${T_LIBS} ${_gtest_main})
        set_target_properties(${T_NAME} PROPERTIES BUILD_WITH_INSTALL_RPATH OFF)
    endfunction()
endif()

desktop_test(
    NAME    desktopeditors_setup_test
    SOURCES ${CMAKE_CURRENT_LIST_DIR}/setup_test.cpp ${DESKTOP_TEST_MAIN}
    LIBS    Qt${QT_VERSION_MAJOR}::Widgets
)

# The --assoc command line of projicons (Windows), parsed without Windows APIs
desktop_test(
    NAME    desktopeditors_assocargs_test
    SOURCES ${CMAKE_CURRENT_LIST_DIR}/assocargs_test.cpp
    LIBS    Qt${QT_VERSION_MAJOR}::Core
    GTEST_MAIN
)

desktop_test(
    NAME    desktopeditors_brandname_test
    SOURCES ${CMAKE_CURRENT_LIST_DIR}/brandname_test.cpp ${DESKTOP_TEST_MAIN}
    LIBS    desktopeditors_core
)

desktop_test(
    NAME    desktopeditors_utils_test
    SOURCES ${CMAKE_CURRENT_LIST_DIR}/utils_test.cpp ${DESKTOP_TEST_MAIN}
    LIBS    desktopeditors_core
)

desktop_test(
    NAME    desktopeditors_langater_test
    SOURCES ${CMAKE_CURRENT_LIST_DIR}/langater_test.cpp ${DESKTOP_TEST_MAIN}
    LIBS    desktopeditors_core
)

desktop_test(
    NAME    desktopeditors_providers_test
    SOURCES ${CMAKE_CURRENT_LIST_DIR}/providers_test.cpp ${DESKTOP_TEST_MAIN}
    LIBS    desktopeditors_core
)

desktop_test(
    NAME    desktopeditors_tabdata_test
    SOURCES ${CMAKE_CURRENT_LIST_DIR}/tabdata_test.cpp ${DESKTOP_TEST_MAIN}
    LIBS    desktopeditors_core
)

desktop_test(
    NAME    desktopeditors_tabpanel_test
    SOURCES ${CMAKE_CURRENT_LIST_DIR}/tabpanel_test.cpp ${DESKTOP_TEST_MAIN}
    LIBS    desktopeditors_core
    SCOPE   unit
)

desktop_test(
    NAME    desktopeditors_editortools_test
    SOURCES ${CMAKE_CURRENT_LIST_DIR}/editortools_test.cpp ${DESKTOP_TEST_MAIN}
    LIBS    desktopeditors_core
    SCOPE   unit
)

desktop_test(
    NAME    desktopeditors_appmanager_test
    SOURCES ${CMAKE_CURRENT_LIST_DIR}/appmanager_test.cpp ${DESKTOP_TEST_MAIN}
    LIBS    desktopeditors_core
    SCOPE   unit
)

desktop_test(
    NAME    desktopeditors_startapp_test
    SOURCES ${CMAKE_CURRENT_LIST_DIR}/startapp_test.cpp ${DESKTOP_TEST_MAIN}
    LIBS    desktopeditors_core
    SCOPE   unit
)

desktop_test(
    NAME    desktopeditors_startapp_file_test
    SOURCES ${CMAKE_CURRENT_LIST_DIR}/startapp_file_test.cpp ${DESKTOP_TEST_MAIN}
    LIBS    desktopeditors_core
    SCOPE   unit
)

desktop_test(
    NAME    desktopeditors_filedialog_test
    SOURCES ${CMAKE_CURRENT_LIST_DIR}/filedialog_test.cpp ${DESKTOP_TEST_MAIN}
    LIBS    desktopeditors_core
)

# The suites below start a private D-Bus session bus (fakesecretservice.cpp)
desktop_test(
    NAME    desktopeditors_credentialstore_test
    SOURCES ${CMAKE_CURRENT_LIST_DIR}/credentialstore_test.cpp
            ${CMAKE_CURRENT_LIST_DIR}/fakesecretservice.cpp ${DESKTOP_TEST_MAIN}
    LIBS    desktopeditors_core
    SCOPE   unit
)

desktop_test(
    NAME    desktopeditors_browserauth_test
    SOURCES ${CMAKE_CURRENT_LIST_DIR}/browserauth_test.cpp
            ${CMAKE_CURRENT_LIST_DIR}/fakesecretservice.cpp ${DESKTOP_TEST_MAIN}
    LIBS    desktopeditors_core
    SCOPE   unit
)

# src/cwinsparkle.cpp is Windows-only in the app; here it builds against the
# fake WinSparkle in fake-winsparkle/ with fixed test settings
desktop_test(
    NAME    desktopeditors_winsparkle_test
    SOURCES ${CMAKE_CURRENT_LIST_DIR}/winsparkle_test.cpp
            ${CMAKE_CURRENT_LIST_DIR}/../src/cwinsparkle.cpp
            ${CMAKE_CURRENT_LIST_DIR}/fake-winsparkle/winsparkle.cpp
            ${DESKTOP_TEST_MAIN}
    LIBS    desktopeditors_core
    SCOPE   unit
)
if(TARGET desktopeditors_winsparkle_test)
    target_include_directories(desktopeditors_winsparkle_test PRIVATE ${CMAKE_CURRENT_LIST_DIR}/fake-winsparkle)
    target_compile_definitions(desktopeditors_winsparkle_test PRIVATE
        "EO_UPDATE_FEED_URL=\"https://updates.example.test/appcast.xml\""
        "EO_UPDATE_PUBLIC_KEY=\"test-public-key\""
        "EO_UPDATE_VERSION=L\"9.3.8rc.1\"")
    if(EO_COVERAGE)
        target_compile_options(desktopeditors_winsparkle_test PRIVATE --coverage -O0 -g)
    endif()
endif()
