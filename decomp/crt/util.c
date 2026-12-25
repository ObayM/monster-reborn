/* Random numbers, array iterators, qsort */
#include "../decomp.h"

/* stores the seed in the per-thread data's rand state and returns the pointer to it */
GAME_FN(0x5c3bf5, CDECLCALL, uint32_t, Rand_SetSeed, (uint32_t seed)) {
    uint32_t thread = CALL(Crt_GetPtd);
    FIELD(uint32_t, thread, 0x14) = seed;
    return thread;
}

/* the C library's rand */
GAME_FN(0x5c3c02, CDECLCALL, int, Rand_Next, (void)) {
    uint32_t thread = CALL(Crt_GetPtd);
    uint32_t *state = &FIELD(uint32_t, thread, 0x14);
    *state = *state * 214013 + 2531011;
    return *state >> 16 & 0x7fff;
}

/* Calls the destructor on each element of an array, last one first. */
GAME_FN(0x5c3c2d, STDCALL, void, Array_DestructEach, (uint32_t element, uint32_t size, uint32_t count, uint32_t dtor)) {
    element += size * count;
    while ((int32_t)--count >= 0) {
        element -= size;
        CALL_THIS(dtor, element);
    }
}

/* Calls the function once per element, stepping back from the given one. */
GAME_FN(0x5c3cad, STDCALL, void, Array_UnwindDestruct, (uint32_t element, uint32_t size, uint32_t count, uint32_t dtor)) {
    while ((int32_t)--count >= 0) {
        element -= size;
        CALL_THIS(dtor, element);
    }
}

/* the C library's memchr */
GAME_FN(0x5c3d10, CDECLCALL, const uint8_t *, Mem_FindByte, (const uint8_t *p, uint8_t c, uint32_t size)) {
    for (; size != 0; size--, p++)
        if (*p == c) return p;
    return NULL;
}

/* does nothing */
GAME_FN(0x5c3e06, CDECLCALL, void, Crt_Nop, (void)) {}

/* CRT float-conversion hook table initializer */
GAME_FN(0x5c3e07, CDECLCALL, void, FloatHooks_Init, (void)) {
    Float_CropZerosHook = AT_Crt_CropZeros;
    Float_FormatHook = AT_Crt_FormatFloat;
    Float_AssignHook = AT_Crt_FloatAssign;
    Float_ForcePointHook = AT_Crt_InsertDecimalPoint;
    Float_IsPositiveHook = AT_Crt_IsPositive;
    Float_FormatFnHook = AT_Crt_FormatFloat;
}

/* calls a constructor once for each of count elements */
GAME_FN(0x5c3e67, STDCALL, void, Array_ConstructEach, (uint8_t *ptr, int32_t stride, int32_t count, uint32_t fn, uint32_t unused)) {
    for (int32_t i = 0; i < count; i++) {
        CALL_THIS(fn, ptr);
        ptr += stride;
    }
}

/* The C library's qsort: quicksort with an explicit stack, short ranges go to the short sort. */
GAME_FN(0x5c3ee9, CDECLCALL, void, Qsort_Sort, (uint32_t base, uint32_t count, uint32_t width, uint32_t compare)) {
    uint32_t low_stack[30];
    uint32_t high_stack[30];
    uint32_t *low_top, *high_top;
    int32_t depth;
    uint32_t low, high, up, down, size;

    if (count < 2 || width == 0) {
        return;
    }
    depth = 0;
    high = base + (count - 1) * width;
    low = base;
    high_top = high_stack;
    low_top = low_stack;
sort_range:
    size = (high - low) / width + 1;
    if (size > 8) {
        CALL(Mem_SwapBytes, (size >> 1) * width + low, low, width);
        up = low;
        down = high + width;
        do {
            up += width;
        } while (up <= high && (int32_t)CALL_CDECL(compare, up, low) <= 0);
        do {
            down -= width;
        } while (down > low && (int32_t)CALL_CDECL(compare, down, low) >= 0);
        while (down >= up) {
            CALL(Mem_SwapBytes, up, down, width);
            do {
                up += width;
            } while (up <= high && (int32_t)CALL_CDECL(compare, up, low) <= 0);
            do {
                down -= width;
            } while (down > low && (int32_t)CALL_CDECL(compare, down, low) >= 0);
        }
        CALL(Mem_SwapBytes, low, down, width);

        if ((int32_t)((down - low) - 1) >= (int32_t)(high - up)) {
            if (low + width < down) {
                depth++;
                *low_top = low;
                *high_top = down - width;
                high_top++;
                low_top++;
            }
            if (up < high) {
                low = up;
                goto sort_range;
            }
        } else {
            if (up < high) {
                depth++;
                *low_top = up;
                *high_top = high;
                high_top++;
                low_top++;
            }
            if (low + width < down) {
                high = down - width;
                goto sort_range;
            }
        }
    } else {
        CALL(Qsort_ShortSort, low, high, width, compare);
    }
    depth--;
    low_top--;
    high_top--;
    if (depth < 0) {
        return;
    }
    low = *low_top;
    high = *high_top;
    goto sort_range;
}

