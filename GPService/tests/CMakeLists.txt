# GPService tests. They need Qt6 Test; without it the tests are skipped with a
# warning, so the normal build and install keep working.

find_package(Qt6 QUIET COMPONENTS Test)
if (NOT Qt6Test_FOUND)
    message(WARNING "Qt6 Test not found, the GPService tests are not built")
    return()
endif()

# Tests for the matching of openconnect output lines to Tunnel events.
add_executable(tst_tunnelevent
    tst_tunnelevent.cpp
    ../tunnelevent.cpp
)
target_include_directories(tst_tunnelevent PRIVATE ${CMAKE_SOURCE_DIR}/GPService)
target_link_libraries(tst_tunnelevent Qt6::Test Qt6::Core)
add_test(NAME tst_tunnelevent COMMAND tst_tunnelevent)
set_tests_properties(tst_tunnelevent PROPERTIES TIMEOUT 60)

# Tests for the buffer that splits openconnect output into lines to match and text to log.
add_executable(tst_openconnectoutput
    tst_openconnectoutput.cpp
    ../openconnectoutput.cpp
)
target_include_directories(tst_openconnectoutput PRIVATE ${CMAKE_SOURCE_DIR}/GPService)
target_link_libraries(tst_openconnectoutput Qt6::Test Qt6::Core)
add_test(NAME tst_openconnectoutput COMMAND tst_openconnectoutput)
set_tests_properties(tst_openconnectoutput PROPERTIES TIMEOUT 60)

# Tests that one openconnect process is reported as disconnected exactly once.
add_executable(tst_processerror
    tst_processerror.cpp
    ../processerror.cpp
)
target_include_directories(tst_processerror PRIVATE ${CMAKE_SOURCE_DIR}/GPService)
target_link_libraries(tst_processerror Qt6::Test Qt6::Core)
add_test(NAME tst_processerror COMMAND tst_processerror)
set_tests_properties(tst_processerror PROPERTIES TIMEOUT 60)
