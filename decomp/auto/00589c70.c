#include "../decomp.h"

/* validates two values for param_1 and, on a special -1 match, copies a word into param_2 */
GAME_FN(0x589c70, CDECLCALL, uint16_t, sub_589c70, (uint8_t *param_1, uint8_t *param_2)) {
    uint8_t *frame;
    uint32_t r;
    uint32_t local0;
    uint32_t local1;
    uint32_t esi_v;
    uint32_t edi_v;
    uint32_t ebx_v;
    uint32_t ebp_v;
    uint32_t word;
    uint8_t flags;

    if ((*(uint8_t *)(param_1 + 4) & 4u) != 0)
        return 0;

    frame = (uint8_t *)guest_frame();

    r = CALL(Effect_TargetIsThere, param_1, 0, frame + 0x10);
    if (r == 0)
        return 0;

    r = CALL(Effect_TargetIsThere, param_1, 1, frame + 0x14);
    if (r == 0)
        return 0;

    local0 = *(volatile uint32_t *)(frame + 0x10);
    local1 = *(volatile uint32_t *)(frame + 0x14);

    esi_v = local0 & 0xffu;
    edi_v = (local0 >> 8) & 0xffu;
    ebx_v = local1 & 0xffu;
    ebp_v = (local1 >> 8) & 0xffu;

    r = CALL(Target_TailorOfTheFickle, param_1, local0);
    if (r == 0)
        return 0;

    r = CALL(Place_EquipFits, esi_v, edi_v, ebx_v, ebp_v);
    if (r == 0)
        return 0;

    r = CALL(Place_AttachedTo, esi_v, edi_v);
    if ((r & 0xffffu) == local1)
        return 0;

    flags = *(volatile uint8_t *)(Place_State + edi_v * 0x90u + (esi_v & 1u) * 0xd44u);
    if ((flags & 2u) == 0)
        goto call_fail;

    r = CALL(Place_AttachedTo, esi_v, edi_v);
    if ((r & 0xffffu) != 0xffffu)
        goto call_fail;

    word = *(volatile uint16_t *)(param_2 + 2);
    if (esi_v != (word & 1u))
        return 0;
    if (edi_v != ((word >> 1) & 0x1fu))
        return 0;

    *(volatile uint16_t *)(param_2 + 6) = *(volatile uint16_t *)(param_1 + 8);
    return 0;

call_fail:
    CALL(Place_MoveLinkTo, local0, local1);
    return 0;
}
