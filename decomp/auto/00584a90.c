#include "../cards.h"

/* a new field card arrives: the other player's goes, face-up monsters on both sides get looked at again, and if it
 * replaces Umi (0x14d) every Tornado Wall (0x58f) goes too */
GAME_FN(0x584a90, CDECLCALL, uint16_t, FieldCard_584a90, (uint8_t *effect)) {
#define FACE_UP(p) ((p)[6] & 2)
    uint32_t owner = OWNER(effect), other = ID(PLACE(1 - owner, 10));
    if (ID(PLACE(owner, EFFECT_AT(effect) >> 1 & 0x1f)) != EFFECT_ID(effect)) return 0;
    if (other && FACE_UP(PLACE(1 - owner, 10))) CALL_CDECL(0x577880, effect, 1 - owner, 10);

    for (uint32_t player = 0; player < 2; player++)
        for (uint32_t i = 0; i < 5; i++) {
            uint8_t *p = PLACE(player, i);
            if (!ID(p) || !FACE_UP(p)) continue;
            uint32_t at = EFFECT_AT(effect);
            CALL_CDECL(0x5747e0, at & 1, (at >> 1 & 0x1f) << 8 | (at & 1), i << 8 | player, 8);
        }

    if (EFFECT_ID(effect) == other) return 0;
    uint32_t card = CALL_CDECL(0x569660, KIND(EFFECT_ID(effect)));
    CALL_CDECL(0x5b9170, (uint16_t)(EFFECT_AT(effect) << 15) | 0x11, card, 1, 0);
    if (KIND(other) != 0x14d) return 0;

    uint32_t places = 0;
    for (uint32_t player = 0; player < 2; player++)
        for (uint32_t i = 5; i <= 10; i++) {
            uint8_t *p = PLACE(player, i);
            if (KIND(ID(p)) == 0x58f && FACE_UP(p) && !(p[0x8c] & 0x20)) places |= 1u << (player * 16 + i);
        }
    CALL_CDECL(0x576940, effect, places);
    return 0;
}
