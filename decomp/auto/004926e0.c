#include "../decomp.h"

/* Opens a WAV file through the stream object at this-0x34 and parses the RIFF/WAVE "fmt " and "data" chunks */
static void StrRelease_4926e0(uint8_t *ptr) {
    if (ptr) {
        uint8_t *rc = ptr - 1;
        uint8_t c = *rc;
        if (c == 0 || c == 0xff) {
            CALL(Mem_Free, rc);
        } else {
            *rc = (uint8_t)(c - 1);
        }
    }
}

#define VT_4926E0(obj, off) (*(uint32_t *)(*(uint32_t *)(obj) + (off)))

GAME_FN(0x4926e0, THISCALL, uint8_t, WavFile_Open, (uint8_t *self, const char *name)) {
    uint8_t *str = self - 0x50;
    uint8_t *io = self - 0x34;
    uint32_t n = 0;
    uint8_t L[16];
    uint8_t out[16];
    uint32_t tag, size, ok, msg[4];
    const char *empty = (const char *)STR(0x5ec944, "rb");
    uint32_t en = 0;

    while (name[n]) n++;
    if ((uint8_t)CALL(String_Reserve, str, n, 1)) {
        uint8_t *d = FIELD(uint8_t *, str, 4);
        uint32_t i;
        for (i = 0; i < n; i++) d[i] = (uint8_t)name[i];
        FIELD(uint32_t, str, 8) = n;
        FIELD(uint8_t *, str, 4)[n] = 0;
    }

    L[0] = (uint8_t)(uint32_t)(uintptr_t)name;
    while (empty[en]) en++;
    FIELD(uint32_t, L, 4) = 0;
    FIELD(uint32_t, L, 8) = 0;
    FIELD(uint32_t, L, 0xc) = 0;
    CALL(String_AssignN, L, STR(0x5ec944, "rb"), en);

    ok = CALL_THIS(VT_4926E0(io, 0), io, str, L);
    StrRelease_4926e0(FIELD(uint8_t *, L, 4));

    if (ok != 0) {
        uint32_t r;
        r = CALL(String_ConcatCStrString, out, STR(0x5ec930, "kmMmioFile::open "), str);
        CALL(String_ConcatCStr, msg, r, ADDR(WavFile_OpenErrorSuffix));
        CALL_THIS(AT_String_ReleaseRef, ADDR(Sound_StringReleaser), msg[0], msg[1], msg[2], msg[3]);
        StrRelease_4926e0(FIELD(uint8_t *, out, 4));
        return 1;
    }

    CALL_THIS(VT_4926E0(io, 0x44), io, &tag, 4);
    if (tag != 0x46464952) {
        CALL_THIS(VT_4926E0(io, 0xc), io);
        return 0;
    }
    CALL_THIS(VT_4926E0(io, 0x44), io, &size, 4);
    CALL_THIS(VT_4926E0(io, 0x44), io, &tag, 4);
    if (tag != 0x45564157) {
        CALL_THIS(VT_4926E0(io, 0xc), io);
        return 0;
    }

    for (;;) {
        CALL_THIS(VT_4926E0(io, 0x44), io, &tag, 4);
        CALL_THIS(VT_4926E0(io, 0x44), io, &size, 4);
        if (tag == 0x20746d66) {
            uint32_t sz = size;
            uint32_t buf;
            if (sz < 0x12) sz = 0x12;
            buf = CALL(Crt_Calloc, 1, sz);
            FIELD(uint32_t, self, -0x3c) = buf;
            CALL_THIS(VT_4926E0(io, 0x44), io, buf, size);
            buf = FIELD(uint32_t, self, -0x3c);
            if (FIELD(uint16_t, buf, 0x10) == 0) {
                FIELD(uint16_t, buf, 0x10) = 0x12;
            }
        } else if (tag == 0x61746164) {
            break;
        } else {
            CALL_THIS(VT_4926E0(io, 0x10), io, size);
        }
    }

    FIELD(uint32_t, self, -0x40) = size;
    FIELD(uint32_t, self, -0x38) = CALL_THIS(VT_4926E0(io, 0x14), io);
    if (FIELD(uint32_t, self, -0x3c) != 0 && FIELD(uint32_t, self, -0x40) != 0) {
        return 1;
    }
    return 0;
}
