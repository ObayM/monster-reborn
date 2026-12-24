#include "../decomp.h"

/* advances a scripted card-effect step: either picks a random value from the 0xa57814 table
   or advances the packed step counter at 0xa57810 */
GAME_FN(0x5aa020, CDECLCALL, uint32_t, sub_5aa020_5aa020, (uint32_t param1, uint32_t param2)) {
    uint32_t sel = ((uint32_t)GAME_VAR(uint8_t, 0xa54e5c) >> 1) & 3;
    if ((sel >> (param1 & 31)) & 1) {
        uint32_t id = CALL_CDECL(0x4022e0, param2) & 0xffff;
        if (id == 0x439) {
            int32_t r = CALL_CDECL(0x5bddb0, 5);
            GAME_VAR(uint16_t, 0xa57822) = *(uint16_t *)(0xa57814 + (uint32_t)r * 2);
            return 1;
        }
        if (id == 0x586) {
            int32_t r = CALL_CDECL(0x5bddb0, 3);
            GAME_VAR(uint16_t, 0xa57822) = *(uint16_t *)(0xa57814 + (uint32_t)r * 2);
            return 1;
        }
        return 1;
    }
    {
        uint32_t step = (uint32_t)GAME_VAR(uint16_t, 0xa57810) >> 9;
        if (step == 0) {
            CALL_CDECL(0x5bf800, 0xf6);
            uint32_t x = (uint32_t)GAME_VAR(uint16_t, 0xa57810);
            GAME_VAR(uint16_t, 0xa57810) = (uint16_t)(((x & 0xfe00u) + 0x200u) ^ (x & 0x1ffu));
            return 0;
        }
        if (step != 1) {
            uint32_t p = CALL_CDECL(0x40cab0, 0);
            GAME_VAR(uint16_t, 0xa57822) = (uint16_t)(*(uint16_t *)p & 0xfff);
            return 1;
        }
        uint32_t id = CALL_CDECL(0x4022e0, param2) & 0xffff;
        if (id == 0x439) {
            uint32_t id2 = CALL_CDECL(0x4022e0, param2) & 0xffff;
            CALL_CDECL(0x40c940, param1, 6, id2, 1);
        } else if (id == 0x586) {
            uint32_t id2 = CALL_CDECL(0x4022e0, param2) & 0xffff;
            CALL_CDECL(0x40c940, param1, 0x29, id2, 0);
        }
        {
            uint32_t x = (uint32_t)GAME_VAR(uint16_t, 0xa57810);
            GAME_VAR(uint16_t, 0xa57810) = (uint16_t)(((x & 0xfe00u) + 0x200u) ^ (x & 0x1ffu));
        }
        return 0;
    }
}
