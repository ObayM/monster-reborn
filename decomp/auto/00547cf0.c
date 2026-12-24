#include "../decomp.h"

/* Joystick init: probes device caps/position, stores axis thresholds, clears state block */
GAME_FN(0x547cf0, THISCALL, uint32_t, Joystick_Init_547cf0, (uint8_t *self)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t *joycaps = (uint32_t *)(frame + 0x1c);
    uint32_t r;
    uint32_t xmin, xmax, ymin, ymax;

    FIELD(uint8_t, self, 0x208) = 0;
    if (FIELD(uint32_t, self, 0x224) == 0x13) {
        return 2;
    }
    if (CALL_STD(GAME_VAR(uint32_t, 0x5da324)) == 0) {
        return 1;
    }

    switch (FIELD(uint32_t, self, 0x224)) {
    case 0:
        r = CALL_STD(GAME_VAR(uint32_t, 0x5da328), 0,
                     (uint32_t)(frame + 0x1c), 0x194);
        if (r != 0) goto fail;
        FIELD(uint32_t, self, 0x20c) = 0;
        break;
    case 1:
        r = CALL_STD(GAME_VAR(uint32_t, 0x5da328), 1,
                     (uint32_t)(frame + 0x1c), 0x194);
        if (r != 0) goto fail;
        FIELD(uint32_t, self, 0x20c) = 1;
        break;
    case 2:
        r = CALL_STD(GAME_VAR(uint32_t, 0x5da328), 0,
                     (uint32_t)(frame + 0x1c), 0x194);
        if (r == 0) {
            FIELD(uint32_t, self, 0x20c) = 0;
        } else {
            r = CALL_STD(GAME_VAR(uint32_t, 0x5da328), 1,
                         (uint32_t)(frame + 0x1c), 0x194);
            if (r != 0) goto fail;
            FIELD(uint32_t, self, 0x20c) = 1;
        }
        break;
    default:
        goto fail;
    }

    xmin = joycaps[9];
    xmax = joycaps[10];
    ymin = joycaps[11];
    ymax = joycaps[12];

    FIELD(uint32_t, self, 0x214) = (xmax + xmin * 2) / 3;
    FIELD(uint32_t, self, 0x218) = (xmin + xmax * 2) / 3;
    FIELD(uint32_t, self, 0x21c) = (ymax + ymin * 2) / 3;
    FIELD(uint32_t, self, 0x220) = (ymin + ymax * 2) / 3;

    r = CALL_STD(GAME_VAR(uint32_t, 0x5da32c), FIELD(uint32_t, self, 0x20c),
                 (uint32_t)(frame + 0xc));
    if (r != 0) {
        return 2;
    }

    FIELD(uint8_t, self, 0x208) = 1;
    for (uint32_t i = 0; i < 0x80; i++) {
        FIELD(uint32_t, self, 8 + i * 4) = 0;
    }
    return 0;

fail:
    FIELD(uint32_t, self, 0x224) = 0x13;
    return 2;
}
