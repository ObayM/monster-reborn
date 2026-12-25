#include "../decomp.h"

/* Scans a 2x5 table of entries and calls Place_AddLinkFrom for each entry whose flags pass the checks. */
typedef struct {
    uint16_t value; /* 0x00 */
    uint8_t id;     /* 0x02 */
    uint8_t pad;    /* 0x03 */
    uint8_t flags;  /* 0x04 */
} ScanCfg_5881d0;
_Static_assert(offsetof(ScanCfg_5881d0, value) == 0x00, "value");
_Static_assert(offsetof(ScanCfg_5881d0, id) == 0x02, "id");
_Static_assert(offsetof(ScanCfg_5881d0, flags) == 0x04, "flags");

GAME_FN(0x5881d0, CDECLCALL, uint16_t, Run_ShieldAndSword, (ScanCfg_5881d0 *cfg)) {
    if ((cfg->flags & 4) != 0) {
        return 0;
    }
    uint8_t *frame = (uint8_t *)guest_frame();
    /* original's [esp+0x14] after pushing edi, ebx, ebp, esi is 0x8 past the
       post-prologue (push edi) esp */
    uint32_t *slot = (uint32_t *)(frame + 0x8);
    *slot = 0;

    uint32_t eax_val = 0;
    uint32_t outer = 0;
    while (outer < 2) {
        eax_val = outer & 1;
        uint8_t *base = (uint8_t *)ADDR(Place_Flags) + (outer & 1) * 0x0d44;
        uint32_t inner = 0;
        while (inner < 5) {
            uint8_t *p = base + inner * 0x90;
            if ((FIELD(uint32_t, p - 6, 0) & 0x00000fff) != 0 &&
                (FIELD(uint8_t, p, 0) & 2) != 0) {
                eax_val = CALL(Place_AddLinkFrom,
                                     (uint32_t)(cfg->id & 1),
                                     (uint32_t)cfg->value,
                                     ((inner & 0xff) << 8) | (outer & 0xff),
                                     0x0c);
            }
            inner = inner + 1;
        }
        outer = outer + 1;
        *slot = outer;
    }
    return eax_val & 0xffff0000;
}
