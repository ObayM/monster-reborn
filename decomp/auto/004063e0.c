#include "../types/duel.h"

/* special summons the card with the serial number in Event_Arg2 at the place in Event_Arg1,
 * once the effects registered on the duel field agree */
GAME_FN(0x4063e0, CDECLCALL, uint32_t, Command_SpecialSummonBySerial, (void)) {
    uint8_t *frame = (uint8_t *)guest_frame();

    uint32_t player = GAME_VAR(uint8_t, ADDR(Event_Arg1));
    uint32_t place = GAME_VAR(uint8_t, ADDR(Event_Arg1) + 1);
    uint32_t serial = GAME_VAR(uint16_t, ADDR(Event_Arg2));
    uint32_t face_up = GAME_VAR(uint8_t, ADDR(Event_Arg3));
    uint32_t defense = GAME_VAR(uint8_t, ADDR(Event_Arg3) + 1);

    FIELD(uint32_t, frame, 0x1c) = player;
    FIELD(uint32_t, frame, 0x18) = face_up;
    FIELD(uint32_t, frame, 0x14) = defense;
    FIELD(uint32_t, frame, 0x24) = place;

    uint32_t state = Command_State;
    uint32_t step = state & 0x7f;

    switch (step) {
    case 0: {
        uint8_t *field = (uint8_t *)(uint32_t)DuelField_Instance;
        uint32_t ref = FIELD(uint32_t, field, 0x132c);
        uint32_t ref_end = FIELD(uint32_t, field, 0x1330);

        while (ref != ref_end) {
            uint32_t object = FIELD(uint32_t, (void *)ref, 0x4);
            uint32_t vtbl = FIELD(uint32_t, (void *)object, 0x0);
            uint32_t fn = FIELD(uint32_t, (void *)vtbl, 0x4);
            uint32_t answer = CALL_THIS(fn, (void *)object);
            if ((answer & 0xff) != 0)
                return answer;
            ref_end = FIELD(uint32_t, field, 0x1330);
            ref += 0x10;
        }

        uint32_t id = CALL(Card_IdFromSerial, serial);

        uint32_t spot = ((face_up * 2) | (defense & 1));
        spot <<= 13;
        spot |= (place & 0x1f);
        spot <<= 1;
        spot |= (player & 1);
        FIELD(uint16_t, frame, 0x24) = (uint16_t)spot;

        uint32_t mem = CALL(Mem_Alloc, 0x188);
        uint32_t effect;
        if (mem == 0)
            effect = 0;
        else
            effect = CALL(SpSummonEffect_Construct, (void *)mem, id, (uint32_t)(frame + 0x24));

        field = (uint8_t *)(uint32_t)DuelField_Instance;

        FIELD(uint32_t, frame, 0x34) = 0;
        FIELD(uint32_t, frame, 0x30) = ADDR(EffectRef_Vtable);
        FIELD(uint32_t, frame, 0x3c) = 0;
        FIELD(uint32_t, frame, 0x38) = 0;

        CALL_THIS(GAME_VAR(uint32_t, ADDR(EffectRef_Vtable) + 0x4), (void *)(frame + 0x30));

        if (effect != 0) {
            FIELD(uint32_t, frame, 0x34) = effect;
            FIELD(uint32_t, frame, 0x3c) = (uint32_t)(frame + 0x30);
            FIELD(uint32_t, frame, 0x38) = (uint32_t)(frame + 0x30);
        }

        uint32_t pos = FIELD(uint32_t, field, 0x1330);
        CALL(Vector_InsertEffectRef, (void *)(field + 0x1328), pos, (uint32_t)(frame + 0x30));
        CALL(SharedRef_DestructEffect, (void *)(frame + 0x30));

        uint8_t *screen = (uint8_t *)(uint32_t)DuelField_Instance;
        uint32_t vtbl = FIELD(uint32_t, screen, 0x3c);
        uint32_t fn = FIELD(uint32_t, (void *)vtbl, 0x24);
        CALL_THIS(fn, (void *)(screen + 0x3c), id);

        uint32_t st = Command_State;
        st &= 0xffffc07f;
        st ^= ((st + 1) ^ st) & 0x7f;
        Command_State = st;
        return st;
    }

    case 1: {
        uint32_t changed = (state & 0xffffff80) + 0x80;
        changed = (changed ^ state) & 0x3f80;
        uint32_t counted = state ^ changed;
        Command_State = counted;

        uint32_t shown = counted & 0x3f80;
        if (shown < 0x400)
            return shown;

        uint32_t st = counted & 0xffffc07f;
        st ^= ((st + 1) ^ st) & 0x7f;
        Command_State = st;
        return shown;
    }

    case 2: {
        uint32_t found = CALL(Card_FindLocation, serial);
        uint32_t index = found >> 16;
        uint32_t found_place = (found >> 8) & 0xff;

        FIELD(uint32_t, frame, 0x2c) = index;
        FIELD(uint16_t, frame, 0x28) = (uint16_t)found_place;

        uint32_t source = CALL(Card_At, found & 0xff, found_place, index & 0xffff);
        CALL(Card_Copy, ADDR(Moving_Card), source);

        uint32_t previous = FIELD(uint32_t, frame, 0x10);
        uint32_t packed = ((found_place & 0x1f) | ((index & 0xff) << 5)) << 1;
        uint16_t from = (uint16_t)(packed | (found & 1) | (previous & 0xc000));
        FIELD(uint16_t, frame, 0x10) = from;

        uint32_t is_defense = CALL(Card_IsInDefense, from & 1, (from >> 1) & 0x1f, (from >> 6) & 0xff);
        from = (uint16_t)((from & 0xbfff) | ((is_defense & 1) << 14));
        FIELD(uint16_t, frame, 0x10) = from;

        uint32_t is_face_up = CALL(Card_IsFaceUp, from & 1, (from >> 1) & 0x1f, (from >> 6) & 0xff);
        from = (uint16_t)((from & 0x7fff) | ((is_face_up << 15) & 0xffff));
        FIELD(uint16_t, frame, 0x10) = from;

        uint32_t to_defense = FIELD(uint8_t, frame, 0x14);
        uint32_t to_face_up = FIELD(uint32_t, frame, 0x18);
        uint32_t to_place = FIELD(uint8_t, frame, 0x24);
        uint32_t to_player = FIELD(uint32_t, frame, 0x1c);

        uint32_t to_spot = (to_face_up * 2) | (to_defense & 1);
        to_spot <<= 13;
        to_spot |= (to_place & 0x1f);
        to_spot <<= 1;
        to_spot |= (to_player & 1);
        uint16_t to = (uint16_t)to_spot;
        FIELD(uint16_t, frame, 0x20) = to;

        CALL(Card_TakeAway, from & 1, (from >> 1) & 0x1f, (from >> 6) & 0xff);

        uint32_t put_flags = ((FIELD(uint8_t, frame, 0x14) & 0xff) << 8) | (FIELD(uint8_t, frame, 0x18) & 0xff);
        CALL(Card_PutAt, to & 1, (to >> 1) & 0x1f, put_flags, ADDR(Moving_Card));

        CALL(CardAnim_MoveToPlace, Moving_Card & 0xfff, (uint16_t *)(frame + 0x10), (uint16_t *)(frame + 0x20));

        uint32_t to_place_now = FIELD(uint32_t, frame, 0x24);
        CALL(Place_SetFlag, to_player, to_place_now, PLACE_FLAG_IN_USE, 1);

        uint32_t st = Command_State;
        st ^= ((st + 1) ^ st) & 0x7f;
        Command_State = st;
        return st;
    }

    case 3: {
        uint8_t *field = (uint8_t *)(uint32_t)DuelField_Instance;
        uint32_t ref = FIELD(uint32_t, field, 0x132c);
        uint32_t ref_end = FIELD(uint32_t, field, 0x1330);

        while (ref != ref_end) {
            uint32_t object = FIELD(uint32_t, (void *)ref, 0x4);
            uint32_t vtbl = FIELD(uint32_t, (void *)object, 0x0);
            uint32_t fn = FIELD(uint32_t, (void *)vtbl, 0x4);
            uint32_t answer = CALL_THIS(fn, (void *)object);
            if ((answer & 0xff) != 0)
                return answer;
            ref_end = FIELD(uint32_t, field, 0x1330);
            ref += 0x10;
        }

        uint32_t st = Command_State;
        st &= 0xffffbfff;
        Command_State = st;
        return ref_end;
    }

    default:
        return step;
    }
}
