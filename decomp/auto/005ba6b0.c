#include "../decomp.h"

/* like Effect_QueueInResponse, but Chain_Add gets 1 and Effect_CanActivate its second argument from the caller */
GAME_FN(0x5ba6b0, CDECLCALL, uint32_t, Chain_AddInResponse,
        (uint32_t desc, uint32_t serial, uint32_t can_arg, uint32_t can_data)) {
    uint16_t effect[10];    /* an Effect */
    for (int i = 0; i < 10; i++)
        effect[i] = 0;

    uint32_t from = (desc >> 24) & 1;
    from <<= 2;
    from |= (desc >> 21) & 3;
    from <<= 11;
    from |= (desc >> 16) & 0x1f;
    from <<= 1;
    from |= (desc >> 31) & 1 & 0x8fc1;

    effect[0] = (uint16_t)desc;
    effect[1] = (uint16_t)from;
    effect[2] = (uint16_t)((serial & 0xff) << 5);

    if ((Trigger_State & 0x7f00) == 0) {
        if (CALL(Effect_CanActivate, effect, can_arg, can_data) == 0)
            return 0;
        from = effect[1];
        uint32_t answer = (from & 0x3e) | (from << 16);
        answer = (answer << 5) | (from & 0x4000);
        answer = (answer << 1) | (from & 0x3000);
        answer = (answer << 9) | effect[0];
        return CALL(Chain_Add, 1, answer, serial, 0);
    }

    uint32_t i = 0;
    for (;;) {
        uint8_t kind = ((uint8_t *)&Trigger_Kinds)[i];
        uint32_t place = ((uint32_t *)&Trigger_Places)[i];
        effect[1] = (uint16_t)((effect[1] & 0xf03f) | ((kind & 0x3f) << 6));
        effect[8] = (uint16_t)place;
        effect[9] = (uint16_t)(place >> 16);
        if (CALL(Effect_CanActivate, effect, can_arg, can_data) != 0) {
            place = ((uint32_t *)&Trigger_Places)[i];
            from = effect[1];
            uint32_t answer = (from & 0xfc0) | (from << 12);
            answer = (answer << 4) | (from & 0x3e);
            answer = (answer << 5) | (from & 0x4000);
            answer = (answer << 1) | (from & 0x3000);
            answer = (answer << 9) | effect[0];
            return CALL(Chain_Add, 1, answer, serial, place);
        }
        i++;
        if ((int32_t)i >= (int32_t)((Trigger_State >> 8) & 0x7f))
            return 0;
    }
}
