#include "../decomp.h"

/* Initializes interpolation targets at 1.2 times the delta from each start, then copies the starts into the current values */
typedef struct InterpState {
    uint8_t pad00[0x24];
    int32_t target24;   /* 0x24 */
    int32_t target28;   /* 0x28 */
    uint8_t pad2c[0x28];
    int32_t start54;    /* 0x54 */
    int32_t start58;    /* 0x58 */
    int32_t current5c;  /* 0x5c */
    int32_t current60;  /* 0x60 */
    int32_t end64;      /* 0x64 */
    int32_t end68;      /* 0x68 */
    uint8_t pad6c[0x14];
    uint32_t state80;   /* 0x80 */
} InterpState;

_Static_assert(
    offsetof(InterpState, target24) == 0x24 &&
    offsetof(InterpState, target28) == 0x28 &&
    offsetof(InterpState, start54) == 0x54 &&
    offsetof(InterpState, start58) == 0x58 &&
    offsetof(InterpState, current5c) == 0x5c &&
    offsetof(InterpState, current60) == 0x60 &&
    offsetof(InterpState, end64) == 0x64 &&
    offsetof(InterpState, end68) == 0x68 &&
    offsetof(InterpState, state80) == 0x80,
    "InterpState");

GAME_FN(0x46ad90, THISCALL, uint32_t, CardTile_AimBounce, (InterpState *self)) {
    uint32_t start54 = (uint32_t)self->start54;
    uint32_t end64 = (uint32_t)self->end64;

    self->state80 = 0;

    uint32_t prod1 = (end64 - start54) * 12u;
    int32_t q1 = (int32_t)prod1 / 10;
    self->target24 = (int32_t)((uint32_t)q1 + start54);

    uint32_t end68 = (uint32_t)self->end68;
    uint32_t start58 = (uint32_t)self->start58;
    uint32_t prod2 = (end68 - start58) * 12u;
    int32_t q2 = (int32_t)prod2 / 10;
    self->target28 = (int32_t)((uint32_t)q2 + start58);

    uint32_t current54 = (uint32_t)self->start54;
    self->current5c = (int32_t)current54;
    self->current60 = (int32_t)start58;

    return start58;
}
