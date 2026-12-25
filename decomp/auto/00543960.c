#include "../decomp.h"

/* reads lines from a stream (vtable+0x38) into a pool buffer, appending until a line
   ends in '"', then copies/strips the quoted text into out; returns 0 on success, 1 on END/failure */
typedef struct SharedBuf_543960 SharedBuf_543960;
struct SharedBuf_543960 {
    uint32_t type;  /* 0x00 */
    uint32_t data;  /* 0x04 */
    uint32_t flag;  /* 0x08 */
    uint32_t size;  /* 0x0c */
    uint32_t ref;   /* 0x10 */
    uint32_t prev;  /* 0x14 */
};
_Static_assert(offsetof(SharedBuf_543960, type) == 0 &&
               offsetof(SharedBuf_543960, data) == 4 &&
               offsetof(SharedBuf_543960, flag) == 8 &&
               offsetof(SharedBuf_543960, size) == 0xc &&
               offsetof(SharedBuf_543960, ref) == 0x10 &&
               offsetof(SharedBuf_543960, prev) == 0x14, "SharedBuf_543960");

GAME_FN(0x543960, THISCALL, uint32_t, GameFile_ReadQuoted, (void *self, char *out, uint32_t size)) {
    SharedBuf_543960 s;
    uint32_t fn;
    uint32_t arg;
    uint32_t vtbl;

    s.data = 0;
    s.flag = 0;
    s.size = 0;
    s.ref = 0;
    s.prev = 0;
    s.type = ADDR(SharedBuffer_Vtable);
    CALL(SharedBuffer_Release, &s);

    s.size = size;
    s.data = CALL(Mem_Alloc, size);
    s.flag = 1;
    s.prev = (uint32_t)&s;
    s.ref = (uint32_t)&s;
    WIN32(lstrcpyA, out, (const char *)0x5f23d4);

    vtbl = *(uint32_t *)self;
    if (CALL_THIS(*(uint32_t *)(vtbl + 0x38), self, s.data, 0x100) != 0) {
        s.type = ADDR(SharedBuffer_Vtable);
        CALL(SharedBuffer_Release, &s);
        return 1;
    }
    if (WIN32(lstrcmpA, s.data, (const char *)STR(0x5eca6c, "\"END\"")) == 0) {
        s.type = ADDR(SharedBuffer_Vtable);
        CALL(SharedBuffer_Release, &s);
        return 1;
    }

    fn = IMPORT(lstrcpyA);   /* lstrcpyA */
    arg = s.data + 1;

    for (;;) {
        uint32_t len;
        uint8_t ch;

        CALL_STD(fn, out, arg);

        len = 0;
        while (((uint8_t *)out)[len] != 0) len++;
        ch = *(uint8_t *)((uint32_t)out + len - 1);

        if (ch == 0x22) {
            uint32_t l = WIN32(lstrlenA, out); /* lstrlenA */
            ((uint8_t *)out)[l - 1] = 0;

            {
                uint32_t ref = s.ref;
                s.type = ADDR(SharedBuffer_Vtable);
                if (ref != 0) {
                    if (ref == (uint32_t)&s) {
                        CALL(Mem_Free, s.data);
                    } else {
                        uint32_t p, a, b;
                        p = s.prev;
                        *(uint32_t *)(ref + 0x14) = p;
                        a = s.prev;
                        b = s.ref;
                        *(uint32_t *)(a + 0x10) = b;
                    }
                }
            }
            return 0;
        }

        vtbl = *(uint32_t *)self;
        if (CALL_THIS(*(uint32_t *)(vtbl + 0x38), self, s.data, 0x100) != 0) {
            uint32_t ref = s.ref;
            s.type = ADDR(SharedBuffer_Vtable);
            if (ref != 0) {
                if (ref == (uint32_t)&s) {
                    CALL(Mem_Free, s.data);
                    return 1;
                } else {
                    uint32_t p, a, b;
                    p = s.prev;
                    *(uint32_t *)(ref + 0x14) = p;
                    a = s.prev;
                    b = s.ref;
                    *(uint32_t *)(a + 0x10) = b;
                }
            }
            return 1;
        }

        fn = IMPORT(lstrcatA);  /* lstrcatA */
        CALL_STD(fn, out, (const char *)0x5ec804);
        arg = s.data;
    }
}
