#include "../decomp.h"

/* offers an effect that answers what just happened to the chain, trying it with each pending trigger */
GAME_FN(0x5ba4d0, CDECLCALL, uint32_t, Effect_QueueInResponse, (uint32_t desc, uint32_t serial, uint32_t can_data)) {
    uint16_t effect[10];    /* an Effect */
    effect[0] = (uint16_t)desc;
    uint32_t high = (desc >> 21 & 3) | (desc >> 24 & 1) << 2;
    effect[1] = (uint16_t)((high << 11 | (desc >> 16 & 0x1f)) << 1 | (desc >> 31 & 1));
    effect[2] = (uint16_t)((serial & 0xff) << 5);
    effect[3] = 0;
    effect[4] = 0;
    effect[5] = 0;
    effect[6] = 0;
    effect[7] = 0;
    effect[8] = 0;
    effect[9] = 0;

    if ((Trigger_State & 0x7f00) == 0) {
        if (CALL(Effect_CanActivate, effect, 0, can_data) == 0)
            return 0;
        uint32_t from = effect[1];
        uint32_t id = effect[0];
        uint32_t answer = ((((from & 0x3e) | from << 16) << 5 | (from & 0x4000)) << 1 | (from & 0x3000)) << 9 | id;
        return CALL(Chain_Add, 0, answer, serial, 0);
    }

    uint32_t i = 0;
    for (;;) {
        uint32_t kind = ((uint8_t *)ADDR(Trigger_Kinds))[i] & 0x3f;
        uint32_t from = effect[1] & 0xf03f;
        uint32_t low = ((uint16_t *)ADDR(Trigger_Places))[i * 2];
        effect[1] = (uint16_t)(from | kind << 6);
        uint32_t place = ((uint32_t *)ADDR(Trigger_Places))[i];
        effect[8] = (uint16_t)low;
        effect[9] = (uint16_t)(place >> 16);

        if (CALL(Effect_CanActivate, effect, 0, can_data) != 0) {
            from = effect[1];
            place = ((uint32_t *)ADDR(Trigger_Places))[i];
            uint32_t id = effect[0];
            uint32_t answer = ((((from & 0xfc0) | from << 12) << 4 | (from & 0x3e)) << 5 | (from & 0x4000)) << 1;
            answer = (answer | (from & 0x3000)) << 9 | id;
            return CALL(Chain_Add, 0, answer, serial, place);
        }

        i++;
        if ((int32_t)i >= (int32_t)((Trigger_State >> 8) & 0x7f))
            return 0;
    }
}
