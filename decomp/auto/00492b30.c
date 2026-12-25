#include "../decomp.h"

/* destructor-like teardown of an object with a virtual base: resets vbase vtable, calls its virtual fn, destroys the member at -0x34, releases the refcounted buffer at -0x4c */
GAME_FN(0x492b30, THISCALL, void, WavFile_Destruct, (uint8_t *self)) {
    uint32_t *vbtbl = FIELD(uint32_t *, self, -0x54);
    uint32_t vbo = vbtbl[1];
    FIELD(uint32_t, self, vbo - 0x54) = ADDR(WavFile_Vtable);

    vbtbl = FIELD(uint32_t *, self, -0x54);
    vbo = vbtbl[1];
    FIELD(uint32_t, self, vbo - 0x58) = vbo - 0x54;

    vbtbl = FIELD(uint32_t *, self, -0x54);
    vbo = vbtbl[1];
    {
        uint8_t *sub = self + vbo - 0x54;
        uint32_t fn = *(uint32_t *)sub;
        CALL_THIS(*(uint32_t *)fn, sub);
    }

    CALL(GameFile_Destruct, self - 0x34);

    {
        uint8_t *p = FIELD(uint8_t *, self, -0x4c);
        if (p != NULL) {
            uint8_t *hdr = p - 1;
            uint8_t c = *hdr;
            if (c == 0 || c == 0xff) {
                CALL(Mem_Free, hdr);
            } else {
                *hdr = (uint8_t)(c - 1);
            }
        }
    }
    FIELD(uint32_t, self, -0x4c) = 0;
    FIELD(uint32_t, self, -0x48) = 0;
    FIELD(uint32_t, self, -0x44) = 0;
}
