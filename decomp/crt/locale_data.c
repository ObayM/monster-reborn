/* Time, number and money formats of a locale */
#include "../decomp.h"

/* the C runtime's __init_locale time data: rebuild it when the locale says it changed; returns 1 on failure */
GAME_FN(0x5c8525, CDECLCALL, uint32_t, Locale_InitTime, (void)) {
#define OLD_TIME_DATA Locale_TimeData
    uint32_t data = 0;
    if (Locale_TimeDirty != 0) {
        data = (uint32_t)CALL(Crt_Calloc, 1, 0xac);
        if (data == 0) return 1;
        if (CALL(Locale_LoadTimeStrings, data) != 0) {
            CALL(Locale_FreeTimeStrings, data);
            CALL(Crt_Free, data);
            return 1;
        }
    }
    Locale_TimeStrings = data ? data : ADDR(Locale_DefaultTimeStrings);
    CALL(Locale_FreeTimeStrings, OLD_TIME_DATA);
    CALL(Crt_Free, OLD_TIME_DATA);
    OLD_TIME_DATA = data;
    return 0;
}

/* reads the locale's time strings into a struct, one field at a time; 0xffffffff if there is no struct */
GAME_FN(0x5c85b6, CDECLCALL, uint32_t, Locale_LoadTimeStrings, (uint32_t base)) {
    /* locale character, offset in the struct */
    static const uint16_t tab[39][2] = {
        {0x31,0x04},{0x32,0x08},{0x33,0x0c},{0x34,0x10},{0x35,0x14},{0x36,0x18},{0x37,0x00},
        {0x2a,0x20},{0x2b,0x24},{0x2c,0x28},{0x2d,0x2c},{0x2e,0x30},{0x2f,0x34},{0x30,0x1c},
        {0x44,0x38},{0x45,0x3c},{0x46,0x40},{0x47,0x44},{0x48,0x48},{0x49,0x4c},{0x4a,0x50},
        {0x4b,0x54},{0x4c,0x58},{0x4d,0x5c},{0x4e,0x60},{0x4f,0x64},{0x38,0x68},{0x39,0x6c},
        {0x3a,0x70},{0x3b,0x74},{0x3c,0x78},{0x3d,0x7c},{0x3e,0x80},{0x3f,0x84},{0x40,0x88},
        {0x41,0x8c},{0x42,0x90},{0x43,0x94},{0x28,0x98}
    };
    uint32_t first_lcid = Locale_TimeCountryA;
    uint32_t second_lcid = Locale_TimeCountryB;
    uint32_t result = 0;
    int i;
    if (base == 0) {
        return 0xffffffff;
    }
    for (i = 0; i < 39; i++) {
        result |= CALL(Locale_ReadSetting, 1, first_lcid, tab[i][0], base + tab[i][1]);
    }
    result |= CALL(Locale_ReadSetting, 1, first_lcid, 0x29, base + 0x9c);
    result |= CALL(Locale_ReadSetting, 1, second_lcid, 0x1f, base + 0xa0);
    result |= CALL(Locale_ReadSetting, 1, second_lcid, 0x20, base + 0xa4);
    result |= CALL(Locale_ReadSetting, 1, second_lcid, 0x1003, base + 0xa8);
    return result;
}

