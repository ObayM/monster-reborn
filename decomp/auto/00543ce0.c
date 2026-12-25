#include "../decomp.h"

/* opens a named handle, validates each 16-byte entry of param_2, then closes the handle */
GAME_FN(0x543ce0, STDCALL, uint32_t, GameFile_SaveLines, (uint8_t *param_1, uint8_t *param_2)) {
    int32_t count;
    uint32_t begin = FIELD(uint32_t, param_2, 4);

    if (begin == 0) {
        count = 0;
    } else {
        count = ((int32_t)(FIELD(uint32_t, param_2, 8) - begin)) >> 4;
    }

    uint32_t name = FIELD(uint32_t, param_1, 4);
    if (name == 0) {
        name = ADDR(String_Empty);
    }

    uint32_t handle = CALL(Crt_FOpen, name, 0x5eca74);
    if (handle == 0) {
        return 1;
    }

    if (count > 0) {
        int32_t i = 0;
        uint32_t offset = 0;
        do {
            uint32_t entry_name = FIELD(uint32_t, (uint8_t *)(begin + offset), 4);
            if (entry_name == 0) {
                entry_name = ADDR(String_Empty);
            }

            int32_t result = (int32_t)CALL(Output_Printf, handle, entry_name);
            if (result < 0) {
                return 2;
            }

            i++;
            offset += 0x10;
        } while (i < count);
    }

    CALL(Crt_FClose, handle);
    return 0;
}
