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

# web build (emscripten): game code runs in the interpreter, guest memory sits below GLOBAL_BASE
EMCC ?= emcc
EMFLAGS := -O2 -pthread -sPROXY_TO_PTHREAD -sGLOBAL_BASE=256MB -sINITIAL_MEMORY=512MB -sSTACK_SIZE=1MB \
           -sPTHREAD_POOL_SIZE=6 -sEXIT_RUNTIME=1 -fno-strict-aliasing -D_FILE_OFFSET_BITS=64 \
           -Wall -Wno-unused -Wno-misleading-indentation -Wno-parentheses -Wno-ignored-attributes -Wno-c23-extensions \
           -DFONT_DIR='"$(FONT_DIR)"' -DFONT_REGULAR='"$(FONT_DIR)/LiberationSans-Regular.ttf"' -DFONT_BOLD='"$(FONT_DIR)/LiberationSans-Bold.ttf"'
web: build/web/ygo.js
build/web/ygo.js: $(CORE_SRC) core/win.h common/shm.h $(wildcard web/*)
	@mkdir -p build/web
	$(EMCC) $(EMFLAGS) -sENVIRONMENT=web,worker -sMODULARIZE -sEXPORT_ES6 -sEXPORT_NAME=createYgo \
	    -sEXPORTED_RUNTIME_METHODS=FS,HEAPU8 -sFORCE_FILESYSTEM -o $@ $(CORE_SRC)
	cp web/index.html web/main.js web/game-worker.js web/fetcher.js web/savedb.js web/audio.js build/web/
# the same build for node, to check its traces against the native core
build/node/ygo.js: $(CORE_SRC) core/win.h common/shm.h web/node-pre.js
	@mkdir -p build/node
	$(EMCC) $(EMFLAGS) -sENVIRONMENT=node -sNODERAWFS=1 --pre-js web/node-pre.js -o $@ $(CORE_SRC)

clean:
	rm -rf build
