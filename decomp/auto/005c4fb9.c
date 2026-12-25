#include "../decomp.h"

/* what `throw` calls. The exception's record holds its number, its flags and the count of values */
GAME_FN(0x5c4fb9, STDCALL, uint32_t, Crt_ThrowException, (uint32_t object, uint32_t type)) {
    const uint32_t *record = (const uint32_t *)ADDR(Crt_MsvcExceptionRecord);
    uint32_t args[3] = { record[5], object, type };
    return WIN32(RaiseException, record[0], record[1], record[4], args);
}
