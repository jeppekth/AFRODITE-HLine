#!/usr/bin/env bash

if [ $# -ne 1 ]; then
    echo $0 " needs one argument for build type, 0 for Release and 1 for DEBUG"
    exit 1 
fi

BUILD_TYPE="Release"

if [ $1 -eq 1 ]; then
    BUILD_TYPE="DEBUG"
fi

echo "Build type: ${BUILD_TYPE}"

SCRIPT_DIR=$(dirname "$(realpath -- "${BASH_SOURCE[0]}")")

CWD=$SCRIPT_DIR

cd $SCRIPT_DIR
cmake -DCMAKE_BUILD_TYPE=$BUILD_TYPE -H. -Bbuild

EXIT_CODE=$?
if [ $EXIT_CODE -ne 0 ]; then
    echo "Command failed with exit code ${EXIT_CODE}"
    echo "Command: cmake -DCMAKE_BUILD_TYPE=${BUILD_TYPE} -H. -Bbuild"
    echo "Working directory: ${CWD}"
    exit $EXIT_CODE
fi

CWD=$CWD/build
cd $CWD
make -j4

EXIT_CODE=$?
if [ $EXIT_CODE -ne 0 ]; then
    echo "Command failed with exit code ${EXIT_CODE}"
    echo "Command: make -j4"
    echo "Working directory: ${CWD}"
    exit $EXIT_CODE
fi

CWD=$SCRIPT_DIR/app

cd $CWD
cmake -DCMAKE_BUILD_TYPE=$BUILD_TYPE -H. -Bbuild

EXIT_CODE=$?
if [ $EXIT_CODE -ne 0 ]; then
    echo "Command failed with exit code ${EXIT_CODE}"
    echo "Command: cmake -DCMAKE_BUILD_TYPE=${BUILD_TYPE} -H. -Bbuild"
    echo "Working directory: ${CWD}"
    exit $EXIT_CODE
fi

CWD=$CWD/build
cd $CWD
make -j4

EXIT_CODE=$?
if [ $EXIT_CODE -ne 0 ]; then
    echo "Command failed with exit code ${EXIT_CODE}"
    echo "Command: make -j4"
    echo "Working directory: ${CWD}"
    exit $EXIT_CODE
fi
