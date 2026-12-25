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
GAME_FN(0x566f30, STDCALL, uint8_t, WndClass_IsStandard, (uint32_t a1, uint8_t *str, uint32_t len, uint32_t a4)) {
    uint32_t *obj = STACK_ARGS(uint32_t, 0);   /* the by-value string, which the compares get as this */
    uint32_t result, r;

    r = CALL(String_CompareSub, obj, 0, obj[2], STR(0x5ecf04, "BUTTON"), strlen_566f30((const char *)STR(0x5ecf04, "BUTTON")));
    if (r != 0)
        r = CALL(String_CompareSub, obj, 0, obj[2], STR(0x5ecef8, "COMBOBOX"), strlen_566f30((const char *)STR(0x5ecef8, "COMBOBOX")));
    if (r != 0)
        r = CALL(String_CompareSub, obj, 0, obj[2], STR(0x5ecef0, "EDIT"), strlen_566f30((const char *)STR(0x5ecef0, "EDIT")));
    if (r != 0)
        r = CALL(String_CompareSub, obj, 0, obj[2], STR(0x5ec95c, "LISTBOX"), strlen_566f30((const char *)STR(0x5ec95c, "LISTBOX")));

    if (r == 0) {
        result = 1;
    } else {
        const uint8_t *s = (const uint8_t *)obj[1];
        uint32_t n = obj[2];
        result = cmpName_566f30(s, n, (const char *)STR(0x5ecee4, "MDICLIENT"))
              || cmpName_566f30(s, n, (const char *)STR(0x5eced8, "SCROLLBAR"))
              || cmpName_566f30(s, n, (const char *)STR(0x5eced0, "STATIC"));
    }

    uint8_t *p = (uint8_t *)obj[1];
    if (p != 0) {
        uint8_t b = p[-1];
        if (b == 0 || b == 0xff) {
            CALL(sub_54a2d0, p - 1);
        } else {
            p[-1] = (uint8_t)(b - 1);
        }
    }
    return result;
}
