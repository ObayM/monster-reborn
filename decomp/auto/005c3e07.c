#include "../decomp.h"

/* CRT float-conversion hook table initializer */
GAME_FN(0x5c3e07, CDECLCALL, void, FloatHooks_Init, (void)) {
    Float_CropZerosHook = AT_Crt_CropZeros;
    Float_FormatHook = AT_Crt_FormatFloat;
    Float_AssignHook = AT_Crt_FloatAssign;
    Float_ForcePointHook = AT_Crt_InsertDecimalPoint;
    Float_IsPositiveHook = AT_Crt_IsPositive;
    Float_FormatFnHook = AT_Crt_FormatFloat;
}
