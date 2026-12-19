# futari_recomp (BSD 3-Clause): the unit tests, configured through the root CMakeLists.txt with FUTARI_TESTS_ONLY=ON
# (the `tests` preset). Every tests/*_test.cpp becomes one executable and one CTest test, so a new test needs no edit
# here. C++20, not the exe's C++23: the headers under test stay buildable by the plainer standard.

find_package(Threads REQUIRED)

file(GLOB test_sources CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/*_test.cpp")

foreach(test_source IN LISTS test_sources)
    get_filename_component(test_name "${test_source}" NAME_WE)
    add_executable(${test_name} "${test_source}")
    set_target_properties(${test_name} PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED ON CXX_EXTENSIONS OFF)
    target_include_directories(${test_name} PRIVATE "${PROJECT_SOURCE_DIR}/src")
    if(MSVC)
        target_compile_options(${test_name} PRIVATE /W4 /WX)
    else()
        target_compile_options(${test_name} PRIVATE -Wall -Wextra -Werror)
    endif()
    target_link_libraries(${test_name} PRIVATE Threads::Threads)
    add_test(NAME ${test_name} COMMAND ${test_name})
endforeach()
