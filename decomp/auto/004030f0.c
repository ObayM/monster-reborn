#include "../types/duel.h"

/* Plays a voice line for a played card: a fixed one for the player on this screen, otherwise
 * a reaction to a trap or spell by the other one. */
GAME_FN(0x4030f0, CDECLCALL, void, BustUp_OnCardPlayed, (uint32_t player, uint32_t kind))
{
    uint32_t character = 0;
    uint32_t sound = 0;

    if (player == (~Duel_Seats & 1)) {
        switch (kind) {
        case KIND_MIRROR_FORCE:       sound = 0x1000003f; break;
        case KIND_MAGIC_ARM_SHIELD:   character = 7; sound = 0x1000006c; break;
        case KIND_DARK_HOLE:          sound = 0x1000003b; break;
        case KIND_KUNAI_WITH_CHAIN:   character = 2; sound = 0x10000035; break;
        case KIND_SHIELD_SWORD:       character = 7; sound = 0x10000068; break;
        case KIND_TRAP_HOLE:          sound = 0x1000003e; break;
        case KIND_MONSTER_REBORN:     sound = 0x1000003d; break;
        case KIND_CHANGE_OF_HEART:    sound = 0x1000003c; break;
        case KIND_SKULL_DICE:         character = 7; sound = 0x1000006a; break;
        case KIND_GIANT_TRUNADE:      character = 2; sound = 0x10000069; break;
        case KIND_GRAVEROBBER:        character = 2; sound = 0x1000006b; break;
        case KIND_GRACEFUL_DICE:      character = 7; sound = 0x10000066; break;
        case KIND_COPYCAT:            character = 5; sound = 0x1000006d; break;
        case KIND_SCAPEGOAT:          character = 7; sound = 0x10000067; break;
        }
    } else {
        uint32_t id = CALL(Card_FromKind, kind);
        uint32_t type = CALL(Card_Type, id) & 0xffff;
        if (type == TYPE_TRAP) {
            character = 4;
            sound = (CALL(Random_Next, (uint32_t *)ADDR(Rand_Twister)) & 1) + 0x10000052;
        } else if (type == TYPE_SPELL) {
            CALL(BustUp_Play, 4, 0x10000057);
            return;
        }
    }
    CALL(BustUp_Play, character, sound);
}
