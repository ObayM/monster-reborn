#include "../decomp.h"

/* scans 5 slots of two team tables, testing status flags and triggering events */
GAME_FN(0x58eee0, CDECLCALL, uint16_t, sub_58eee0, (void *param)) {
    uint8_t *p = (uint8_t *)param;
    uint32_t last_eax;
    int32_t i;
    int32_t off_i;

    if ((FIELD(uint8_t, p, 4) & 4) != 0)
        return 0;

    last_eax = 0;
    off_i = 0;
    for (i = 0; off_i < 0x2d0; i++, off_i += 0x90) {
        uint32_t sel = FIELD(uint8_t, p, 2) & 1;
        uint32_t off = (uint32_t)off_i + sel * 0xd44;

        last_eax = sel;
        if ((FIELD(uint32_t, (uint8_t *)Place_Card, off) & 0xfff) != 0 &&
            (FIELD(uint8_t, (uint8_t *)Place_Card, off + 6) & 2) != 0) {
            uint32_t r1 = CALL(Monster_Race, sel, (uint32_t)i);
            last_eax = r1;
            if ((uint16_t)r1 == 7) {
                uint32_t s1 = FIELD(uint8_t, p, 2) & 1;
                uint32_t edi = CALL(Monster_Attack, s1, (uint32_t)i);
                uint32_t q = (uint32_t)((int32_t)edi / 5);
                uint32_t arg2 = q | 0x8000u;
                uint32_t s2 = FIELD(uint8_t, p, 2) & 1;
                uint32_t arg3 = (((uint32_t)i & 0xffu) << 8) | s2;
                uint32_t s3 = FIELD(uint8_t, p, 2) & 1;
                last_eax = CALL(Place_AddLinkFrom, s3, arg2, arg3, 0xc);
            }
        }
    }
    return last_eax & 0xffff0000u;
}
