FONT_DIR ?= /usr/share/fonts/truetype/liberation
CORE_SRC := $(wildcard core/*.c) $(wildcard decomp/*.c)
CFLAGS32 := -m32 -O1 -g -static -no-pie -fno-pie -Wl,-Ttext-segment=0x60000000 -msse2 -mfpmath=sse -pthread -mincoming-stack-boundary=2 -fno-strict-aliasing -U_FORTIFY_SOURCE -D_FORTIFY_SOURCE=0 -fno-stack-protector -D_FILE_OFFSET_BITS=64 \
            -Wall -Wno-unused -Wno-misleading-indentation -Wno-parentheses -DFONT_DIR='"$(FONT_DIR)"'

all: build/ygocore build/yugioh-legend-reborn

build/ygocore: $(CORE_SRC) core/win.h common/shm.h
	@mkdir -p build
	gcc $(CFLAGS32) $(EXTRA) -o $@ $(CORE_SRC) -lm

# native launcher with the 32-bit core embedded
build/yugioh-legend-reborn: frontend/main.c common/shm.h build/ygocore
	gcc -O2 -g -Wall -Wno-unused -DCORE_PATH='"build/ygocore.stripped"' -o $@ frontend/main.c $(shell sdl2-config --cflags --libs)

build/ygocore.stripped: build/ygocore
	strip -o $@ $<

build/yugioh-legend-reborn: build/ygocore.stripped

clean:
	rm -rf build
