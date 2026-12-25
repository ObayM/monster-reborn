#include "../decomp.h"

/* 128-state tick handler: validates the current card id, spawns shared refs for matching slots, or drains the shared-ref vector */
static uint32_t BumpTickState_40aa40(void) {
    uint32_t a = GAME_VAR(uint32_t, Command_State);
    uint32_t n = a ^ (((a + 1u) ^ a) & 0x7fu);
    GAME_VAR(uint32_t, Command_State) = n;
    return n;
}

GAME_FN(0x40aa40, CDECLCALL, uint32_t, GameTickState_40aa40, (void)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t word0 = GAME_VAR(uint32_t, Event_Current);
    uint32_t bit15 = (word0 & 0x8000u) >> 15;
    FIELD(uint32_t, frame, 0x2c) = bit15;

    uint32_t id = CALL(Card_FromKind, word0 >> 16) & 0xffffu;

    FIELD(uint32_t, frame, 0x28) = GAME_VAR(uint32_t, Event_Arg2) & 0xffffu;
    FIELD(uint32_t, frame, 0x14) = id;

    uint32_t state = GAME_VAR(uint32_t, Command_State) & 0x7fu;

    if (state == 0) {
        if (CALL(Card_IsMonster, id) != 0) {
            uint32_t cid = CALL(Card_Kind, id) & 0xffffu;
            CALL(sub_403bf0, bit15, cid);
        }
        return BumpTickState_40aa40();
    }

    if (state == 1) {
        uint32_t root = GAME_VAR(uint32_t, 0x5f3280);
        uint32_t esi = *(uint32_t *)(root + 0x132c);
        if (esi != *(uint32_t *)(root + 0x1330)) {
            do {
                uint32_t obj = *(uint32_t *)(esi + 4);
                uint32_t vt = *(uint32_t *)obj;
                uint32_t r = CALL_THIS(*(uint32_t *)(vt + 4), obj);
                if ((uint8_t)r != 0) return r;
                esi += 0x10;
            } while (esi != *(uint32_t *)(root + 0x1330));
        }

        FIELD(uint32_t, frame, 0x20) = 0;
        if (CALL(Card_IsMonster, id) != 0) {
            FIELD(uint32_t, frame, 0x1c) = 0;
            FIELD(uint32_t, frame, 0x18) = 4;
        } else {
            FIELD(uint32_t, frame, 0x1c) = 5;
            FIELD(uint32_t, frame, 0x18) = 10;
        }

        FIELD(uint32_t, frame, 0x24) = 0;
        for (;;) {
            int32_t ii = (int32_t)FIELD(uint32_t, frame, 0x24);
            uint32_t slotB = FIELD(uint32_t, frame, 0x28);
            uint32_t b15 = FIELD(uint32_t, frame, 0x2c);

            if (slotB != 0 || ii == (int32_t)b15) {
                int32_t start = (int32_t)FIELD(uint32_t, frame, 0x1c);
                int32_t end = (int32_t)FIELD(uint32_t, frame, 0x18);

                if (start <= end) {
                    uint8_t *p = (uint8_t *)(Place_State + (uint32_t)start * 0x90u +
                                             ((uint32_t)ii & 1u) * 0xd44u);
                    int32_t k = start;
                    do {
                        if ((*(uint32_t *)(p - 0x8c) & 0xfffu) == id) {
                            uint32_t a = *(uint32_t *)p;
                            uint32_t b = *(uint8_t *)(p - 0x86);
                            if ((((b >> 1) & ~(a >> 5) & ~(a >> 1)) & 1u) != 0) {
                                uint32_t slot = CALL(Slot_GetEntry, (uint32_t)ii, (uint32_t)k, 0);
                                if (slot != 0) {
                                    uint32_t pobj = CALL(new_54a1d0, 0x12cu);
                                    uint32_t obj;
                                    if (pobj != 0) {
                                        uint32_t field = CALL(GetField24_418b50, slot,
                                            (uint32_t)(uintptr_t)(frame + 0x12));
                                        obj = CALL(DuelEffect_Construct_450260, pobj, id, field);
                                    } else {
                                        obj = 0;
                                    }

                                    uint32_t base = GAME_VAR(uint32_t, 0x5f3280);
                                    uint32_t vec = base + 0x1328u;
                                    uint8_t *node = frame + 0x30;

                                    CALL(ListNode_Init_40c3b0, (uint32_t)(uintptr_t)node, 0, 0);
                                    uint32_t nvt = *(uint32_t *)node;
                                    CALL_THIS(*(uint32_t *)(nvt + 4), (uint32_t)(uintptr_t)node);

                                    if (obj != 0) {
                                        FIELD(uint32_t, node, 0x04) = obj;
                                        FIELD(uint32_t, node, 0x0c) = (uint32_t)(uintptr_t)node;
                                        FIELD(uint32_t, node, 0x08) = (uint32_t)(uintptr_t)node;
                                    }

                                    uint32_t vecEnd = *(uint32_t *)(vec + 8);
                                    CALL(Vec16_Insert_40c3e0, vec, vecEnd, (uint32_t)(uintptr_t)node);
                                    CALL(SharedRef_Dtor_40c240, (uint32_t)(uintptr_t)node);

                                    FIELD(uint32_t, frame, 0x20) =
                                        FIELD(uint32_t, frame, 0x20) + 1;
                                }
                            }
                        }
                        k++;
                        p += 0x90;
                    } while (k <= (int32_t)FIELD(uint32_t, frame, 0x18));
                }
            }

            ii = (int32_t)FIELD(uint32_t, frame, 0x24);
            ii++;
            FIELD(uint32_t, frame, 0x24) = (uint32_t)ii;
            if (!(ii < 2)) break;
        }

        if (FIELD(uint32_t, frame, 0x20) == 0) {
            uint32_t pobj = CALL(new_54a1d0, 0x134u);
            uint32_t obj;
            if (pobj != 0) {
                obj = CALL(CardListMgr_Ctor, pobj, id);
            } else {
                obj = 0;
            }

            uint32_t base = GAME_VAR(uint32_t, 0x5f3280);
            uint32_t vec = base + 0x1328u;
            uint8_t *node = frame + 0x30;

            FIELD(uint32_t, node, 0x04) = 0;
            FIELD(uint32_t, node, 0x0c) = 0;
            FIELD(uint32_t, node, 0x08) = 0;
            FIELD(uint32_t, node, 0x00) = 0x5da438u;

            CALL(SharedRef_Set, (uint32_t)(uintptr_t)node, obj);

            uint32_t vecEnd = *(uint32_t *)(vec + 8);
            CALL(Vec16_Insert_40c3e0, vec, vecEnd, (uint32_t)(uintptr_t)node);
            CALL(SharedRef_Dtor_40c240, (uint32_t)(uintptr_t)node);
        }

        {
            uint32_t base = GAME_VAR(uint32_t, 0x5f3280);
            uint32_t vt = *(uint32_t *)(base + 0x3c);
            CALL_THIS(*(uint32_t *)(vt + 0x24), base + 0x3c, id);
        }
        return BumpTickState_40aa40();
    }

    if (state == 2) {
        uint32_t root = GAME_VAR(uint32_t, 0x5f3280);
        uint32_t esi = *(uint32_t *)(root + 0x132c);
        if (esi != *(uint32_t *)(root + 0x1330)) {
            do {
                uint32_t obj = *(uint32_t *)(esi + 4);
                uint32_t vt = *(uint32_t *)obj;
                uint32_t r = CALL_THIS(*(uint32_t *)(vt + 4), obj);
                if ((uint8_t)r != 0) return r;
                esi += 0x10;
            } while (esi != *(uint32_t *)(root + 0x1330));
        }

        uint32_t v = GAME_VAR(uint32_t, Command_State) & ~0x4000u;
        GAME_VAR(uint32_t, Command_State) = v;
        return v;
    }

    return state - 2u;
}
