
LOG_LEVEL ?= 0

.PHONY: all configure build clean

all: build

configure:
	cmake -B build -DLOG_LEVEL=$(LOG_LEVEL)

build: configure
	cmake --build build

clean:
	rm -rf build
	rm -rf bin
