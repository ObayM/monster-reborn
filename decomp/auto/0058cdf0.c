#include "../decomp.h"

typedef struct Obj_58cdf0 {
    uint16_t w0; /* 0x00 */
    uint16_t w2; /* 0x02 */
} Obj_58cdf0;
_Static_assert(offsetof(Obj_58cdf0, w0) == 0 && offsetof(Obj_58cdf0, w2) == 2, "Obj_58cdf0");

/* updates channel/state fields, falling back to an alternate update on a failed lookup */
GAME_FN(0x58cdf0, CDECLCALL, uint32_t, sub_58cdf0, (Obj_58cdf0 *param)) {
    volatile Obj_58cdf0 *p = (volatile Obj_58cdf0 *)param;
    uint32_t firstBit = ((volatile uint8_t *)param)[2] & 1u;
    int32_t res = (int32_t)CALL(Field_FindFreeSpellZone, firstBit);

    if (res < 0) {
        uint32_t w2 = p->w2;
        uint32_t w0 = p->w0;
        CALL(Place_Destroy, w2 & 1u, (w2 >> 1) & 0x1fu, 0u, w0);
    } else {
        uint8_t globalByte = GAME_VAR(uint8_t, Battle_State);
        uint32_t retLow = (uint32_t)res & 0xffu;
        uint32_t w2 = p->w2;
        uint32_t b = w2 & 0xffu;

        uint32_t arg3 = (retLow << 8) | (((uint32_t)globalByte >> 1) & 1u);
        uint32_t arg2 = (((b >> 1) & 0x1fu) << 8) | (b & 1u);
        uint32_t arg1 = w2 & 1u;
        CALL(Place_MoveTo, arg1, arg2, arg3);

        uint32_t globalWord = GAME_VAR(uint16_t, Battle_State);
        uint32_t postBit = ((volatile uint8_t *)param)[2] & 1u;
        uint32_t arg3b = globalWord & 0x0701u;
        uint32_t arg2b = (retLow << 8) | ((globalWord >> 1) & 1u);
        CALL(Place_LinkEquip, postBit, arg2b, arg3b);
    }

    uint32_t ev = CALL(Event_Post, 0x39u, 0u, 0u, 0u);
    return ev & 0xffff0000u;
}
