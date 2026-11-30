#include "../decomp.h"

static uint32_t strlen_566f30(const char *p) {
    uint32_t n = 0;
    while (p[n]) n++;
    return n;
}

static int cmpName_566f30(const uint8_t *s, uint32_t n, const char *lit) {
    uint32_t len = strlen_566f30(lit);
    uint32_t i;
    if (n != len) return 0;
    for (i = 0; i < n; i++) {
        if (s[i] != (uint8_t)lit[i]) return 0;
    }
    return 1;
}

/* checks whether a ref-counted string is a standard window class name (BUTTON/COMBOBOX/EDIT/LISTBOX/MDICLIENT/SCROLLBAR/STATIC), then releases it */
GAME_FN(0x566f30, STDCALL, uint32_t, WndClass_IsStandard_566f30, (uint32_t a1, uint8_t *str, uint32_t len, uint32_t a4)) {
    uint32_t obj[4];
    uint32_t result;
    obj[0] = a1; obj[1] = (uint32_t)str; obj[2] = len; obj[3] = a4;

    if (CALL_THIS(0x4796e0, obj, 0, len, 0x5ecf04, strlen_566f30((const char *)0x5ecf04)) == 0) {
        result = 1;
    } else if (CALL_THIS(0x4796e0, obj, 0, len, 0x5ecef8, strlen_566f30((const char *)0x5ecef8)) == 0) {
        result = 1;
    } else if (CALL_THIS(0x4796e0, obj, 0, len, 0x5ecef0, strlen_566f30((const char *)0x5ecef0)) == 0) {
        result = 1;
    } else if (CALL_THIS(0x4796e0, obj, 0, len, 0x5ec95c, strlen_566f30((const char *)0x5ec95c)) == 0) {
        result = 1;
    } else if (cmpName_566f30(str, len, (const char *)0x5ecee4)) {
        result = 1;
    } else if (cmpName_566f30(str, len, (const char *)0x5eced8)) {
        result = 1;
    } else if (cmpName_566f30(str, len, (const char *)0x5eced0)) {
        result = 1;
    } else {
        result = 0;
    }

    if (str != 0) {
        uint8_t b = str[-1];
        if (b == 0 || b == 0xff) {
            CALL_CDECL(0x54a2d0, str - 1);
        } else {
            str[-1] = (uint8_t)(b - 1);
        }
    }
    return result;
}
