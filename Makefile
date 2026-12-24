FONT_DIR ?= $(firstword $(wildcard /usr/share/fonts/truetype/liberation /usr/share/fonts/liberation /usr/share/fonts/liberation-sans /usr/share/fonts/liberation-sans-fonts) /usr/share/fonts/truetype/liberation)
CORE_SRC := $(wildcard core/*.c) $(wildcard decomp/*.c) $(wildcard decomp/auto/*.c)
# decomp files with x86 asm (stack leftovers for the native replay check) stay out of wasm, which runs the original code for them
WEB_SRC = $(filter-out $(shell grep -l __asm__ decomp/auto/*.c),$(CORE_SRC))
GAME ?= /root/yugioh/lr2
AOT_EXE ?= $(GAME)/Yugi Reborn - Normal.exe
# translated game code (make aot), compiled per file so it can go in parallel
AOT_SRC := $(wildcard build/aot/aot_*.c)
AOT_O32 := $(AOT_SRC:build/aot/%.c=build/aot32/%.o)
AOT_OW := $(AOT_SRC:build/aot/%.c=build/aotw/%.o)
CFLAGS32 := -m32 -O1 -g -static -no-pie -fno-pie -Wl,-Ttext-segment=0x60000000 -msse2 -mfpmath=sse -pthread -mincoming-stack-boundary=2 -fno-strict-aliasing -fwrapv -U_FORTIFY_SOURCE -D_FORTIFY_SOURCE=0 -fno-stack-protector -D_FILE_OFFSET_BITS=64 \
            -Wall -Wno-unused -Wno-misleading-indentation -Wno-parentheses -DFONT_DIR='"$(FONT_DIR)"'

all: build/ygocore build/yugioh-legend-reborn

# rewritten only when the set of sources changes, so deleting one still relinks
build/srclist: FORCE
	@mkdir -p build; echo '$(CORE_SRC)' | cmp -s - $@ || echo '$(CORE_SRC)' > $@
FORCE:

CORE_OBJ := $(CORE_SRC:%.c=build/obj/%.o)
build/ygocore: $(CORE_OBJ) build/srclist $(AOT_O32)
	gcc $(CFLAGS32) $(EXTRA) -o $@ $(CORE_OBJ) $(AOT_O32) -lm
build/obj/%.o: %.c
	@mkdir -p $(@D)
	gcc $(CFLAGS32) $(EXTRA) -MMD -MP -c -o $@ $<
-include $(CORE_OBJ:.o=.d)
# the same with unverified drafts in build/dc/try linked in, for tools/decomp/check.sh
TRY_OBJ := $(patsubst %.c,%.o,$(wildcard build/dc/try/*.c))
build/ygocore.try: $(CORE_OBJ) $(TRY_OBJ) $(AOT_O32)
	gcc $(CFLAGS32) -s -o $@ $^ -lm
build/dc/try/%.o: build/dc/try/%.c decomp/decomp.h core/gcall.h
	gcc $(CFLAGS32) -w -g0 -c -o $@ $<
build/aot32/%.o: build/aot/%.c build/aot/aot.h core/x86.h
	@mkdir -p build/aot32
	gcc $(CFLAGS32) -Icore -c -o $@ $<

build/aotgen: tools/aot/aotgen.c core/x86.h
	@mkdir -p build
	gcc -O2 -o $@ $<
aot: build/aotgen
	rm -rf build/aot && mkdir -p build/aot
	build/aotgen "$(AOT_EXE)" re/ghidra/functions.tsv re/ghidra/blocks.tsv build/aot 16 $(AOT_ONLY)

# native launcher with the 32-bit core embedded
build/yugioh-legend-reborn: frontend/main.c common/shm.h build/ygocore
	gcc -O2 -g -Wall -Wno-unused -DCORE_PATH='"build/ygocore.stripped"' -o $@ frontend/main.c $(shell sdl2-config --cflags --libs)

build/ygocore.stripped: build/ygocore
	strip -o $@ $<

build/yugioh-legend-reborn: build/ygocore.stripped

# web build (emscripten): game code runs in the interpreter, guest memory sits below GLOBAL_BASE
EMCC ?= emcc
EMFLAGS := -O2 -pthread -sPROXY_TO_PTHREAD -sGLOBAL_BASE=256MB -sINITIAL_MEMORY=512MB -sSTACK_SIZE=8MB -sDEFAULT_PTHREAD_STACK_SIZE=4MB \
           -sPTHREAD_POOL_SIZE=6 -sEXIT_RUNTIME=1 -fno-strict-aliasing -fwrapv -D_FILE_OFFSET_BITS=64 \
           -Wall -Wno-unused -Wno-misleading-indentation -Wno-parentheses -Wno-ignored-attributes -Wno-c23-extensions \
           -DFONT_DIR='"$(FONT_DIR)"' -DFONT_REGULAR='"$(FONT_DIR)/LiberationSans-Regular.ttf"' -DFONT_BOLD='"$(FONT_DIR)/LiberationSans-Bold.ttf"'
web: build/web/ygo.js
build/web/ygo.js: $(WEB_SRC) build/srclist core/win.h core/x86.h common/shm.h $(wildcard web/*) $(AOT_OW)
	@mkdir -p build/web
	$(EMCC) $(EMFLAGS) -sENVIRONMENT=web,worker -sMODULARIZE -sEXPORT_ES6 -sEXPORT_NAME=createYgo \
	    -sEXPORTED_RUNTIME_METHODS=FS,HEAPU8,ENV $(WEBFLAGS) -sFORCE_FILESYSTEM -o $@ $(WEB_SRC) $(AOT_OW)
	cp web/index.html web/main.js web/game-worker.js web/fetcher.js web/savedb.js web/audio.js web/inter.woff2 build/web/
# the same build for node, to check its traces against the native core
build/node/ygo.js: $(WEB_SRC) build/srclist core/win.h core/x86.h common/shm.h web/node-pre.js $(AOT_OW)
	@mkdir -p build/node
	$(EMCC) $(EMFLAGS) -sENVIRONMENT=node -sNODERAWFS=1 --pre-js web/node-pre.js -o $@ $(WEB_SRC) $(AOT_OW)
build/aotw/%.o: build/aot/%.c build/aot/aot.h core/x86.h
	@mkdir -p build/aotw
	$(EMCC) $(EMFLAGS) -Icore -c -o $@ $<

clean:
	rm -rf build
