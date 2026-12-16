#!/usr/bin/env bash
# usage: ./build.sh [debug]
#        ./build.sh -practice <file.cpp>   builds one practice file into ./<file>
#        ./build.sh -test                  builds test/**/*_test.cpp with GoogleTest into ./hermes_tests and runs it
if [[ "$1" == "-practice" ]]; then
    if [[ -z "$2" ]]; then
        echo "usage: ./build.sh -practice <file.cpp>" >&2
        exit 1
    fi
    out="$(basename "${2%.*}")"
    clang++ -std=c++23 -g -O0 -Wall -Wextra -Wconversion -Wsign-conversion "$2" -o "$out"
elif [[ "$1" == "-test" ]]; then
    # GoogleTest from Homebrew (brew install googletest). CMake replaces this in week 4 (#114).
    gtest_prefix="$(brew --prefix 2>/dev/null)"
    if [[ ! -f "$gtest_prefix/include/gtest/gtest.h" ]]; then
        echo "GoogleTest not found under '$gtest_prefix'. Run: brew install googletest" >&2
        exit 1
    fi
    test_files=()
    while IFS= read -r f; do test_files+=("$f"); done < <(find test -name '*_test.cpp' | sort)
    if [[ ${#test_files[@]} -eq 0 ]]; then
        echo "no *_test.cpp files under test/" >&2
        exit 1
    fi
    # Decoder sources without src/Protocol.cpp: it holds the app's main(), which would
    # clash with gtest_main, and it pulls in tools/packetizer (test-only feeder).
    src_files=()
    for f in src/*.cpp; do [[ "$f" != "src/Protocol.cpp" ]] && src_files+=("$f"); done
    clang++ -std=c++23 -g -O0 -Wall -Wextra -Wconversion -Wsign-conversion \
        -isystem "$gtest_prefix/include" -Iinclude -Itools \
        "${test_files[@]}" "${src_files[@]}" tools/*.cpp \
        -L"$gtest_prefix/lib" -lgtest -lgtest_main -pthread \
        -o hermes_tests || exit 1
    ./hermes_tests
    exit $?
elif [[ "$1" == "debug" ]]; then
    clang++ -std=c++23 -g -O0 -Wall -Wextra -Wconversion -Wsign-conversion -Iinclude -Itools tools/*.cpp src/*.cpp -o hermes
else
    clang++ -std=c++23 -Wall -Wextra -Wconversion -Wsign-conversion -Iinclude -Itools tools/*.cpp src/*.cpp -o hermes
fi