/* frees every string the time data points at, in the original's order */
GAME_FN(0x5c8904, CDECLCALL, void, Locale_FreeTimeStrings, (uint32_t *time_data)) {
    if (time_data == NULL) return;
    CALL(Crt_Free, time_data[1]);
    CALL(Crt_Free, time_data[2]);
    CALL(Crt_Free, time_data[3]);
    CALL(Crt_Free, time_data[4]);
    CALL(Crt_Free, time_data[5]);
    CALL(Crt_Free, time_data[6]);
    CALL(Crt_Free, time_data[0]);
    CALL(Crt_Free, time_data[8]);
    CALL(Crt_Free, time_data[9]);
    CALL(Crt_Free, time_data[10]);
    CALL(Crt_Free, time_data[11]);
    CALL(Crt_Free, time_data[12]);
    CALL(Crt_Free, time_data[13]);
    CALL(Crt_Free, time_data[7]);
    CALL(Crt_Free, time_data[14]);
    CALL(Crt_Free, time_data[15]);
    CALL(Crt_Free, time_data[16]);
    CALL(Crt_Free, time_data[17]);
    CALL(Crt_Free, time_data[18]);
    CALL(Crt_Free, time_data[19]);
    CALL(Crt_Free, time_data[20]);
    CALL(Crt_Free, time_data[21]);
    CALL(Crt_Free, time_data[22]);
    CALL(Crt_Free, time_data[23]);
    CALL(Crt_Free, time_data[24]);
    CALL(Crt_Free, time_data[25]);
    CALL(Crt_Free, time_data[26]);
    CALL(Crt_Free, time_data[27]);
    CALL(Crt_Free, time_data[28]);
    CALL(Crt_Free, time_data[29]);
    CALL(Crt_Free, time_data[30]);
    CALL(Crt_Free, time_data[31]);
    CALL(Crt_Free, time_data[32]);
    CALL(Crt_Free, time_data[33]);
    CALL(Crt_Free, time_data[34]);
    CALL(Crt_Free, time_data[35]);
    CALL(Crt_Free, time_data[36]);
    CALL(Crt_Free, time_data[37]);
    CALL(Crt_Free, time_data[38]);
    CALL(Crt_Free, time_data[39]);
    CALL(Crt_Free, time_data[40]);
    CALL(Crt_Free, time_data[41]);
    CALL(Crt_Free, time_data[42]);
}

/* the C runtime's __init_numeric: the current locale's decimal point, thousands separator and grouping */
#define POINT Locale_DecimalPointPtr
#define THOUSANDS Locale_ThousandsSep
#define GROUPING Locale_Grouping
#define LCONV GAME_VAR(uint32_t *, ADDR(Locale_Conventions))

/* lets go of the three numeric strings and empties their slots */
static void Locale_FreeNumericStrings(void) {
    CALL(Crt_Free, POINT);
    CALL(Crt_Free, THOUSANDS);
    CALL(Crt_Free, GROUPING);
    POINT = THOUSANDS = GROUPING = 0;
}

GAME_FN(0x5c8a94, CDECLCALL, int, Locale_InitNumeric, (void)) {
    uint32_t country = Locale_NumericCountry;

    if (Locale_NumericDirty != 0) {
        uint32_t failed = CALL(Locale_ReadSetting, 1, country, 0xe, &POINT);
        failed |= CALL(Locale_ReadSetting, 1, country, 0xf, &THOUSANDS);
        failed |= CALL(Locale_ReadSetting, 1, country, 0x10, &GROUPING);
        CALL(Locale_FixGrouping, GROUPING);
        if (failed) {
            Locale_FreeNumericStrings();
            return -1;
        }
        if (LCONV[0] != 0x5f20c8)
            for (int i = 0; i < 3; i++)
                CALL(Crt_Free, LCONV[i]);
        LCONV[0] = POINT;
        LCONV[1] = THOUSANDS;
        LCONV[2] = GROUPING;
    } else {
        Locale_FreeNumericStrings();
        LCONV[0] = CALL(Crt_Malloc, 2);
        if (!LCONV[0]) return -1;
        CALL(Crt_StrCopy, LCONV[0], 0x5ebb00);
        LCONV[1] = CALL(Crt_Malloc, 2);
        if (!LCONV[1]) return -1;
        *(char *)LCONV[1] = '\0';
        LCONV[2] = CALL(Crt_Malloc, 2);
        if (!LCONV[2]) return -1;
        *(char *)LCONV[2] = '\0';
    }

    char decimal = *(char *)LCONV[0];
    Locale_UsesDotPoint = 1;
    GAME_VAR(char, ADDR(Locale_DecimalPoint)) = decimal;
    return 0;
}

#define OLD GAME_VAR(uint32_t *, ADDR(Locale_OldMonetaryPtr))

