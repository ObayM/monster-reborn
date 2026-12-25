#include "../decomp.h"

/* normalizes the given path into a local string, copies it into the object's path
   field and loads the DLL it names */
GAME_FN(0x48e7f0, THISCALL, uint32_t, Module_Load, (uint32_t self, uint32_t path)) {
    uint32_t normalized_str[4] = {0};
    uint32_t normalized;
    uint32_t text;
    uint8_t *ref;
    uint8_t count;
    uint32_t dll_text;
    uint32_t handle;

    CALL(Module_Unload, self);
    normalized = CALL(Path_Normalize, (uint32_t)normalized_str, path);
    CALL(String_AssignSub, (uint32_t)(self + 8), normalized, 0, String_NoPosition);

    text = FIELD(uint32_t, normalized_str, 4);
    if (text != 0) {
        ref = (uint8_t *)(text - 1);
        count = *ref;
        if (count == 0 || count == 0xff) {
            CALL(Mem_Free, (uint32_t)ref);
        } else {
            *ref = (uint8_t)(count - 1);
        }
    }

    dll_text = FIELD(uint32_t, self, 0xc);
    if (dll_text == 0) {
        dll_text = ADDR(String_Empty);
    }
    handle = WIN32(LoadLibraryA, dll_text);
    FIELD(uint32_t, self, 4) = handle;
    return handle;
}
