#include "../types/duel.h"

/* Red-Eyes B. Dragon and Zoa with Metalmorph on them */
GAME_FN(0x57f360, CDECLCALL, uint32_t, CanUse_TurnToMetal, (volatile uint16_t *effect, uint32_t unused, uint32_t cause)) {
    (void)unused;

    /* Effect.from: player, place, part and by_other in one word */
    uint32_t from = effect[1];
    uint32_t player = from & 1;
    uint32_t target = ((from >> 14) & 1) ^ player;

    if (cause != 0) return 0;
    if ((from & 0x3000) == 0x2000) return 0;

    uint32_t place = (from >> 1) & 0x1f;
    if (!CALL(Place_CanTribute, target, player, place)) return 0;
    if (!CALL(Player_CanSpecialSummon, target)) return 0;

    from = effect[1];
    player = from & 1;
    place = (from >> 1) & 0x1f;
    if (!CALL(Place_CountLinkedKind, player, place, KIND_METALMORPH)) return 0;

    uint32_t kind = CALL(Card_Kind, effect[0]) & 0xffff;
    uint32_t metal_kind = 0;
    if (kind == KIND_RED_EYES_B_DRAGON) metal_kind = KIND_RED_EYES_BLACK_METAL_DRAGON;
    else if (kind == KIND_ZOA) metal_kind = KIND_METALZOA;

    uint32_t metal_id = CALL(Card_FromKind, metal_kind) & 0xffff;
    if (CALL(Card_IsProhibited, metal_id, 0xffffffff) != 0) return 0;
    if (!CALL(Deck_CountKind, target, metal_kind)) return 0;
    if (CALL(Field_CountFreeZones, target) != 0) return 1;

    from = effect[1];
    player = from & 1;
    if (player != target) return 0;

    place = (from >> 1) & 0x1f;
    return CALL(Zone_IsUsable, player, place) != 0;
}
