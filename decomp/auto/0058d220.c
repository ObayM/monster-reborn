#include "../decomp.h"

/* Handles a unit event when game mode byte is 0x80; returns 0x7f after queuing events, else 0 */
GAME_FN(0x58d220, CDECLCALL, uint16_t, sub_58d220, (uint8_t *p, uint32_t arg2)) {
    uint32_t uVar3 = CALL(Effect_GetTarget, p, 0);
    if (FIELD(uint8_t, p, 4) & 4) return 0;

    uint32_t mode = GAME_VAR(uint8_t, Ask_RunStep);
    if (mode == 0x7f) {
        CALL(Question_FinishFight, 1);
        return 0;
    }
    if (mode != 0x80) return 0;

    if (CALL(CanUse_MirrorForce, p, arg2, 0) == 0) return 0;

    uint32_t gflags = GAME_VAR(uint8_t, Duel_Flags);
    if (gflags & 1) return 0;
    if (!(gflags & 2)) return 0;

    if (CALL(Effect_TargetIsThere, p, 0, 0) == 0) return 0;
    if (CALL(Target_OtherAttacker, p, uVar3) == 0) return 0;

    uint32_t b2 = FIELD(uint8_t, p, 2);
    uint32_t f = b2 & 1;
    uint32_t r = CALL(Field_FindFreeZone, f);
    uint32_t v = ((r & 0xff) << 8) | f;

    volatile uint32_t *slot = (volatile uint32_t *)((uint8_t *)guest_frame() + 0x10);

    uint32_t fresh = FIELD(uint8_t, p, 2) & 1;
    *slot = v;
    uint32_t w0 = FIELD(uint16_t, p, 0);

    CALL(Event_AddLink, fresh, w0, uVar3, (f << 8) | 3);

    uint32_t v2 = *slot;
    uint32_t f2 = FIELD(uint8_t, p, 2) & 1;
    CALL(Place_MoveTo, f2, uVar3, v2);

    uint32_t b10 = FIELD(uint8_t, p, 0x10);
    uint32_t b11 = FIELD(uint8_t, p, 0x11);
    if (CALL(Monster_CanAttack, b10, b11, 0) == 0) return 0;

    uint32_t f3 = FIELD(uint16_t, p, 2) & 1;
    uint32_t b = (v2 >> 8) & 0xff;
    uint32_t b11b = FIELD(uint8_t, p, 0x11);
    uint32_t p1 = (f3 == 0 ? 0x8000 : 0) | 0x33;
    CALL(Event_Post, p1, b11b, b, f3 + 1);

    return 0x7f;
}
