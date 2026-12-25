#include "../decomp.h"

/* CRT float-conversion hook table initializer */
GAME_FN(0x5c3e07, CDECLCALL, void, FloatHooks_Init, (void)) {
    uint32_t v = AT_Crt_FormatFloat;
    Float_CropZerosHook = AT_Crt_CropZeros;
    Float_FormatHook = v;
    Float_AssignHook = AT_Crt_FloatAssign;
    Float_ForcePointHook = AT_Crt_InsertDecimalPoint;
    GAME_VAR(uint32_t, 0x5f0fe0) = AT_Crt_IsPositive;
    GAME_VAR(uint32_t, 0x5f0fe4) = v;
}
