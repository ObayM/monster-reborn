/* C++ exception handling */
#include "../types/crt_thread.h"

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

/* dispatches an object and its two-word context through a per-thread function pointer */
GAME_FN(0x5c337a, CDECLCALL, uint32_t, Exception_CallTranslator,
        (uint32_t *object, uint32_t unused1, uint32_t context, uint32_t unused2, uint32_t unused3,
         uint32_t unused4, uint32_t unused5)) {
    uint32_t ctx[2];
    uint32_t *ptd;
    uint32_t vtable;

    ctx[0] = (uint32_t)object;
    ctx[1] = context;
    vtable = *object;
    ptd = (uint32_t *)CALL(Crt_GetPtd);
    CALL_CDECL(FIELD(uint32_t, ptd, 0x68), vtable, (uint32_t)ctx);
    return 0;
}

typedef struct TryBlock {
    int32_t low_state;          /* 0x00 */
    int32_t high_state;         /* 0x04 */
    int32_t catch_high_state;   /* 0x08 */
    int32_t handler_count;      /* 0x0c */
    uint32_t handlers;          /* 0x10 */
} TryBlock;

typedef struct FunctionInfo {
    uint32_t magic;             /* 0x00 */
    int32_t state_count;        /* 0x04 */
    uint32_t unwind_map;        /* 0x08 */
    uint32_t try_count;         /* 0x0c */
    TryBlock *tries;            /* 0x10 */
} FunctionInfo;

/* Finds the range of try blocks to search for a catch at this depth and state. */
GAME_FN(0x5c34a5, CDECLCALL, uint32_t, Exception_GetTryRange,
        (FunctionInfo *info, int32_t depth, int32_t state, uint32_t *start, uint32_t *end)) {
    uint32_t count = info->try_count;
    TryBlock *tries = info->tries;
    uint32_t index = count;
    uint32_t last = count;
    uint32_t range_end = count;

    if (depth >= 0) {
        do {
            if (index == 0xffffffff) {
                CALL(Crt_Inconsistency);
            }
            index--;
            TryBlock *block = (TryBlock *)((uint32_t)tries + index * 0x14u);
            int found = 0;
            if (block->high_state < state) {
                if (state <= block->catch_high_state) {
                    found = 1;
                }
            }
            if (!found && index == 0xffffffff) {
                found = 1;
            }
            if (found) {
                range_end = last;
                depth--;
                last = index;
            }
        } while (depth >= 0);
    }

    index++;
    *start = index;
    *end = range_end;
    if (range_end > count || index > range_end) {
        CALL(Crt_Inconsistency);
    }
    return (uint32_t)tries + index * 0x14u;
}

/* the runtime's handler while it unwinds: a second unwind takes over from the first */
GAME_FN(0x5c3540, CDECLCALL, uint32_t, Exception_UnwindNested, (uint8_t *record, uint32_t frame, uint32_t context, uint32_t *dispatcher)) {
    if (!(FIELD(uint32_t, record, 4) & 6)) return 1;
    *dispatcher = frame;
    return 3;
}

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

typedef struct FrameNode {
    uint32_t next;              /* 0x00 */
    uint32_t handler;           /* 0x04 */
    int32_t state;              /* 0x08 */
} FrameNode;

typedef struct FindCatch_FunctionInfo {
    uint32_t magic;             /* 0x00 */
    int32_t state_count;        /* 0x04 */
} FindCatch_FunctionInfo;

