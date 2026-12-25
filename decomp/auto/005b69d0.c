#include "../types/cpu.h"

/* plays the computer's queued requests, then looks in the hand for a toon monster to special summon
 * or a spell or trap to set */
GAME_FN(0x5b69d0, CDECLCALL, uint32_t, Cpu_StepSetCards, (void))
{
    uint32_t player = DUEL.phase.player;
    uint8_t state = CPU_PLAN.substep;

    if (state == 0) {
        for (uint32_t p = ADDR(Cpu_PlayLast); p < ADDR(Menu_ActionOrder); p += 8u) {
            if (CALL(Cpu_TryPlay, player, p) != 0) {
                return 0;
            }
        }
        CPU_PLAN.substep++;
    } else if (state == 2) {
        /* the toon monsters that can special summon themselves */
        uint32_t count = PLAYERS[player].hand_count;
        if (count != 0) {
            for (uint32_t i = 0;;) {
                uint32_t card;
                uint32_t kind;
                uint32_t flag;
                int summon;

                card = PLAYERS[player].hand[i].id;
                kind = CALL(Card_Kind, card) & 0xffffu;
                flag = 0;
                summon = 0;

                if (kind >= KIND_TOON_DARK_MAGICIAN_GIRL && (kind <= KIND_TOON_SUMMONED_SKULL
                    || kind == KIND_BLUE_EYES_TOON_DRAGON)) {
                    if (CALL(Cpu_HasTributesFor, player, card, 1u) != 0) {
                        uint32_t check = CALL(Summon_CheckSpecial, player, card);
                        if (check != 0) {
                            if ((check & 0x400u) == 0) {
                                flag = 1;
                            } else if ((check & 0x800u) == 0) {
                                flag = 0;
                            } else {
                                flag = CALL(Cpu_PickSummonPosition, player, card, 1u, 0u);
                            }
                            summon = 1;
                        }
                    }
                }

                if (summon) {
                    Menu_Cursor &= 0x00ffu;   /* do_step = 0 */
                    DUEL.menu.card = card;

                    uint32_t serial = Card_Serial(PLAYERS[player].hand[i].word) & 0xffu;
                    Menu_Serial = (uint16_t)((Menu_Serial & 0xff00u) | serial);

                    uint16_t old_index = Menu_Index;
                    Menu_Place = (uint16_t)(DUEL.menu.picks | (player | PLACE_HAND << 1) << 8);
                    Menu_Index = (uint16_t)((old_index & 0xff00u) | (i & 0xffu));

                    /* picked, on the table */
                    Menu_State = (uint16_t)((Menu_State & 0xff87u)
                        | (flag != 0 ? MENU_SUMMON_ITSELF_DEFENSE : MENU_SUMMON_ITSELF) << 3 | 6u);

                    return 0;
                }

                i++;
                count = PLAYERS[player].hand_count;
                if ((int32_t)i >= (int32_t)count) {
                    break;
                }
            }
        }
        CPU_PLAN.substep++;
        return 1;
    } else if (state != 1) {
        return 1;
    }

    /* step 1, also right after step 0: set a spell or trap from the hand */
    {
        uint32_t next = Cpu_MainStep >> 8;
        uint32_t count = PLAYERS[player].hand_count;

        if (next < count) {
            for (;;) {
                uint32_t card;
                uint32_t w;
                uint16_t nw;

                next = (uint32_t)(Cpu_MainStep >> 8);
                card = PLAYERS[player].hand[next].id;

                if (CALL(Player_CanPayChainEnergy, player, card) != 0 &&
                    CALL(Cpu_HasRoomForSpell, player, card) != 0 &&
                    CALL(Card_IsUnplayable, card) == 0) {
                    uint32_t flag;
                    uint32_t kind;
                    int set_it;

                    flag = 0;
                    uint32_t type = CALL(Card_Type, card) & 0xffffu;
                    if (type == TYPE_TRAP) {
                        flag = 1;
                    } else if (type == TYPE_SPELL) {
                        if ((CALL(Card_SpellIcon, card) & 0xffffu) == 5u) {
                            flag = 1;
                        } else if (CALL(Field_CountActiveBoth, KIND_ANTI_SPELL_FRAGRANCE) != 0) {
                            flag = 1;
                        }
                    }

                    uint32_t at = Cpu_MainStep >> 8;
                    if (PLAYERS[player].hand[at].owner != player)
                        flag = 0;

                    kind = CALL(Card_Kind, card) & 0xffffu;
                    set_it = 0;
                    if (kind == KIND_BLACK_PENDANT) {
                        set_it = 1;
                    } else if (kind == KIND_SEBEKS_BLESSING) {
                        set_it = 0;
                    } else if (flag != 0) {
                        set_it = 1;
                    }

                    if (set_it) {
                        Menu_Cursor &= 0x00ffu;   /* do_step = 0 */
                        DUEL.menu.card = card;

                        uint32_t picked = Cpu_MainStep >> 8;
                        uint32_t serial = Card_Serial(PLAYERS[player].hand[picked].word) & 0xffu;
                        Menu_Serial = (uint16_t)((Menu_Serial & 0xff00u) | serial);

                        uint32_t menu_state = Menu_State;
                        uint8_t picks = DUEL.menu.picks;
                        uint8_t zone = DUEL.menu.zone;

                        Menu_Place = (uint16_t)(picks | (player | PLACE_HAND << 1) << 8);
                        Menu_Index = (uint16_t)(zone << 8 | (picked & 0xffu));
                        /* MENU_SET, picked, on the table */
                        Menu_State = (uint16_t)((menu_state & 0xffa7u) | (MENU_SET << 3 | 6u));

                        return 0;
                    }
                }

                w = (uint32_t)Cpu_MainStep;
                nw = (uint16_t)(((w & 0xff00u) + 0x0100u) ^ (w & 0x00ffu));
                Cpu_MainStep = nw;
                next = (uint32_t)(nw >> 8);
                count = PLAYERS[player].hand_count;
                if (next >= count) {
                    break;
                }
            }
        }

        CPU_PLAN.substep++;
        return 0;
    }
}
