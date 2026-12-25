#include "../cards.h"

/* equip cards and the traps that work like one */
GAME_FN(0x567b00, CDECLCALL, uint32_t, Card_StaysOnMonster, (uint32_t id))
{
    switch (KIND(id)) {
    case KIND_LEGENDARY_SWORD ... KIND_CYBER_SHIELD:
    case KIND_MYSTICAL_MOON:
    case KIND_MALEVOLENT_NUZZLER ... KIND_POWER_OF_KAISHIN:
    case KIND_KUNAI_WITH_CHAIN:
    case KIND_LEVEL_UP:
    case KIND_SALAMANDRA:
    case KIND_MEGAMORPH:
    case KIND_METALMORPH:
    case KIND_BRIGHT_CASTLE:
    case KIND_7_COMPLETED:
    case KIND_BURNING_SPEAR:
    case KIND_GUST_FAN:
    case KIND_SWORD_OF_DEEP_SEATED:
    case KIND_GERM_INFECTION:
    case KIND_PARALYZING_POTION:
    case KIND_RING_OF_MAGNETISM:
    case KIND_STIM_PACK:
    case KIND_SNATCH_STEAL:
    case KIND_SWORD_OF_DRAGONS_SOUL:
    case KIND_FAIRY_METEOR_CRUSH:
    case KIND_NIGHTMARE_WHEEL:
    case KIND_MASK_OF_BRUTALITY:
    case KIND_LIGHTNING_BLADE:
    case KIND_SCROLL_OF_BEWITCHMENT ... KIND_MAGE_POWER:
    case KIND_CYCLON_LASER:
    case KIND_EKIBYO_DRAKMORD:
    case KIND_DRAGONIC_ATTACK:
        return 1;
    }
    return 0;
}
