#include "../types/game_file.h"

/* Loads the file into memory (slot GAMEFILE_LOAD_IN_SEARCH_PATHS), then copies its data (slot
 * GAMEFILE_GET_DATA) into a vector sized to the length from slot GAMEFILE_GET_SIZE; returns 0 on
 * success, else the nonzero result of the load */
GAME_FN(0x543be0, THISCALL, uint32_t, GameFile_LoadIntoVector, (void *self, uint32_t param, Vector *vec)) {
    uint32_t error = VCALL(self, GAMEFILE_LOAD_IN_SEARCH_PATHS, param);
    if (error != 0) {
        return error;
    }
    uint32_t count = VCALL(self, GAMEFILE_GET_SIZE);
    uint8_t fill = 0;
    uint32_t first = (uint32_t)vec->first;
    uint32_t size;
    if (first == 0) {
        size = 0;
    } else {
        size = (uint32_t)vec->last - first;
    }
    if (size < count) {
        uint32_t cur = (first == 0) ? 0 : (uint32_t)vec->last - first;
        CALL(Vector_InsertBytes, vec, vec->last, count - cur, &fill);
    } else if (first != 0) {
        uint32_t end = (uint32_t)vec->last;
        if (count < end - first) {
            vec->last = (uint8_t *)(first + count);
        }
    }
    uint8_t *dst = vec->first;
    uint8_t *src = (uint8_t *)VCALL(self, GAMEFILE_GET_DATA);
    for (uint32_t i = 0; i < count; i++) {
        dst[i] = src[i];
    }
    return 0;
}
