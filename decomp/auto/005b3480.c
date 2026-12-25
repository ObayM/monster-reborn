#include "../types/duel.h"

/* does one of the played effect's targets point at this card of ours */
static int target_is_here(const Effect *mine, uint32_t target)
{
    return (uint8_t)target == mine->player &&
           (uint8_t)(target >> 8) == mine->place;
}

/* the card being played hits this one, so it may as well be used now */
GAME_FN(0x5b3480, CDECLCALL, uint32_t, Cpu_IsAboutToLose, (const Effect *mine, const Effect *played)) {
    uint32_t kind;
    uint32_t target;
    int i;

    if (played == NULL)
        return 0;

    kind = CALL(Card_Kind, played->id) & 0xffff;

    if (kind > KIND_GRYPHON_WING) {
        if (kind > KIND_DRIVING_SNOW) {
            if (kind != KIND_NOBLEMAN_OF_EXTERMINATION && kind != KIND_BAIT_DOLL)
                return 0;
        } else {
            if (kind >= KIND_GUST)
                goto check_target;
            if (kind == KIND_FINAL_DESTINY)
                return 1;
            if (kind != KIND_MYSTICAL_SPACE_TYPHOON && kind != KIND_DUST_TORNADO)
                return 0;
        }
    } else {
        if (kind >= KIND_HEAVY_STORM)
            return 1;

        if (kind > KIND_TIGER_DRAGON) {
            if (kind == KIND_HARPIES_FEATHER_DUSTER)
                return 1;
            if (kind != KIND_REMOVE_TRAP && kind != KIND_DE_SPELL)
                return 0;
        } else if (kind == KIND_TIGER_DRAGON) {
            for (i = 0; i < 2; i++) {
                target = CALL(Effect_GetTarget, played, i);
                if (target_is_here(mine, target))
                    return 1;
            }
            return 0;
        } else {
            if (kind != KIND_TOY_MAGICIAN && kind != KIND_TRAP_MASTER &&
                kind != KIND_BROTHERHOOD_OF_THE_FIRE_FIST_GORILLA)
                return 0;
        }
    }

check_target:
    target = CALL(Effect_GetTarget, played, 0);
    return target_is_here(mine, target) ? 1 : 0;
}
