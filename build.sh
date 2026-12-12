#!/usr/bin/env bash

help_message() {
    echo
    echo "C++ State Machine Project Build Script"
    echo "Usage: options: [-h|--help] [-b|--build] [-r|--run] [-c|--clean] [-a|--all]"
    echo "-h, --help      Show this help message"
    echo "-b, --build     Build the C++ state machine project"
    echo "-r, --run       Run the C++ state machine project"
    echo "-c, --clean     Clean the build directory"
    echo "-a, --all       Build and run the C++ state machine project"
}

build_project() {
    echo "Building the C++ state machine project..."
    mkdir -p build
    cd build || exit 1
    cmake .. || exit 1
    make -j24 || exit 1
    cd .. || exit 1
}

run_project() {
    echo "Running the C++ state machine project..."
    cd build || exit 1
    ./cpp_fsm || exit 1
}

clean_project() {
    echo "Cleaning the build directory..."
    rm -rf build
}

case "$1" in
    -h|--help)
        help_message
        exit 0
        ;;
    -b|--build)
        build_project
        exit 0
        ;;
    -r|--run)
        run_project
        exit 0
        ;;
    -c|--clean)
        clean_project
        exit 0
        ;;
    -a|--all)
        build_project
        run_project
        exit 0
        ;;
    *)
        echo "Invalid option: $1"
        help_message
        exit 1
        ;;
esac
