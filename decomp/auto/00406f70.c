#include "../decomp.h"

/* Processes the current card-event state: plays a card, queues a shared reference, or clears a flag. */
typedef struct LocalSharedRef_406f70 {
    uint32_t vtbl; /* 0x00 */
    uint32_t obj;  /* 0x04 */
    uint32_t next; /* 0x08 */
    uint32_t prev; /* 0x0c */
} LocalSharedRef_406f70;
_Static_assert(offsetof(LocalSharedRef_406f70, vtbl) == 0x00 &&
               offsetof(LocalSharedRef_406f70, obj) == 0x04 &&
               offsetof(LocalSharedRef_406f70, next) == 0x08 &&
               offsetof(LocalSharedRef_406f70, prev) == 0x0c,
               "LocalSharedRef_406f70");

GAME_FN(0x406f70, CDECLCALL, uint32_t, sub_406f70, (void)) {
    uint32_t cardArg = (uint32_t)GAME_VAR(uint16_t, Event_Arg1);
    uint32_t playerBit = ((uint32_t)GAME_VAR(uint16_t, Event_Current)) >> 15;

    uint32_t cardId = CALL(Card_FromKind, cardArg) & 0xffffu;
    uint32_t state = GAME_VAR(uint32_t, Command_State) & 0x7fu;

    if (state == 0) {
        if (CALL(Card_IsMonster, cardId) != 0) {
            uint32_t playedId = CALL(Card_Kind, cardId) & 0xffffu;
            CALL(sub_403bf0, playerBit, playedId, cardId);
        }

        uint32_t v = GAME_VAR(uint32_t, Command_State);
        uint32_t t = ((v + 1) ^ v) & 0x7fu;
        v ^= t;
        GAME_VAR(uint32_t, Command_State) = v;
        return v;
    }

    if (state == 1) {
        uint32_t base = GAME_VAR(uint32_t, 0x5f3280);
        uint32_t it = *(uint32_t *)(base + 0x132c);
        uint32_t endAddr = base + 0x1330;
        uint32_t end = *(uint32_t *)endAddr;

        while (it != end) {
            uint32_t obj = *(uint32_t *)(it + 4);
            uint32_t vtbl = *(uint32_t *)obj;
            uint32_t r = CALL_THIS(*(uint32_t *)(vtbl + 4), (void *)obj);
            if ((r & 0xffu) != 0) {
                return r;
            }
            end = *(uint32_t *)endAddr;
            it += 0x10;
        }

        uint32_t allocated = CALL(new_54a1d0, 0x134);
        uint32_t newObj;
        if (allocated == 0) {
            newObj = 0;
        } else {
            newObj = CALL(CardListMgr_Ctor, (void *)allocated, cardId);
        }

        uint32_t base2 = GAME_VAR(uint32_t, 0x5f3280);
        uint32_t vecSelf = base2 + 0x1328;
        uint8_t *slot = (uint8_t *)guest_frame() + 0xc;
        volatile uint32_t *s = (volatile uint32_t *)slot;

        s[1] = 0;          /* [esp+0x10] obj */
        s[0] = 0x5da438u;  /* [esp+0x0c] vtbl */
        s[3] = 0;          /* [esp+0x18] prev */
        s[2] = 0;          /* [esp+0x14] next */

        uint32_t ctor = GAME_VAR(uint32_t, 0x5da43c);
        CALL_THIS(ctor, (void *)slot);

        if (newObj != 0) {
            s[1] = newObj;
            s[3] = (uint32_t)slot;
            s[2] = (uint32_t)slot;
        }

        uint32_t pos = *(uint32_t *)(vecSelf + 8);
        CALL(Vec16_Insert_40c3e0, (void *)vecSelf, pos, (uint32_t)slot);

        s[0] = 0x5da438u;
        CALL(SharedRef_Release, (void *)slot);

        uint32_t v = GAME_VAR(uint32_t, Command_State);
        uint32_t t = ((v + 1) ^ v) & 0x7fu;
        v ^= t;
        GAME_VAR(uint32_t, Command_State) = v;
        return v;
    }

    if (state == 2) {
        uint32_t base = GAME_VAR(uint32_t, 0x5f3280);
        uint32_t it = *(uint32_t *)(base + 0x132c);
        uint32_t endAddr = base + 0x1330;
        uint32_t end = *(uint32_t *)endAddr;

        while (it != end) {
            uint32_t obj = *(uint32_t *)(it + 4);
            uint32_t vtbl = *(uint32_t *)obj;
            uint32_t r = CALL_THIS(*(uint32_t *)(vtbl + 4), (void *)obj);
            if ((r & 0xffu) != 0) {
                return r;
            }
            end = *(uint32_t *)endAddr;
            it += 0x10;
        }

        uint32_t v = GAME_VAR(uint32_t, Command_State) & 0xffffbfffu;
        GAME_VAR(uint32_t, Command_State) = v;
        return v;
    }

    return state - 2;
}
