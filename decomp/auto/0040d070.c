#include "../decomp.h"

static uint16_t AdvanceStateWord_40d070(uint16_t v)
{
    return (uint16_t)((((uint32_t)v & 0xff00u) + 0x100u) ^ ((uint32_t)v & 0xffu));
}

static uint16_t FrameTransform_40d070(uint16_t *p, uint16_t g, int store_final)
{
    uint8_t gl = (uint8_t)g;
    uint32_t d, eax, ebx, ecx;
    uint16_t ax, t, mix;

    d = (uint32_t)p[0] | ((uint32_t)p[1] << 16);
    eax = (((uint32_t)g ^ d) & 0x7fffu) ^ (uint32_t)g;
    p[0] = (uint16_t)eax;

    ebx = (uint32_t)(uint8_t)(gl ^ (uint8_t)p[0]) & 1u;
    ax = (uint16_t)((uint16_t)eax ^ (uint16_t)ebx);
    p[0] = ax;

    d = (uint32_t)p[0] | ((uint32_t)p[1] << 16);
    ebx = ((uint32_t)g ^ d) & 0x4000u;
    ax = (uint16_t)(ax ^ (uint16_t)ebx);
    p[0] = ax;

    d = (uint32_t)p[0] | ((uint32_t)p[1] << 16);
    ecx = ((uint32_t)g ^ d) & 0x3fc0u;
    ax = (uint16_t)(ax ^ (uint16_t)ecx);
    p[0] = ax;

    t = ax;
    mix = (uint16_t)((((uint16_t)(uint8_t)(gl ^ (uint8_t)t)) & 0x3e) ^ t);
    if (store_final) {
        p[0] = mix;
    }
    return mix;
}