GAME_FN(0x5c8c69, CDECLCALL, uint32_t, Locale_InitMonetary, (void)) {
    uint32_t *fresh = NULL;
    uint32_t *fields = (uint32_t *)ADDR(Locale_MonetaryStrings);   /* the built-in default */

    if (Locale_MonetaryDirty) {
        fresh = (uint32_t *)CALL(Crt_Calloc, 1, 0x30);
        if (!fresh) return 1;
        if (CALL(Locale_ReadMonetaryFields, fresh)) {
            CALL(Locale_FreeMonetaryStrings, fresh);
            CALL(Crt_Free, fresh);
            return 1;
        }
        fields = fresh;
    }
    for (int i = 0; i < 3; i++) fields[i] = LCONV[i];
    LCONV = fields;
    CALL(Locale_FreeMonetaryStrings, OLD);
    CALL(Crt_Free, OLD);
    OLD = fresh;
    return 0;
}

/* reads a batch of monetary fields into a struct via Locale_ReadSetting, ORing the results; -1 if the pointer is NULL */
GAME_FN(0x5c8d34, CDECLCALL, uint32_t, Locale_ReadMonetaryFields, (uint8_t *fields)) {
    if (fields == NULL) return 0xffffffff;

    uint32_t country = Locale_MonetaryCountry;
    uint32_t failed = CALL(Locale_ReadSetting, 1, country, 0x15, fields + 0xc);
    failed |= CALL(Locale_ReadSetting, 1, country, 0x14, fields + 0x10);
    failed |= CALL(Locale_ReadSetting, 1, country, 0x16, fields + 0x14);
    failed |= CALL(Locale_ReadSetting, 1, country, 0x17, fields + 0x18);
    failed |= CALL(Locale_ReadSetting, 1, country, 0x18, fields + 0x1c);
    CALL(Locale_FixGrouping, FIELD(uint32_t, fields, 0x1c));
    failed |= CALL(Locale_ReadSetting, 1, country, 0x50, fields + 0x20);
    failed |= CALL(Locale_ReadSetting, 1, country, 0x51, fields + 0x24);
    failed |= CALL(Locale_ReadSetting, 0, country, 0x1a, fields + 0x28);
    failed |= CALL(Locale_ReadSetting, 0, country, 0x19, fields + 0x29);
    failed |= CALL(Locale_ReadSetting, 0, country, 0x54, fields + 0x2a);
    failed |= CALL(Locale_ReadSetting, 0, country, 0x55, fields + 0x2b);
    failed |= CALL(Locale_ReadSetting, 0, country, 0x56, fields + 0x2c);
    failed |= CALL(Locale_ReadSetting, 0, country, 0x57, fields + 0x2d);
    failed |= CALL(Locale_ReadSetting, 0, country, 0x52, fields + 0x2e);
    failed |= CALL(Locale_ReadSetting, 0, country, 0x53, fields + 0x2f);
    return failed;
}

/* converts ASCII digits in a string to their values (0-9) in place and deletes ';' characters */
GAME_FN(0x5c8e56, CDECLCALL, void, Locale_FixGrouping, (char *s)) {
    char c = *s;
    while (c != '\0') {
        if (c < '0' || c > '9') {
            if (c == ';') {
                /* drop it and stay on the same character, the rest moves one up */
                char *p = s;
                do {
                    *p = p[1];
                    p++;
                } while (*p != '\0');
                c = *s;
                continue;
            }
        } else {
            *s = (char)(c - '0');
        }
        s++;
        c = *s;
    }
}

/* frees the owned string/data pointers of a locale-info style struct unless it is the static default */
GAME_FN(0x5c8e8d, CDECLCALL, void, Locale_FreeMonetaryStrings, (uint32_t *p)) {
    if (p != NULL && p[3] != ADDR(Locale_DefaultMonetaryStr)) {
        CALL(Crt_Free, p[3]);
        CALL(Crt_Free, p[4]);
        CALL(Crt_Free, p[5]);
        CALL(Crt_Free, p[6]);
        CALL(Crt_Free, p[7]);
        CALL(Crt_Free, p[8]);
        CALL(Crt_Free, p[9]);
    }
}

