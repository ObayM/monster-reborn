#include "../decomp.h"

/* builds "<src>/trunk.ydt" into a local path string, opens it, and on failure stores src into this+0x78 */
typedef struct PathStr PathStr;
struct PathStr {
    uint8_t flag;      /* 0x00 */
    char *data;        /* 0x04 */
    int32_t len;       /* 0x08 */
    int32_t cap;       /* 0x0c */
};
_Static_assert(offsetof(PathStr, flag) == 0, "PathStr");
_Static_assert(offsetof(PathStr, data) == 4, "PathStr");
_Static_assert(offsetof(PathStr, len) == 8, "PathStr");
_Static_assert(offsetof(PathStr, cap) == 0xc, "PathStr");
_Static_assert(sizeof(PathStr) == 0x10, "PathStr");

GAME_FN(0x44ac10, THISCALL, int32_t, DeckStore_OpenTrunk, (uint8_t *self, PathStr *src)) {
    PathStr local;
    const char *suffix = (const char *)STR(0x5ebb3c, "/trunk.ydt"); /* "/trunk.ydt" */
    uint32_t i;
    uint32_t suflen = 0;
    int32_t handle;

    local.flag = FIELD(uint8_t, src, 0);
    local.data = (char *)0;
    local.len = 0;
    local.cap = 0;

    CALL(String_AssignSub, &local, src, 0, String_NoPosition);

    while (suffix[suflen] != '\0') suflen++;

    if ((uint32_t)(String_NoPosition - (uint32_t)local.len) <= suflen) {
        CALL(String_ThrowLengthError);
    }

    if (suflen != 0) {
        uint32_t newlen = (uint32_t)local.len + suflen;
        if ((uint8_t)CALL(String_Reserve, &local, newlen, 0) != 0) {
            char *dst = local.data + local.len;
            for (i = 0; i < suflen; i++) dst[i] = suffix[i];
            CALL(String_SetLength, &local, newlen);
        }
    }

    handle = (int32_t)CALL(SaveFile_LoadFrom, (void *)(uint32_t)SaveFile_Instance, &local);
    if (handle == 0) {
        CALL(String_AssignSub, self + 0x78, src, 0, String_NoPosition);
        CALL_FAST(AT_DeckStore_LoadTrunkDeck, (void *)(uint32_t)DeckStore_Instance, 0, &local);
    }

    if (local.data != (char *)0) {
        uint8_t *p = (uint8_t *)local.data;
        uint8_t ref = *(p - 1);
        if (ref == 0 || ref == 0xff) {
            CALL(Mem_Free, (uint32_t)(p - 1));
        } else {
            *(p - 1) = (uint8_t)(ref - 1);
        }
    }

    return handle;
}
