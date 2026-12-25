#include "../types/duel.h"

/* card-id event dispatcher: selects an event code and forwards it to BustUp_Play */
GAME_FN(0x402be0, CDECLCALL, uint32_t, BustUp_OnCardActivated, (uint32_t player, int32_t kind)) {
    uint32_t variant = 0;
    uint32_t sound = 0;
    if (player == (~Duel_Seats & 1)) {
        switch (kind) {
        case KIND_MONSTER_REBORN:
        case KIND_CALL_OF_THE_HAUNTED:
        case KIND_THE_SHALLOW_GRAVE:
            sound = 0x10000043 + (CALL(Random_Next, (uint32_t *)ADDR(Rand_Twister)) & 1);
            break;
        case KIND_MIRROR_FORCE:
            variant = 5;
            sound = 0x10000037;
            break;
        case KIND_KUNAI_WITH_CHAIN:
        case KIND_SHIELD_SWORD:
        case KIND_MAGIC_ARM_SHIELD:
        case KIND_GIANT_TRUNADE:
        case KIND_GRAVEROBBER:
        case KIND_GRACEFUL_DICE:
        case KIND_SKULL_DICE:
        case KIND_COPYCAT:
        case KIND_SCAPEGOAT:
            break;
        default: {
            uint32_t card_id = CALL(Card_FromKind, kind);
            uint32_t type = CALL(Card_Type, card_id) & 0xffff;
            if (type == TYPE_TRAP) {
                uint32_t phase = Duel_Phase;
                uint32_t line_count = ((phase & 1) != player && (phase >> 1 & 7) == PHASE_BATTLE) ? 6 : 3;
                uint32_t pick = CALL(Random_Next, (uint32_t *)ADDR(Rand_Twister)) % line_count;
                switch (pick) {
                case 0: variant = 2; sound = 0x10000033; break;
                case 1: sound = 0x10000036; break;
                case 2: variant = 2; sound = 0x10000038; break;
                case 3: variant = 1; sound = 0x10000034; break;
                case 4: variant = 5; sound = 0x10000037; break;
                default: variant = 10; sound = 0x10000039; break;
                }
            } else if (type == TYPE_SPELL) {
                uint32_t spell_id = CALL(Card_FromKind, kind);
                uint32_t icon = CALL(Card_SpellIcon, spell_id);
                variant = 7;
                sound = (uint16_t)icon == 2 ? 0x10000051 : 0x1000003a;
            }
            break;
        }
        }
    }
    return CALL(BustUp_Play, variant, sound);
}
