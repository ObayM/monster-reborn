#include "../cards.h"

/* a healing card's effect: how many life points it gives depends on which card it is */
GAME_FN(0x584d00, CDECLCALL, uint16_t, Run_GainLife, (Effect *effect)) {
    if (effect->negated) return (uint32_t)(uintptr_t)effect & 0xffff0000;

    uint32_t player = effect->targets[0] & 1;
    uint16_t kind = KIND(effect->id);
    uint32_t amount = 0;

    if (kind == KIND_BLUE_MEDICINE) {
        amount = 400;
    } else if (kind >= KIND_MOOYAN_CURRY && kind <= KIND_DIAN_KETO_THE_CURE_MASTER) {
        switch (kind - KIND_MOOYAN_CURRY) {
        case 0: amount = 200; break;
        case 1: amount = 500; break;
        case 2: amount = 600; break;
        case 3: amount = 800; break;
        case 4: amount = 1000; break;
        }
    }
    return CALL(Player_GainLife, player, amount) & 0xffff0000;
}
