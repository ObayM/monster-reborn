#include "../cards.h"
#include "../types/cursor.h"

GAME_FN(0x593a20, CDECLCALL, uint32_t, Ask_EquipTarget, (Effect *effect, uint32_t arg)) {
    if (effect->part == 2 || !CALL(Effect_CountTargets, effect)) return 1;
    if (IS_COMPUTER(effect->player)) return CALL(Cpu_AskTarget, effect, arg, 300);
    if (!ASKED) {
        if (KIND(effect->id) == KIND_MASKED_BEAST_DES_GARDIUS)
            SHOW_NAME(0x100, 0x43, CALL(Card_FromKind, KIND_THE_MASK_OF_REMNANTS));
        else
            SHOW(0x65);
        effect->target_count = 0;
        ASK_STEP(ASKED + 1);
        return 0;
    }
    if (CANCELLED) {
        ASK_STEP(ASKED - 1);
        return 0;
    }

    CALL(Hint_WrongTarget);
    if (!CALL(Pick_ClickedOn, 0xe000e0)) return 0;
    uint32_t player = CURSOR.now.player;
    uint32_t place = CURSOR.now.place + CURSOR.now.index;
    if (!CALL(Target_Equip, effect, TABLE_SPOT(player & 0xff, place & 0xff))) return 0;
    return CALL(Ask_ConfirmTarget, effect, player, place) != 0;
}
