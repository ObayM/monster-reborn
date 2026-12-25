#include "../decomp.h"

/* searches the catch tables for an exception handler and invokes it when found */
GAME_FN(0x5c657f, CDECLCALL, void, Exception_FindCatch,
        (uint32_t param_1, uint32_t param_2, uint32_t param_3, uint32_t param_4,
         uint32_t param_5, uint32_t param_6, uint32_t param_7, uint32_t param_8))
{
    uint32_t flag = ORIG_STACK(uint32_t, 0x10);
    uint32_t local_18 = ORIG_STACK(uint32_t, 0x0c);
    uint32_t local_4 = ORIG_STACK(uint32_t, 0x20);
    int32_t index;
    uint32_t exrec = param_1;
    uint32_t param3_cur = param_3;
    uint32_t rec;
    uint32_t handler;
    int32_t outer;
    int32_t inner;
    uint32_t throw_info;
    uint32_t inner_list;
    uint32_t inner_ptr;
    uint32_t inner_val;

    flag &= 0xffffff00u;
    index = (int32_t)FIELD(uint32_t, (void *)param_2, 0x08);

    if (index < -1 || index >= (int32_t)FIELD(uint32_t, (void *)param_5, 0x04)) {
        CALL(Crt_Inconsistency);
    }

    if (FIELD(uint32_t, (void *)exrec, 0x00) != 0xe06d7363u) {
        goto label_6707;
    }

    if (FIELD(uint32_t, (void *)exrec, 0x10) == 3u &&
        FIELD(uint32_t, (void *)exrec, 0x14) == 0x19930520u &&
        FIELD(uint32_t, (void *)exrec, 0x1c) == 0u) {
        uint32_t ptd;

        ptd = CALL(Crt_GetPtd);
        if (FIELD(uint32_t, (void *)ptd, 0x6c) == 0u) {
            return;
        }

        ptd = CALL(Crt_GetPtd);
        exrec = FIELD(uint32_t, (void *)ptd, 0x6c);

        ptd = CALL(Crt_GetPtd);
        param3_cur = FIELD(uint32_t, (void *)ptd, 0x70);

        flag = (flag & 0xffffff00u) | 1u;

        if (CALL(Memory_IsReadable, exrec, 1u) == 0u) {
            CALL(Crt_Inconsistency);
        }

        if (FIELD(uint32_t, (void *)exrec, 0x00) != 0xe06d7363u) {
            goto label_6707;
        }

        if (FIELD(uint32_t, (void *)exrec, 0x10) == 3u &&
            FIELD(uint32_t, (void *)exrec, 0x14) == 0x19930520u &&
            FIELD(uint32_t, (void *)exrec, 0x1c) == 0u) {
            CALL(Crt_Inconsistency);
        }
    }

    if (FIELD(uint32_t, (void *)exrec, 0x00) != 0xe06d7363u) goto label_6707;
    if (FIELD(uint32_t, (void *)exrec, 0x10) != 3u) goto label_6707;
    if (FIELD(uint32_t, (void *)exrec, 0x14) != 0x19930520u) goto label_6707;

    rec = CALL(Exception_GetTryRange, param_5, param_7, (uint32_t)index, &local_4, &local_18);

    while (local_4 < local_18) {
        if ((int32_t)FIELD(uint32_t, (void *)rec, 0x00) <= index &&
            index <= (int32_t)FIELD(uint32_t, (void *)rec, 0x04)) {
            handler = FIELD(uint32_t, (void *)rec, 0x10);
            outer = (int32_t)FIELD(uint32_t, (void *)rec, 0x0c);

            while (outer > 0) {
                throw_info = FIELD(uint32_t, (void *)exrec, 0x1c);
                inner_list = FIELD(uint32_t, (void *)throw_info, 0x0c);
                inner_ptr = inner_list + 4u;
                inner = (int32_t)FIELD(uint32_t, (void *)inner_list, 0x00);

                while (inner > 0) {
                    inner_val = FIELD(uint32_t, (void *)inner_ptr, 0x00);
                    if (CALL(Exception_TypeMatches, handler, inner_val,
                                   FIELD(uint32_t, (void *)exrec, 0x1c)) != 0u) {
                        CALL(Exception_CatchException, exrec, param_2, param3_cur, param_4,
                                   param_5, handler, inner_val, rec, param_7,
                                   param_8, flag);
                        goto next_record;
                    }
                    inner--;
                    inner_ptr += 4u;
                }

                outer--;
                handler += 0x10u;
            }
        }

    next_record:
        local_4++;
        rec += 0x14u;
    }

    if ((param_6 & 0xffu) != 0u) {
        CALL(Obj_RunCleanup, exrec, 1u);
    }
    return;

label_6707:
    if ((param_6 & 0xffu) != 0u) {
        CALL(Crt_Terminate);
        return;
    }

    CALL(Exception_FindCatchForOsError, exrec, param_2, param3_cur, param_4, param_5,
               (uint32_t)index, param_7, param_8);
}
