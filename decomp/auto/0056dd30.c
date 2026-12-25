#include "../decomp.h"

typedef struct EvalOut EvalOut;
struct EvalOut {
    uint16_t id;    /* 0x00 */
    uint16_t flags; /* 0x02 */
    int32_t atk;    /* 0x04 */
    int32_t def;    /* 0x08 */
};
_Static_assert(offsetof(EvalOut, id) == 0 && offsetof(EvalOut, flags) == 2 && offsetof(EvalOut, atk) == 4 && offsetof(EvalOut, def) == 8, "EvalOut");

#define DM8(a)   (*(uint8_t *)(uintptr_t)(a))
#define DM16(a)  (*(uint16_t *)(uintptr_t)(a))
#define DM32(a)  (*(uint32_t *)(uintptr_t)(a))
#define DMS16(a) (*(int16_t *)(uintptr_t)(a))

GAME_FN(0x56dd30, CDECLCALL, void, Monster_CalcStats, (uint32_t player, int32_t idx, EvalOut *out)) {
    int32_t ebx = 0;
    int32_t v10 = 0, v14 = 0, v18 = 0, v1c = 0, v20 = 0, v28 = 0, v30 = 0, v34 = 0;
    uint32_t v38;
    uint32_t side;
    uint32_t off14, slot0, sd;
    uint32_t c, w0;
    int32_t r;
    uint32_t fl;

    v38 = CALL(Monster_IgnoresSpells, player, idx);
    side = player & 1;
    out->flags = 0;
    out->atk = 0;
    out->def = 0;
    off14 = (uint32_t)idx * 0x90 + side * 0xd44;
    slot0 = ADDR(Place_Card) + off14;
    sd = side * 0xd44;
    out->id = DM16(slot0) & 0xfff;
    if (out->id == 0) return;
    if (idx >= 5) return;

    {
        uint8_t b = (uint8_t)CALL(Monster_Race, player, idx);
        out->flags = (uint16_t)(((uint8_t)(b ^ (uint8_t)out->flags)) ^ out->flags);
        uint8_t b2 = (uint8_t)CALL(Monster_Attribute, player, idx);
        out->flags = (uint16_t)(((uint32_t)b2 << 8) | (uint8_t)out->flags);
    }
    out->atk = (int32_t)(CALL(Card_Attack, (uint32_t)out->id) & 0xffff);
    out->def = (int32_t)(CALL(Card_Defense, (uint32_t)out->id) & 0xffff);
    if ((DM8(slot0 + 6) & 2) == 0) return;

    w0 = DM32(slot0);
    r = (int32_t)CALL(Card_IsProhibited, (uint32_t)out->id, ((w0 >> 12) & 1) + ((w0 >> 24) & 0x7f) * 2);
    if (r == 0) {
        c = CALL(Card_Kind, (uint32_t)out->id) & 0xffff;
        switch (c) {
        case 0x267:
            if ((DM8(slot0 + 7) & 2) == 0) {
                int32_t q = (int32_t)CALL(Place_FindMark, player, idx, 0x267);
                if (q >= 0) {
                    uint32_t ix = (uint32_t)q + (uint32_t)idx * 0x48 + side * 0x6a2;
                    if (DM8(ADDR(Place_LinkValue) + ix * 2) == 1) {
                        out->atk = (int32_t)((CALL(Card_Attack, (uint32_t)out->id) & 0xffff) << 1);
                        out->def = (int32_t)((CALL(Card_Defense, (uint32_t)out->id) & 0xffff) << 1);
                        break;
                    }
                }
                out->atk = (int32_t)CALL(Half_RoundUp, CALL(Card_Attack, (uint32_t)out->id) & 0xffff);
                out->def = (int32_t)CALL(Half_RoundUp, CALL(Card_Defense, (uint32_t)out->id) & 0xffff);
            }
            break;
        case 0x181: {
            int32_t a = (int32_t)CALL(Field_CountFaceUpBoth, 0x4e1);
            int32_t b = (int32_t)CALL(Field_CountFaceUpBoth, 0x3d);
            ebx = (a + b) * 300;
            v18 = ebx;
            break;
        }
        case 0xea: {
            int32_t a = (int32_t)CALL(Field_CountRace, 0, 0xd);
            int32_t b = (int32_t)CALL(Field_CountRace, 1, 0xd);
            ebx = a * 100 + b * 100;
            break;
        }
        case 0xb:
            ebx = (int32_t)CALL(Field_CountFaceUp, player, 0x229) * 500;
            break;
        case 0x62: {
            uint32_t cx = DM16(slot0 + 6);
            uint32_t si = cx & 0x3c;
            uint32_t e1 = (si <= 0x10) ? ((cx >> 2) & 0xf) : 4;
            uint32_t e2 = (~cx >> 9) & 1;
            ebx = (int32_t)((e1 + e2) * 100);
            v18 = (int32_t)((e2 + e1) * 100);
            break;
        }
        case 0x16f:
            if ((uint16_t)DM8(ADDR(Player_GraveCount) + sd) != 0) {
                uint32_t p = ADDR(Player_Grave) + sd;
                int32_t i = 0;
                do {
                    uint32_t v = CALL(Card_Type, DM16(p) & 0xfff);
                    if ((uint16_t)v < 0x15) ebx += 100;
                    i++;
                    p += 4;
                } while (i < (int32_t)DM8(ADDR(Player_GraveCount) + sd));
            }
            break;
        case 0x196: {
            int32_t a = (int32_t)CALL(Field_CountRace, 0, 7);
            int32_t b = (int32_t)CALL(Field_CountRace, 1, 7);
            ebx = a * 100 + b * 100;
            break;
        }
        case 0x1ec:
            ebx = (int32_t)CALL(Monster_CountEquips, player, idx) * 500;
            break;
        case 0x203:
            ebx = (int32_t)DM8(ADDR(Player_HandCount) + sd) * 300;
            v18 = ebx;
            break;
        case 0x229:
            ebx = (int32_t)CALL(Field_CountFaceUp, player, 0xb) * 500;
            break;
        case 0x2f9: {
            int32_t a = (int32_t)CALL(Field_CountRace, 0, 10);
            int32_t b = (int32_t)CALL(Field_CountRace, 1, 10);
            ebx = a * 200 + b * 200;
            break;
        }
        case 0x2f7: {
            int32_t k;
            for (k = 0; k < 2; k++) {
                uint32_t so = ((uint32_t)k & 1) * 0xd44;
                if ((uint16_t)DM8(ADDR(Player_GraveCount) + so) != 0) {
                    uint32_t p = ADDR(Player_Grave) + so;
                    int32_t i = 0;
                    do {
                        uint32_t g = CALL(Card_Kind, DM16(p) & 0xfff) & 0xffff;
                        if (g == 0x4ba || g == 0x22 || g == 0x2d1 || g == 0x7f2) ebx += 300;
                        i++;
                        p += 4;
                    } while (i < (int32_t)DM8(ADDR(Player_GraveCount) + so));
                }
            }
            break;
        }
        case 0x328: {
            uint32_t o = (0xffffffffu - player) & 1;
            uint32_t so = o * 0xd44;
            int32_t q;
            if ((uint16_t)DM8(ADDR(Player_GraveCount) + so) != 0) {
                uint32_t p = ADDR(Player_Grave) + so;
                int32_t i = 0;
                do {
                    uint32_t v = CALL(Card_Type, DM16(p) & 0xfff);
                    if ((uint16_t)v == 1) ebx += 500;
                    i++;
                    p += 4;
                } while (i < (int32_t)DM8(ADDR(Player_GraveCount) + so));
            }
            q = (int32_t)CALL(Field_CountRace, 1 - player, 1);
            ebx += q * 500;
            break;
        }
        case 0x457:
            ebx = (int32_t)DM8(ADDR(Player_HandCount) + sd) * -400;
            v18 = ebx;
            break;
        case 0x45e: {
            int32_t q = (int32_t)CALL(Field_CountMonsters, 1 - player);
            if (q > 0) ebx = -1000;
            break;
        }
        case 0x4e6: {
            int32_t q = (int32_t)CALL(Field_CountFaceUpBoth, 0x5fa);
            if (q == 0 && (DM8(slot0 + 7) & 2) == 0) {
                ebx = 500;
                v18 = 500;
            }
            break;
        }
        case 0x585: {
            int32_t q = (int32_t)CALL(Field_CountMonsters, 1 - player);
            ebx = q * -200;
            break;
        }
        case 0x5ec: {
            uint8_t al = DM8(ADDR(Duel_Phase));
            if (player != (uint32_t)(al & 1)) break;
            if ((al & 0xe) == 6) ebx = 300;
            break;
        }
        case 0x5ee: {
            uint8_t al = DM8(ADDR(Duel_Phase));
            if (player == (uint32_t)(al & 1)) break;
            if ((al & 0xe) == 6) ebx = 300;
            break;
        }
        default:
            break;
        }
    }

    fl = out->flags;
    if ((fl & 0xff) != 0 && (fl & 0xff) < 0x15 && (uint8_t)fl == 0xd) {
        int32_t a = (int32_t)CALL(Field_CountInPosition, player, 0x4e4, 1);
        ebx += a * 500;
        int32_t b = (int32_t)CALL(Field_CountInPosition, player, 0x4e4, 1);
        v18 += b * 500;
    }

    fl = out->flags;
    if ((fl & 0xff00) != 0 && (fl & 0xff00) < 0x700 && v38 == 0) {
        int32_t edi = 0;
        uint32_t esi = ADDR(Monster_FieldAttributeBoosts2);
        do {
            int32_t a = (int32_t)CALL(Field_CountActiveBoth, (uint32_t)(int32_t)DMS16(esi));
            esi += 0x10;
            uint32_t ix = ((uint32_t)out->flags >> 8) + (uint32_t)edi;
            edi += 8;
            ebx += (int32_t)DMS16(ADDR(Monster_FieldAttributeBoosts2) + ix * 2) * a;
        } while ((int32_t)esi < ADDR(Duel_KeyCardKinds));
        if ((out->flags & 0xff00) == 0x300) {
            int32_t a = (int32_t)CALL(Field_CountActiveBoth, 0x58e);
            ebx += a * -500;
        }
    }

    {
        uint8_t al = DM8(ADDR(Duel_Phase));
        if (player == (uint32_t)(al & 1) && (al & 0xe) == 6) {
            int32_t a = (int32_t)CALL(Field_CountActive, 1 - player, 0x5eb);
            ebx += a * -300;
        }
    }

    {
        int32_t e = (int32_t)CALL(Monster_CountAquaChorus, player, idx) * 500;
        ebx += e;
        v18 += e;
    }
    v1c = ebx;

    if ((DM32(ADDR(Duel_Flags)) & 0x20000) == 0 && v38 == 0) {
        int32_t edi = 0;
        int32_t k;
        v30 = 0;
        v34 = 0;
        for (k = 0; k < 2; k++) {
            uint32_t so = ((uint32_t)k & 1) * 0xd44;
            uint32_t c12 = DM16(ADDR(FieldPlace_Card) + so) & 0xfff;
            if (c12 != 0 && (DM8(ADDR(FieldPlace_State) + so) & 0x20) == 0 && (DM8(ADDR(FieldPlace_Flags) + so) & 2) != 0) {
                uint32_t g = CALL(Card_Kind, c12);
                uint32_t h = CALL(Terrain_FromKind, g);
                if ((uint16_t)(DM8(ADDR(Duel_Terrain)) & 0xf) == (uint16_t)h) {
                    uint32_t id = CALL(Card_Kind, c12) & 0xffff;
                    uint32_t f2 = out->flags;
                    if (id > 0x42d) {
                        if (id >= 0x465 && id <= 0x46a && (f2 & 0xff00) != 0 && (f2 & 0xff00) < 0x700) {
                            uint32_t i1 = CALL(Card_Kind, c12) & 0xffff;
                            int32_t ix1 = (int32_t)(((uint32_t)out->flags >> 8) + i1 * 8) - 0x2328;
                            v34 = (int32_t)DMS16(ADDR(Monster_FieldAttributeBoosts) + (uint32_t)ix1 * 2) * 500;
                            uint32_t i2 = CALL(Card_Kind, c12) & 0xffff;
                            int32_t ix2 = (int32_t)(((uint32_t)out->flags >> 8) + i2 * 8) - 0x2328;
                            edi = (int32_t)DMS16(ADDR(Monster_FieldAttributeBoosts) + (uint32_t)ix2 * 2) * -400;
                            v30 = edi;
                        }
                    } else if (id == 0x42d) {
                        if ((DM8(slot0 + 6) & 1) != 0) {
                            edi = 500;
                            v30 = edi;
                        }
                    } else if (id >= 0x149 && id <= 0x14e && (f2 & 0xff) != 0 && (f2 & 0xff) < 0x15) {
                        uint32_t i1 = CALL(Card_Kind, c12) & 0xffff;
                        v34 = (int32_t)DMS16(ADDR(Monster_FieldRaceBoosts) + (((uint32_t)(out->flags & 0xff)) + (i1 - 0x149) * 24) * 2);
                        uint32_t i2 = CALL(Card_Kind, c12) & 0xffff;
                        edi = (int32_t)DMS16(ADDR(Monster_FieldRaceBoosts) + (((uint32_t)(out->flags & 0xff)) + (i2 - 0x149) * 24) * 2);
                        v30 = edi;
                    }
                    {
                        int32_t q = (int32_t)CALL(Place_FindLink, player, idx, k, 10);
                        if (q == -1) {
                            v18 += edi;
                            v1c += v34;
                            v30 = 0;
                            v34 = 0;
                        }
                    }
                    break;
                }
            }
        }
    }

    if (DM16(slot0 + 0xa) != 0) {
        uint32_t L4 = (uint32_t)idx * 0x48 + side * 0x6a2;
        int32_t i = 0;
        do {
            uint32_t o = ((uint32_t)i + L4) * 2;
            uint8_t tb = DM8(ADDR(Place_LinkKind) + o);
            uint32_t w = DM16(ADDR(Place_LinkFrom) + o);
            uint32_t bp = DM8(ADDR(Place_LinkValue) + o);
            uint32_t type = tb & 0xf;
            uint32_t hi = (w >> 8) & 0xff;
            uint32_t lo = w & 0xff;

            switch (type) {
            case 1: {
                uint32_t s2 = lo & 1;
                uint32_t sdo = s2 * 0xd44;
                uint32_t pp = ADDR(Place_Card) + hi * 0x90 + sdo;
                if ((DM32(pp) & 0xfff) != 0 && (DM8(pp + 6) & 2) != 0 && (DM8(pp + 0x8c) & 0x20) == 0 &&
                    (DM32(ADDR(Duel_Flags)) & 0x10000) == 0 && (DM32(ADDR(Duel_Flags)) & 0x10) == 0 &&
                    (v38 == 0 || (uint16_t)CALL(Card_Type, DM16(pp) & 0xfff) == 0x15)) {
                    uint32_t id = CALL(Card_Kind, DM16(pp) & 0xfff) & 0xffff;
                    int dc = 0;
                    if (id >= 0x417) {
                        if (id > 0x58e) {
                            switch (id) {
                            case 0x5a9: {
                                int32_t a = (int32_t)CALL(Field_CountMonstersIf, lo, 1, 0);
                                v14 += a * 800;
                                int32_t b = (int32_t)CALL(Field_CountMonstersIf, lo, 1, 0);
                                v28 += b * 800;
                                break;
                            }
                            case 0x5aa: {
                                int32_t a = (int32_t)CALL(Field_CountSpells, lo, 0, 0, 1);
                                v14 += a * 500;
                                int32_t b = (int32_t)CALL(Field_CountSpells, lo, 0, 0, 1);
                                v28 += b * 500;
                                break;
                            }
                            case 0x604:
                                dc = 1;
                                break;
                            case 0x60e: {
                                uint32_t q = CALL(Monster_RaceWithout, player, idx, (uint32_t)DM16(pp + 4));
                                if ((uint16_t)q == 0xf) {
                                    v14 += 500;
                                    v28 += 500;
                                }
                                break;
                            }
                            default:
                                break;
                            }
                        } else if (id == 0x58e) {
                            dc = 1;
                        } else if (id > 0x49e) {
                            if (id == 0x4da || id == 0x58c) dc = 1;
                        } else if (id == 0x49e) {
                            dc = 1;
                        } else if (id == 0x422) {
                            dc = 1;
                        } else if (id == 0x424) {
                            int32_t n = (int32_t)((DM8(pp + 6) >> 2) & 0xf);
                            v14 += 700 - n * 200;
                        }
                    } else if (id == 0x416) {
                        if ((uint8_t)out->flags != 7) {
                            int32_t n = (int32_t)((DM8(pp + 6) >> 2) & 0xf);
                            v14 += n * -300;
                        }
                    } else if (id > 0x290) {
                        if (id > 0x3c2) {
                            if (id == 0x3f4 || id == 0x3f5 || id == 0x412) dc = 1;
                        } else if (id == 0x3c2) {
                            if ((uint8_t)out->flags == 7) {
                                uint32_t ww = DM16(pp + 8);
                                if (ww == 1) v14 += 700;
                                else if (ww == 2) v28 += 700;
                            }
                        } else if (id == 0x291 || id == 0x29b) {
                            dc = 1;
                        }
                    } else if (id == 0x290) {
                        uint32_t o2 = (0xffffffffu - lo) & 1;
                        uint32_t oo = o2 * 0xd44;
                        if (DM16(ADDR(Player_LifePoints) + sdo) < DM16(ADDR(Player_LifePoints) + oo)) {
                            out->atk = (int32_t)((CALL(Card_Attack, (uint32_t)out->id) & 0xffff) << 1);
                        }
                        if (DM16(ADDR(Player_LifePoints) + sdo) > DM16(ADDR(Player_LifePoints) + oo)) {
                            out->atk = (int32_t)CALL(Half_RoundUp, CALL(Card_Attack, (uint32_t)out->id) & 0xffff);
                        }
                    } else if (id > 0x147) {
                        if (id == 0x28a || id == 0x28d) dc = 1;
                    } else {
                        if (id >= 0x140 || (id >= 0x12c && (id <= 0x13c || id == 0x13e))) dc = 1;
                    }
                    if (dc) {
                        CALL(Equip_AddBonus, (uint32_t)(uintptr_t)out, DM32(pp) & 0xfff,
                                   (uint32_t)(uintptr_t)&v14, (uint32_t)(uintptr_t)&v28);
                    }
                }
                if ((uint16_t)CALL(Card_Kind, (uint32_t)out->id) == 0x115 &&
                    (uint16_t)CALL(Card_Kind, DM16(pp) & 0xfff) == 0x47) {
                    out->atk = 0;
                    out->def = 2000;
                }
                break;
            }
            case 2:
            case 6:
            case 7:
            case 8: {
                uint32_t s2 = lo & 1;
                uint32_t pp = ADDR(Place_Card) + hi * 0x90 + s2 * 0xd44;
                uint32_t ww = DM32(pp);
                if ((ww & 0xfff) != 0 && (DM8(pp + 0x8c) & 0x20) == 0 &&
                    CALL(Card_IsProhibited, ww & 0xfff, ((ww >> 12) & 1) + ((ww >> 24) & 0x7f) * 2) == 0) {
                    uint32_t id = CALL(Card_Kind, DM16(pp) & 0xfff) & 0xffff;
                    int ec = 0;
                    if (id > 0x46a) {
                        if (id == 0x4dc) {
                            v1c -= 700;
                        } else if (id == 0x590) {
                            v10 = 0;
                            v14 = 0;
                            out->atk = 0;
                            v1c = 0;
                        }
                    } else if (id >= 0x465) {
                        ec = 1;
                    } else if (id > 0x14e) {
                        if (id == 0x42d) ec = 1;
                    } else if (id >= 0x149) {
                        ec = 1;
                    } else if (id == 0x52) {
                        if ((uint8_t)out->flags == 2) {
                            v1c += 200;
                            v18 += 200;
                        }
                    }
                    if (ec) {
                        v1c += v34;
                        v18 += v30;
                        v30 = 0;
                        v34 = 0;
                    }
                }
                break;
            }
            case 3:
            case 0xb:
            case 0xc: {
                uint32_t t3 = w & 0xe000;
                if (t3 > 0x6000) {
                    if (t3 == 0x8000) {
                        out->atk = (int32_t)((w & 0x1fff) * 10);
                        v10 = 0;
                        v14 = 0;
                        v1c = 0;
                    }
                } else if (t3 == 0x6000) {
                    uint32_t m = w & 0x1fff;
                    out->atk = (int32_t)(CALL(Card_Attack, m) & 0xffff);
                    out->def = (int32_t)(CALL(Card_Defense, m) & 0xffff);
                } else if (t3 == 0) {
                    uint32_t id = CALL(Card_Kind, w) & 0xffff;
                    if (id > 0x458) {
                        if (id > 0x587) {
                            if (id == 0x5e9) v10 += (int32_t)bp * 300;
                            else if (id == 0x5f3) v10 -= 200;
                            else if (id == 0x5fe) v10 += (int32_t)bp * 100;
                        } else if (id == 0x587) {
                            v10 -= 700;
                        } else {
                            switch (id) {
                            case 0x4b3:
                                v10 += (int32_t)bp * 100;
                                v20 += (int32_t)bp * 100;
                                break;
                            case 0x4b4:
                                v10 -= (int32_t)bp * 100;
                                v20 -= (int32_t)bp * 100;
                                break;
                            case 0x4cf:
                                v10 -= 500;
                                break;
                            case 0x4e6:
                            case 0x4e7:
                            case 0x4e8:
                                if (type == 0xb) {
                                    v10 -= 500;
                                    v20 -= 500;
                                }
                                break;
                            default:
                                break;
                            }
                        }
                    } else if (id == 0x458) {
                        out->atk = (int32_t)((CALL(Card_Attack, (uint32_t)out->id) & 0xffff) << 1);
                    } else if (id > 0x3f8) {
                        if (id == 0x433) v10 += 700;
                        else if (id == 0x434) v20 += 700;
                        else if (id == 0x43a) v20 -= 500;
                    } else if (id == 0x3f8) {
                        v20 += 500;
                    } else if (id > 0x1ac) {
                        if (id == 0x3f7) v10 += 500;
                    } else if (id == 0x1ac) {
                        if (bp == 0) {
                            int32_t sum = out->atk + v1c + v10 + v14;
                            out->atk = (int32_t)CALL(Half_RoundUp, (uint32_t)sum);
                            v10 = 0;
                            v14 = 0;
                            v1c = 0;
                        } else {
                            int32_t sum = out->atk + v1c + v10 + v14;
                            v10 = 0;
                            v14 = 0;
                            v1c = 0;
                            out->atk = sum * 2;
                        }
                    } else if (id == 0x62) {
                        v1c += 100;
                        v18 += 100;
                    } else if (id == 0x105) {
                        v10 += 700;
                    }
                } else if (t3 == 0x4000) {
                    int32_t v = (int32_t)((w & 0x1fff) * 5);
                    if (bp == 0) {
                        v10 = 0;
                        v14 = 0;
                        v1c = 0;
                        out->atk = v;
                    } else {
                        out->atk += v;
                    }
                }
                break;
            }
            case 4: {
                uint32_t s2 = lo & 1;
                uint32_t pp = ADDR(Place_Card) + hi * 0x90 + s2 * 0xd44;
                if ((DM32(pp) & 0xfff) != 0 && (DM8(pp + 0x8c) & 0x20) == 0 &&
                    (DM32(ADDR(Duel_Flags)) & 0x10000) == 0 && (DM32(ADDR(Duel_Flags)) & 0x10) == 0) {
                    v14 += 200;
                }
                break;
            }
            case 5: {
                uint32_t id = CALL(Card_Kind, (uint32_t)out->id) & 0xffff;
                if (id == 0x2da || id == 0x536) {
                    uint32_t s2 = lo & 1;
                    uint32_t pp = ADDR(Place_Card) + hi * 0x90 + s2 * 0xd44;
                    if ((DM8(pp + 6) & 2) != 0) {
                        out->atk = (int32_t)(CALL(Card_Attack, DM16(pp) & 0xfff) & 0xffff);
                        out->def = (int32_t)(CALL(Card_Defense, DM16(pp) & 0xfff) & 0xffff);
                        v20 = 0;
                        v10 = 0;
                    } else {
                        out->atk = 0;
                        out->def = 0;
                        v20 = 0;
                        v10 = 0;
                    }
                }
                break;
            }
            default:
                break;
            }
            i++;
        } while (i < (int32_t)DM16(slot0 + 0xa));
    }

    {
        uint32_t q = CALL(Place_CountMarks, player, idx, 0x3c7);
        if ((q & 1) != 0) {
            int32_t t = out->atk;
            out->atk = out->def;
            out->def = t;
        }
    }

    if ((DM32(ADDR(Duel_Flags)) & 0x100000) != 0) {
        int32_t s = v1c + v10 + v14;
        out->atk = out->atk - s;
        int32_t s2 = v18 + v20 + v28;
        out->def = out->def - s2;
    } else {
        int32_t s = v1c + v10 + v14;
        out->atk = out->atk + s;
        int32_t s2 = v18 + v20 + v28;
        out->def = out->def + s2;
    }
    if (out->atk < 0) out->atk = 0;
    if (out->def < 0) out->def = 0;

    {
        int32_t n = (int32_t)CALL(Place_CountAffecting, player, idx, 0x44b);
        if (n - 1 >= 0) {
            do {
                out->atk = (int32_t)CALL(Half_RoundUp, (uint32_t)out->atk);
                n--;
            } while (n != 0);
        }
    }
}
