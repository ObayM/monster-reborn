#include "../decomp.h"

/* advances a game phase machine and updates the associated card/record data */
GAME_FN(0x4063e0, CDECLCALL, uint32_t, sub_4063e0, (void)) {
    uint8_t *fr = (uint8_t *)guest_frame();

    uint32_t bA2 = GAME_VAR(uint8_t, Event_Arg1);
    uint32_t bA3 = GAME_VAR(uint8_t, 0xa550a3);
    uint32_t wA4 = GAME_VAR(uint16_t, Event_Arg2);
    uint32_t bA6 = GAME_VAR(uint8_t, Event_Arg3);
    uint32_t bA7 = GAME_VAR(uint8_t, 0xa550a7);

    FIELD(uint32_t, fr, 0x1c) = bA2;
    FIELD(uint32_t, fr, 0x18) = bA6;
    FIELD(uint32_t, fr, 0x14) = bA7;
    FIELD(uint32_t, fr, 0x24) = bA3;

    uint32_t state = GAME_VAR(uint32_t, Command_State);
    uint32_t sw = state & 0x7fu;

    switch (sw) {
    case 0: {
        uint8_t *base = (uint8_t *)GAME_VAR(uint32_t, 0x5f3280);
        uint32_t idx = FIELD(uint32_t, base, 0x132c);
        uint32_t endv = FIELD(uint32_t, base, 0x1330);

        while (idx != endv) {
            uint32_t obj = FIELD(uint32_t, (void *)idx, 0x4);
            uint32_t vtbl = FIELD(uint32_t, (void *)obj, 0x0);
            uint32_t fn = FIELD(uint32_t, (void *)vtbl, 0x4);
            uint32_t rv = CALL_THIS(fn, (void *)obj);
            if ((rv & 0xffu) != 0u) {
                return rv;
            }
            endv = FIELD(uint32_t, base, 0x1330);
            idx += 0x10u;
        }

        uint32_t locres = CALL(Card_IdFromSerial, wA4);

        uint32_t packed = ((bA6 * 2u) | (bA7 & 1u));
        packed <<= 13;
        packed |= (bA3 & 0x1fu);
        packed <<= 1;
        packed |= (bA2 & 1u);
        FIELD(uint16_t, fr, 0x24) = (uint16_t)packed;

        uint32_t mem = CALL(new_54a1d0, 0x188u);
        uint32_t obj2;
        if (mem == 0u) {
            obj2 = 0u;
        } else {
            obj2 = CALL(EffectSummonCtor_44fcc0, (void *)mem, locres,
                             (uint32_t)(fr + 0x24));
        }

        base = (uint8_t *)GAME_VAR(uint32_t, 0x5f3280);

        FIELD(uint32_t, fr, 0x34) = 0u;
        FIELD(uint32_t, fr, 0x30) = 0x5da438u;
        FIELD(uint32_t, fr, 0x3c) = 0u;
        FIELD(uint32_t, fr, 0x38) = 0u;

        CALL_THIS(GAME_VAR(uint32_t, 0x5da43c), (void *)(fr + 0x30));

        if (obj2 != 0u) {
            FIELD(uint32_t, fr, 0x34) = obj2;
            FIELD(uint32_t, fr, 0x3c) = (uint32_t)(fr + 0x30);
            FIELD(uint32_t, fr, 0x38) = (uint32_t)(fr + 0x30);
        }

        uint32_t pos = FIELD(uint32_t, base, 0x1330);
        CALL(Vec16_Insert_40c3e0, (void *)(base + 0x1328), pos,
                  (uint32_t)(fr + 0x30));
        CALL(SharedRef_Dtor_40c240, (void *)(fr + 0x30));

        uint8_t *base3 = (uint8_t *)GAME_VAR(uint32_t, 0x5f3280);
        uint32_t vtbl3 = FIELD(uint32_t, base3, 0x3c);
        uint32_t fn3 = FIELD(uint32_t, (void *)vtbl3, 0x24);
        CALL_THIS(fn3, (void *)(base3 + 0x3c), locres);

        uint32_t st = GAME_VAR(uint32_t, Command_State);
        st &= 0xffffc07fu;
        st ^= ((st + 1u) ^ st) & 0x7fu;
        GAME_VAR(uint32_t, Command_State) = st;
        return st;
    }

    case 1: {
        uint32_t t = (state & 0xffffff80u) + 0x80u;
        t = (t ^ state) & 0x3f80u;
        uint32_t st0 = state ^ t;
        GAME_VAR(uint32_t, Command_State) = st0;

        uint32_t ret_eax = st0 & 0x3f80u;
        if (ret_eax < 0x400u) {
            return ret_eax;
        }

        uint32_t st1 = st0 & 0xffffc07fu;
        st1 ^= ((st1 + 1u) ^ st1) & 0x7fu;
        GAME_VAR(uint32_t, Command_State) = st1;
        return ret_eax;
    }

    case 2: {
        uint32_t r = CALL(Card_FindLocation, wA4);
        uint32_t high16 = r >> 16;
        uint32_t byte1 = (r >> 8) & 0xffu;

        FIELD(uint32_t, fr, 0x2c) = high16;
        FIELD(uint16_t, fr, 0x28) = (uint16_t)byte1;

        uint32_t q = CALL(Card_At, r & 0xffu, byte1,
                                high16 & 0xffffu);
        CALL(Card_Copy, 0xa558b0u, q);

        uint32_t l30_old = FIELD(uint32_t, fr, 0x10);
        uint32_t l30_pack = ((byte1 & 0x1fu) | ((high16 & 0xffu) << 5)) << 1;
        uint16_t l30 = (uint16_t)(l30_pack | (r & 1u) |
                                  (l30_old & 0xc000u));
        FIELD(uint16_t, fr, 0x10) = l30;

        uint32_t rv1 = CALL(Card_IsInDefense, l30 & 1u,
                                  (l30 >> 1) & 0x1fu,
                                  (l30 >> 6) & 0xffu);
        l30 = (uint16_t)((l30 & 0xbfffu) | ((rv1 & 1u) << 14));
        FIELD(uint16_t, fr, 0x10) = l30;

        uint32_t rv2 = CALL(Card_IsFaceUp, l30 & 1u,
                                  (l30 >> 1) & 0x1fu,
                                  (l30 >> 6) & 0xffu);
        l30 = (uint16_t)((l30 & 0x7fffu) | ((rv2 << 15) & 0xffffu));
        FIELD(uint16_t, fr, 0x10) = l30;

        uint32_t fA7 = FIELD(uint8_t, fr, 0x14);
        uint32_t fA6 = FIELD(uint32_t, fr, 0x18);
        uint32_t fA3 = FIELD(uint8_t, fr, 0x24);
        uint32_t fA2 = FIELD(uint32_t, fr, 0x1c);

        uint32_t l20_pack = (fA6 * 2u) | (fA7 & 1u);
        l20_pack <<= 13;
        l20_pack |= (fA3 & 0x1fu);
        l20_pack <<= 1;
        l20_pack |= (fA2 & 1u);
        uint16_t l20 = (uint16_t)l20_pack;
        FIELD(uint16_t, fr, 0x20) = l20;

        CALL(Card_TakeAway, l30 & 1u,
                   (l30 >> 1) & 0x1fu,
                   (l30 >> 6) & 0xffu);

        uint32_t packedAB =
            ((FIELD(uint8_t, fr, 0x14) & 0xffu) << 8) |
            (FIELD(uint8_t, fr, 0x18) & 0xffu);
        CALL(Card_PutAt, l20 & 1u, (l20 >> 1) & 0x1fu,
                   packedAB, 0xa558b0u);

        uint32_t rec = GAME_VAR(uint32_t, Card_Moving) & 0xfffu;
        CALL(sub_40ce10, rec, (uint32_t)(fr + 0x10),
                   (uint32_t)(fr + 0x20));

        uint32_t fA3d = FIELD(uint32_t, fr, 0x24);
        CALL(Place_SetFlag, fA2, fA3d, 1u, 1u);

        uint32_t st = GAME_VAR(uint32_t, Command_State);
        st ^= ((st + 1u) ^ st) & 0x7fu;
        GAME_VAR(uint32_t, Command_State) = st;
        return st;
    }

    case 3: {
        uint8_t *base = (uint8_t *)GAME_VAR(uint32_t, 0x5f3280);
        uint32_t idx = FIELD(uint32_t, base, 0x132c);
        uint32_t endv = FIELD(uint32_t, base, 0x1330);

        while (idx != endv) {
            uint32_t obj = FIELD(uint32_t, (void *)idx, 0x4);
            uint32_t vtbl = FIELD(uint32_t, (void *)obj, 0x0);
            uint32_t fn = FIELD(uint32_t, (void *)vtbl, 0x4);
            uint32_t rv = CALL_THIS(fn, (void *)obj);
            if ((rv & 0xffu) != 0u) {
                return rv;
            }
            endv = FIELD(uint32_t, base, 0x1330);
            idx += 0x10u;
        }

        uint32_t st = GAME_VAR(uint32_t, Command_State);
        st &= 0xffffbfffu;
        GAME_VAR(uint32_t, Command_State) = st;
        return endv;
    }

    default:
        return sw;
    }
}
