#include "../types/text_layout.h"

/* calls slot 0 of the object the global factory points at with the style, returns the style */
GAME_FN(0x41af00, CDECLCALL, uint32_t, TextLayout_CreateStyle, (TextStyle *style)) {
    void *obj = GAME_VAR(void *, ADDR(TextLayout_Factory));
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, obj, 0), 0), obj, style);
    return (uint32_t)style;
}
