# Build everything:  make
# Needs: gcc, make, Cyclone DDS (Ubuntu/WSL: sudo apt install cyclonedds-dev)
#
# The two .idl files are turned into C code by "idlc" (part of Cyclone DDS).
# The generated files go to build/ so they do not mix with our own code.

CFLAGS = -Wall -O2

all: platoon_threads platoon_openmp platoon_dds

platoon_threads: platoon_threads.c platoon.h
	gcc $(CFLAGS) -pthread platoon_threads.c -o $@

platoon_openmp: platoon_openmp.c platoon.h
	gcc $(CFLAGS) -fopenmp platoon_openmp.c -o $@

build/platoon_msgs.c build/platoon_msgs.h: platoon_msgs.idl
	mkdir -p build
	idlc -o build platoon_msgs.idl

platoon_dds: platoon_dds.c platoon.h build/platoon_msgs.c build/platoon_msgs.h
	gcc $(CFLAGS) -Ibuild platoon_dds.c build/platoon_msgs.c -lddsc -o $@

clean:
	rm -rf build platoon_threads platoon_openmp platoon_dds

.PHONY: all clean
