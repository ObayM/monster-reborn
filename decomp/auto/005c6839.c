#include "../decomp.h"

typedef struct UnwindEntry {
    int32_t to_state;           /* 0x00 */
    uint32_t action;            /* 0x04 */
} UnwindEntry;

typedef struct FunctionInfo {
    uint32_t magic;             /* 0x00 */
    int32_t state_count;        /* 0x04 */
    UnwindEntry *unwind_map;    /* 0x08 */
} FunctionInfo;

typedef struct FrameNode {
    uint32_t next;              /* 0x00 */
    uint32_t handler;           /* 0x04 */
    int32_t state;              /* 0x08 */
} FrameNode;

/* Runs the frame's unwind actions until it is back at the target state. */
GAME_FN(0x5c6839, CDECLCALL, void, Exception_UnwindToState,
        (FrameNode *frame, uint32_t unused, FunctionInfo *info, int32_t target)) {
    int32_t state = frame->state;

    while (state != target) {
        if (state <= -1 || state >= info->state_count) {
            CALL(Crt_Inconsistency);
        }
        if (info->unwind_map[state].action != 0) {
            CALL_STD(0x5c6d00, info->unwind_map[state].action, frame, 0x103);
        }
        state = info->unwind_map[state].to_state;
    }

    frame->state = state;
}
