#include "../decomp.h"

/* passes the frame's scope state on to the shared frame handler */
GAME_FN(0x5c3355, CDECLCALL, uint32_t, Exception_FrameHandler, (uint32_t *record, uint8_t *frame, uint32_t context)) {
    return CALL(Exception_HandleFrame,
        record,
        FIELD(uint32_t, frame, 0x0c),
        context,
        0,
        FIELD(uint32_t, frame, 0x08),
        FIELD(uint32_t, frame, 0x10),
        frame,
        0);
}
