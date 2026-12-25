#include "../decomp.h"

/* printf-style wrapper: passes the format and the address of its own stack argument slot (va_list) to two helpers */
GAME_FN(0x5691d0, CDECLCALL, void, sub_5691d0, (uint32_t fmt)) {
    uint32_t saved = fmt;
    if (CALL(List_RemoveAt, saved, 0, &fmt) != 0) {
        CALL(sub_56cef0, saved, &fmt);
    }
}
