#include "../decomp.h"

/* searches the catch tables for an exception handler and invokes it when found */
GAME_FN(0x5c657f, CDECLCALL, void, Exception_FindCatch,
        (uint8_t *exrec, uint32_t frame_node, uint32_t context, uint32_t dispatcher,
         uint32_t func_info, uint32_t cleanup_flag, uint32_t frame_ptr, uint32_t val_ptr))
{
    uint32_t flag = ORIG_STACK(uint32_t, 0x10) & 0xffffff00u;
    uint32_t try_last = ORIG_STACK(uint32_t, 0x0c);
    uint32_t try_first = ORIG_STACK(uint32_t, 0x20);
    int32_t index = (int32_t)FIELD(uint32_t, (void *)frame_node, 0x08);

    if (index < -1 || index >= (int32_t)FIELD(uint32_t, (void *)func_info, 0x04))
        CALL(Crt_Inconsistency);

    if (FIELD(uint32_t, exrec, 0x00) != 0xe06d7363u)
        goto os_error;

    /* a rethrow carries no throw info of its own: the real record sits in the per-thread data */
    if (FIELD(uint32_t, exrec, 0x10) == 3u &&
        FIELD(uint32_t, exrec, 0x14) == 0x19930520u &&
        FIELD(uint32_t, exrec, 0x1c) == 0u) {
        uint32_t *ptd;

        ptd = (uint32_t *)CALL(Crt_GetPtd);
        if (FIELD(uint32_t, ptd, 0x6c) == 0)
            return;

        ptd = (uint32_t *)CALL(Crt_GetPtd);
        exrec = (uint8_t *)FIELD(uint32_t, ptd, 0x6c);
        ptd = (uint32_t *)CALL(Crt_GetPtd);
        context = FIELD(uint32_t, ptd, 0x70);
        flag |= 1u;

        if (CALL(Memory_IsReadable, exrec, 1u) == 0u)
            CALL(Crt_Inconsistency);

        if (FIELD(uint32_t, exrec, 0x00) != 0xe06d7363u)
            goto os_error;

        if (FIELD(uint32_t, exrec, 0x10) == 3u &&
            FIELD(uint32_t, exrec, 0x14) == 0x19930520u &&
            FIELD(uint32_t, exrec, 0x1c) == 0u)
            CALL(Crt_Inconsistency);
    }

    if (FIELD(uint32_t, exrec, 0x00) != 0xe06d7363u ||
        FIELD(uint32_t, exrec, 0x10) != 3u ||
        FIELD(uint32_t, exrec, 0x14) != 0x19930520u)
        goto os_error;

    uint32_t try_rec = CALL(Exception_GetTryRange, func_info, frame_ptr, index,
                            &try_first, &try_last);

    while (try_first < try_last) {
        if ((int32_t)FIELD(uint32_t, try_rec, 0x00) <= index &&
            index <= (int32_t)FIELD(uint32_t, try_rec, 0x04)) {
            uint32_t handler = FIELD(uint32_t, try_rec, 0x10);
            int32_t handlers_left = (int32_t)FIELD(uint32_t, try_rec, 0x0c);

            while (handlers_left > 0) {
                uint32_t throw_info = FIELD(uint32_t, exrec, 0x1c);
                uint32_t catch_list = FIELD(uint32_t, throw_info, 0x0c);
                uint32_t type_entry = catch_list + 4u;
                int32_t types_left = (int32_t)FIELD(uint32_t, catch_list, 0x00);

                while (types_left > 0) {
                    uint32_t catch_type = FIELD(uint32_t, type_entry, 0x00);
                    if (CALL(Exception_TypeMatches, handler, catch_type,
                             FIELD(uint32_t, exrec, 0x1c)) != 0u) {
                        CALL(Exception_CatchException, exrec, frame_node, context, dispatcher,
                             func_info, handler, catch_type, try_rec, frame_ptr,
                             val_ptr, flag);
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
        try_first++;
        try_rec += 0x14u;
    }

    if ((cleanup_flag & 0xffu) != 0u)
        CALL(Obj_RunCleanup, exrec, 1u);
    return;

os_error:
    if ((cleanup_flag & 0xffu) != 0u) {
        CALL(Crt_Terminate);
        return;
    }

    CALL(Exception_FindCatchForOsError, exrec, frame_node, context, dispatcher, func_info,
         index, frame_ptr, val_ptr);
}
