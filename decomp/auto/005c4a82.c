#include "../decomp.h"

/* resolves a locale name (including the special "C" case), updates locale globals, and writes results to outputs */
GAME_FN(0x5c4a82, CDECLCALL, uint32_t, Locale_ResolveName,
        (const uint8_t *name, uint8_t *outName, uint16_t *outCategory, uint32_t *outCodePage))
{
    /* original stack buffer at [ebp-0x88]; esp after prologue is ebp-0x94, so offset 0xc */
    uint8_t *record = (uint8_t *)guest_frame() + 0xc;

    if (name == NULL) {
        return 0;
    }

    if (name[0] == 'C' && name[1] == '\0') {
        outName[1] = '\0';
        outName[0] = 'C';
        if (outCategory != NULL) {
            outCategory[0] = 0;
            outCategory[1] = 0;
            outCategory[2] = 0;
        }
        if (outCodePage != NULL) {
            *outCodePage = 0;
        }
        return (uint32_t)outName;
    }

    if (CALL(Crt_StrCmp, 0x5f0cec, name) != 0) {
        if (CALL(Crt_StrCmp, 0x5f0c68, name) != 0) {
            if (CALL(Locale_ParseNameRecord, record, name) != 0) {
                return 0;
            }
            if (CALL(Locale_GetQualified, record, &GAME_VAR(uint16_t, ADDR(Locale_QualifiedName)), record) == 0) {
                return 0;
            }
            Locale_CurrentCodePage = Locale_LocaleId;
            CALL(Locale_CombineNameRecord, 0x5f0cec, record);
            if (name[0] == '\0') {
                CALL(Crt_StrCopy, 0x5f0c68, 0x5f0cec);
            } else {
                CALL(Crt_StrCopy, 0x5f0c68, name);
            }
        }
    }

    if (outCategory != NULL) {
        CALL(Memory_MoveBlock, outCategory, &GAME_VAR(uint16_t, ADDR(Locale_QualifiedName)), 6);
    }
    if (outCodePage != NULL) {
        CALL(Memory_MoveBlock, outCodePage, &Locale_CurrentCodePage, 4);
    }
    CALL(Crt_StrCopy, outName, 0x5f0cec);
    return ADDR(Locale_RecordName);
}
