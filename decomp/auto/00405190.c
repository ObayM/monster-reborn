#include "../decomp.h"

static uint16_t read16_405190(const void *p) {
    const uint8_t *b = (const uint8_t *)p;
    return (uint16_t)((uint32_t)b[0] | ((uint32_t)b[1] << 8));
}

static uint32_t read32_405190(const void *p) {
    const uint8_t *b = (const uint8_t *)p;
    return (uint32_t)b[0] | ((uint32_t)b[1] << 8) |
           ((uint32_t)b[2] << 16) | ((uint32_t)b[3] << 24);
}

static void write16_405190(void *p, uint16_t v) {
    uint8_t *b = (uint8_t *)p;
    b[0] = (uint8_t)v;
    b[1] = (uint8_t)(v >> 8);
}

static void write32_405190(void *p, uint32_t v) {
    uint8_t *b = (uint8_t *)p;
    b[0] = (uint8_t)v;
    b[1] = (uint8_t)(v >> 8);
    b[2] = (uint8_t)(v >> 16);
    b[3] = (uint8_t)(v >> 24);
}

/* one stage of the card/state update machine */
GAME_FN(0x405190, CDECLCALL, void, sub_405190, (void)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint8_t *slotA = frame + 0x10;
    uint8_t *slotB = frame + 0x14;
    uint8_t *ref = frame + 0x18;

    uint32_t d_a57840 = GAME_VAR(uint32_t, Battle_State);
    uint32_t d_a550a0 = GAME_VAR(uint32_t, Event_Current);
    uint32_t d_a550a4 = GAME_VAR(uint32_t, Event_Arg2);
    uint32_t eax_bit = (uint32_t)(GAME_VAR(uint8_t, Event_Arg3) & 1);
    uint32_t word_a2 = (uint32_t)GAME_VAR(uint16_t, Event_Arg1);
    uint32_t ebx_u = (d_a550a0 & 0xffff) >> 15;
    uint32_t edi_u = d_a550a4 & 1;
    uint32_t edx_low = d_a57840 & 0xffff;
    uint32_t esi_orig = edx_low & 1;

    write32_405190(slotB, word_a2);

    uint8_t *ptr;
    if (ebx_u == esi_orig && word_a2 == ((edx_low >> 8) & 7)) {
        ptr = (uint8_t *)Battle_AttackerCard;
    } else {
        ptr = (uint8_t *)Battle_TargetCard;
    }

    uint32_t state = GAME_VAR(uint32_t, Command_State);
    uint32_t case_no = state & 0x7f;
    if (case_no > 4) {
        return;
    }

    switch (case_no) {
    case 0: {
        uint32_t word6 = read16_405190(ptr + 6);
        uint32_t val = ((word6 << 13) & 0xffffu) | (word_a2 & 0x1f) | 0x1fe0u;
        val = (val << 1) | (ebx_u & 1);
        write16_405190(slotB, (uint16_t)val);

        uint32_t ecx = read32_405190(slotB);
        uint8_t bl = (uint8_t)ecx;

        uint32_t eax = read32_405190(slotA);
        eax ^= ecx;
        eax &= 0x7ffe;
        eax ^= ecx;
        write16_405190(slotA, (uint16_t)eax);
        uint16_t ax = (uint16_t)eax;

        uint32_t edx = read32_405190(slotA);
        edx ^= ecx;
        edx &= 0x4000;
        ax ^= (uint16_t)edx;
        write16_405190(slotA, ax);

        uint8_t dl = slotA[0] ^ bl;
        uint32_t d = (uint32_t)dl & 0x3e;
        ax ^= (uint16_t)d;
        write16_405190(slotA, ax);

        edx = read32_405190(slotA);
        edx ^= ecx;
        edx &= 0x3fc0;
        ax ^= (uint16_t)edx;
        write16_405190(slotA, ax);

        uint32_t pool = CALL(new_54a1d0, 0xac);
        uint32_t edi_res = 0;
        if (pool != 0) {
            uint32_t pval = read32_405190(ptr) & 0xfff;
            edi_res = CALL(ExplosionEffect_Construct, pool, pval, slotA);
        }

        write32_405190(ref + 0x04, 0);
        write32_405190(ref + 0x00, 0x5da438);
        write32_405190(ref + 0x0c, 0);
        write32_405190(ref + 0x08, 0);
        CALL_THIS(GAME_VAR(uint32_t, 0x5da43c), ref);

        if (edi_res != 0) {
            write32_405190(ref + 0x04, edi_res);
            write32_405190(ref + 0x0c, (uint32_t)ref);
            write32_405190(ref + 0x08, (uint32_t)ref);
        }

        uint32_t vec = GAME_VAR(uint32_t, 0x5f3280) + 0x1328;
        uint32_t pos = read32_405190((uint8_t *)(vec + 8));
        CALL(Vector_InsertN_40c570, vec, pos, 1, ref);

        uint32_t next_val = read32_405190(ref + 0x08);
        write32_405190(ref + 0x00, 0x5da438);

        if (next_val != 0) {
            if (next_val == (uint32_t)ref) {
                uint32_t obj = read32_405190(ref + 0x04);
                if (obj != 0) {
                    uint32_t vtable = read32_405190((uint8_t *)obj);
                    uint32_t fn = read32_405190((uint8_t *)vtable);
                    CALL_THIS(fn, obj, 1);
                }
            } else {
                uint32_t p = read32_405190(ref + 0x0c);
                write32_405190((uint8_t *)(next_val + 0x0c), p);
                p = read32_405190(ref + 0x0c);
                uint32_t n = read32_405190(ref + 0x08);
                write32_405190((uint8_t *)(p + 0x08), n);
            }
        }

        uint32_t s = GAME_VAR(uint32_t, Command_State);
        uint32_t t = (s + 1) ^ s;
        t &= 0x7f;
        t ^= s;
        t &= 0xffffc07f;
        GAME_VAR(uint32_t, Command_State) = t;
        return;
    }

    case 1: {
        uint32_t edx = state;
        uint32_t eax = edx & 0xffffff80u;
        eax += 0x80;
        eax ^= edx;
        eax &= 0x3f80;
        edx ^= eax;
        GAME_VAR(uint32_t, Command_State) = edx;

        if ((edx & 0x3f80) > 0x700) {
            uint32_t t = (edx + 1) ^ edx;
            t &= 0x7f;
            edx ^= t;
            GAME_VAR(uint32_t, Command_State) = edx;
        }
        return;
    }

    case 2: {
        uint32_t old = read32_405190(ptr);
        uint32_t newv = (old & 0xffbfffff) | ((eax_bit & 1) << 22) | 0xa00000;
        write32_405190(ptr, newv);

        if (ebx_u == ((newv >> 12) & 1) &&
            (int32_t)word_a2 < 5 &&
            edi_u == 0) {
            uint32_t r1 = CALL(Card_Kind, newv & 0xfff);
            int set_flag = 0;

            if ((uint16_t)r1 < 0x780) {
                set_flag = 1;
            } else {
                uint32_t id2 = read32_405190(ptr) & 0xfff;
                uint32_t r2 = CALL(Card_Kind, id2);
                if ((uint16_t)r2 > 0x783) {
                    set_flag = 1;
                }
            }

            if (set_flag) {
                uint32_t off = (ebx_u & 1) * 0xd44;
                uint8_t *fp = (uint8_t *)(Player_State + off);
                uint32_t cur = read32_405190(fp);
                write32_405190(fp, cur | 0x1000000);
            }
        }

        CALL(Card_Copy, (uint32_t *)0xa558b0, ptr);

        uint32_t word6 = read16_405190(ptr + 6);
        uint32_t c = ((word6 << 13) & 0xffffu) |
                     (read32_405190(slotB) & 0x1f) |
                     0x1fe0u;
        c = (c << 1) | (ebx_u & 1);

        uint8_t bl_a = slotA[0];
        uint32_t dst = GAME_VAR(uint32_t, Card_Moving);
        uint32_t edx = dst >> 12;
        edx ^= (uint32_t)bl_a;
        edx &= 1;

        write16_405190(slotB, (uint16_t)c);

        uint32_t a_full = read32_405190(slotA);
        edx ^= a_full;
        edx &= 0xc041;

        uint32_t add = ((uint32_t)((edi_u != 0) + 0xe)) & 0x1f;
        add |= 0x20;
        add <<= 1;
        edx |= add;

        write16_405190(slotA, (uint16_t)edx);

        uint32_t bcur = read32_405190(slotB) & 0xffff;
        CALL(Card_TakeAway,
                   bcur & 1,
                   (bcur >> 1) & 0x1f,
                   (bcur >> 6) & 0xff);

        uint32_t acur = read32_405190(slotA) & 0xffff;
        CALL(Card_PutAt,
                   acur & 1,
                   (acur >> 1) & 0x1f,
                   (acur >> 6) & 0xff,
                   (uint32_t *)0xa558b0);

        acur = read32_405190(slotA) & 0xffff;
        uint32_t r3 = CALL(Card_IsInDefense,
                                 acur & 1,
                                 (acur >> 1) & 0x1f,
                                 (acur >> 6) & 0xff);

        uint32_t a_before3 = read32_405190(slotA);
        uint32_t v3 = ((r3 & 1) << 14) | (a_before3 & 0xbfff);
        write16_405190(slotA, (uint16_t)v3);

        acur = read32_405190(slotA) & 0xffff;
        uint32_t r4 = CALL(Card_IsFaceUp,
                                 acur & 1,
                                 (acur >> 1) & 0x1f,
                                 (acur >> 6) & 0xff);

        uint32_t a_before4 = read32_405190(slotA);
        uint32_t v4 = ((r4 & 1) << 15) | (a_before4 & 0x7fff);
        write16_405190(slotA, (uint16_t)v4);

        uint32_t cardid = GAME_VAR(uint32_t, Card_Moving) & 0xfff;
        CALL(sub_40ce10, cardid, slotB, slotA);

        uint32_t s = GAME_VAR(uint32_t, Command_State);
        uint32_t t = (s + 1) ^ s;
        t &= 0x7f;
        s ^= t;
        GAME_VAR(uint32_t, Command_State) = s;
        return;
    }

    case 3: {
        uint32_t id = GAME_VAR(uint32_t, Card_Moving) & 0xfff;
        uint32_t cardid = CALL(Card_Kind, id) & 0xffff;
        CALL(sub_403cb0, ebx_u, cardid);

        uint32_t s = GAME_VAR(uint32_t, Command_State);
        uint32_t t = (s + 1) ^ s;
        t &= 0x7f;
        s ^= t;
        GAME_VAR(uint32_t, Command_State) = s;
        return;
    }

    case 4: {
        uint32_t base = GAME_VAR(uint32_t, 0x5f3280);
        uint32_t esi = read32_405190((uint8_t *)(base + 0x132c));
        uint32_t end = read32_405190((uint8_t *)(base + 0x1330));

        if (esi != end) {
            for (;;) {
                uint32_t obj = read32_405190((uint8_t *)(esi + 4));
                uint32_t vtable = read32_405190((uint8_t *)obj);
                uint32_t fn = read32_405190((uint8_t *)(vtable + 4));
                uint8_t r = (uint8_t)CALL_THIS(fn, obj);
                if (r != 0) {
                    return;
                }

                uint32_t cur_end = read32_405190((uint8_t *)(base + 0x1330));
                esi += 0x10;
                if (esi == cur_end) {
                    break;
                }
            }
        }

        uint32_t s = GAME_VAR(uint32_t, Command_State);
        s &= 0xffffbfff;
        GAME_VAR(uint32_t, Command_State) = s;
        return;
    }
    }
}
