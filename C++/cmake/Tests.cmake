option(BUILD_TESTING "Build the three test suites" OFF)
if(NOT BUILD_TESTING)
    return()
endif()

include(CTest)
include(FetchContent)

find_path(LR3_BOOST_INCLUDE_DIR NAMES boost/test/included/unit_test.hpp
    DOC "Directory containing the Boost headers" REQUIRED
)

set(BUILD_GMOCK OFF)
set(INSTALL_GTEST OFF)
set(gtest_force_shared_crt ON)
FetchContent_Declare(
    googletest
    URL https://codeload.github.com/google/googletest/zip/refs/tags/v1.17.0
    URL_HASH SHA256=40d4ec942217dcc84a9ebe2a68584ada7d4a33a8ee958755763278ea1c5e18ff
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
FetchContent_Declare(
    catch2
    URL https://codeload.github.com/catchorg/Catch2/zip/refs/tags/v3.8.1
    URL_HASH SHA256=11e422a9d5a0a1732b3845ebb374c2d17e9d04337f3e717b21210be4ec2ec45b
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
FetchContent_MakeAvailable(googletest catch2)

function(lr3_add_tests framework file_suffix)
    set(target "lr3_${framework}")
    add_executable("${target}"
        "test_runners/main_${file_suffix}.cpp"
        "tests/test_${file_suffix}.cpp"
    )
    target_link_libraries("${target}" PRIVATE adt ${ARGN})
    set_target_properties("${target}" PROPERTIES CXX_EXTENSIONS OFF)
    add_test(NAME "${framework}" COMMAND "${target}")
endfunction()

lr3_add_tests(google_test gtest GTest::gtest)
lr3_add_tests(boost_test boost)
target_include_directories(lr3_boost_test SYSTEM PRIVATE "${LR3_BOOST_INCLUDE_DIR}")
lr3_add_tests(catch2 catch Catch2::Catch2)