/* state-machine step driven by the high byte of the word at 0xa5506a */
GAME_FN(0x40d070, CDECLCALL, void, sub_40d070, (void)) {
    uint32_t saved_g6c = GAME_VAR(uint32_t, 0x00a5506c);
    uint32_t obj = GAME_VAR(uint32_t, 0x005f300c);
    uint16_t w[8];
    uint16_t st;
    uint32_t state, e, a, kind, bad, rec, cur, res, idx;

    w[0] = ORIG_STACK(uint16_t, 0x0c);
    w[1] = ORIG_STACK(uint16_t, 0x0e);
    w[2] = ORIG_STACK(uint16_t, 0x10);
    w[3] = ORIG_STACK(uint16_t, 0x12);
    w[4] = ORIG_STACK(uint16_t, 0x14);
    w[5] = ORIG_STACK(uint16_t, 0x16);
    w[6] = ORIG_STACK(uint16_t, 0x18);
    w[7] = ORIG_STACK(uint16_t, 0x1a);

    st = GAME_VAR(uint16_t, 0x00a5506a);
    state = (uint32_t)(st >> 8);

    if (state == 0) {
        if ((GAME_VAR(uint8_t, 0x00a55070) & 0x3e) == 0x1c) {
            int32_t n = (int32_t)CALL(Duel_GetVersion);
            bad = 0;
            if (n > 0x3e8) {
                e = GAME_VAR(uint32_t, 0x00a55070);
                a = e & 1u;
                kind = (e >> 6) & 0xffu;
                {
                    uint8_t bv = GAME_VAR(uint8_t, ADDR(Player_GraveCount) + 3396u * a);
                    bad = (((uint32_t)bv ^ kind) & 0xffffu) != 0;
                }
            } else {
                e = GAME_VAR(uint32_t, 0x00a55070) & 0xffffu;
                a = e & 1u;
                kind = (e >> 1) & 0x1fu;
                rec = CALL(Record_GetSubBlock, a, kind);
                bad = *(uint32_t *)(rec + 0x10) != GAME_VAR(uint32_t, 0x00a5506c);
            }

            if (bad) {
                CALL(Sound_PlayMenu, 7);
                e = GAME_VAR(uint32_t, 0x00a55070) & 0xffffu;
                a = e & 1u;
                kind = (e >> 1) & 0x1fu;
                cur = GAME_VAR(uint32_t, 0x00a5506c);
                rec = CALL(Record_GetSubBlock, a, kind);
                CALL(sub_43c730, rec, cur);
                st = GAME_VAR(uint16_t, 0x00a5506a);
                GAME_VAR(uint16_t, 0x00a5506a) = AdvanceStateWord_40d070(st);
                return;
            }
        }

        st = GAME_VAR(uint16_t, 0x00a5506a);
        GAME_VAR(uint16_t, 0x00a5506a) = (uint16_t)((st & 0x00ffu) | 0x1000u);
        goto state_10;
    }

    if (state == 0x11) {
        if ((uint8_t)CALL(sub_41d0c0, obj) != 0) {
            return;
        }
        st = GAME_VAR(uint16_t, 0x00a55072);
        kind = ((uint32_t)st >> 1) & 0x1fu;
        {
            uint32_t flag = 0;
            if (kind == 0xc) {
                flag = (GAME_VAR(uint16_t, 0x00a55072) & 0x3fc0u) == 0;
            } else if (kind == 0xd) {
                flag = (GAME_VAR(uint16_t, 0x00a55072) & 0x3fc0u) != 0;
            }
            if (flag) {
                rec = CALL(Record_GetSubBlock, (uint32_t)st & 1u, kind);
                *(uint32_t *)(rec + 0x0c) = 0x100u;
            }
        }
        GAME_VAR(uint16_t, 0x00a5506a) =
            (uint16_t)(GAME_VAR(uint16_t, 0x00a5506a) & 0xfffeu);
        return;
    }

    if (state != 0x10) {
        st = GAME_VAR(uint16_t, 0x00a5506a);
        GAME_VAR(uint16_t, 0x00a5506a) = AdvanceStateWord_40d070(st);
        return;
    }

state_10:
    if ((uint8_t)CALL(sub_41d0c0, obj) != 0) {
        return;
    }

    st = GAME_VAR(uint16_t, 0x00a55072);
    kind = ((uint32_t)st >> 1) & 0x1fu;
    {
        uint32_t flag = 0;
        if (kind == 0xc) {
            flag = (GAME_VAR(uint16_t, 0x00a55072) & 0x3fc0u) == 0;
        } else if (kind == 0xd) {
            flag = (GAME_VAR(uint16_t, 0x00a55072) & 0x3fc0u) != 0;
        }
        if (flag) {
            rec = CALL(Record_GetSubBlock, (uint32_t)st & 1u, kind);
            *(uint32_t *)(rec + 0x0c) = 0x810u;
        }
    }

    e = GAME_VAR(uint32_t, 0x00a55070);
    a = e & 0xffffu;
    kind = ((a >> 1) & 0x1fu);

    if (kind < 0xc || kind > 0xf) {
        res = CALL(Slot_GetEntry, (uint32_t)(a & 1u), kind, (a >> 6) & 0xffu);
        if (res == 0) {
            GAME_VAR(uint16_t, 0x00a5506a) =
                (uint16_t)(GAME_VAR(uint16_t, 0x00a5506a) & 0xfffeu);
            return;
        }
    } else {
        FrameTransform_40d070(&w[0], (uint16_t)a, 1);
        CALL(sub_41d160, obj, GAME_VAR(uint32_t, 0x00a5506c), (uint32_t)&w[0]);
    }

    {
        uint16_t cid = (uint16_t)CALL(Card_Kind, saved_g6c);
        if (cid >= 0x780) {
            cid = (uint16_t)CALL(Card_Kind, saved_g6c);
            if (cid <= 0x783) {
                uint32_t k = ((uint32_t)GAME_VAR(uint8_t, 0x00a55072) >> 1) & 0x1fu;
                if (k >= 0xc && k <= 0xf) {
                    e = GAME_VAR(uint32_t, 0x00a55070);
                    FrameTransform_40d070(&w[2], (uint16_t)e, 1);
                    CALL(sub_41d3f0, obj, (uint32_t)&w[2]);
                    return;
                }
            }
        }
    }

    CALL(Sound_PlayMenu, 7);
    {
        uint16_t g72w = GAME_VAR(uint16_t, 0x00a55072);
        uint16_t mix1 = FrameTransform_40d070(&w[6], g72w, 0);
        w[5] = mix1;
        e = GAME_VAR(uint32_t, 0x00a55070);
        FrameTransform_40d070(&w[6], (uint16_t)e, 1);
    }
    CALL(sub_41d6c0, obj, (uint32_t)&w[6], (uint32_t)&w[5]);
    st = GAME_VAR(uint16_t, 0x00a5506a);
    GAME_VAR(uint16_t, 0x00a5506a) = AdvanceStateWord_40d070(st);
}
