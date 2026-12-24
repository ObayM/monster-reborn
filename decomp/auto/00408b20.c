#include "../decomp.h"

/* fetches sub-block 0xd of a record, invokes its vtable[4] with a per-player masked table value, then passes the result to sub_43c550 */
GAME_FN(0x408b20, CDECLCALL, uint32_t, sub_408b20_408b20, (uint32_t param)) {
    uint8_t flag = (CALL_CDECL(0x570420u, param, 0xdu, 0u) != 0) ? 1 : 0;

    uint32_t obj = CALL_CDECL(0x41cf60u, param, 0xdu);
    uint32_t vtable = *(uint32_t *)obj;
    uint32_t masked = (&GAME_VAR(uint32_t, 0x00a56574))[(param & 1u) * 0x351u] & 0xfffu;
    CALL_THIS(*(uint32_t *)(vtable + 0x10u), obj, masked);

    uint32_t obj2 = CALL_CDECL(0x41cf60u, param, 0xdu);
    uint32_t modified = (param & 0xffffff00u) | (uint32_t)flag;
    return CALL_THIS(0x43c550u, obj2, param, 0xdu, modified);
}
