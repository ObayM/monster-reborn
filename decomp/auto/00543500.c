#include "../decomp.h"

typedef struct StrRef {
    uint32_t f0;      /* 0x00 */
    char *data;       /* 0x04 */
} StrRef;
_Static_assert(offsetof(StrRef, data) == 4, "StrRef");

static void Str_ReleaseRef_543500(char *data) {
    if (data != 0) {
        uint8_t *hdr = (uint8_t *)data - 1;
        uint8_t ref = *hdr;
        if (ref == 0 || ref == 0xff) {
            CALL_CDECL(0x54a2d0, hdr);
        } else {
            *hdr = (uint8_t)(ref - 1);
        }
    }
}

/* resolves path from param1, opens it for writing (truncating existing, else create new), writes param2[0..param3), closes it */
GAME_FN(0x543500, STDCALL, uint32_t, File_SaveData_543500, (uint32_t param1, uint32_t param2, uint32_t param3)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    StrRef *str = (StrRef *)(frame + 0xc);
    StrRef *ret;
    char *path;
    uint32_t hFile;

    ret = (StrRef *)CALL_CDECL(0x5422c0, str, param1);
    path = ret->data;
    if (path == 0) path = (char *)0x5da40c;
    hFile = CALL_STD(GAME_VAR(uint32_t, 0x5da190), path, 0x40000000, 0, 0, 5, 0x80, 0);
    Str_ReleaseRef_543500(str->data);

    if (hFile == 0xffffffff) {
        ret = (StrRef *)CALL_CDECL(0x5422c0, str, param1);
        path = ret->data;
        if (path == 0) path = (char *)0x5da40c;
        hFile = CALL_STD(GAME_VAR(uint32_t, 0x5da190), path, 0x40000000, 0, 0, 1, 0x80, 0);
        Str_ReleaseRef_543500(str->data);
        if (hFile == 0xffffffff) return 1;
    }

    *(uint32_t *)(frame + 0x20) = 0;
    if (CALL_STD(GAME_VAR(uint32_t, 0x5da06c), hFile, param2, param3, (uint32_t *)(frame + 0x20), 0) == 0) {
        CALL_STD(GAME_VAR(uint32_t, 0x5da1c0), hFile);
        return 2;
    }
    return (CALL_STD(GAME_VAR(uint32_t, 0x5da1c0), hFile) != 0) ? 0 : 3;
}
