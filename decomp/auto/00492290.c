#include "../decomp.h"

/* write/read helper: calls the underlying stream's vtable[3](buf,count); on a short result with the flag set, calls vtable[4]() and retries for the remainder */
GAME_FN(0x492290, THISCALL, int32_t, Stream_Transfer_492290, (uint8_t *self, uint32_t buf, uint32_t count)) {
    uint32_t *obj;
    uint32_t done, more;
    if (count == 0 || buf == 0) {
        return 0;
    }
    obj = FIELD(uint32_t *, self, -0xc);
    done = CALL_THIS(((uint32_t *)*obj)[3], obj, buf, count);
    if (done != count && FIELD(uint8_t, self, -8) != 0) {
        obj = FIELD(uint32_t *, self, -0xc);
        CALL_THIS(((uint32_t *)*obj)[4], obj);
        obj = FIELD(uint32_t *, self, -0xc);
        more = CALL_THIS(((uint32_t *)*obj)[3], obj, done + buf, count - done);
        done += more;
    }
    return (int32_t)done;
}
