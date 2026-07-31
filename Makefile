
LOG_LEVEL ?= 0
BUILD_TESTS ?= OFF

.PHONY: all configure build clean

all: build

configure:
	cmake -B build -DLOG_LEVEL=$(LOG_LEVEL) -DBUILD_TESTS=$(BUILD_TESTS)

build: configure
	cmake --build build

build-test: BUILD_TESTS = ON
build-test: build

run-test: build-test
	cd build && ctest --output-on-failure

clean:
	rm -rf build
	rm -rf bin

rebuild: clean build
