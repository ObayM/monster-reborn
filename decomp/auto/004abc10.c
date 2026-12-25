#include "../pictures.h"

/* makes the main surface, w by h: on the screen directly, or as a bitmap of the kind the settings ask for. 0 if it worked */
GAME_FN(0x4abc10, THISCALL, uint32_t, CreateMain_4abc10, (uint8_t *self, int w, int h, uint8_t bitmap, uint8_t direct))
{
    CALL_THIS(VIRTUAL(self, 0x5c), self);
    if (!w || !h) return 1;
    uint32_t kind = FIELD(uint32_t, CALL(ThreadTable_FindCurrent_494470), 0x94);
    if (!bitmap) {
        if (kind == 2 && !direct) return CALL(Surface_Create_4aba00, self, w, h, 4);
        if (direct) self[0x7c] = 1;
        uint32_t desc[27] = { 0x6c, 7, h, w };
        desc[26] = self[0x68] ? 0x840 : 0x40;
        FIELD(int, self, 0x3c) = w;
        FIELD(int, self, 0x40) = h;
        if (CALL_CDECL(0x4a8d80) == 24 && desc[2] & 1) desc[2]++;
        uint32_t screen = FIELD(uint32_t, CALL(ThreadTable_FindCurrent_494470), 8);
        if (!screen) return 1;
        if (CALL_STD(VIRTUAL(screen, 0x18), screen, desc, self + 4, 0)) return 2;
        CALL(sub_4ac000, self);
    } else {
        switch (FIELD(uint32_t, CALL(ThreadTable_FindCurrent_494470), 0x94)) {
        case 3: return CALL(Surface_Create_4aba00, self, w, h, 0xa);
        case 2: case 4: return CALL(Surface_Create_4aba00, self, w, h, 0xb);
        case 5: case 7: return CALL(Surface_Create_4aba00, self, w, h, 0xc);
        case 6: case 8: return CALL(Surface_Create_4aba00, self, w, h, 0xd);
        }
    }
    CALL(Surface_FillRect_4b1160, self, 0);
    self[0x78] = bitmap;
    return 0;
}
