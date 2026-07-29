
all: asan_off.so

NATIVE_CXX=g++
TARGET_CC=gcc

PLUGIN_INCLUDE=$(shell $(TARGET_CC) -print-file-name=plugin/include)

asan_off.so: asan_off.cc
	$(NATIVE_CXX) -fPIC -shared -g -O2 $< -o $@  -I $(PLUGIN_INCLUDE) -Wl,-export-dynamic

clean:
	rm -f asan_off.so
