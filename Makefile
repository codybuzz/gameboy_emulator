
LOG_LEVEL ?= 0

.PHONY: all configure build clean

all: build

configure:
	cmake -B build -DLOG_LEVEL=$(LOG_LEVEL)

build: configure
	cmake --build build

test: configure
	cd build && ctest --output-on-failure

clean:
	rm -rf build
	rm -rf bin

rebuild: clean build
retest: clean test
