#include "../decomp.h"

/* snapshots the Trunk_Cards flag table, builds a title string object and runs setup calls,
   then propagates 0x4000 flag bits back into the table */
typedef struct StrTmp16 {
    uint8_t  al;      /* 0x00 */
    uint8_t  pad[3];  /* 0x01 */
    uint32_t ptr;     /* 0x04 */
    uint32_t len;     /* 0x08 */
    uint32_t res;     /* 0x0c */
} StrTmp16;
_Static_assert(offsetof(StrTmp16, ptr) == 4 && offsetof(StrTmp16, len) == 8 && offsetof(StrTmp16, res) == 0xc, "StrTmp16");

typedef struct Obj12 {
    uint32_t f0; /* 0x00 */
    uint32_t f4; /* 0x04 */
    uint32_t f8; /* 0x08 */
} Obj12;
_Static_assert(offsetof(Obj12, f8) == 8, "Obj12");

/* Reloads the trunk but keeps which cards were already looked at. */
GAME_FN(0x47dce0, CDECLCALL, uint32_t, CardAlbum_ReloadTrunk, (void)) {
    uint16_t snap[1115];
    uint16_t *g = &Trunk_Cards;
    Obj12 obj;
    StrTmp16 tmp;
    uint32_t len;
    uint32_t ok;
    uint32_t allocbyte;
    int32_t off;

    for (off = 0; off < 1115; off++) {
        snap[off] = g[off];
    }

    CALL(Mutex_Construct, (uint32_t)&obj);

    allocbyte = (uint32_t)ORIG_STACK(uint8_t, 0x13);

    tmp.al = (uint8_t)allocbyte;
    tmp.ptr = 0;
    tmp.len = 0;
    tmp.res = 0;
    obj.f8 = (uint32_t)&tmp;

    len = 0;
    while (((const char *)STR(0x5ebac4, "Yu-Gi-Oh! Power of Chaos!!"))[len] != '\0') {
        len++;
    }

    ok = CALL(String_Reserve, (uint32_t)&tmp, len, 1u);
    if ((ok & 0xffu) != 0) {
        uint8_t *dst = (uint8_t *)tmp.ptr;
        const char *src = (const char *)STR(0x5ebac4, "Yu-Gi-Oh! Power of Chaos!!");
        uint32_t i;
        for (i = 0; i < len; i++) {
            dst[i] = (uint8_t)src[i];
        }
        tmp.len = len;
        dst[len] = 0;
    }

    CALL(Mutex_CreateAndWait, (uint32_t)&obj, allocbyte, tmp.ptr, tmp.len, tmp.res);

    CALL(Save_Reload);

    for (off = 0; off < 0x8b6; off += 2) {
        if ((snap[off >> 1] & 0x4000u) != 0) {
            g[off >> 1] |= 0x4000u;
        }
    }

    CALL_CDECL(0x5be090);

    CALL_THIS(0x54d660, (uint32_t)&obj);
    return CALL(Mutex_Destruct, (uint32_t)&obj);
}
