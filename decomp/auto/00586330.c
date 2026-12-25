#include "../decomp.h"

GAME_FN(0x586330, CDECLCALL, uint16_t, Run_MutantMindmaster, (uint8_t *param_1)) {
    if (FIELD(uint8_t, param_1, 4) & 0x04u) {
        return 0;
    }

    uint32_t flags = FIELD(uint16_t, param_1, 2);
    uint32_t flag = flags & 1u;
    uint32_t idx = (flags >> 1) & 0x1fu;
    uint32_t off = flag * 0xd44u + idx * 0x90u;

    if ((FIELD(uint32_t, (void *)ADDR(Place_Card), off) & 0xfffu) != FIELD(uint16_t, param_1, 0)) {
        return 0;
    }
    if ((FIELD(uint8_t, (void *)ADDR(Place_Card), off + 6u) & 0x02u) == 0) {
        return 0;
    }

    uint8_t *frame = (uint8_t *)guest_frame();
    int32_t r = (int32_t)CALL(Effect_TargetIsThere, param_1, 0, (void *)(frame + 0x0c));
    if (r == 0) {
        return 0;
    }

    uint32_t out = *(uint32_t *)(frame + 0x0c);
    flags = FIELD(uint16_t, param_1, 2);
    uint32_t oldflag = flags & 1u;
    uint32_t u5 = (flags >> 1) & 0x1fu;
    uint32_t outlow = out & 0xffu;
    uint32_t outhigh = (out >> 8) & 0xffu;

    *(uint32_t *)(frame + 0x18) = outlow;

    if (oldflag == outlow) {
        return 0;
    }

    off = oldflag * 0xd44u + u5 * 0x90u;
    if ((FIELD(uint32_t, (void *)ADDR(Place_Card), off) & 0xfffu) == 0) {
        return 0;
    }

    off = (outlow & 1u) * 0xd44u + outhigh * 0x90u;
    if ((FIELD(uint32_t, (void *)ADDR(Place_Card), off) & 0xfffu) == 0) {
        return 0;
    }

    uint32_t card = FIELD(uint16_t, param_1, 0);
    uint32_t cid1 = CALL(Card_Kind, card) & 0xffffu;
    CALL(Place_PostMarkDrop, oldflag, u5, cid1, 1u);

    card = FIELD(uint16_t, param_1, 0);
    uint32_t cid2 = CALL(Card_Kind, card) & 0xffffu;
    uint32_t ret2 = CALL(Place_PostMarkDrop, outlow, outhigh, cid2, 1u);

    *(uint16_t *)(frame + 0x10) = (uint16_t)outlow;

    uint32_t p2_ev1 = (ret2 & 0xffff0000u) | FIELD(uint16_t, param_1, 0);
    uint32_t p3_ev1 = (u5 << 8) | oldflag;
    uint32_t p4_ev1 = (outlow << 8) | 0x0du;
    uint32_t ret3 = CALL(Event_AddLink, oldflag, p2_ev1, p3_ev1, p4_ev1);

    uint32_t p1_ev2 = *(uint32_t *)(frame + 0x18);
    uint32_t p2_ev2 = (ret3 & 0xffff0000u) | FIELD(uint16_t, param_1, 0);
    uint32_t p3_ev2 = (outhigh << 8) | *(uint32_t *)(frame + 0x10);
    uint32_t p4_ev2 = (oldflag << 8) | 0x0du;
    CALL(Event_AddLink, p1_ev2, p2_ev2, p3_ev2, p4_ev2);

    CALL(Field_SwapPlaces, oldflag, p3_ev1, p3_ev2);
    return 0;
}
