#include "../decomp.h"

/* what the two fighters do right after the damage */
GAME_FN(0x5a2d60, CDECLCALL, uint32_t, BattleStep_FlipEffects, (uint32_t param_1)) {
    uint32_t flags = GAME_VAR(uint32_t, Battle_State);
    uint32_t flag_a = (flags >> 1) & 1u;
    uint32_t esi;
    uint32_t slot_other;

    if ((flags & 4u) != 0) {
        return 1;
    }

    esi = param_1 << 4;
    slot_other = 0xa57854u - esi;

    {
        uint16_t w44 = FIELD(uint16_t, (uint8_t *)(uintptr_t)(Battle_Fighters + esi), 0);
        uint16_t w46 = FIELD(uint16_t, (uint8_t *)(uintptr_t)(0xa57846u + esi), 0);

        if (CALL(Card_IsProhibited, (uint32_t)w46, (uint32_t)(w44 >> 8)) == 0) {
            uint32_t f1 = GAME_VAR(uint32_t, Battle_State);
            uint16_t w46_now = FIELD(uint16_t, (uint8_t *)(uintptr_t)(0xa57846u + esi), 0);
            uint32_t code1 = (((f1 & 0x700u) | (param_1 << 0x17) | 0x282000u) << 8) |
                             (uint32_t)w46_now;
            uint32_t id = CALL(Card_Kind, (uint32_t)w46_now) & 0xffffu;

            if (id <= 0x18eu) {
                if (id == 0x18eu || id == 0x188u) {
                    uint32_t f2 = GAME_VAR(uint32_t, Battle_State);
                    uint16_t w46_a = FIELD(uint16_t, (uint8_t *)(uintptr_t)(0xa57846u + esi), 0);

                    CALL(Event_ShowEffect, param_1, (uint32_t)w46_a, (f2 >> 8) & 7u);

                    f2 = GAME_VAR(uint32_t, Battle_State);
                    {
                        uint32_t ev = flag_a ? 0x8097u : 0x97u;
                        CALL(Event_Post, ev, (f2 >> 0xb) & 7u, 5u, 0u);
                    }
                } else if (id == 0xffu) {
                    uint8_t b = FIELD(uint8_t, (uint8_t *)(uintptr_t)(0xa57845u + esi), 0);
                    CALL(Effect_Queue, code1, (uint32_t)b, 0u);
                }
            } else if (id == 0x5f3u) {
                uint8_t half = FIELD(uint8_t, (uint8_t *)(uintptr_t)slot_other, 0);

                if ((half & 0x10u) != 0) {
                    uint32_t f2 = GAME_VAR(uint32_t, Battle_State);
                    uint32_t small = (f2 >> 8) & 7u;
                    uint32_t table_addr = Place_Card + small * 0x90u +
                                          (param_1 & 1u) * 0xd44u;
                    uint32_t table_val = FIELD(uint32_t, (uint8_t *)(uintptr_t)table_addr, 0);

                    if ((table_val & 0xfffu) != 0) {
                        uint16_t w46_b = FIELD(uint16_t, (uint8_t *)(uintptr_t)(0xa57846u + esi), 0);
                        uint8_t b;
                        uint32_t packed;
                        uint32_t res;

                        CALL(Event_ShowEffect, param_1, (uint32_t)w46_b, small);

                        b = GAME_VAR(uint8_t, Battle_Places);
                        packed = (((uint32_t)b & 7u) << 8) | (param_1 & 0xffu);
                        res = CALL(Card_FromKind, 0x5f3u);
                        CALL(Event_Post_Flag, param_1, res, packed, 0xbu);
                    }
                }
            }
        }
    }

    {
        uint16_t w0 = FIELD(uint16_t, (uint8_t *)(uintptr_t)slot_other, 0);
        uint16_t w2 = FIELD(uint16_t, (uint8_t *)(uintptr_t)slot_other, 2);

        if (CALL(Card_IsProhibited, (uint32_t)w2, (uint32_t)(w0 >> 8)) != 0) {
            return 1;
        }

        {
            uint32_t f2 = GAME_VAR(uint32_t, Battle_State);
            uint16_t w2_now = FIELD(uint16_t, (uint8_t *)(uintptr_t)slot_other, 2);
            uint32_t code2 = (((f2 & 0x3800u) | (flag_a << 0x1a) | 0x1410000u) << 5) |
                             (uint32_t)w2_now;
            uint32_t id2 = CALL(Card_Kind, (uint32_t)w2_now) & 0xffffu;

            if (id2 > 0x261u) {
                if (id2 == 0x419u) {
                    uint8_t b = FIELD(uint8_t, (uint8_t *)(uintptr_t)slot_other, 1);
                    CALL(Effect_Queue, code2, (uint32_t)b, 0u);
                } else if (id2 == 0x5f3u) {
                    uint8_t half = FIELD(uint8_t, (uint8_t *)(uintptr_t)(Battle_Fighters + esi), 0);

                    if ((half & 0x10u) != 0) {
                        uint32_t f3 = GAME_VAR(uint32_t, Battle_State);
                        uint32_t small = (f3 >> 0xb) & 7u;
                        uint32_t table_addr = Place_Card + small * 0x90u +
                                              (flag_a & 1u) * 0xd44u;
                        uint32_t table_val = FIELD(uint32_t, (uint8_t *)(uintptr_t)table_addr, 0);

                        if ((table_val & 0xfffu) != 0) {
                            uint16_t w2_a = FIELD(uint16_t, (uint8_t *)(uintptr_t)slot_other, 2);
                            uint32_t packed;
                            uint32_t res;

                            CALL(Event_ShowEffect, flag_a, (uint32_t)w2_a, small);

                            f3 = GAME_VAR(uint32_t, Battle_State);
                            packed = (((f3 >> 0xb) & 7u) << 8) | (flag_a & 0xffu);
                            res = CALL(Card_FromKind, 0x5f3u);
                            CALL(Event_Post_Flag, flag_a, res, packed, 0xbu);
                        }
                    }
                }
            } else if (id2 == 0x261u) {
                uint32_t f3 = GAME_VAR(uint32_t, Battle_State);
                uint32_t r = CALL(Monster_Race, param_1, (f3 >> 8) & 7u);

                if ((r & 0xffffu) != 2u) {
                    uint16_t w2_a = FIELD(uint16_t, (uint8_t *)(uintptr_t)slot_other, 2);
                    uint32_t f4;

                    CALL(Event_ShowEffect, flag_a, (uint32_t)w2_a, (f3 >> 0xb) & 7u);

                    f4 = GAME_VAR(uint32_t, Battle_State);
                    w2_a = FIELD(uint16_t, (uint8_t *)(uintptr_t)slot_other, 2);
                    {
                        uint32_t arg3 = (((f4 >> 8) & 7u) << 8) | (f4 & 1u);
                        CALL(Event_Post_Flag, f4 & 1u, (uint32_t)w2_a, arg3, 0x23u);
                    }
                }
            } else if (id2 == 0xffu) {
                uint8_t b = FIELD(uint8_t, (uint8_t *)(uintptr_t)slot_other, 1);
                CALL(Effect_Queue, code2, (uint32_t)b, 0u);
            } else if (id2 == 0x189u) {
                uint32_t f3 = GAME_VAR(uint32_t, Battle_State);
                uint32_t r = CALL(Monster_Race, param_1, (f3 >> 8) & 7u);

                if ((r & 0xffffu) != 7u) {
                    uint32_t f4 = GAME_VAR(uint32_t, Battle_State);
                    uint16_t w2_a = FIELD(uint16_t, (uint8_t *)(uintptr_t)slot_other, 2);
                    uint8_t b;
                    uint32_t ev;

                    CALL(Event_ShowEffect, flag_a, (uint32_t)w2_a, (f4 >> 0xb) & 7u);

                    b = GAME_VAR(uint8_t, Battle_Places);
                    ev = (param_1 != 0) ? 0x8097u : 0x97u;
                    CALL(Event_Post, ev, (uint32_t)b & 7u, 3u, 0u);
                }
            }

            {
                uint16_t special_card = GAME_VAR(uint16_t, Battle_FlippedCard);

                if (special_card != 0 &&
                    CALL(Card_HasFlipEffect, (uint32_t)special_card, 1u) != 0) {
                    uint16_t w0_b = FIELD(uint16_t, (uint8_t *)(uintptr_t)slot_other, 0);
                    uint8_t low_byte = (uint8_t)w0_b;
                    uint8_t high_byte = (uint8_t)(w0_b >> 8);
                    uint8_t dl = (uint8_t)(((low_byte & 0x2eu) | (flag_a & 1u)) | 0x40u);
                    uint32_t cx = ((uint32_t)dl << 8) | (uint32_t)high_byte;

                    cx |= param_1 & 0xc000u;
                    cx &= 0xffffu;

                    if (CALL(Effect_CanQueue, code2, cx & 0xffu, cx) != 0) {
                        uint16_t card2 = GAME_VAR(uint16_t, Battle_FlippedCard);
                        uint32_t card_id = CALL(Card_Kind, (uint32_t)card2);
                        uint32_t ev = flag_a ? 0x80adu : 0xadu;
                        uint8_t b;

                        CALL(Event_Post, ev, card_id, 1u, 0u);

                        b = FIELD(uint8_t, (uint8_t *)(uintptr_t)slot_other, 1);
                        CALL(Effect_Queue, code2, (uint32_t)b, cx);
                    }
                }
            }
        }
    }

    return 1;
}
