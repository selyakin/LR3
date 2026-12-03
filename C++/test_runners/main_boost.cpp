#define BOOST_TEST_MODULE LR3
#define BOOST_TEST_NO_MAIN
#include <boost/test/included/unit_test.hpp>

int main(int argc, char* argv[]) {
    return boost::unit_test::unit_test_main(&init_unit_test_suite, argc, argv);
}
