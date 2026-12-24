#include "../decomp.h"

typedef struct CardInfo CardInfo;
struct CardInfo {
    uint16_t id;      /* 0x00 */
    uint8_t  pad02;   /* 0x02 */
    uint8_t  pad03;   /* 0x03 */
    uint8_t  flags04; /* 0x04 */
    uint8_t  pad05;   /* 0x05 */
    uint8_t  flags06; /* 0x06 */
    uint8_t  pad07;   /* 0x07 */
};
_Static_assert(offsetof(CardInfo, id) == 0 && offsetof(CardInfo, flags04) == 4 &&
               offsetof(CardInfo, flags06) == 6, "CardInfo");

/* prepares/updates something for a card (side effect only; returns 0 in the low word) */
GAME_FN(0x584d00, CDECLCALL, uint16_t, sub_584d00, (CardInfo *p)) {
    uint32_t eax;
    uint32_t bit = (uint32_t)(p->flags06 & 1);

    if ((p->flags04 & 4) == 0) {
        uint32_t id = CALL_CDECL(0x4022e0, (uint32_t)p->id) & 0xffff;
        uint32_t val = 0;

        if (id == 0x3ee) {
            val = 400;
        } else if (id >= 0x151 && id <= 0x155) {
            switch (id - 0x151) {
            case 0: val = 200;  break;
            case 1: val = 500;  break;
            case 2: val = 600;  break;
            case 3: val = 800;  break;
            case 4: val = 1000; break;
            }
        }
        eax = CALL_CDECL(0x5787f0, bit, val);
    } else {
        eax = (uint32_t)(uintptr_t)p;
    }
    return eax & 0xffff0000;
}
