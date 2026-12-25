#include "../decomp.h"

/* takes one message from the other player */
GAME_FN(0x5bd2d0, CDECLCALL, uint32_t, Net_Receive, (void)) {
    uint32_t cmd0;
    uint32_t saved_esi;
    uint32_t cmd;

    if ((GAME_VAR(uint8_t, Pending_Questions) & 0x20u) != 0u) {
        CALL(sub_444230);
        return 1u;
    }

    GAME_VAR(uint16_t, Net_Message) = 0xf000u;
    saved_esi = CALL(Buffer_GetCopy, 0xa57f60u);

    if (saved_esi == 0u) {
        if (CALL(sub_444220) == 0u) {
            goto fail;
        }
        if (CALL(Net_IsLost) != 0u) {
            goto fail;
        }
        return 1u;
    }

    cmd0 = GAME_VAR(uint32_t, Net_Message) & 0xffffu;
    CALL(Net_CountUnanswered, cmd0, 0u);
    cmd = GAME_VAR(uint32_t, Net_Message) & 0xffffu;

    if (cmd > 0xf056u) {
        switch (cmd) {
        case 0xf057u: {
            uint32_t w62, w64, w66, w68;
            w62 = (uint32_t)GAME_VAR(uint16_t, 0xa57f62);
            w64 = (uint32_t)GAME_VAR(uint16_t, 0xa57f64);
            w66 = (uint32_t)GAME_VAR(uint16_t, 0xa57f66);
            w68 = (uint32_t)GAME_VAR(uint16_t, 0xa57f68);
            CALL(Trigger_Post, w62, w64, (w68 << 16) | w66);
            return 1u;
        }
        case 0xf058u: {
            uint16_t v;
            v = GAME_VAR(uint16_t, 0xa57f62);
            if (v == 0u) {
                CALL(Trigger_Release);
            } else if (v == 1u) {
                CALL(Trigger_Hold);
            }
            return 1u;
        }
        case 0xf059u: {
            uint32_t count, oldv, i;
            count = (uint32_t)GAME_VAR(uint8_t, 0xa57f62);
            oldv = GAME_VAR(uint32_t, Trigger_State) & 0x80ffu;
            GAME_VAR(uint16_t, Trigger_State) =
                (uint16_t)(oldv | ((count & 0x7fu) << 8));
            for (i = 0u; i < count; ++i) {
                uint8_t bv;
                uint32_t dv, rec;
                rec = 0xa57f63u + i * 5u;
                bv = FIELD(uint8_t, (uint8_t *)rec, 0u);
                dv = FIELD(uint32_t, (uint8_t *)rec, 1u);
                FIELD(uint8_t, (uint8_t *)Trigger_Kinds, i) = bv;
                FIELD(uint32_t, (uint8_t *)Trigger_Places, i * 4u) = dv;
            }
            return 1u;
        }
        case 0xf05au:
            CALL(MemCopy, 0xa55080u, 0xa57f62u, 0x14u);
            CALL(Summon_StartReceived);
            return 1u;
        case 0xf05bu:
            GAME_VAR(uint32_t, Pending_Questions) |= 0x40u;
            return 1u;
        case 0xf071u: {
            uint32_t count, oldv, shifted, tmp, cond;
            uint16_t w1, w2;
            count = (uint32_t)GAME_VAR(uint8_t, 0xa57f62);
            shifted = (count & 0x7fu) << 1;
            oldv = GAME_VAR(uint32_t, Pending_HasCause) & 0xff01u;
            w1 = (uint16_t)(oldv | shifted);
            GAME_VAR(uint16_t, Pending_HasCause) = w1;
            tmp = (uint32_t)w1 & 0xfeu;
            cond = (2u < tmp) ? 1u : 0u;
            w2 = (uint16_t)(w1 ^ (uint16_t)((cond ^ ((uint32_t)w1 & 1u)) & 1u));
            GAME_VAR(uint16_t, Pending_HasCause) = w2;
            CALL(MemCopy, 0xa58264u, 0xa57f64u, 0x28u);
            GAME_VAR(uint16_t, Pending_TargetStep) &= 0x00ffu;
            GAME_VAR(uint32_t, Pending_Questions) |= 0x80000u;
            return 1u;
        }
        case 0xf072u: {
            uint32_t w62, w6c, d64, d68;
            w62 = (uint32_t)GAME_VAR(uint16_t, 0xa57f62);
            d64 = GAME_VAR(uint32_t, 0xa57f64);
            w6c = (uint32_t)GAME_VAR(uint16_t, 0xa57f6c);
            d68 = GAME_VAR(uint32_t, 0xa57f68);
            CALL(Chain_Add, w62, d64, w6c, d68);
            return 1u;
        }
        case 0xf073u: {
            uint16_t idx1, idx2, check;
            GAME_VAR(uint32_t, Pending_Questions) |= 0x100000u;
            idx1 = (uint16_t)GAME_VAR(uint32_t, Chain_Count);
            CALL(MemCopy, 0xa55b2cu + (uint32_t)idx1 * 20u,
                       0xa57f62u, 0x14u);
            check = GAME_VAR(uint16_t, Chain_Count);
            if (check > 1u) {
                idx2 = (uint16_t)GAME_VAR(uint32_t, Chain_Count);
                CALL(MemCopy, 0xa55b18u + (uint32_t)idx2 * 20u,
                           0xa57f76u, 0x14u);
            }
            return 1u;
        }
        case 0xf081u: {
            GAME_VAR(uint16_t, Pending_Cause) = 0u;
            CALL(MemCopy, 0xa58264u, 0xa57f62u, saved_esi);
            GAME_VAR(uint16_t, Pending_TargetStep) &= 0xff00u;
            GAME_VAR(uint32_t, Pending_Questions) |= 0x8000u;
            return 1u;
        }
        case 0xf082u: {
            uint32_t idx;
            GAME_VAR(uint32_t, Pending_Questions) |= 0x10000u;
            idx = (uint32_t)GAME_VAR(uint16_t, Chain_BuildState) >> 8;
            CALL(MemCopy, Chain_Links + idx * 20u, 0xa57f62u, 0x14u);
            return 1u;
        }
        case 0xf091u: {
            GAME_VAR(uint16_t, Pending_Cause) = 0u;
            CALL(MemCopy, 0xa58264u, 0xa57f62u, saved_esi);
            GAME_VAR(uint16_t, Net_EventStep) &= 0xffu;
            GAME_VAR(uint32_t, Pending_Questions) |= 0x20000u;
            return 1u;
        }
        case 0xf092u: {
            uint32_t idx;
            GAME_VAR(uint32_t, Pending_Questions) |= 0x40000u;
            idx = (uint32_t)GAME_VAR(uint16_t, Chain_BuildState) >> 8;
            CALL(MemCopy, Chain_Links + idx * 20u, 0xa57f62u, 0x14u);
            return 1u;
        }
        case 0xf0a1u: {
            uint32_t flag, w62;
            flag = GAME_VAR(uint32_t, Duel_Seats) & 1u;
            w62 = (uint32_t)GAME_VAR(uint16_t, 0xa57f62);
            CALL(Question_AskWith, flag, w62, 0xa57f64u, 8u);
            GAME_VAR(uint8_t, Question_State) |= 0x01u;
            return 1u;
        }
        case 0xf0a2u:
            CALL(MemCopy, 0xa57822u, 0xa57f62u, 0x10u);
            GAME_VAR(uint32_t, Pending_Questions) |= 0x4000u;
            return 1u;
        default:
            goto dispatch_fail;
        }
    } else if (cmd == 0xf056u) {
        CALL(Chain_Receive, 1u, 0xa57f62u);
        GAME_VAR(uint8_t, 0xa55ce9) |= 0x40u;
        GAME_VAR(uint32_t, Pending_Questions) |= 0x400u;
        return 1u;
    } else if (cmd > 0xf041u) {
        switch (cmd) {
        case 0xf042u:
            GAME_VAR(uint32_t, Pending_Questions) |= 0x100u;
            return 1u;
        case 0xf051u:
            GAME_VAR(uint16_t, Chain_AskStep) &= 0xff00u;
            GAME_VAR(uint32_t, Pending_Questions) |= 0x200u;
            return 1u;
        case 0xf052u:
        case 0xf055u:
            GAME_VAR(uint32_t, Pending_Questions) |= 0x400u;
            return 1u;
        case 0xf053u:
            CALL(Chain_Receive, 0u, 0xa57f62u);
            GAME_VAR(uint8_t, 0xa55ce9) |= 0x40u;
            GAME_VAR(uint32_t, Pending_Questions) |= 0x400u;
            return 1u;
        case 0xf054u: {
            uint16_t w;
            CALL(MemCopy, 0xa55d28u, 0xa57f62u, 0x14u);
            w = GAME_VAR(uint16_t, Chain_AskStep);
            GAME_VAR(uint16_t, Chain_AskStep) = (uint16_t)((w & 0xff80u) | 0x80u);
            GAME_VAR(uint32_t, Pending_Questions) |= 0x200u;
            return 1u;
        }
        default:
            goto dispatch_fail;
        }
    } else if (cmd == 0xf041u) {
        uint32_t w62, w64, w66, w68;
        w62 = (uint32_t)GAME_VAR(uint16_t, 0xa57f62);
        w64 = (uint32_t)GAME_VAR(uint16_t, 0xa57f64);
        w66 = (uint32_t)GAME_VAR(uint16_t, 0xa57f66);
        w68 = (uint32_t)GAME_VAR(uint16_t, 0xa57f68);
        CALL(Event_Receive, w62, w64, w66, w68);
        return 1u;
    } else if (cmd > 0xf003u) {
        if (cmd == 0xf004u) {
            uint16_t c1, c2;
            uint32_t esi;

            c1 = (uint16_t)GAME_VAR(uint8_t, 0xa57f62);
            c2 = (uint16_t)GAME_VAR(uint8_t, 0xa57f63);
            GAME_VAR(uint16_t, 0xa5501e) = c1;
            GAME_VAR(uint16_t, 0xa55022) = c2;
            GAME_VAR(uint16_t, 0xa55020) = 0u;
            esi = 1u;

            if (c1 != 0u) {
                uint32_t src, dst, idx;
                src = 0xa57f64u;
                dst = 0xa54f42u;
                idx = 0u;
                do {
                    uint16_t val;
                    int32_t bound;
                    val = FIELD(uint16_t, (uint8_t *)src, 0u);
                    ++esi;
                    FIELD(uint16_t, (uint8_t *)dst, 0u) = val;
                    bound = (int32_t)(uint32_t)GAME_VAR(uint16_t, 0xa5501e);
                    ++idx;
                    src += 2u;
                    dst += 2u;
                    if (!((int32_t)idx < bound)) {
                        break;
                    }
                } while (1);
            }

            if (GAME_VAR(uint16_t, 0xa55022) != 0u) {
                uint32_t src, dst, idx;
                src = 0xa57f62u + esi * 2u;
                dst = 0xa55000u;
                idx = 0u;
                do {
                    uint16_t val;
                    int32_t bound;
                    val = FIELD(uint16_t, (uint8_t *)src, 0u);
                    src += 2u;
                    FIELD(uint16_t, (uint8_t *)dst, 0u) = val;
                    bound = (int32_t)(uint32_t)GAME_VAR(uint16_t, 0xa55022);
                    ++idx;
                    dst += 2u;
                    if (!((int32_t)idx < bound)) {
                        break;
                    }
                } while (1);
            }

            GAME_VAR(uint32_t, Pending_Questions) |= 0x08u;
            return 1u;
        }
        if (cmd == 0xf005u) {
            uint32_t packed;
            packed = ((GAME_VAR(uint32_t, 0xa57f64) & 0xffffu) << 16) |
                     (uint32_t)GAME_VAR(uint16_t, 0xa57f62);
            CALL(SetGlobal_44b9d0, packed);
            GAME_VAR(uint32_t, Pending_Questions) |= 0x10u;
            return 1u;
        }
        if (cmd == 0xf006u) {
            uint32_t idx, r;
            idx = (uint32_t)GAME_VAR(uint16_t, 0xa57f62);
            idx += 0x9c4u;
            r = CALL(Dialog_Text, idx);
            CALL(Chat_AddLine, 1u, r);
            return 1u;
        }
        goto dispatch_fail;
    } else if (cmd == 0xf003u) {
        GAME_VAR(uint32_t, Pending_Questions) |= 0x20u;
        return 1u;
    } else if (cmd == 0xef00u) {
        goto fail;
    } else if (cmd == 0xf000u) {
        return 1u;
    } else if (cmd == 0xf002u) {
        uint16_t ax, oldw, neww;
        uint32_t v;
        ax = GAME_VAR(uint16_t, 0xa57f62);
        GAME_VAR(uint32_t, Pending_Questions) |= 0x20u;
        if (ax < 3u) {
            v = 3u - (uint32_t)ax;
        } else {
            v = 3u;
        }
        oldw = GAME_VAR(uint16_t, Duel_Phase);
        neww = (uint16_t)((oldw & 0xff3fu) | ((v & 3u) << 6));
        GAME_VAR(uint16_t, Duel_Phase) = neww;
        CALL(Match_AddResult, ((uint32_t)neww >> 6) & 3u);
        CALL(Net_SendWords, 0xf003u, 0u, 0u, 0u);
        return 1u;
    } else {
        goto dispatch_fail;
    }

dispatch_fail:
    CALL(Net_SendWords, 0xef00u, 0u, 0u, 0u);
fail:
    GAME_VAR(uint16_t, Duel_Phase) |= 0x20u;
    return 0u;
}
