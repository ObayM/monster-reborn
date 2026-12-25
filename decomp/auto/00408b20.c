#include "../decomp.h"

/* fetches sub-block 0xd of a record, invokes its vtable[4] with a per-player masked table value, then passes the result to Pile_SetPlace */
GAME_FN(0x408b20, CDECLCALL, uint32_t, Command_RefreshDeckTop, (uint32_t param)) {
    uint8_t flag = (CALL(Card_IsFaceUp, param, 0xdu, 0u) != 0) ? 1 : 0;

    uint32_t obj = CALL(CardViews_GetPile, param, 0xdu);
    uint32_t vtable = *(uint32_t *)obj;
    uint32_t masked = (&Player_Deck)[(param & 1u) * 0x351u] & 0xfffu;
    CALL_THIS(*(uint32_t *)(vtable + 0x10u), obj, masked);

    uint32_t obj2 = CALL(CardViews_GetPile, param, 0xdu);
    uint32_t modified = (param & 0xffffff00u) | (uint32_t)flag;
    return CALL(Pile_SetPlace, obj2, param, 0xdu, modified);
}
