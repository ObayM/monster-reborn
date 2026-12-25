#include "../decomp.h"

/* shared string buffer helper: releases or reallocates the buffer based on requested size */
typedef struct Str54 {
    uint32_t reserved; /* 0x00 */
    uint32_t data;     /* 0x04  pointer to string data, refcount byte at data-1 */
    uint32_t length;   /* 0x08 */
    uint32_t capacity; /* 0x0c */
} Str54;
_Static_assert(offsetof(Str54, data) == 4 && offsetof(Str54, length) == 8 &&
               offsetof(Str54, capacity) == 0xc, "Str54");

GAME_FN(0x54cf60, THISCALL, uint32_t, WideString_Reserve,
        (Str54 *self, uint32_t n, uint32_t flag))
{
    uint32_t eax;
    uint32_t ret;
    uint32_t cap;
    uint8_t cl;

    if (n > 0x7ffffffdu) {
        CALL(String_ThrowLengthError);
    }

    eax = self->data;
    if (eax != 0) {
        cl = *(uint8_t *)(eax - 1);
        if (cl != 0 && cl != 0xff) {
            if (n == 0) {
                *(uint8_t *)(eax - 1) = (uint8_t)(cl - 1);
                self->data = 0;
                self->length = 0;
                self->capacity = 0;
                return eax & 0xffffff00u;
            }
            ret = CALL(WideString_Grow, self, n);
            return (ret & 0xffffff00u) | 1u;
        }
    }

    cl = (uint8_t)flag;
    if (n == 0) {
        if (cl == 0) {
            if (eax != 0) {
                self->length = 0;
                *(uint16_t *)(void *)eax = 0;
            }
            return eax & 0xffffff00u;
        }

        if (eax == 0) {
            goto zero_fields_n0;
        }

        cl = *(uint8_t *)(eax - 1);
        if (cl == 0 || cl == 0xff) {
            eax = CALL(Mem_Free, eax - 2);
            goto zero_fields_n0;
        }

        *(uint8_t *)(eax - 1) = (uint8_t)(cl - 1);
        self->data = 0;
        self->length = 0;
        self->capacity = 0;
        return eax & 0xffffff00u;

    zero_fields_n0:
        self->data = 0;
        self->length = 0;
        self->capacity = 0;
        return eax & 0xffffff00u;
    }

    if (cl != 0) {
        cap = self->capacity;
        if (cap <= 0x1fu && cap >= n) {
            goto return_one;
        }

        if (eax != 0) {
            cl = *(uint8_t *)(eax - 1);
            if (cl != 0 && cl != 0xff) {
                *(uint8_t *)(eax - 1) = (uint8_t)(cl - 1);
                self->data = 0;
                self->length = 0;
                self->capacity = 0;
                ret = CALL(WideString_Grow, self, n);
                return (ret & 0xffffff00u) | 1u;
            }
            eax = CALL(Mem_Free, eax - 2);
        }

        self->data = 0;
        self->length = 0;
        self->capacity = 0;
        ret = CALL(WideString_Grow, self, n);
        return (ret & 0xffffff00u) | 1u;
    }

    if (self->capacity >= n) {
        goto return_one;
    }

    ret = CALL(WideString_Grow, self, n);
    return (ret & 0xffffff00u) | 1u;

return_one:
    return (eax & 0xffffff00u) | 1u;
}
