#include "../cards.h"
#include "../types/cursor.h"

GAME_FN(0x596910, CDECLCALL, int, Ask_NewAttackTarget, (Effect *effect))
{
    switch (ASKED) {
    case 0:
        effect->flags &= 0x1fff;
        if (!CALL(Effect_CountTargets, effect)) return -1;
        if (COMPUTER(OWNER(effect))) {
            int target_player = (KIND(EFFECT_ID(effect)) == KIND_ANCIENT_LAMP) ^ OWNER(effect);
            int place = CALL(Cpu_PickBestMonster, OWNER(effect), target_player, -1, 1, 0);
            if (place < 0 || !CALL(Effect_IsTarget, effect, target_player, place))
                place = CALL(Cpu_PickBestMonster, OWNER(effect), target_player, place, 1, 0);
            if (place >= 0 && CALL(Effect_IsTarget, effect, target_player, place)) {
                CALL(Effect_AddTarget, effect, target_player, place);
                return 1;
            }
        }
        switch (KIND(EFFECT_ID(effect))) {
        case KIND_ANCIENT_LAMP:
            if (COMPUTER(OWNER(effect)))
                ANSWER = 1;
            else {
                SHOW_NAME(0x100, 0xe2, EFFECT_ID(effect));
                YES_OR_NO(1, 0);
            }
            break;
        case KIND_SHIFT:
        case KIND_MAGICIANS_VALKYRIA:
            if (!COMPUTER(OWNER(effect))) SHOW(0xf);
            ANSWER = 1;
            break;
        }
        ASK_STEP(ASKED + 1);
        return 0;
    case 1:
        if (!ANSWER) return -1;
        int player;
        int place;
        if (COMPUTER(OWNER(effect))) {
            player = CALL(Rand_Range, 2);
            place = CALL(Rand_Range, 5);
        } else {
            CALL(Hint_WrongTarget);
            if (CANCELLED) {
                ASK_STEP(ASKED - 1);
                return 0;
            }
            if (!CALL(Cursor_IsOnCard)) return 0;
            player = CURSOR.now.player;
            place = CURSOR.now.index;
        }
        return CALL(Effect_IsTarget, effect, player, place) && CALL(Ask_ConfirmTarget, effect, player, place);
    }
    return 1;
}
