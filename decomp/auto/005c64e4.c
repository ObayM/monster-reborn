#include "../decomp.h"

/* the part of an NT EXCEPTION_RECORD that this handler looks at */
typedef struct ExceptionRecord {
    uint32_t code;             /* 0x00 */
    uint32_t flags;            /* 0x04 */
    uint32_t next;             /* 0x08 */
    uint32_t address;          /* 0x0c */
    uint32_t count;            /* 0x10 */
    uint32_t info[15];         /* 0x14  the thrown object's ThrowInfo sits in info[2] */
} ExceptionRecord;

/* the part of a thrown exception's ThrowInfo that this handler looks at */
typedef struct ThrowInfo {
    uint32_t attributes;       /* 0x00 */
    uint32_t unwind_fn;        /* 0x04 */
    uint32_t handler;          /* 0x08  function the dispatcher hands the frame to */
} ThrowInfo;

/* exception handling filter/cleanup helper (MSVC 6 style), dispatches to handler tables */
GAME_FN(0x5c64e4, CDECLCALL, uint32_t, Exception_HandleFrame,
        (ExceptionRecord *record, uint32_t frame, uint32_t context, uint32_t dispatcher,
         uint32_t *scope_table, uint32_t frame_ptr, uint32_t val_ptr, uint32_t cleanup_flag))
{
    if (scope_table[0] != 0x19930520u) {
        CALL(Crt_Inconsistency);
    }
    if (record->flags & 0x66) {
        /* unwinding: walk back to state -1 while this frame still sits in a state */
        if (scope_table[1] != 0 && frame_ptr == 0) {
            CALL(Exception_UnwindToState, frame, dispatcher, scope_table, -1);
        }
    } else if (scope_table[3] != 0) {
        if (record->code == 0xe06d7363u && record->info[0] > 0x19930520u) {
            ThrowInfo *throw_info = (ThrowInfo *)(uintptr_t)record->info[2];
            if (throw_info->handler != 0) {
                return CALL_CDECL(throw_info->handler, record, frame, context, dispatcher,
                                  scope_table, frame_ptr, val_ptr, cleanup_flag & 0xff);
            }
        }
        CALL(Exception_FindCatch, record, frame, context, dispatcher, scope_table,
             cleanup_flag, frame_ptr, val_ptr);
    }
    return 1;
}
