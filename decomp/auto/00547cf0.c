#include "../decomp.h"

/* Joystick init: probes caps/pos, stores axis thresholds, clears state block */
GAME_FN(0x547cf0, THISCALL, uint32_t, Joystick_Init_547cf0, (uint8_t *self)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t r;
    uint32_t state;
    uint32_t xmin, xmax, ymin, ymax;
    int i;

    FIELD(uint8_t, self, 0x208) = 0;
    if (FIELD(uint32_t, self, 0x224) == 0x13) {
        return 2;
    }
    if (CALL_STD(GAME_VAR(uint32_t, 0x5da324)) == 0) {
        return 1;
    }

    state = FIELD(uint32_t, self, 0x224);
    if (state == 0) {
        r = CALL_STD(GAME_VAR(uint32_t, 0x5da328), 0u, (uint32_t)(frame + 0x1c), 0x194u);
        if (r != 0) goto fail;
        FIELD(uint32_t, self, 0x20c) = 0;
    } else if (state == 1) {
        r = CALL_STD(GAME_VAR(uint32_t, 0x5da328), 1u, (uint32_t)(frame + 0x1c), 0x194u);
        if (r != 0) goto fail;
        FIELD(uint32_t, self, 0x20c) = 1;
    } else if (state == 2) {
        r = CALL_STD(GAME_VAR(uint32_t, 0x5da328), 0u, (uint32_t)(frame + 0x1c), 0x194u);
        if (r == 0) {
            FIELD(uint32_t, self, 0x20c) = 0;
        } else {
            r = CALL_STD(GAME_VAR(uint32_t, 0x5da328), 1u, (uint32_t)(frame + 0x1c), 0x194u);
            if (r != 0) goto fail;
            FIELD(uint32_t, self, 0x20c) = 1;
        }
    } else {
        goto fail;
    }

    xmin = FIELD(uint32_t, frame, 0x40);
    xmax = FIELD(uint32_t, frame, 0x44);
    ymin = FIELD(uint32_t, frame, 0x48);
    ymax = FIELD(uint32_t, frame, 0x4c);
    FIELD(uint32_t, self, 0x214) = (xmax + xmin * 2u) / 3u;
    FIELD(uint32_t, self, 0x218) = (xmin + xmax * 2u) / 3u;
    FIELD(uint32_t, self, 0x21c) = (ymax + ymin * 2u) / 3u;
    FIELD(uint32_t, self, 0x220) = (ymin + ymax * 2u) / 3u;

    r = CALL_STD(GAME_VAR(uint32_t, 0x5da32c), FIELD(uint32_t, self, 0x20c), (uint32_t)(frame + 0x0c));
    if (r != 0) {
        return 2;
    }
    FIELD(uint8_t, self, 0x208) = 1;
    for (i = 0; i < 0x80; i++) {
        FIELD(uint32_t, self, 8 + i * 4) = 0;
    }
    return 0;

fail:
    FIELD(uint32_t, self, 0x224) = 0x13;
    return 2;
}
