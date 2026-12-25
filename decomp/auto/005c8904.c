#include "../decomp.h"

/* frees every string the time data points at, in the original's order */
GAME_FN(0x5c8904, CDECLCALL, void, Locale_FreeTimeStrings, (uint32_t *time_data)) {
    if (time_data == NULL) return;
    CALL(Crt_Free, time_data[1]);
    CALL(Crt_Free, time_data[2]);
    CALL(Crt_Free, time_data[3]);
    CALL(Crt_Free, time_data[4]);
    CALL(Crt_Free, time_data[5]);
    CALL(Crt_Free, time_data[6]);
    CALL(Crt_Free, time_data[0]);
    CALL(Crt_Free, time_data[8]);
    CALL(Crt_Free, time_data[9]);
    CALL(Crt_Free, time_data[10]);
    CALL(Crt_Free, time_data[11]);
    CALL(Crt_Free, time_data[12]);
    CALL(Crt_Free, time_data[13]);
    CALL(Crt_Free, time_data[7]);
    CALL(Crt_Free, time_data[14]);
    CALL(Crt_Free, time_data[15]);
    CALL(Crt_Free, time_data[16]);
    CALL(Crt_Free, time_data[17]);
    CALL(Crt_Free, time_data[18]);
    CALL(Crt_Free, time_data[19]);
    CALL(Crt_Free, time_data[20]);
    CALL(Crt_Free, time_data[21]);
    CALL(Crt_Free, time_data[22]);
    CALL(Crt_Free, time_data[23]);
    CALL(Crt_Free, time_data[24]);
    CALL(Crt_Free, time_data[25]);
    CALL(Crt_Free, time_data[26]);
    CALL(Crt_Free, time_data[27]);
    CALL(Crt_Free, time_data[28]);
    CALL(Crt_Free, time_data[29]);
    CALL(Crt_Free, time_data[30]);
    CALL(Crt_Free, time_data[31]);
    CALL(Crt_Free, time_data[32]);
    CALL(Crt_Free, time_data[33]);
    CALL(Crt_Free, time_data[34]);
    CALL(Crt_Free, time_data[35]);
    CALL(Crt_Free, time_data[36]);
    CALL(Crt_Free, time_data[37]);
    CALL(Crt_Free, time_data[38]);
    CALL(Crt_Free, time_data[39]);
    CALL(Crt_Free, time_data[40]);
    CALL(Crt_Free, time_data[41]);
    CALL(Crt_Free, time_data[42]);
}
