#include "../decomp.h"

/* Updates calendar/time-of-day globals from date and time components given as arguments */
GAME_FN(0x5ca02a, CDECLCALL, uint32_t, Calendar_SetTime_5ca02a,
        (int32_t param_1, int32_t param_2, uint32_t param_3, int32_t param_4,
         int32_t param_5, int32_t param_6, int32_t param_7, int32_t param_8,
         int32_t param_9, int32_t param_10, int32_t param_11))
{
    int32_t *tblA = &GAME_VAR(int32_t, 0x5f1ba0);
    int32_t *tblB = &GAME_VAR(int32_t, 0x5f1bd4);
    uint32_t ebx = param_3;
    int32_t ecx;

    if (param_2 == 1) {
        int32_t tableval;
        int32_t dayval;
        uint32_t prod;
        int32_t sar;
        int32_t dividend;
        int32_t rem;
        int32_t adj;

        tableval = ((param_3 & 3) == 0) ? tblA[param_4] : tblB[param_4];
        dayval = tableval + 1;
        prod = ebx * 0x16du;
        sar = ((int32_t)(ebx - 1u)) >> 2;
        dividend = (int32_t)(prod + (uint32_t)(dayval + sar) - 0x63dbu);
        rem = dividend % 7;
        adj = param_5 * 7 - rem + param_6;
        if (rem < param_6)
            ecx = dayval + adj - 7;
        else
            ecx = dayval + adj;
        if (param_5 == 5) {
            int32_t secondval = ((param_3 & 3) == 0) ? tblA[param_4 + 1] : tblB[param_4 + 1];
            if (ecx > secondval)
                ecx -= 7;
        }
    } else {
        int32_t tableval = ((param_3 & 3) == 0) ? tblA[param_4] : tblB[param_4];
        ecx = tableval + param_7;
    }

    if (param_1 == 1) {
        uint32_t ms;
        GAME_VAR(int32_t, 0x5f1b8c) = ecx;
        ms = (uint32_t)param_8 * 60u + (uint32_t)param_9;
        GAME_VAR(int32_t, 0x5f1b88) = (int32_t)ebx;
        ms = ms * 60u + (uint32_t)param_10;
        ms = ms * 1000u + (uint32_t)param_11;
        GAME_VAR(uint32_t, 0x5f1b90) = ms;
        return ms;
    } else {
        uint32_t tod;
        GAME_VAR(int32_t, 0x5f1b9c) = ecx;
        tod = (uint32_t)param_8 * 60u + (uint32_t)param_9;
        tod = tod * 60u + GAME_VAR(uint32_t, 0x5f1af8) + (uint32_t)param_10;
        tod = tod * 1000u + (uint32_t)param_11;
        GAME_VAR(uint32_t, 0x5f1ba0) = tod;
        if ((int32_t)tod < 0) {
            tod += 86400000u;
            ecx -= 1;
            GAME_VAR(uint32_t, 0x5f1ba0) = tod;
            GAME_VAR(int32_t, 0x5f1b9c) = ecx;
        } else if ((int32_t)tod >= 86400000) {
            tod -= 86400000u;
            ecx += 1;
            GAME_VAR(uint32_t, 0x5f1ba0) = tod;
            GAME_VAR(int32_t, 0x5f1b9c) = ecx;
        }
        GAME_VAR(int32_t, 0x5f1b98) = (int32_t)ebx;
        return tod;
    }
}
