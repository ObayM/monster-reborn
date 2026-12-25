#include "../decomp.h"

/* lazy one-time initialization of a 16-entry vector of objects destroyed by RefString_Tidy */
GAME_FN(0x44b920, CDECLCALL, void, Lan_DestroyNames, (void)) {
    uint8_t flags = Lan_NamesInit;
    if (!(flags & 1)) {
        Lan_NamesInit = flags | 1;
        CALL(Array_DestructEach, ADDR(Lan_MyName), 0x10, 2, AT_RefString_Tidy);
    }
}
