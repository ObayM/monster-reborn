#include "../decomp.h"

/* returns the first value written by vtable slot 0x38 of the object at +4, divided by the int at +8 */
GAME_FN(0x480200, THISCALL, int32_t, sub_480200_480200, (uint8_t *self)) {
    int32_t a, b;
    void **obj = FIELD(void **, self, 4);
    CALL_THIS(((uint32_t *)*obj)[0x38 / 4], obj, &a, &b);
    return a / FIELD(int32_t, self, 8);
}
