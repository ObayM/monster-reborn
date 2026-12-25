#include "../types/duel.h"

/* whether the target is a spell or set card; D.D. Designator may not pick its own card */
GAME_FN(0x57a6e0, CDECLCALL, uint32_t, Target_SpellOrFaceDown, (Effect *effect, uint32_t target)) {
    uint32_t player = target & 0xff;
    uint32_t place = (target >> 8) & 0xff;
    uint32_t owner = player & 1;
    uint32_t offset = place * 0x90 + owner * 0xd44;
    uint8_t *places = (uint8_t *)ADDR(Place_Card);
    uint32_t id = FIELD(uint16_t, places, offset) & 0xfff;

    if (id == 0)
        return 0;
    if (place < 5 || place > 10)
        return 0;

    if ((places[offset + 6] & 2) != 0) {
        if ((CALL(Card_Type, id) & 0xffff) == TYPE_TRAP)
            return 0;
    }

    if ((CALL(Card_Kind, effect->id) & 0xffff) != KIND_DE_SPELL)
        return 1;

    uint32_t from = effect->from;
    if (player != (from & 1))
        return 1;
    if (place != ((from >> 1) & 0x1f))
        return 1;

    return 0;
}
