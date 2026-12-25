#include "../decomp.h"

/* step one state machine phase for an entity and update its selection/save data */
GAME_FN(0x595ac0, CDECLCALL, uint32_t, sub_595ac0, (uint16_t *param_1)) {
    uint16_t state = GAME_VAR(uint16_t, Ask_TargetStep);
    uint32_t uVar4 = ((((uint8_t *)param_1)[2] & 1u) ^ (uint32_t)(state >> 8));
    uint32_t phase = (uint32_t)(state & 0xffu);
    uint32_t tmp;

    switch (phase) {
    case 0:
        param_1[2] = (uint16_t)(param_1[2] & 0x1fff);
        GAME_VAR(uint16_t, Ask_TargetStep) = (uint16_t)(GAME_VAR(uint16_t, Ask_TargetStep) & 0xff);
        break;

    case 1:
        if (CALL(Field_CountFreeZones, uVar4) != 0 &&
            CALL(Player_CanSpecialSummon, uVar4) != 0) {
            tmp = CALL(Card_Kind, (uint32_t)*param_1);
            if (CALL(Selection_Build, uVar4, tmp, (uint32_t)(((uint16_t)param_1[2] & 0x1fe0) >> 5)) != 0) {
                CALL(Question_SummonFromGrave,
                           uVar4,
                           (uint32_t)*param_1,
                           (uint32_t)(((uint16_t)param_1[2] & 0x1fe0) >> 5));
                GAME_VAR(uint8_t, Ask_TargetStep) =
                    (uint8_t)(GAME_VAR(uint8_t, Ask_TargetStep) + 1u);
                return 0;
            }
        }
        GAME_VAR(uint32_t, Question_Result2) =
            GAME_VAR(uint32_t, Question_Result2) & 0xffff0000u;
        GAME_VAR(uint16_t, Question_Result) = 0;
        GAME_VAR(uint8_t, Ask_TargetStep) =
            (uint8_t)(GAME_VAR(uint8_t, Ask_TargetStep) + 2u);
        return 0;

    case 2: {
        uint32_t flag = (uVar4 != 0) ? 0x8000u : 0u;
        uint32_t g22 = GAME_VAR(uint16_t, Question_Result);
        uint32_t g24 = GAME_VAR(uint32_t, Question_Result2);

        tmp = CALL(Card_Kind, g22 & 0xfffu);
        CALL(Event_Post, flag | 0xdfu, tmp, ((g22 & 0x1000u) >> 0xc) +
                             ((((g24 & 0xffffu) >> 8) & 0x7fu) * 2u), 0);
        CALL(Event_Post, flag | 8u, uVar4, 0xeu, 0);
        break;
    }

    case 3: {
        uint32_t oldword, byteB, tmp4, tmp3, delta;

        param_1[uVar4 * 2u + 3u] = GAME_VAR(uint16_t, Question_Result);
        param_1[uVar4 * 2u + 4u] = GAME_VAR(uint16_t, Question_Result2);
        param_1[2] = (uint16_t)((param_1[2] & 0x1fff) | 0x8000);

        oldword = GAME_VAR(uint16_t, Ask_TargetStep);
        tmp4 = (oldword & 0xff00u) + 0x100u;
        byteB = (uint32_t)GAME_VAR(uint8_t, Ask_TargetStep);
        tmp3 = tmp4 ^ byteB;

        if ((tmp3 & 0xff00u) < 0x200u) {
            GAME_VAR(uint16_t, Ask_TargetStep) =
                (uint16_t)((((tmp4 >> 8) & 0xffu) << 8) | 1u);
            return 0;
        }

        delta = ((byteB + 1u) ^ byteB) & 0xffu;
        GAME_VAR(uint16_t, Ask_TargetStep) =
            (uint16_t)((uint16_t)tmp3 ^ (uint16_t)delta);
        return 0;
    }

    default:
        return 1;
    }

    GAME_VAR(uint8_t, Ask_TargetStep) =
        (uint8_t)(GAME_VAR(uint8_t, Ask_TargetStep) + 1u);
    return 0;
}
