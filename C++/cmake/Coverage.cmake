option(LR3_ENABLE_COVERAGE "Enable GCC code coverage for the tests" OFF)
if(NOT LR3_ENABLE_COVERAGE)
    return()
endif()

if(NOT BUILD_TESTING)
    message(FATAL_ERROR "LR3_ENABLE_COVERAGE requires BUILD_TESTING=ON.")
endif()

if(NOT CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    message(FATAL_ERROR "This coverage configuration requires GCC.")
endif()

find_package(Python3 REQUIRED COMPONENTS Interpreter)
get_filename_component(compiler_dir "${CMAKE_CXX_COMPILER}" DIRECTORY)
find_program(GCOV_EXECUTABLE NAMES gcov HINTS "${compiler_dir}" REQUIRED)

set(LR3_REPORTS_ROOT "" CACHE PATH "Write coverage to the example's build_* folders")

function(lr3_add_coverage framework report_folder report_file)
    set(target "lr3_${framework}")
    set(profile_dir "${CMAKE_CURRENT_BINARY_DIR}/CMakeFiles/${target}.dir")
    if(LR3_REPORTS_ROOT)
        set(coverage_dir "${LR3_REPORTS_ROOT}/${report_folder}")
        set(coverage_report "${coverage_dir}/${report_file}")
    else()
        set(coverage_dir "${CMAKE_CURRENT_BINARY_DIR}/coverage/${framework}")
        set(coverage_report "${coverage_dir}/index.html")
    endif()
    target_compile_options("${target}" PRIVATE --coverage -O0 -g)
    target_link_options("${target}" PRIVATE --coverage)

    add_custom_target("coverage_${framework}"
        COMMAND "${CMAKE_COMMAND}"
            "-DPROFILE_DIR=${profile_dir}"
            -P "${CMAKE_CURRENT_SOURCE_DIR}/cmake/ResetCoverage.cmake"
        COMMAND "$<TARGET_FILE:${target}>"
        COMMAND "${CMAKE_COMMAND}" -E make_directory "${coverage_dir}"
        COMMAND "${CMAKE_COMMAND}" -E chdir "${CMAKE_CURRENT_SOURCE_DIR}"
            "${Python3_EXECUTABLE}" -m gcovr
            --root "${CMAKE_CURRENT_SOURCE_DIR}"
            --filter "include/adt/"
            --merge-lines
            --gcov-executable "${GCOV_EXECUTABLE}"
            --html-details "${coverage_report}"
            --print-summary --fail-under-line 85
            "${profile_dir}"
        DEPENDS "${target}"
        WORKING_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}"
        USES_TERMINAL
        VERBATIM
    )
endfunction()

lr3_add_coverage(google_test build_gtest coverage_gtest.html)
lr3_add_coverage(boost_test build_boost coverage_boost.html)
lr3_add_coverage(catch2 build_catch coverage_catch.html)
add_custom_target(coverage)
add_dependencies(coverage coverage_google_test coverage_boost_test coverage_catch2)
