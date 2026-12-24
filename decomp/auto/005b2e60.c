#include "../decomp.h"

static uint8_t LookupBit_5b2e60(uint32_t player, uint32_t slot) {
    return ((const uint8_t *)&GAME_VAR(uint8_t, 0x00a55d7a))[slot * 0x90 + player * 0xd44];
}

static uint32_t PositiveNeg_5b2e60(uint32_t x) {
    uint32_t y = 0u - x;
    return (y & 0x80000000u) ? 0u : y;
}

static uint32_t PositiveSelf_5b2e60(uint32_t x) {
    return (x & 0x80000000u) ? 0u : x;
}

/* checks whether a card can be used under the current duel state */
GAME_FN(0x5b2e60, CDECLCALL, uint32_t, sub_5b2e60_5b2e60, (uint8_t *param)) {
    uint16_t flags = FIELD(uint16_t, param, 2);
    if ((flags & 0x0fc0) != 0x04c0) {
        return 0;
    }

    uint32_t cardFlag = flags & 1u;
    uint32_t g = GAME_VAR(uint32_t, 0x00a57840) & 0xffffu;
    uint32_t bit0 = g & 1u;
    uint32_t bit1 = (g >> 1) & 1u;
    uint32_t bits8 = (g >> 8) & 7u;
    uint32_t slot = (g >> 11) & 7u;

    uint32_t stack10 = 0;
    uint32_t uVar9 = 0;

    CALL_CDECL(0x56f690, bit0, bits8);

    if (slot < 5) {
        uint8_t lk = LookupBit_5b2e60(bit1, slot);
        if (lk & 1) {
            CALL_CDECL(0x56f6b0, bit1, slot);
        } else {
            CALL_CDECL(0x56f690, bit1, slot);
        }
    }

    uint32_t id = CALL_CDECL(0x4022e0, (uint32_t)FIELD(uint16_t, param, 0)) & 0xffffu;

    if (id > 0x43a) {
        if (id > 0x587) {
            if (id == 0x5fe) {
                uVar9 = CALL_CDECL(0x56cdc0, cardFlag);
            }
        } else if (id == 0x587) {
            uVar9 = 0xfffffd44u;
        } else if (id == 0x4b3) {
            uVar9 = 400u;
            stack10 = 400u;
        } else if (id == 0x4b4) {
            uVar9 = 0xfffffe70u;
            stack10 = 0xfffffe70u;
        }
    } else if (id == 0x43a) {
        stack10 = 0xfffffe0cu;
    } else if (id == 0x3f7) {
        uVar9 = 500u;
    } else if (id == 0x3f8) {
        stack10 = 500u;
    } else if (id == 0x433) {
        uVar9 = 700u;
    } else if (id == 0x434) {
        stack10 = 700u;
    }

    if (slot >= 5) {
        uint32_t sum = 0;
        for (uint32_t i = 0; i < 5; i++) {
            sum += CALL_CDECL(0x56b730, bit0, i, 1);
        }
        if ((int32_t)sum <= 1) {
            return 0;
        }

        uint32_t id2 = CALL_CDECL(0x4022e0, (uint32_t)FIELD(uint16_t, param, 0)) & 0xffffu;
        if (id2 == 0x4b3) {
            return ((FIELD(uint8_t, param, 2) & 1u) == bit0) ? 1u : 0u;
        }
        if (id2 == 0x4b4) {
            return ((FIELD(uint8_t, param, 2) & 1u) == bit1) ? 1u : 0u;
        }
        return 0;
    }

    if (bit0 == bit1) {
        return 0;
    }
    if ((stack10 | uVar9) == 0) {
        return 0;
    }

    if (cardFlag == bit1) {
        uint8_t lk = LookupBit_5b2e60(cardFlag, slot);
        int32_t first = (int32_t)CALL_CDECL(0x56f690, 1u - cardFlag, bits8);
        int32_t second;
        uint32_t extra;

        if (lk & 1) {
            second = (int32_t)CALL_CDECL(0x56f6b0, cardFlag, slot);
            extra = PositiveNeg_5b2e60(uVar9) + PositiveSelf_5b2e60(stack10);
        } else {
            second = (int32_t)CALL_CDECL(0x56f690, cardFlag, slot);
            extra = PositiveNeg_5b2e60(uVar9) + PositiveSelf_5b2e60(uVar9);
        }

        uint32_t limit = (uint32_t)second + extra;
        if (first > second && first <= (int32_t)limit) {
            return 1;
        }
        return 0;
    } else {
        uint8_t lk = LookupBit_5b2e60(1u - cardFlag, slot);
        int32_t first = (int32_t)CALL_CDECL(0x56f690, cardFlag, bits8);
        int32_t second;
        uint32_t extra;

        if (lk & 1) {
            second = (int32_t)CALL_CDECL(0x56f6b0, 1u - cardFlag, slot);
            extra = PositiveNeg_5b2e60(stack10) + PositiveSelf_5b2e60(uVar9);
        } else {
            second = (int32_t)CALL_CDECL(0x56f690, 1u - cardFlag, slot);
            extra = PositiveNeg_5b2e60(uVar9) + PositiveSelf_5b2e60(uVar9);
        }

        uint32_t limit = (uint32_t)second + extra;
        if (first <= second && first > (int32_t)limit) {
            return 1;
        }
        return 0;
    }
}
