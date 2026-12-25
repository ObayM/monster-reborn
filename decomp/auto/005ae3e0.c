#include "../types/duel.h"

/* whether the computer holds this card back instead of playing it */
GAME_FN(0x5ae3e0, CDECLCALL, uint32_t, Cpu_ShouldKeep, (uint32_t player, int32_t advantage, uint32_t card)) {
    uint32_t id = card & 0xffff;

    /* the five pieces of Exodia are never played */
    if (id >= KIND_RIGHT_LEG_OF_THE_FORBIDDEN_ONE && id <= KIND_EXODIA_THE_FORBIDDEN_ONE) return 1;

    if (advantage > 0) {
        if (id > KIND_MONSTER_REBORN) {
            switch (id) {
            case KIND_POT_OF_GREED: case KIND_CHANGE_OF_HEART: case KIND_MAGIC_JAMMER:
            case KIND_SEVEN_TOOLS_OF_THE_BANDIT: case KIND_MIRROR_FORCE: case KIND_HEAVY_STORM:
            case KIND_SNATCH_STEAL:
                return 1;
            case KIND_CYBER_JAR:
                if ((int32_t)CALL(Cpu_CompareFields, player) > 0) return 1;
                break;
            default:
                break;
            }
        } else if (id == KIND_MONSTER_REBORN) {
            return 1;
        } else if (id > KIND_WITCH_OF_THE_BLACK_FOREST) {
            if (id == KIND_HARPIES_FEATHER_DUSTER || id == KIND_RELINQUISHED || id == KIND_TOON_WORLD) return 1;
        } else if (id == KIND_WITCH_OF_THE_BLACK_FOREST) {
            if (advantage == 1) return 1;
        } else if (id > KIND_RAIGEKI) {
            if (id == KIND_SWORDS_OF_REVEALING_LIGHT) return 1;
        } else if (id >= KIND_DARK_HOLE) {
            return 1;
        } else if (id == KIND_SANGAN) {
            if (advantage == 1) return 1;
        }
    }

    if (advantage < 2) return 0;

    if (id < KIND_THE_CLAW_OF_HERMOS) {
        if (id == KIND_MAGICIAN_OF_FAITH) return CALL(Grave_CountType, player, TYPE_SPELL) == 0;
        if (id > KIND_TRAP_MASTER) {
            switch (id) {
            case KIND_BOWGANIAN:
                return CALL(Field_CountSetReady, 1 - player, 0) == 0;
            case KIND_GEAR_GOLEM_THE_MOVING_FORTRESS: case KIND_WATTGIRAFFE:
            case KIND_SONIC_SHOOTER: case KIND_JINZO_RETURNER:
                return CALL(Field_CountActiveBoth, KIND_GRAVITY_BIND) == 0;
            default:
                return 0;
            }
        }
        if (id == KIND_TRAP_MASTER) return CALL(Field_CountSetReady, 1 - player, 0) == 0;
        switch (id) {
        case KIND_TIME_WIZARD:
            return (int32_t)CALL(Cpu_CompareFields, player) > 0;
        case KIND_DRAGON_PIPER: {
            uint32_t foe = 1 - player;
            if (CALL(Field_CountActive, foe, KIND_DRAGON_CAPTURE_JAR) != 0) return 0;
            int32_t in_hand = (int32_t)CALL(Hand_CountKind, foe, KIND_DRAGON_CAPTURE_JAR);
            int32_t in_grave = (int32_t)CALL(Grave_CountKind, foe, KIND_DRAGON_CAPTURE_JAR);
            return in_hand + in_grave > 0;
        }
        case KIND_KURIBOH:
            return 1;
        case KIND_MASK_OF_DARKNESS:
            return CALL(Grave_CountType, player, TYPE_TRAP) == 0;
        default:
            return 0;
        }
    } else {
        if (id > KIND_COPYCAT) {
            if (id != KIND_THE_LEGENDARY_FISHERMAN && id != KIND_DIVINE_DRAGON_AQUABIZARRE) {
                if (id == KIND_ARCANA_FORCE_XIV_THE_TEMPERANCE) return 1;
                return 0;
            }
            if (CALL(Terrain_Is, KIND_UMI) != 0) return 0;
            int32_t in_hand = (int32_t)CALL(Hand_CountKind, player, KIND_UMI);
            int32_t in_grave = (int32_t)CALL(Grave_CountKind, player, KIND_UMI);
            if (in_hand + in_grave < 1) return 0;
            return 1;
        }
        if (id == KIND_COPYCAT) return CALL(Field_CountMonstersIf, 1 - player, 1, 0) == 0;
        switch (id) {
        case KIND_SUBMARINEROID: case KIND_GOBLIN_BLACK_OPS:
            return CALL(Field_CountActiveBoth, KIND_GRAVITY_BIND) == 0;
        case KIND_WEATHER_REPORT: {
            uint32_t foe = 1 - player;
            if (CALL(Field_CountActive, foe, KIND_SWORDS_OF_REVEALING_LIGHT) != 0) return 0;
            int32_t in_hand = (int32_t)CALL(Hand_CountKind, foe, KIND_SWORDS_OF_REVEALING_LIGHT);
            int32_t in_grave = (int32_t)CALL(Grave_CountKind, foe, KIND_SWORDS_OF_REVEALING_LIGHT);
            return in_hand + in_grave > 0;
        }
        case KIND_TIGER_DRAGON:
            return CALL(Field_CountSetReady, 1 - player, 0) == 0;
        default:
            return 0;
        }
    }
}
