#include "../decomp.h"

/* Scales each entry of a table by the given factor (value/127) and passes it to a virtual method (vtable+0x34) of each object; returns 1 if all succeed, 0 on first failure */
GAME_FN(0x5c06a0, CDECLCALL, uint32_t, sub_5c06a0_5c06a0, (int32_t *param)) {
    int32_t i = 0;
    uint32_t off = 0;
    uint32_t cnt;
    uint32_t r;
    int32_t local;
    uint32_t tbl = 0x5efd54;

    GAME_VAR(int32_t, 0x5f0a20) = *param;
    cnt = CALL_CDECL(0x5c09f0);
    if ((int32_t)cnt > 0) {
        for (;;) {
            int32_t g = GAME_VAR(int32_t, 0x5f0a20);
            uint32_t base = GAME_VAR(uint32_t, 0xa5388c);
            void *obj = (void *)FIELD(uint32_t, (void *)(off + base), 4);
            uint32_t vt = FIELD(uint32_t, obj, 0);
            uint32_t fn = FIELD(uint32_t, (void *)vt, 0x34);
            uint32_t v;
            local = (int32_t)((uint32_t)g * GAME_VAR(uint32_t, tbl));
            local = local / 127;
            v = CALL_CDECL(0x5c0f40, &local);
            r = CALL_THIS(fn, obj, v);
            if (r != 0) {
                return r & 0xffffff00u;
            }
            off += 0x18;
            i++;
            tbl += 0x10;
            cnt = CALL_CDECL(0x5c09f0);
            if (!(i < (int32_t)cnt)) break;
        }
    }
    return (cnt & 0xffffff00u) | 1;
}
