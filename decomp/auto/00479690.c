#include "../decomp.h"

/* transfers ownership of the reference, releasing any existing one */
typedef struct ResourceRef ResourceRef;
struct ResourceRef {
    uint8_t flag;       /* 0x00 */
    uint32_t value;     /* 0x04 */
};
_Static_assert(offsetof(ResourceRef, flag) == 0 && offsetof(ResourceRef, value) == 4, "ResourceRef");

GAME_FN(0x479690, THISCALL, ResourceRef *, ResourceRef_Transfer_479690, (ResourceRef *self, ResourceRef *other)) {
    if (self != other) {
        if (self->value != other->value) {
            if (self->flag != 0) {
                CALL_CDECL(0x54a2d0, self->value);
            }
            self->flag = other->flag;
            other->flag = 0;
            self->value = other->value;
            return self;
        }
        self->flag = other->flag;
        other->flag = 0;
    }
    return self;
}