/* CRT code-page setup (setSBCS-style): rebuilds the single-byte ctype/case tables for the current code page */
GAME_FN(0x5c8edb, CDECLCALL, uint32_t, Locale_BuildCtypeTables, (void)) {
    uint8_t cpinfo[0x14];
    uint16_t *tab14;
    uint16_t *tab10;
    uint8_t *bytes;
    uint16_t *wide;

    bytes = NULL;
    wide = NULL;
    if (Locale_CtypeId == 0) {
        Ctype_Table = ADDR(Ctype_DefaultWideTable);
        Ctype_WideTable = ADDR(Ctype_DefaultWideTable);
        CALL(Crt_Free, Locale_UpperTablePtr);
        CALL(Crt_Free, Locale_LowerTablePtr);
        Locale_UpperTablePtr = 0;
        Locale_LowerTablePtr = 0;
        return 0;
    }
    if (Locale_CodePage == 0) {
        if (CALL(Locale_ReadSetting, 0, Locale_CodePageCountry, 0x1004, &Locale_CodePage) != 0) goto fail;
    }
    tab14 = (uint16_t *)CALL(Crt_Malloc, 0x202);
    tab10 = (uint16_t *)CALL(Crt_Malloc, 0x202);
    bytes = (uint8_t *)CALL(Crt_Malloc, 0x101);
    wide = (uint16_t *)CALL(Crt_Malloc, 0x202);
    if (tab14 == NULL || tab10 == NULL || bytes == NULL || wide == NULL) goto fail;

    for (int32_t i = 0; i < 0x100; i++) bytes[i] = (uint8_t)i;
    if (WIN32(GetCPInfo, Locale_CodePage, cpinfo) == 0) goto fail;
    if (*(uint32_t *)cpinfo > 2) goto fail;  /* MaxCharSize: (uint16_t) at +0 per movzx, upper half zero */
    Locale_MaxCharBytes = (int32_t)*(uint16_t *)cpinfo;
    if (Locale_MaxCharBytes > 1 && cpinfo[6] != 0) {
        uint8_t *p = &cpinfo[7];
        while (*p != 0) {
            int32_t c = p[-1];
            int32_t e = *p;
            while (c <= e) {
                bytes[c] = 0;
                c++;
                e = *p;
            }
            p += 2;
            if (p[-1] == 0) break;
        }
    }
    if (CALL(Crt_GetStringTypeA, 1, bytes, 0x100, tab14 + 1, 0, 0, 0) == 0) goto fail;
    tab14[0] = 0;
    for (int32_t i = 0; i < 0x100; i++) wide[i] = (uint16_t)i;
    if (CALL(CRT_GetStringTypeW, 1, wide, 0x100, tab10 + 1, 0, 0) == 0) goto fail;
    tab10[0] = 0;
    if (Locale_MaxCharBytes > 1 && cpinfo[6] != 0) {
        uint8_t *p = &cpinfo[7];
        while (*p != 0) {
            int32_t c = p[-1];
            if (c <= (int32_t)*p) {
                uint16_t *w = tab14 + c + 1;
                do {
                    *w = 0x8000;
                    c++;
                    w++;
                } while (c <= (int32_t)*p);
            }
            p += 2;
            if (p[-1] == 0) break;
        }
    }
    Ctype_WideTable = (uint32_t)(tab10 + 1);
    Ctype_Table = (uint32_t)(tab14 + 1);
    if (Locale_UpperTablePtr != 0) CALL(Crt_Free, Locale_UpperTablePtr);
    Locale_UpperTablePtr = (uint32_t)tab14;
    if (Locale_LowerTablePtr != 0) CALL(Crt_Free, Locale_LowerTablePtr);
    Locale_LowerTablePtr = (uint32_t)tab10;
    CALL(Crt_Free, (uint32_t)bytes);
    CALL(Crt_Free, (uint32_t)wide);
    return 0;

fail:
    CALL(Crt_Free, (uint32_t)tab14);
    CALL(Crt_Free, (uint32_t)tab10);
    CALL(Crt_Free, (uint32_t)bytes);
    CALL(Crt_Free, (uint32_t)wide);
    return 1;
}

/* returns zero */
GAME_FN(0x5c9120, CDECLCALL, uint32_t, Locale_InitCollate, (void)) {
    return 0;
}
