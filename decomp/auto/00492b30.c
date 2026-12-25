#include "../decomp.h"

/* Tears down a WavFile through its virtual base, including its GameFile member and file name. */
GAME_FN(0x492b30, THISCALL, void, WavFile_Destruct, (uint8_t *self)) {
    uint32_t *vbtable = FIELD(uint32_t *, self, -0x54);
    uint32_t base_offset = vbtable[1];
    FIELD(uint32_t, self, base_offset - 0x54) = ADDR(WavFile_Vtable);

    vbtable = FIELD(uint32_t *, self, -0x54);
    base_offset = vbtable[1];
    FIELD(uint32_t, self, base_offset - 0x58) = base_offset - 0x54;

    vbtable = FIELD(uint32_t *, self, -0x54);
    base_offset = vbtable[1];
    {
        uint8_t *reader = self + base_offset - 0x54;
        uint32_t destructor = *(uint32_t *)reader;
        CALL_THIS(*(uint32_t *)destructor, reader);
    }

    CALL(GameFile_Destruct, self - 0x34);

    {
        uint8_t *text = FIELD(uint8_t *, self, -0x4c);
        if (text != NULL) {
            uint8_t *users = text - 1;
            uint8_t count = *users;
            if (count == 0 || count == 0xff) {
                CALL(Mem_Free, users);
            } else {
                *users = (uint8_t)(count - 1);
            }
        }
    }
    FIELD(uint32_t, self, -0x4c) = 0;
    FIELD(uint32_t, self, -0x48) = 0;
    FIELD(uint32_t, self, -0x44) = 0;
}
