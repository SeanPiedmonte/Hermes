# usage: ./build.sh [debug]
#        ./build.sh -practice <file.cpp>   builds one practice file into ./<file>
if [[ "$1" == "-practice" ]]; then
    if [[ -z "$2" ]]; then
        echo "usage: ./build.sh -practice <file.cpp>" >&2
        exit 1
    fi
    out="$(basename "${2%.*}")"
    clang++ -std=c++23 -g -O0 -Wall -Wextra -Wconversion -Wsign-conversion "$2" -o "$out"
elif [[ "$1" == "debug" ]]; then
    clang++ -std=c++23 -g -O0 -Wall -Wextra -Wconversion -Wsign-conversion -Iinclude -Itools tools/*.cpp src/*.cpp -o hermes
else
    clang++ -std=c++23 -Wall -Wextra -Wconversion -Wsign-conversion -Iinclude -Itools tools/*.cpp src/*.cpp -o hermes
fi