/* MSVC CRT qsort shortsort: selection sort of [lo, hi] with element width and comparator */
GAME_FN(0x5c403d, CDECLCALL, void, Qsort_ShortSort, (uint32_t lo, uint32_t hi, uint32_t width, uint32_t comp)) {
    uint32_t first, max, p;

    if (hi <= lo) return;
    first = lo + width;
    do {
        max = lo;
        for (p = first; p <= hi; p += width)
            if ((int32_t)CALL_CDECL(comp, p, max) > 0) max = p;
        CALL(Mem_SwapBytes, max, hi, width);
        hi -= width;
    } while (hi > lo);
}

/* swaps n bytes between two buffers */
GAME_FN(0x5c408b, CDECLCALL, void, Mem_SwapBytes, (uint8_t *a, uint8_t *b, int32_t n)) {
    if (a == b) return;
    while (n != 0) {
        uint8_t t = *a;
        *a++ = *b;
        *b++ = t;
        n--;
    }
}

/* _itoa: lets the unsigned worker handle the digits, only the sign for radix 10 is ours */
GAME_FN(0x5c4e3b, CDECLCALL, uint32_t, Crt_IntToString, (int32_t value, uint32_t buf, int32_t radix)) {
    uint32_t negative = radix == 10 && value < 0;
    CALL(Crt_UintToString, value, buf, radix, negative);
    return buf;
}

/* CRT _xtoa: writes the digits of an unsigned value in the given radix, with an optional leading '-' */
GAME_FN(0x5c4e68, CDECLCALL, void, Crt_UintToString, (uint32_t val, char *buf, uint32_t radix, int32_t is_neg)) {
    char *first;
    char *p = buf;
    if (is_neg != 0) {
        *p = '-';
        p++;
        val = (uint32_t)(0 - val);
    }
    first = p;
    do {
        uint32_t digit = val % radix;
        val = val / radix;
        if (digit > 9) {
            *p = (char)(digit + 0x57);
        } else {
            *p = (char)(digit + 0x30);
        }
        p++;
    } while (val > 0);
    *p = '\0';
    p--;
    do {
        char t = *p;
        *p = *first;
        *first = t;
        p--;
        first++;
    } while (first < p);
}

/* what the compiler calls to divide unsigned 64-bit numbers */
GAME_FN(0x5c4ed0, STDCALL, uint64_t, Crt_DivideU64, (uint32_t a_low, uint32_t a_high, uint32_t b_low, uint32_t b_high)) {
    uint64_t a = (uint64_t)a_high << 32 | a_low, b = (uint64_t)b_high << 32 | b_low;
    return a / b;
}

/* what the compiler calls to multiply 64-bit numbers */
GAME_FN(0x5c4f40, STDCALL, uint64_t, Crt_Multiply64, (uint32_t a_low, uint32_t a_high, uint32_t b_low, uint32_t b_high)) {
    uint64_t a = (uint64_t)a_high << 32 | a_low, b = (uint64_t)b_high << 32 | b_low;
    return a * b;
}

/* type_info destructor: back to the empty state, freeing the name under the CRT lock */
GAME_FN(0x5c4f74, THISCALL, uint32_t, TypeInfo_Destruct, (uint8_t *self)) {
    FIELD(uint32_t, self, 0) = ADDR(TypeInfo_Vtable);
    CALL(Crt_Lock, 0x1b);
    void *name = (void *)FIELD(uint32_t, self, 4);
    if (name) {
        CALL(Crt_Free, name);
    }
    return CALL(Crt_Unlock, 0x1b);
}

GAME_DELETE(0x5c4f9d, TypeInfo_Delete, TypeInfo_Destruct)

/* what `throw` calls. The exception's record holds its number, its flags and the count of values */
GAME_FN(0x5c4fb9, STDCALL, uint32_t, Crt_ThrowException, (uint32_t object, uint32_t type)) {
    const uint32_t *record = (const uint32_t *)ADDR(Crt_MsvcExceptionRecord);
    uint32_t args[3] = { record[5], object, type };
    return WIN32(RaiseException, record[0], record[1], record[4], args);
}

/* what the compiler calls to divide 64-bit numbers */
GAME_FN(0x5c5000, STDCALL, uint64_t, Crt_DivideI64, (uint32_t a_low, uint32_t a_high, uint32_t b_low, uint32_t b_high)) {
    int64_t a = (int64_t)((uint64_t)a_high << 32 | a_low), b = (int64_t)((uint64_t)b_high << 32 | b_low);
    return b == -1 ? -(uint64_t)a : a / b;
}

/* what the compiler calls for the rest of a 64-bit division */
GAME_FN(0x5c5bc0, STDCALL, uint64_t, Crt_ModuloI64, (uint32_t a_low, uint32_t a_high, uint32_t b_low, uint32_t b_high)) {
    int64_t a = (int64_t)((uint64_t)a_high << 32 | a_low);
    int64_t b = (int64_t)((uint64_t)b_high << 32 | b_low);
    return b == -1 ? 0 : a % b;
}

/* what the compiler calls for the rest of an unsigned 64-bit division */
GAME_FN(0x5ca170, STDCALL, uint64_t, Crt_ModuloU64, (uint32_t a_low, uint32_t a_high, uint32_t b_low, uint32_t b_high)) {
    uint64_t a = (uint64_t)a_high << 32 | a_low, b = (uint64_t)b_high << 32 | b_low;
    return a % b;
}
