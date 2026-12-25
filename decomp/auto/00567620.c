#include "../types/duel.h"

/* whether this monster has an effect that triggers when it is flipped face up */
GAME_FN(0x567620, CDECLCALL, uint32_t, Card_HasFlipEffect, (uint32_t card, int32_t option)) {
    uint16_t kind = (uint16_t)CALL(Card_Kind, card);

    if (kind > KIND_HIROS_SHADOW_SCOUT) {
        if (kind > KIND_RIGRAS_LEEVER) {
            switch (kind) {
            case KIND_GRAVEKEEPERS_SPY:
            case KIND_BITE_SHOES:
            case KIND_BROTHERHOOD_OF_THE_FIRE_FIST_BEAR:
            case KIND_4_STARRED_LADYBUG_OF_DOOM:
            case KIND_LADY_ASSAILANT_OF_FLAMES:
            case KIND_FIRE_SORCERER:
            case KIND_SUMMONER_OF_ILLUSIONS:
            case KIND_TORNADO_BIRD:
            case KIND_WROUGHTWEILER:
                return 1;
            default:
                return 0;
            }
        }
        if (kind >= KIND_SLATE_WARRIOR)     /* 0x4e6 to 0x4e8, 0x4e7 has no kind name */
            return 1;
        if (kind <= KIND_THE_STERN_MYSTIC) {
            if (kind == KIND_THE_STERN_MYSTIC)
                return 1;
            switch (kind) {
            case KIND_MUTANT_MINDMASTER:
                return option != 1;
            case KIND_DARK_EYES_ILLUSIONIST:
            case KIND_JIGEN_BAKUDAN:
            case KIND_PARASITE_PARACIDE:
                return 1;
            default:
                return 0;
            }
        }
        if (kind == KIND_CYBER_JAR || kind == KIND_SPEAR_CRETIN || kind == KIND_MORPHING_JAR_2)
            return 1;
        return 0;
    }
    if (kind == KIND_HIROS_SHADOW_SCOUT)
        return 1;
    if (kind > KIND_BROTHERHOOD_OF_THE_FIRE_FIST_GORILLA) {
        switch (kind) {
        case KIND_NEEDLE_BALL:
        case KIND_OLD_VINDICTIVE_MAGICIAN:
        case KIND_SKELENGEL:
        case KIND_EVILSWARM_HRAESVELG:
        case KIND_NEEDLE_WORM:
        case KIND_WEATHER_REPORT:
        case KIND_TIGER_DRAGON:
        case KIND_MORPHING_JAR:
        case KIND_PENGUIN_SOLDIER:
            return 1;
        default:
            return 0;
        }
    }
    if (kind == KIND_BROTHERHOOD_OF_THE_FIRE_FIST_GORILLA)
        return 1;
    if (kind > KIND_TRAP_MASTER) {
        if (kind == KIND_BOWGANIAN || kind == KIND_MAGICIAN_OF_FAITH || kind == KIND_THE_IMMORTAL_OF_THUNDER)
            return 1;
        return 0;
    }
    if (kind == KIND_TRAP_MASTER)
        return 1;
    switch (kind) {
    case KIND_DRAGON_PIPER:
    case KIND_CASTLE_OF_DARK_ILLUSIONS:
    case KIND_TOY_MAGICIAN:
    case KIND_MASK_OF_DARKNESS:
    case KIND_BIG_EYE:
        return 1;
    default:
        return 0;
    }
}
