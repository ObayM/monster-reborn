#include "../decomp.h"

/* step of a small battle/action state machine; advances on cards drawn from per-player tables */
typedef struct {
    uint16_t id;    /* 0x00 */
    uint8_t  unk2;  /* 0x02 */
    uint8_t  unk3;  /* 0x03 */
    uint8_t  unk4;  /* 0x04 */
} Sub_5999d0_Arg;
_Static_assert(offsetof(Sub_5999d0_Arg, id) == 0 &&
               offsetof(Sub_5999d0_Arg, unk2) == 2 &&
               offsetof(Sub_5999d0_Arg, unk4) == 4, "Sub_5999d0_Arg");

GAME_FN(0x5999d0, CDECLCALL, uint16_t, sub_5999d0, (Sub_5999d0_Arg *self)) {
    if (self->unk4 & 4) return 0;

    switch (GAME_VAR(uint8_t, 0xa55c8a)) {
    case 99: {
        uint32_t player = self->unk2 & 1;
        CALL_CDECL(0x5adb10, player, 0xa55c90u, 1u, 1u, 0xbu,
                   (uint32_t)GAME_VAR(uint32_t, 0xa53750));
        return 0x62;
    }
    case 100: {
        uint32_t p, i, count, cid, idx, data, src;
        uint16_t card;
        p = self->unk2 & 1;
        i = 0;
        count = *(uint8_t *)(0xa55d68u + 0xd44u * p);
        if (count == 0) return 0;
        do {
            card = *(uint16_t *)(0xa56434u + 4u * (i + 0x351u * p));
            cid = CALL_CDECL(0x4022e0, (uint32_t)(card & 0xfff));
            idx = CALL_CDECL(0x598ed0, (uint32_t)self->id);
            data = ((uint32_t *)0x5ed060u)[idx] & 0x1fff;
            if ((cid & 0xffff) == data) {
                p = self->unk2 & 1;
                src = 0xa56434u + 4u * (i + 0x351u * p);
                CALL_CDECL(0x5675c0, 0xa55c90u, src);
                GAME_VAR(uint32_t, 0xa53750) = i;
                return 0x63;
            }
            p = self->unk2 & 1;
            i++;
            count = *(uint8_t *)(0xa55d68u + 0xd44u * p);
        } while (i < count);
        return 0;
    }
    case 0x78: {
        uint32_t p, i, count, found, found_i, card_found;
        uint32_t k, off;

        if (GAME_VAR(uint8_t, 0xa55c8b) == 0) return 0x64;

        found = 0;
        found_i = 0;
        card_found = 0;
        p = self->unk2 & 1;
        i = 0;
        count = *(uint8_t *)(0xa55d68u + 0xd44u * p);
        if (count != 0) {
            do {
                uint32_t card = *(uint16_t *)(0xa56434u + 4u * (i + 0x351u * p)) & 0xfff;
                if (card != 0) {
                    if (CALL_CDECL(0x599140, (uint32_t)self, p, 0xbu, i) != 0) {
                        found = 1;
                        found_i = i;
                        card_found = card;
                        break;
                    }
                }
                p = self->unk2 & 1;
                i++;
                count = *(uint8_t *)(0xa55d68u + 0xd44u * p);
            } while (i < count);
        }

        if (found) {
            uint32_t u = CALL_CDECL(0x4026c0, card_found) & 0xffff;
            uint32_t diff = (uint32_t)GAME_VAR(uint8_t, 0xa55c8b) - u;
            uint32_t clamp = ((int32_t)diff < 0) ? 0 : diff;
            uint32_t c_low = GAME_VAR(uint8_t, 0xa55c8c);
            uint32_t minv = ((int32_t)u < (int32_t)c_low) ? u : c_low;
            uint32_t res;
            GAME_VAR(uint8_t, 0xa55c8b) = (uint8_t)clamp;
            GAME_VAR(uint8_t, 0xa55c8c) = (uint8_t)minv;
            p = self->unk2 & 1;
            res = CALL_CDECL(0x5700f0, p, 0xbu, found_i);
            CALL_CDECL(0x575af0, self->unk2 & 1u, res, 0u);
            return 0x78;
        }

        k = 0;
        off = 0;
        for (;;) {
            uint32_t p2 = self->unk2 & 1;
            uint32_t card2 = *(uint16_t *)(0xa55d74u + off + 0xd44u * p2) & 0xfff;
            if (card2 != 0) {
                if (CALL_CDECL(0x599140, (uint32_t)self, p2, 0u, k) != 0) {
                    uint32_t u = CALL_CDECL(0x4026c0, card2) & 0xffff;
                    uint32_t diff = (uint32_t)GAME_VAR(uint8_t, 0xa55c8b) - u;
                    uint32_t clamp = ((int32_t)diff < 0) ? 0 : diff;
                    uint32_t c_low = GAME_VAR(uint8_t, 0xa55c8c);
                    uint32_t minv = ((int32_t)u < (int32_t)c_low) ? u : c_low;
                    GAME_VAR(uint8_t, 0xa55c8b) = (uint8_t)clamp;
                    GAME_VAR(uint8_t, 0xa55c8c) = (uint8_t)minv;
                    CALL_CDECL(0x577b30, self->unk2 & 1u, k);
                    return 0x78;
                }
            }
            off += 0x90;
            k++;
            if (off >= 0x2d0) break;
        }
        return 0x78;
    }
    case 0x80: {
        int32_t idx;
        uint32_t player, cd, a, v, bit;
        uint8_t cl;

        GAME_VAR(uint8_t, 0xa55c8b) = 0;
        if (CALL_CDECL(0x599850, (uint32_t)self, 0u, 0u) == 0) return 0;
        idx = (int32_t)CALL_CDECL(0x598ed0, (uint32_t)self->id);
        if (idx < 0) return 0;
        player = self->unk2 & 1;
        if (CALL_CDECL(0x598f30, player, (uint32_t)idx) == 0) return 0;

        cd = ((uint32_t *)0x5ed060u)[idx];
        cl = (uint8_t)((cd >> 26) & 0x3f);
        GAME_VAR(uint8_t, 0xa55c8c) = 0xff;
        GAME_VAR(uint8_t, 0xa55c8b) = cl;

        a = GAME_VAR(uint8_t, 0xa54e5c);
        v = (a >> 1) & 3u;
        bit = (v >> (self->unk2 & 1u)) & 1u;
        if (bit) return 0x78;

        CALL_CDECL(0x5bf800, 0xcfu);
        CALL_CDECL(0x5bf9a0, 9u, (uint32_t)GAME_VAR(uint8_t, 0xa55c8b));
        return 0x64;
    }
    default:
        GAME_VAR(uint8_t, 0xa55c8a) = 0;
        return 0;
    }
}
