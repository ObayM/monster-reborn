#include "../decomp.h"

/* builds and sends a batch of UI/effect commands for the current step of a state machine; arg is the sink object */
GAME_FN(0x47ed50, THISCALL, uint32_t, CardAlbum_DrawDecorations, (uint8_t *self, uint8_t *arg)) {
    int32_t tbl[32] = {
        0,0,0,0,0,0,0,0,
        2,2,0,1,0,1,0,1,
        1,0,1,0,1,0,1,0,
        2,2,2,2,0,2,1,2
    };
    int32_t s[4];
    uint8_t *sub = self + 0x37c;
    uint32_t obj3cc, vt, v, r;
    int32_t val, v2, quot, rem, e, t;
    int32_t *base;
    int32_t cnt;

    cnt = FIELD(int32_t, self, 0x40c) + 1;
    FIELD(int32_t, self, 0x40c) = cnt;
    if ((uint8_t)cnt == 0x10) {
        uint32_t r1 = CALL(Random_Next, ADDR(Rand_Twister));
        uint32_t r2 = CALL(Random_Next, ADDR(Rand_Twister));
        FIELD(int32_t, self, 0x40c) = FIELD(int32_t, self, 0x40c) + (int32_t)(((r1 & 3) << 8) + (r2 & 0x7f));
    }
    v2 = FIELD(int32_t, self, 0x40c);
    val = 0;
    if ((v2 & 0xff) < 0x10) {
        int32_t idx = ((v2 >> 1) & 0x7f) + ((((v2 + ((v2 >> 31) & 0xff)) >> 8) & 3) * 8);
        if (tbl[idx] != 0) val = tbl[idx] + 0x12;
    }
    s[0] = val;
    s[2] = val;
    base = FIELD(int32_t *, self, 0x384);
    obj3cc = FIELD(uint32_t, self, 0x3cc);
    e = base[val * 2 + 1];
    CALL_THIS(((uint32_t *)*(uint32_t *)obj3cc)[0], obj3cc, (uint32_t)(uintptr_t)s);
    CALL_THIS(((uint32_t *)*(uint32_t *)sub)[2], sub, s[0], 0xffffffff);
    FIELD(int32_t *, sub, 0x28)[s[0]] = 0;
    rem = e % 1000;
    quot = e / 1000;
    s[3] = rem;
    s[1] = quot;
    CALL_THIS(((uint32_t *)*(uint32_t *)arg)[3], arg,
              FIELD(uint32_t *, sub, 0x60)[s[0] * 2 + 1], quot, rem, 0, 0, 0);

    if (s[2] == 0) {
        s[2] = 0xff;
        t = (GAME_VAR(int32_t, ADDR(Math_Cosines) + 0) , Math_Cosines[(GAME_VAR(int32_t, ADDR(Game_FrameCount)) * 8 - 0x80) & 0x1ff]);
        t = (t >> 9) + 0x80;
        if (t <= 0xff) s[2] = t;
        s[0] = 0x13;
        obj3cc = FIELD(uint32_t, sub, 0x50);
        CALL_THIS(((uint32_t *)*(uint32_t *)obj3cc)[0], obj3cc, (uint32_t)(uintptr_t)s);
        CALL_THIS(((uint32_t *)*(uint32_t *)sub)[2], sub, s[0], 0xffffffff);
        FIELD(int32_t *, sub, 0x28)[s[0]] = 0;
        CALL_THIS(((uint32_t *)*(uint32_t *)arg)[6], arg,
                  FIELD(uint32_t *, sub, 0x60)[s[0] * 2 + 1], s[1], s[3], s[2], 0, 0, 0);
    }

    {
        int32_t f42c = FIELD(int32_t, self, 0x42c);
        s[2] = FIELD(int32_t, FIELD(uint8_t *, self, 0x384), 0xc);
        s[0] = (f42c == -1) + 1;
    }
    obj3cc = FIELD(uint32_t, sub, 0x50);
    CALL_THIS(((uint32_t *)*(uint32_t *)obj3cc)[0], obj3cc, (uint32_t)(uintptr_t)s);
    CALL_THIS(((uint32_t *)*(uint32_t *)sub)[2], sub, s[0], 0xffffffff);
    FIELD(int32_t *, sub, 0x28)[s[0]] = 0;
    rem = s[2] % 1000;
    quot = s[2] / 1000;
    vt = *(uint32_t *)arg;
    CALL_THIS(((uint32_t *)vt)[3], arg,
              FIELD(uint32_t *, sub, 0x60)[s[0] * 2 + 1], quot, rem, 0, 0, 0);

    if (FIELD(int32_t, self, 0x42c) == 0x32 && FIELD(int32_t, self, 0x424) > 0) {
        int32_t ev = FIELD(int32_t, FIELD(uint8_t *, self, 0x384), 0x2c);
        uint32_t g = (uint32_t)Mouse_Object;
        s[1] = ev;
        r = CALL_THIS(((uint32_t *)*(uint32_t *)g)[3], g);
        s[0] = (int32_t)((r & 0xff) + 5);
        obj3cc = FIELD(uint32_t, sub, 0x50);
        CALL_THIS(((uint32_t *)*(uint32_t *)obj3cc)[0], obj3cc, (uint32_t)(uintptr_t)s);
        CALL_THIS(((uint32_t *)*(uint32_t *)sub)[2], sub, s[0], 0xffffffff);
        FIELD(int32_t *, sub, 0x28)[s[0]] = 0;
        rem = ev % 1000;
        quot = s[1] / 1000;
        vt = *(uint32_t *)arg;
        s[1] = (int32_t)vt;
        CALL_THIS(((uint32_t *)vt)[2], arg,
                  FIELD(uint32_t *, sub, 0x60)[s[0] * 2 + 1], quot, rem, 0, 0, 0);
    }

    if (FIELD(int32_t, self, 0x42c) == 0x33 &&
        FIELD(int32_t, self, 0x424) < FIELD(int32_t, self, 0x438) - 1) {
        int32_t ev = FIELD(int32_t, FIELD(uint8_t *, self, 0x384), 0x3c);
        uint32_t g = (uint32_t)Mouse_Object;
        s[1] = ev;
        r = CALL_THIS(((uint32_t *)*(uint32_t *)g)[3], g);
        s[0] = (int32_t)((r & 0xff) + 7);
        obj3cc = FIELD(uint32_t, sub, 0x50);
        CALL_THIS(((uint32_t *)*(uint32_t *)obj3cc)[0], obj3cc, (uint32_t)(uintptr_t)s);
        CALL_THIS(((uint32_t *)*(uint32_t *)sub)[2], sub, s[0], 0xffffffff);
        FIELD(int32_t *, sub, 0x28)[s[0]] = 0;
        rem = ev % 1000;
        quot = s[1] / 1000;
        vt = *(uint32_t *)arg;
        s[1] = (int32_t)vt;
        CALL_THIS(((uint32_t *)vt)[2], arg,
                  FIELD(uint32_t *, sub, 0x60)[s[0] * 2 + 1], quot, rem, 0, 0, 0);
    }

    s[0] = 3;
    obj3cc = FIELD(uint32_t, sub, 0x50);
    CALL_THIS(((uint32_t *)*(uint32_t *)obj3cc)[0], obj3cc, (uint32_t)(uintptr_t)s);
    CALL_THIS(((uint32_t *)*(uint32_t *)sub)[2], sub, s[0], 0xffffffff);
    FIELD(int32_t *, sub, 0x28)[s[0]] = 0;
    v = FIELD(uint32_t *, sub, 0x60)[s[0] * 2 + 1];
    FIELD(int32_t, self, 0x378) = 10;
    FIELD(uint32_t, self, 0x374) = v;
    {
        int32_t a = FIELD(int32_t, FIELD(uint8_t *, self, 0x384), 0x1c);
        int32_t c = FIELD(int32_t, self, 0x424);
        if (c < 0) c = FIELD(int32_t, self, 0x428);
        c++;
        CALL(NumberFont_DrawCentered, self + 0x370, arg, a / 1000, a % 1000, c, 0, 0);
    }
    {
        int32_t b = FIELD(int32_t, FIELD(uint8_t *, self, 0x384), 0x24);
        int32_t c = FIELD(int32_t, self, 0x438);
        return CALL(NumberFont_DrawCentered, self + 0x370, arg, b / 1000, b % 1000, c, 0, 0);
    }
}
