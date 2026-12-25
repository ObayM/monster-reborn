#include "../decomp.h"

/* finalizes param2's entry into the per-layer list at self and pops the last element of that layer */
GAME_FN(0x464be0, THISCALL, uint32_t, DeckTable_RemoveTile, (uint32_t self, uint32_t param2, int32_t param3)) {
    uint32_t tmp_eax, tmp_ecx, tmp_edx;
    uint32_t esi, edi, ebx_p, ebp_end;
    uint32_t e, obj, e2;

    tmp_eax = *(uint32_t *)(param2 + 4);
    tmp_ecx = *(uint32_t *)(tmp_eax + 0x50);
    CALL(DeckTable_ChangeCount, self, tmp_ecx, (uint32_t)param3, 0xffffffffu);

    edi = (((uint32_t)param3 + 2u) << 4) + self;
    ebp_end = *(uint32_t *)(edi + 8);

    if (param2 + 0x10u != ebp_end) {
        esi = param2 + 0x1cu;
        do {
            ebx_p = esi - 0x1cu;
            tmp_edx = *(uint32_t *)(esi - 0x1cu);
            CALL_THIS(*(uint32_t *)(tmp_edx + 4), ebx_p);
            tmp_eax = *(uint32_t *)(esi - 4);
            if (tmp_eax != 0) {
                tmp_eax = esi - 0xcu;
                *(uint32_t *)(esi - 0x14) = tmp_eax;
                tmp_ecx = *(uint32_t *)(esi);
                *(uint32_t *)(esi - 0x10) = tmp_ecx;
                tmp_edx = *(uint32_t *)(esi);
                *(uint32_t *)(tmp_edx + 8) = ebx_p;
                *(uint32_t *)(esi) = ebx_p;
            }
            tmp_eax = *(uint32_t *)(esi - 8);
            *(uint32_t *)(esi - 0x18) = tmp_eax;
            esi += 0x10u;
            tmp_ecx = esi - 0xcu;
        } while (tmp_ecx != ebp_end);
    }

    e = *(uint32_t *)(edi + 8);
    obj = e - 0x10u;
    tmp_edx = *(uint32_t *)(obj);
    CALL_THIS(*(uint32_t *)(tmp_edx), obj, 0);

    e2 = *(uint32_t *)(edi + 8);
    e2 -= 0x10u;
    *(uint32_t *)(edi + 8) = e2;
    return e2;
}
