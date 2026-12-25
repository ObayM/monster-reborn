#include "../decomp.h"

/* one step of a scripted update state machine: advances a step counter in the low bits of Command_State and runs the step's action */
GAME_FN(0x405620, CDECLCALL, void, sub_405620, (void)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t state = GAME_VAR(uint32_t, Command_State);
    uint32_t w0 = GAME_VAR(uint32_t, Event_Current);
    uint32_t ebx = (w0 & 0xffff) >> 15;
    uint32_t eax = (w0 >> 16) & 0xffff;
    uint32_t esi = GAME_VAR(uint32_t, 0xa550a4) & 1;

    *(uint32_t *)(frame + 0x10) = eax;

    switch (state & 0x7f) {
    case 0: {
        uint32_t r = CALL(Slot_GetEntry, ebx, eax, 0);
        if (r != 0) {
            GAME_VAR(uint32_t, 0x5f25d8) = *(uint32_t *)(r + 0x10);
        } else {
            GAME_VAR(uint32_t, 0x5f25d8) = 0;
        }
        uint32_t v = GAME_VAR(uint32_t, Command_State);
        v = v ^ (((v + 1) ^ v) & 0x7f);
        GAME_VAR(uint32_t, Command_State) = v;
        return;
    }
    case 1: {
        uint32_t ecx1 = ebx & 1;
        uint32_t idx = eax + eax * 8;
        idx <<= 4;
        uint32_t edx1 = ecx1 + ecx1 * 2;
        edx1 = edx1 + edx1 * 8;
        edx1 <<= 1;
        edx1 -= ecx1;
        edx1 <<= 4;
        edx1 += ecx1;
        ebx &= 1;
        uint32_t tb = *(uint8_t *)(Place_Flags + idx + edx1 * 4);
        uint32_t c = ((tb & 0xff) << 8) | (eax & 0xff);
        uint32_t l14 = *(uint32_t *)(frame + 0x10);
        c <<= 6;
        c |= ebx;
        *(uint16_t *)(frame + 0x0c) = (uint16_t)c;
        uint32_t ecx2 = *(uint32_t *)(frame + 0x0c);
        uint32_t bl = ecx2 & 0xff;
        uint32_t a = l14 ^ ecx2;
        a &= 0x7ffe;
        a ^= ecx2;
        *(uint16_t *)(frame + 0x10) = (uint16_t)a;
        uint32_t d = *(uint32_t *)(frame + 0x10);
        d ^= ecx2;
        d &= 0x4000;
        a ^= d;
        *(uint16_t *)(frame + 0x10) = (uint16_t)a;
        uint32_t dl = *(uint8_t *)(frame + 0x10);
        dl ^= bl;
        dl &= 0x3e;
        a ^= dl;
        *(uint16_t *)(frame + 0x10) = (uint16_t)a;
        d = *(uint32_t *)(frame + 0x10);
        d ^= ecx2;
        d &= 0x3fc0;
        a ^= d;
        *(uint16_t *)(frame + 0x10) = (uint16_t)a;

        uint32_t pool = CALL(new_54a1d0, 0xac);
        uint32_t edi1 = 0;
        if (pool != 0) {
            edi1 = CALL(ExplosionEffect_Construct, pool, GAME_VAR(uint32_t, 0x5f25d8), frame + 0x10);
        }
        uint32_t vec = GAME_VAR(uint32_t, 0x5f3280);
        *(uint32_t *)(frame + 0x18) = 0;
        *(uint32_t *)(frame + 0x14) = 0x5da438;
        *(uint32_t *)(frame + 0x20) = 0;
        *(uint32_t *)(frame + 0x1c) = 0;
        CALL_THIS(GAME_VAR(uint32_t, 0x5da43c), frame + 0x14);
        if (edi1 != 0) {
            *(uint32_t *)(frame + 0x18) = edi1;
            *(uint32_t *)(frame + 0x20) = (uint32_t)(frame + 0x14);
            *(uint32_t *)(frame + 0x1c) = (uint32_t)(frame + 0x14);
        }
        uint32_t pos = *(uint32_t *)(vec + 0x1330);
        CALL(Vector_InsertN_40c570, vec + 0x1328, pos, 1, frame + 0x14);
        *(uint32_t *)(frame + 0x14) = 0x5da438;
        CALL(SharedRef_Release, frame + 0x14);
        uint32_t v = GAME_VAR(uint32_t, Command_State);
        v = (v ^ (((v + 1) ^ v) & 0x7f)) & 0xffffc07f;
        GAME_VAR(uint32_t, Command_State) = v;
        return;
    }
    case 2: {
        uint32_t v = state;
        uint32_t a = (v & 0xffffff80) + 0x80;
        a = (a ^ v) & 0x3f80;
        v ^= a;
        GAME_VAR(uint32_t, Command_State) = v;
        if ((v & 0x3f80) > 0x700) {
            v ^= ((v + 1) ^ v) & 0x7f;
            GAME_VAR(uint32_t, Command_State) = v;
        }
        return;
    }
    case 3: {
        uint32_t ecx1 = ebx & 1;
        uint32_t a = (eax + eax * 8) << 4;
        uint32_t edx1 = ecx1 + ecx1 * 2;
        edx1 = edx1 + edx1 * 8;
        edx1 <<= 1;
        edx1 -= ecx1;
        edx1 <<= 4;
        edx1 += ecx1;
        uint32_t edi1 = a + edx1 * 4;
        CALL(CopyWord_5675c0, 0xa558b0, Place_Card + edi1);
        uint32_t cp = GAME_VAR(uint32_t, 0xa558b0);
        uint32_t d = ((uint32_t)*(uint8_t *)(Place_Flags + edi1)) << 8;
        ebx &= 1;
        d |= (uint32_t)*(uint8_t *)(frame + 0x10);
        d <<= 6;
        d |= ebx;
        *(uint16_t *)(frame + 0x10) = (uint16_t)d;
        uint32_t c = (esi != 0) ? 1 : 0;
        c += 0xe;
        c &= 0x1f;
        c |= 0xc020;
        uint32_t first = cp & 0xfff;
        uint32_t t = (cp >> 12) & 1;
        c <<= 1;
        c |= t;
        *(uint16_t *)(frame + 0x0c) = (uint16_t)c;
        CALL(sub_40ce10, first, frame + 0x10, frame + 0x0c);
        uint32_t v = GAME_VAR(uint32_t, Command_State);
        v = v ^ (((v + 1) ^ v) & 0x7f);
        GAME_VAR(uint32_t, Command_State) = v;
        return;
    }
    case 4: {
        uint32_t arg = (state & 0xffff0000) | (uint16_t)GAME_VAR(uint32_t, 0x5f25d8);
        uint32_t r = CALL(Card_Kind, arg);
        r &= 0xffff;
        CALL(sub_403cb0, ebx, r);
        uint32_t v = GAME_VAR(uint32_t, Command_State);
        v = v ^ (((v + 1) ^ v) & 0x7f);
        GAME_VAR(uint32_t, Command_State) = v;
        return;
    }
    case 5: {
        uint32_t vec = GAME_VAR(uint32_t, 0x5f3280);
        uint32_t it = *(uint32_t *)(vec + 0x132c);
        uint32_t end = *(uint32_t *)(vec + 0x1330);
        if (it == end) {
            GAME_VAR(uint32_t, Command_State) = state & 0xffffbfff;
            return;
        }
        for (;;) {
            uint32_t obj = *(uint32_t *)(it + 4);
            uint32_t vt = *(uint32_t *)obj;
            uint32_t r = CALL_THIS(*(uint32_t *)(vt + 4), obj);
            if ((r & 0xff) != 0) {
                return;
            }
            end = *(uint32_t *)(vec + 0x1330);
            it += 0x10;
            if (it == end) {
                break;
            }
        }
        uint32_t v = GAME_VAR(uint32_t, Command_State);
        GAME_VAR(uint32_t, Command_State) = v & 0xffffbfff;
        return;
    }
    default:
        return;
    }
}
