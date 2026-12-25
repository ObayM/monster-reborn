#include "../types/crt_thread.h"

typedef struct FrameNode {
    uint32_t next;              /* 0x00 */
    uint32_t handler;           /* 0x04 */
    int32_t state;              /* 0x08 */
} FrameNode;

typedef struct FunctionInfo {
    uint32_t magic;             /* 0x00 */
    int32_t state_count;        /* 0x04 */
} FunctionInfo;

typedef struct TryBlock {
    int32_t low_state;          /* 0x00 */
    int32_t high_state;         /* 0x04 */
    int32_t catch_high_state;   /* 0x08 */
    int32_t handler_count;      /* 0x0c */
    uint32_t handlers;          /* 0x10  0x10 bytes each */
} TryBlock;

/* Looks for a catch clause that takes this exception in the current function, and runs it. */
GAME_FN(0x5c657f, CDECLCALL, void, Exception_FindCatch,
        (uint8_t *record, uint32_t frame, uint32_t context, uint32_t dispatcher,
         uint32_t info, uint32_t destruct, uint32_t depth, uint32_t outer_frame))
{
    uint32_t rethrown = ORIG_STACK(uint32_t, 0x10) & 0xffffff00u;
    uint32_t end = ORIG_STACK(uint32_t, 0x0c);
    uint32_t index = ORIG_STACK(uint32_t, 0x20);
    int32_t state = ((FrameNode *)frame)->state;

    if (state < -1 || state >= ((FunctionInfo *)info)->state_count)
        CALL(Crt_Inconsistency);

    if (FIELD(uint32_t, record, 0x00) != 0xe06d7363)
        goto not_cpp;

    /* a rethrow carries no throw info of its own: the real record sits in the per-thread data */
    if (FIELD(uint32_t, record, 0x10) == 3 &&
        FIELD(uint32_t, record, 0x14) == 0x19930520 &&
        FIELD(uint32_t, record, 0x1c) == 0) {
        CrtThread *thread;

        thread = (CrtThread *)CALL(Crt_GetPtd);
        if (FIELD(uint32_t, thread, 0x6c) == 0)
            return;

        thread = (CrtThread *)CALL(Crt_GetPtd);
        record = (uint8_t *)FIELD(uint32_t, thread, 0x6c);
        thread = (CrtThread *)CALL(Crt_GetPtd);
        context = FIELD(uint32_t, thread, 0x70);
        rethrown |= 1;

        if (CALL(Memory_IsReadable, record, 1) == 0)
            CALL(Crt_Inconsistency);

        if (FIELD(uint32_t, record, 0x00) != 0xe06d7363)
            goto not_cpp;

        if (FIELD(uint32_t, record, 0x10) == 3 &&
            FIELD(uint32_t, record, 0x14) == 0x19930520 &&
            FIELD(uint32_t, record, 0x1c) == 0)
            CALL(Crt_Inconsistency);
    }

    if (FIELD(uint32_t, record, 0x00) != 0xe06d7363 ||
        FIELD(uint32_t, record, 0x10) != 3 ||
        FIELD(uint32_t, record, 0x14) != 0x19930520)
        goto not_cpp;

    TryBlock *block = (TryBlock *)CALL(Exception_GetTryRange, info, depth, state, &index, &end);

    while (index < end) {
        if (block->low_state <= state && state <= block->high_state) {
            uint32_t handler = block->handlers;
            int32_t handlers_left = block->handler_count;

            while (handlers_left > 0) {
                uint32_t throw_info = FIELD(uint32_t, record, 0x1c);
                uint32_t catch_list = FIELD(uint32_t, throw_info, 0x0c);
                uint32_t type_entry = catch_list + 4u;
                int32_t types_left = (int32_t)FIELD(uint32_t, catch_list, 0x00);

                while (types_left > 0) {
                    uint32_t type = FIELD(uint32_t, type_entry, 0x00);
                    if (CALL(Exception_TypeMatches, handler, type,
                             FIELD(uint32_t, record, 0x1c)) != 0) {
                        CALL(Exception_CatchException, record, frame, context, dispatcher, info, handler, type, block,
                             depth, outer_frame, rethrown);
                        goto next_record;
                    }
                    types_left--;
                    type_entry += 4u;
                }

                handlers_left--;
                handler += 0x10u;
            }
        }

    next_record:
        index++;
        block++;
    }

    if ((uint8_t)destruct != 0)
        CALL(Obj_RunCleanup, record, 1);
    return;

not_cpp:
    if ((uint8_t)destruct != 0) {
        CALL(Crt_Terminate);
        return;
    }

    CALL(Exception_FindCatchForOsError, record, frame, context, dispatcher, info, state, depth, outer_frame);
}
