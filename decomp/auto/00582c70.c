#include "../decomp.h"

/* Checks a card/parameter condition and queries the player's card state */
GAME_FN(0x582c70, CDECLCALL, int32_t, sub_582c70, (uint8_t *param1, uint8_t *param2, int32_t param3)) {
    uint16_t cx;
    uint32_t uVar2;
    uint32_t uVar3;
    uint32_t uVar4;
    uint32_t index;
    int32_t result;

    if (param3 != 0) {
        return 0;
    }

    if (param2 != NULL && FIELD(uint16_t, param2, 0x00) == FIELD(uint16_t, param1, 0x00)) {
        return 0;
    }

    cx = FIELD(uint16_t, param1, 0x02);
    if ((cx & 0xfc0u) != 0x480u) {
        return 0;
    }

    uVar2 = (uint32_t)(cx & 1u);
    uVar3 = (uint32_t)FIELD(uint8_t, param1, 0x12);
    uVar4 = (uint32_t)FIELD(uint8_t, param1, 0x13);
    if ((uint32_t)FIELD(uint8_t, param1, 0x10) != 1u - uVar2) {
        return 0;
    }
    if (uVar3 != uVar2) {
        return 0;
    }
    if ((int32_t)uVar4 > 4) {
        return 0;
    }

    index = uVar4 * 144u + ((uVar3 & 1u) * 3396u);
    if ((FIELD(uint32_t, (uint8_t *)Place_Card, index) & 0xfffu) == 0u) {
        return 0;
    }

    result = (int32_t)CALL(Field_CountActiveExcept, uVar3, 0x57d, uVar4);
    if (result <= 0) {
        return 0;
    }
    return 1;
}
