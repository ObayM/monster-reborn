#include "../decomp.h"

/* builds a temporary source descriptor from a coordinate pair, blits through this+0x3d4, then destroys temporaries */
GAME_FN(0x47c0d0, THISCALL, uint32_t, JapaneseTextBox_DrawPart, (uint8_t *self, uint32_t param1, uint32_t param2, uint32_t *param3)) {
    uint32_t localObj[0x64 / 4];
    uint8_t *localBytes = (uint8_t *)localObj;

    CALL(TextImage_Init, localObj);
    CALL(Text_ApplyStyle, self, localBytes + 0xc, param1, &param2);
    CALL(TextImage_Draw, localObj);

    uint32_t v0 = param3[0];
    uint32_t v1 = param3[1];
    CALL(Blit_DispatchByMode, self + 0x3d4, localObj, v0, v1, 0, 0, 0);

    FIELD(uint32_t, localObj, 0x0) = ADDR(TextImage_Vtable);

    CALL(Font_Destruct, localBytes + 0xc);
    return CALL(CanvasRef_Destruct, localObj);
}
