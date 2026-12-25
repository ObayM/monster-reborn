#include "../types/cursor.h"

/* Asks for a monster type: DNA Surgery picks a type the player has a card of, The Regulation of Tribe
 * takes the type of the other player's best monster */
GAME_FN(0x5a9870, CDECLCALL, uint32_t, Ask_MonsterType, (uint32_t player, uint32_t card_word)) {
    if ((GAME_VAR(uint32_t, ADDR(Question_State)) & 0xfe00u) != 0) {
        Question_Result = Dialog_Answer;
        return 1;
    }

    if (!IS_COMPUTER(player)) {
        CALL(Dialog_SetText, KIND_SKULL_FLAME);
        CALL(Dialog_SetKind, DIALOG_MONSTER_TYPE, 0);
    } else {
        uint16_t kind = (uint16_t)CALL(Card_Kind, card_word);
        uint16_t type = 0;

        if (kind == KIND_DNA_SURGERY) {
            if (CALL(Player_HasKindAnywhere, player, KIND_INSECT_BARRIER) != 0) type = 10;
            if (CALL(Player_HasKindAnywhere, player, KIND_KINETIC_SOLDIER) != 0) type = 15;
            Dialog_Answer = type - 1;
        } else if (kind == KIND_THE_REGULATION_OF_TRIBE) {
            int32_t picked = (int32_t)CALL(Cpu_PickBestMonster, player, 1u - player, -1, 1, 0);

            if (picked >= 0) {
                uint32_t parity = (0xffffffffu - player) & 1u;
                uint32_t offset = (uint32_t)picked * 0x90u + parity * 0xd44u;
                uint32_t word = FIELD(uint16_t, (void *)ADDR(Place_Card), offset) & 0xfffu;
                type = (uint16_t)CALL(Card_Type, word);
            }
            Dialog_Answer = type - 1;
        }
    }

    uint32_t state = GAME_VAR(uint32_t, ADDR(Question_State));
    Question_State = (uint16_t)(((state & 0xfe00u) + 0x200u) ^ (state & 0x1ffu));

    return 0;
}
