#include "../decomp.h"

/* appends a four-word record to a 256-entry table when it is not full */
typedef struct Record5b9370 {
    uint16_t w0; /* 0x00 */
    uint16_t w1; /* 0x02 */
    uint16_t w2; /* 0x04 */
    uint16_t w3; /* 0x06 */
} Record5b9370;
_Static_assert(offsetof(Record5b9370, w0) == 0 && offsetof(Record5b9370, w1) == 2 &&
               offsetof(Record5b9370, w2) == 4 && offsetof(Record5b9370, w3) == 6 &&
               sizeof(Record5b9370) == 8, "Record5b9370");

GAME_FN(0x5b9370, CDECLCALL, void, Event_Append, (uint32_t param_1, uint32_t param_2, uint32_t param_3, uint32_t param_4)) {
    uint16_t count = GAME_VAR(uint16_t, Event_Count);
    if (count < 0x100u) {
        Record5b9370 *rec = &(GAME_VAR(Record5b9370, Event_List)) + count;
        rec->w0 = (uint16_t)(param_1 & 0xffffu);
        rec->w1 = (uint16_t)(param_2 & 0xffffu);
        rec->w2 = (uint16_t)(param_3 & 0xffffu);
        rec->w3 = (uint16_t)(param_4 & 0xffffu);
        GAME_VAR(uint16_t, Event_Count) = (uint16_t)(count + 1u);
    }
}
