#include "../decomp.h"

/* initializes the object's string, normalizes the given path into a local string,
   assigns it to the object's path field, releases the temporary and loads the DLL */
GAME_FN(0x48e7f0, THISCALL, uint32_t, Module_LoadFromPath_48e7f0, (uint32_t self, uint32_t path)) {
    uint32_t local_str[4] = {0};
    uint32_t normalized;
    uint32_t p;
    uint32_t libname;
    uint32_t hmodule;

    CALL_THIS(0x48e890, self);
    normalized = CALL_CDECL(0x5422c0, (uint32_t)local_str, path);
    CALL_THIS(0x403f40, (uint32_t)(self + 8), normalized, 0, GAME_VAR(uint32_t, 0x5da354));

    p = FIELD(uint32_t, local_str, 4);
    if (p != 0) {
        uint8_t *ref = (uint8_t *)(p - 1);
        uint8_t count = *ref;
        if (count == 0 || count == 0xff) {
            CALL_CDECL(0x54a2d0, (uint32_t)ref);
        } else {
            *ref = (uint8_t)(count - 1);
        }
    }

    libname = FIELD(uint32_t, (void *)self, 0xc);
    if (libname == 0) {
        libname = 0x5da40c;
    }
    hmodule = CALL_STD(GAME_VAR(uint32_t, 0x5da1d0), libname);
    FIELD(uint32_t, (void *)self, 4) = hmodule;
    return hmodule;
}
