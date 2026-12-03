#!/usr/bin/env bash
set -euo pipefail

cd -- "$(dirname -- "$0")"
build_dir="${LR3_COVERAGE_BUILD_DIR:-build-coverage}"
python="$(command -v "${PYTHON:-python3}")"
"$python" -m gcovr --version

cmake -S . -B "$build_dir" -G Ninja \
    -DCMAKE_CXX_COMPILER=g++ -DCMAKE_BUILD_TYPE=Debug \
    -DBUILD_TESTING=ON -DLR3_ENABLE_COVERAGE=ON \
    "-DPython3_EXECUTABLE=$python" "-DLR3_REPORTS_ROOT=$PWD"

status=0
for item in "google_test build_gtest lab3_test" \
            "boost_test build_boost lab3_boost" \
            "catch2 build_catch lab3_catch"; do
    read -r framework report_dir executable <<< "$item"
    if cmake --build "$build_dir" --target "coverage_$framework"; then
        cp -- "$build_dir/lr3_$framework" "$report_dir/$executable"
    else
        status=1
    fi
done

printf '%s\n' 'HTML-отчёты:' \
    '  build_gtest/coverage_gtest.html' \
    '  build_boost/coverage_boost.html' \
    '  build_catch/coverage_catch.html'
exit "$status"