/* Looks for a catch clause that takes this exception in the current function, and runs it. */
GAME_FN(0x5c657f, CDECLCALL, void, Exception_FindCatch,
        (uint8_t *record, uint32_t frame, uint32_t context, uint32_t dispatcher,
         uint32_t info, uint32_t destruct, uint32_t depth, uint32_t outer_frame))
{
    uint32_t rethrown = ORIG_STACK(uint32_t, 0x10) & 0xffffff00u;
    uint32_t end = ORIG_STACK(uint32_t, 0x0c);
    uint32_t index = ORIG_STACK(uint32_t, 0x20);
    int32_t state = ((FrameNode *)frame)->state;

    if (state < -1 || state >= ((FindCatch_FunctionInfo *)info)->state_count)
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

/* iterates matching range records and invokes the handler for entries whose flag is clear */
typedef struct RangeRecord {
    int32_t lo;       /* 0x00 */
    int32_t hi;       /* 0x04 */
    uint32_t field_08;/* 0x08 */
    uint32_t index;   /* 0x0c */
    uint32_t base;    /* 0x10 */
} RangeRecord;
_Static_assert(offsetof(RangeRecord, lo) == 0x00 &&
               offsetof(RangeRecord, hi) == 0x04 &&
               offsetof(RangeRecord, field_08) == 0x08 &&
               offsetof(RangeRecord, index) == 0x0c &&
               offsetof(RangeRecord, base) == 0x10 &&
               sizeof(RangeRecord) == 0x14, "RangeRecord");

GAME_FN(0x5c6732, CDECLCALL, uint32_t, Exception_FindCatchForOsError, (uint32_t p1, uint32_t p2, uint32_t p3,
                                                   uint32_t p4, uint32_t p5, int32_t p6,
                                                   uint32_t p7, uint32_t p8)) {
    uint8_t *ptd = (uint8_t *)CALL(Crt_GetPtd);
    uint32_t start, end;

    if (FIELD(uint32_t, ptd, 0x68) != 0) {
        uint32_t result = CALL(Exception_CallTranslator, p1, p2, p3, p4, p5, p7, p8);
        if (result != 0)
            return result;
    }

    RangeRecord *record = (RangeRecord *)CALL(Exception_GetTryRange, p5, p7, (uint32_t)p6, &start, &end);
    for (; start < end; start++, record++) {
        if (record->lo <= p6 && p6 <= record->hi) {
            uint32_t handler = (record->index << 4) + record->base;
            uint32_t catch_type = *(uint32_t *)(handler - 0xc);
            if (catch_type == 0 || *(uint8_t *)(catch_type + 8) == 0) {
                CALL(Exception_CatchException,
                     p1, p2, p3, p4, p5, handler - 0x10, 0, (uint32_t)record, p7, p8, 1);
            }
        }
    }
    return start;
}

/* checks whether the type of thrown matches the one caught, honouring their flags and the required qualifiers */
GAME_FN(0x5c67dc, CDECLCALL, uint32_t, Exception_TypeMatches, (const uint8_t *thrown, const uint8_t *caught,
                                                   const uint8_t *required)) {
    uint8_t *thrown_type = FIELD(uint8_t *, thrown, 4);
    if (thrown_type == NULL || thrown_type[8] == 0)
        return 1;

    uint8_t *caught_type = FIELD(uint8_t *, caught, 4);
    if (thrown_type != caught_type && CALL(Crt_StrCmp, thrown_type + 8, caught_type + 8) != 0)
        return 0;

    if ((caught[0] & 2) && !(thrown[0] & 8))
        return 0;

    uint8_t mask = *required;
    if ((mask & 1) && !(thrown[0] & 1))
        return 0;
    if ((mask & 2) && !(thrown[0] & 2))
        return 0;

    return 1;
}

typedef struct UnwindEntry {
    int32_t to_state;           /* 0x00 */
    uint32_t action;            /* 0x04 */
} UnwindEntry;

typedef struct UnwindToState_FunctionInfo {
    uint32_t magic;             /* 0x00 */
    int32_t state_count;        /* 0x04 */
    UnwindEntry *unwind_map;    /* 0x08 */
} UnwindToState_FunctionInfo;

/* Runs the frame's unwind actions until it is back at the target state. */
GAME_FN(0x5c6839, CDECLCALL, void, Exception_UnwindToState,
        (FrameNode *frame, uint32_t unused, UnwindToState_FunctionInfo *info, int32_t target)) {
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

/* exception filter: only C++ exceptions, which end the program */
GAME_FN(0x5c68d7, CDECLCALL, uint32_t, Exception_UnwindFilter, (uint32_t **info))
{
    if (**info == 0xe06d7363) return CALL(Crt_Terminate, info);
    return 0;
}

/* builds and optionally registers an object, forwarding initialization to several helpers */
GAME_FN(0x5c68ed, CDECLCALL, void, Exception_CatchException,
        (uint32_t p1, uint32_t p2, uint32_t p3, uint32_t p4, uint32_t p5,
         uint32_t p6, uint32_t p7, uint32_t *p8, uint32_t p9, uint32_t p10)) {
    if (p7 != 0)
        CALL(Exception_BuildCatchObject, p1, p2, p6, p7);

    CALL_STD(0x5c327c, p10 == 0 ? p2 : p10, p1);

    CALL(Exception_UnwindToState, p2, p4, p5, *p8);
    FIELD(uint32_t, p2, 8) = p8[1] + 1;

    uint32_t result = CALL(Exception_CallCatchBlock, p1, p2, p3, p5,
                           FIELD(uint32_t, p6, 0xc), p9, 0x100);
    if (result != 0)
        CALL_CDECL(0x5c323a, result, p2);
}

/* sets two per-thread fields, calls the catch block helper with the remaining arguments, then runs cleanup.
 * The saved values are only read for their side effects on the visible state, never restored. */
GAME_FN(0x5c6968, CDECLCALL, uint32_t, Exception_CallCatchBlock,
        (uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4,
         uint32_t a5, uint32_t a6, uint32_t a7)) {
    volatile uint32_t saved_arg2_prev = *(volatile uint32_t *)(a2 - 4u);
    uint8_t *ptd;
    volatile uint32_t saved_6c;
    volatile uint32_t saved_70;
    uint32_t result;

    (void)saved_arg2_prev;

    ptd = (uint8_t *)CALL(Crt_GetPtd);
    saved_6c = FIELD(uint32_t, ptd, 0x6c);

    ptd = (uint8_t *)CALL(Crt_GetPtd);
    saved_70 = FIELD(uint32_t, ptd, 0x70);

    ptd = (uint8_t *)CALL(Crt_GetPtd);
    FIELD(uint32_t, ptd, 0x6c) = a1;

    ptd = (uint8_t *)CALL(Crt_GetPtd);
    FIELD(uint32_t, ptd, 0x70) = a3;

    result = CALL_CDECL(0x5c3301, a2, a4, a5, a6, a7);
    CALL_CDECL(0x5c6a35);

    (void)saved_6c;
    (void)saved_70;
    return result;
}

/* exception filter: a C++ exception that is thrown again */
GAME_FN(0x5c6a83, CDECLCALL, uint32_t, Exception_RethrowFilter, (uint32_t **info)) {
    uint32_t *rec = *info;
    /* 0xe06d7363 is the MSVC C++ exception code, magic 3 / 0x19930520 mark a pure rethrow */
    return rec[0] == 0xe06d7363 && rec[4] == 3 && rec[5] == 0x19930520 && !rec[7];
}

typedef struct BuildCatchObject_ExceptionRecord {
    uint32_t unknown_00[6];     /* 0x00 */
    uint32_t object;            /* 0x18  what was thrown */
} BuildCatchObject_ExceptionRecord;

typedef struct TypeDescriptor {
    uint32_t unknown_00[2];     /* 0x00 */
    uint8_t name;               /* 0x08  first byte of the type's name */
} TypeDescriptor;

typedef struct CatchHandler {
    uint32_t adjectives;        /* 0x00  8 catches by reference */
    TypeDescriptor *type;       /* 0x04 */
    uint32_t object_offset;     /* 0x08  of the catch object in the frame */
} CatchHandler;

typedef struct CatchableType {
    uint32_t properties;        /* 0x00  1 is a plain value, 4 has a virtual base */
    uint32_t type;              /* 0x04 */
    int32_t cast[3];            /* 0x08  how to adjust the pointer */
    uint32_t size;              /* 0x14 */
    uint32_t copy_function;     /* 0x18 */
} CatchableType;

/* Puts the thrown object into the catch clause's variable: a reference, a byte copy or a copy constructor. */
GAME_FN(0x5c6aad, CDECLCALL, void, Exception_BuildCatchObject,
        (BuildCatchObject_ExceptionRecord *record, uint32_t frame, CatchHandler *handler, CatchableType *caught)) {
    TypeDescriptor *type = handler->type;
    if (type == 0 || type->name == 0) {
        return;
    }
    uint32_t offset = handler->object_offset;
    if (offset == 0) {
        return;
    }
    uint32_t *target = (uint32_t *)(offset + frame + 0xc);

    if (*(uint8_t *)&handler->adjectives & 8) {
        if (CALL(Memory_IsReadable, record->object, 1) != 0 && CALL(Mem_IsWritable, target, 1) != 0) {
            uint32_t object = record->object;
            *target = object;
            *target = CALL(Exception_AdjustPointer, object, caught->cast);
            return;
        }
        CALL(Crt_Inconsistency);
        return;
    }

    if (*(uint8_t *)&caught->properties & 1) {
        if (CALL(Memory_IsReadable, record->object, 1) != 0 && CALL(Mem_IsWritable, target, 1) != 0) {
            uint32_t size = caught->size;
            uint32_t object = record->object;
            CALL(Mem_MoveBytes, target, object, size);
            if (caught->size != 4) {
                return;
            }
            uint32_t pointer = *target;
            if (pointer == 0) {
                return;
            }
            *target = CALL(Exception_AdjustPointer, pointer, caught->cast);
            return;
        }
        CALL(Crt_Inconsistency);
        return;
    }

    if (caught->copy_function == 0) {
        if (CALL(Memory_IsReadable, record->object, 1) != 0 && CALL(Mem_IsWritable, target, 1) != 0) {
            uint32_t size = caught->size;
            uint32_t object = record->object;
            uint32_t adjusted = CALL(Exception_AdjustPointer, object, caught->cast);
            CALL(Mem_MoveBytes, target, adjusted, size);
            return;
        }
        CALL(Crt_Inconsistency);
        return;
    }

    if (CALL(Memory_IsReadable, record->object, 1) != 0 &&
        CALL(Mem_IsWritable, target, 1) != 0 &&
        CALL(Memory_IsValidCodePointer, caught->copy_function) != 0) {
        if (*(uint8_t *)&caught->properties & 4) {
            uint32_t object = record->object;
            uint32_t adjusted = CALL(Exception_AdjustPointer, object, caught->cast);
            CALL_CDECL(0x5c3275, target, caught->copy_function, adjusted, 1);
        } else {
            uint32_t object = record->object;
            uint32_t adjusted = CALL(Exception_AdjustPointer, object, caught->cast);
            CALL_CDECL(0x5c326e, target, caught->copy_function, adjusted);
        }
        return;
    }
    CALL(Crt_Inconsistency);
}

/* runs the object's cleanup callback (if any) with the object's context pointer */
GAME_FN(0x5c6c71, CDECLCALL, void, Obj_RunCleanup, (uint32_t obj)) {
    if (obj == 0) return;
    uint32_t cleanup = FIELD(uint32_t, FIELD(uint32_t, obj, 0x1c), 4);
    if (cleanup != 0)
        CALL_CDECL(0x5c326e, FIELD(uint32_t, obj, 0x18), cleanup);
}

/* computes an offset: base + index, plus a table/relocation adjustment when the second field is non-negative */
GAME_FN(0x5c6cd8, CDECLCALL, int32_t, Exception_AdjustPointer, (int32_t base, const int32_t *info)) {
    int32_t index = info[1];
    int32_t result = info[0] + base;
    if (index >= 0) {
        int32_t table = *(int32_t *)(index + base);
        int32_t entry = *(int32_t *)(table + info[2]);
        result += entry + index;
    }
    return result;
}
