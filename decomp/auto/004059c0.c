#include "../types/duel.h"
#include "../types/std.h"

/* Puts a monster from the hand onto the table, one step of the command at a time:
 * 1 take it out of the hand and put it down, 2 a set card files its flip effect with the duel
 * screen, 3 wait until every effect on the table has finished. The animation spots pack the
 * player in bit 0, the place in bits 1 to 5, an index from bit 6, and face up in bit 15
 * (defense in bit 14). */
GAME_FN(0x4059c0, CDECLCALL, void, Command_NormalSummon, (void)) {
    uint32_t player = (Event_Current & 0xffff) >> 15;
    uint32_t card_id = CALL(Card_FromKind, (player << 16) | Event_Arg1);
    uint32_t summon_args = Event_Arg2;
    uint32_t hand_card = summon_args & 0xff;            /* which card of the hand */
    uint32_t slot = (summon_args >> 8) & 0xff;          /* which monster zone */
    uint32_t face_up = (summon_args >> 16) & 0xff;
    uint32_t defense = (summon_args >> 24) & 0xff;
    uint32_t state = Command_State;
    uint32_t player_bit = player & 1;

    switch (state & 0x7f) {
    case 1: {
        uint32_t hand_pos = hand_card + player_bit * 0x351;
        uint32_t spot, from_spot, to_flags;
        uint16_t from, to_spot;
        CALL(Card_Copy, ADDR(Moving_Card), ADDR(Player_Hand) + hand_pos * 4);    /* Moving_Card: the game's scratch card */
        spot = ((hand_card | (face_up << 9)) << 6) | player_bit;
        spot |= PLACE_HAND << 1;
        from = (uint16_t)spot;
        from_spot = from;
        to_flags = (defense & 1) | ((face_up << 1) & 0xff);
        to_spot = (uint16_t)((((to_flags << 8) | slot) << 6) | player_bit);
        CALL(Card_TakeAway, (uint32_t)(from & 1), (uint32_t)((from >> 1) & 0x1f), (uint32_t)((from >> 6) & 0xff));
        CALL(Place_PutMonster, player, slot, ADDR(Moving_Card), defense, face_up);
        CALL(Command_ShowCardMove, card_id, (uint16_t *)&from_spot, (uint16_t *)&to_spot);
        if (face_up != 0) {
            CALL(Place_SetFlag, player, slot, 1, 1);    /* it lies face up */
        }
        state = Command_State;
        Command_State = state ^ (((state + 1) ^ state) & 0x7f);     /* NEXT_STEP */
        return;
    }
    case 2:
        /* only a set card: build the flip effect it will get and file it with the duel screen */
        if (face_up == 0) {
            uint32_t set_spot = (uint16_t)(((((defense & 1) << 8) | slot) << 6) | player_bit);
            uint32_t effect = CALL(Mem_Alloc, 0x144);       /* a SetEffect object */
            uint32_t field;
            SharedRef ref;
            if (effect != 0) {
                effect = CALL(SetEffect_Construct, effect, card_id & 0xffff, (uint16_t *)&set_spot);
            } else {
                effect = 0;
            }
            field = (uint32_t)DuelField_Instance;
            ref.obj = NULL;
            ref.vtbl = ADDR(EffectRef_Vtable);
            ref.prev = NULL;
            ref.next = NULL;
            CALL_THIS(EffectRef_Vtable[1], (uint32_t)&ref);     /* the ref's constructor slot */
            if (effect != 0) {
                ref.obj = (void *)effect;
                ref.prev = &ref;
                ref.next = &ref;
            }
            CALL(Vector_InsertEffectRef, field + 0x1328, FIELD(uint32_t, field + 0x1328, 8), (uint32_t)&ref);
            ref.vtbl = ADDR(EffectRef_Vtable);
            CALL(SharedRef_Release, (uint32_t)&ref);
            state = Command_State;
        }
        Command_State = state ^ (((state + 1) ^ state) & 0x7f);
        return;
    case 0:
        Command_State = state ^ (((state + 1) ^ state) & 0x7f);
        return;
    case 3: {
        /* wait until every effect ref on the duel screen says it is done */
        uint32_t field = (uint32_t)DuelField_Instance;
        uint32_t ref = FIELD(uint32_t, field, 0x132c);
        while (ref != FIELD(uint32_t, field, 0x1330)) {
            void *effect = FIELD(void *, ref, 4);
            if ((VCALL(effect, 4) & 0xff) != 0) {
                return;
            }
            ref += 0x10;
        }
        state = Command_State;
        Command_State = state & 0xffffbfff;     /* clear the busy bit: the summon is done */
        return;
    }
    default:
        return;
    }
}
