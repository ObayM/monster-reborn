#include "../types/duel.h"

/* TRUE for monsters that can only be special summoned: fusion and ritual monsters, and a few named ones */
GAME_FN(0x567a00, CDECLCALL, uint32_t, Card_IsSpecialSummonOnly, (uint32_t card)) {
    if ((uint16_t)CALL(Card_Type, card) >= TYPE_TRAP) return 0;
    uint32_t frame = CALL(Card_Frame, card) & 0xffff;
    if (frame == 0) return 0;
    if (frame > 1 && frame <= 3) return 1;
    uint32_t kind = CALL(Card_Kind, card) & 0xffff;
    if (kind <= KIND_TOON_SUMMONED_SKULL) {
        if (kind >= KIND_TOON_DARK_MAGICIAN_GIRL) return 1;
        if (kind == KIND_SILENT_MAGICIAN_LV8) return 1;
        if (kind < KIND_SILENT_MAGICIAN_LV8) {
            switch (kind) {
            case KIND_SCARY_MOTH: case KIND_GREAT_MOTH:
            case KIND_HARPIE_LADY_SISTERS: case KIND_PERFECTLY_ULTIMATE_GREAT_MOTH:
                return 1;
            default:
                return 0;
            }
        }
        if (kind == KIND_KNIGHT_OF_DESTINY || kind == KIND_METALZOA) return 1;
        return 0;
    }
    if (kind > KIND_DARK_SAGE) {
        if (kind == KIND_MASKED_BEAST_DES_GARDIUS) return 1;
        if (kind > KIND_BAZOO_THE_SOUL_EATER && kind <= KIND_TEMPEST_DRAGON_RULER_OF_STORMS) return 1;
        return 0;
    }
    if (kind == KIND_DARK_SAGE || kind == KIND_RED_EYES_BLACK_METAL_DRAGON ||
        kind == KIND_BLUE_EYES_TOON_DRAGON || kind == KIND_VALKYRION_THE_MAGNA_WARRIOR) return 1;
    return 0;
}
