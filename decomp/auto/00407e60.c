#include "../cards.h"

/* Changing a monster's position: first the cue, then the flip animation, then the card itself is turned over */
GAME_FN(0x407e60, CDECLCALL, uint32_t, Command_ChangePosition, (void)) {
    uint32_t player = (Event_Current & 0xffffu) >> 15;  /* whose place it is: the first argument's top bit */
    uint32_t place = (uint32_t)Event_Arg1;
    uint32_t options = (uint32_t)Event_Arg3;            /* bit 0: play the seat cue, bit 1: set the place's flag */
    uint32_t play_cue = options & 1u;
    uint32_t set_flag = options & 2u;
    /* the top byte of the second argument: the new facing comes with the event */
    uint32_t face_up_given = (uint32_t)GAME_VAR(uint8_t, 0xa550a7);
    uint32_t face_up_arg = Event_Arg2 & 0xffu;          /* its low byte: the facing to show */
    uint8_t *slot = (uint8_t *)(ADDR(Place_Card) + place * 0x90u + player * SIDE);

    if (ID(slot) == 0)
        return END_COMMAND();

    uint32_t step = Command_State & 0x7fu;

    if (step == 0) {
        if (play_cue != 0) {
            CALL(Duel_PlaySeatCue, player);
        }
        uint32_t state = Command_State;
        uint32_t next = state ^ (((state + 1u) ^ state) & 0x7fu);   /* on to the next step */
        Command_State = next;
        return next;
    }

    if (step == 1) {
        uint8_t flags_byte = FIELD(uint8_t, slot, 6);   /* bit 0: it lies in defense, bit 1: face up */
        uint32_t face_up;
        if (face_up_given != 0) {
            face_up = face_up_arg;
        } else {
            face_up = 1u - (((uint32_t)flags_byte >> 1) & 1u);  /* the other way up than it lies now */
        }
        uint32_t payload = player
                         | ((place & 0xffu) << 8)
                         | (((uint32_t)flags_byte & 1u) << 16)
                         | (face_up << 24);
        CALL(CardAnim_Start, 2u, payload);
        if (set_flag != 0) {
            CALL(Place_SetFlag, player, place, 1u, 1u);
        }
        uint32_t state = Command_State;
        uint32_t next = state ^ (((state + 1u) ^ state) & 0x7fu);
        Command_State = next;
        return next;
    }

    if (step == 2) {
        if (face_up_given != 0)
            return END_COMMAND();

        uint16_t flags = FIELD(uint16_t, slot, 6);
        flags ^= 2u;
        FIELD(uint16_t, slot, 6) = flags;

        if ((flags & 2u) != 0) {
            uint16_t stamp = Place_NextStamp;
            FIELD(uint16_t, slot, 4) = stamp;
            Place_NextStamp = (uint16_t)(stamp + 1u);
        } else {
            CALL(Monster_ResetFaceDown, player, place);
        }

        return END_COMMAND();
    }

    return step - 2u;
}
