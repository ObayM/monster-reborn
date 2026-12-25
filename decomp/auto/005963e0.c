#include "../cards.h"

/* the computer's pick, or the first valid target if it has none */
static uint32_t choose_target(Effect *effect, uint32_t of_opponent, int32_t picked)
{
    if (picked < 0) {
        for (picked = 0; picked < 5; picked++) {
            if (CALL(Effect_IsTarget, effect, of_opponent ? 1 - OWNER(effect) : OWNER(effect), picked))
                break;
        }
    }
    return picked;
}

GAME_FN(0x5963e0, CDECLCALL, uint32_t, Ask_MysticBox, (Effect *effect, uint32_t link))
{
    switch (ASKED) {
    case 0:
        effect->target_count = 0;
        if (!CALL(CanUse_MysticBox, effect, link, 0)) return 1;
        if (!COMPUTER(OWNER(effect))) {
            SHOW(0x94);
            break;
        }
        {
            uint32_t picked = choose_target(effect, 1, CALL(Cpu_PickTarget, effect, 1 - OWNER(effect), 1, 1, -1));
            CALL(Effect_AddTarget, effect, 1 - OWNER(effect), picked);
            picked = choose_target(effect, 0, CALL(Cpu_PickTarget, effect, OWNER(effect), -1, -1, -1));
            CALL(Effect_AddTarget, effect, OWNER(effect), picked);
        }
        return 1;
    case 1:
    case 3: {
        if (CANCELLED) {
            ASK_STEP(ASKED - 1);
            return 0;
        }
        uint32_t allowed = ASKED == 1 ? 0xf00000 : 0xf0;
        CALL(Hint_WrongTarget);
        if (!CALL(Pick_ClickedOn, allowed)) return 0;
        uint32_t picked = Cursor_Place + Cursor_Index;
        uint32_t player = Cursor_Player;
        if (!CALL(Effect_IsTarget, effect, player, picked) || !CALL(Ask_ConfirmTarget, effect, player, picked))
            return 0;
        break;
    }
    case 2:
        SHOW(0x95);
        break;
    default:
        return 1;
    }
    ASK_STEP(ASKED + 1);
    return 0;
}
