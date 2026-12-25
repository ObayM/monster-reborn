#include "../types/bust_up.h"
#include "../pictures.h"

/* reads slot `off` of an object's vtable */
static uint32_t ReadVtMethod(uint8_t *obj, uint32_t off) {
    uint32_t vtable = FIELD(uint32_t, obj, 0);
    return FIELD(uint32_t, (uint8_t *)(uintptr_t)vtable, off);
}

/* runs the start cut-in: makes the stage's layer surface once, then shows the layout's
 * pictures as the timer advances. The reader picks each picture by a key written to the
 * guest stack, the layout's name table gives the show time in seconds.millis */
GAME_FN(0x415580, THISCALL, uint32_t, BustUpStart_Update, (BustUpStart *self)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint8_t *game = (uint8_t *)(uintptr_t)(uint32_t)Game_Instance;
    uint8_t *stage = game + 0x38c;

    if (FIELD(uint32_t, stage, 0x28) == 0) {
        uint32_t created = CALL(Surface_MakeNew);
        uint8_t *layer = stage + 0x24;
        CALL_THIS(ReadVtMethod(layer, 4), layer);
        if (created != 0) {
            FIELD(uint32_t, stage, 0x28) = created;
            FIELD(uint32_t, stage, 0x30) = (uint32_t)(uintptr_t)layer;
            FIELD(uint32_t, stage, 0x2c) = (uint32_t)(uintptr_t)layer;
        }
        uint8_t *screen = (uint8_t *)(uintptr_t)FIELD(uint32_t, stage, 0x28);
        CALL_THIS(ReadVtMethod(screen, 0x68), screen, 0x320, 0x258, 0);
        screen = (uint8_t *)(uintptr_t)FIELD(uint32_t, stage, 0x28);
        *(uint8_t *)(screen + 0x7a) = 1;
    }

    uint8_t *screen = (uint8_t *)(uintptr_t)FIELD(uint32_t, stage, 0x28);

    if (FIELD(uint32_t, self, 0x14) == 0) {
        uint8_t *reader = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x68);
        uint8_t *list = (uint8_t *)self + 0x18;

        FIELD(uint32_t, frame, 0x10) = 0;
        CALL_THIS(ReadVtMethod(reader, 0), reader, frame + 0x10);

        uint32_t index = FIELD(uint32_t, frame, 0x10);
        CALL_THIS(ReadVtMethod(list, 8), list, index, 0xffffffff);

        uint8_t *ages = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x40);
        index = FIELD(uint32_t, frame, 0x10);
        FIELD(uint32_t, ages, index * 4) = 0;

        uint8_t *images = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x78);
        index = FIELD(uint32_t, frame, 0x10);
        uint32_t picture = FIELD(uint32_t, images, index * 8 + 4);
        CALL_THIS(ReadVtMethod(screen, 0x0c), screen, picture, 0, 0, 0, 0, 0);
    }

    if (FIELD(uint32_t, self, 0x14) == 0x80) {
        uint8_t *names = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x20);
        uint8_t *reader = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x68);
        uint8_t *list = (uint8_t *)self + 0x18;
        uint32_t millis = FIELD(uint32_t, names, 0x0c);

        FIELD(uint32_t, frame, 0x14) = 1;
        FIELD(uint32_t, frame, 0x10) = millis;
        CALL_THIS(ReadVtMethod(reader, 0), reader, frame + 0x14);

        uint32_t index = FIELD(uint32_t, frame, 0x14);
        CALL_THIS(ReadVtMethod(list, 8), list, index, 0xffffffff);

        uint8_t *ages = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x40);
        index = FIELD(uint32_t, frame, 0x14);
        FIELD(uint32_t, ages, index * 4) = 0;

        int32_t secs = (int32_t)millis / 1000;
        int32_t frac = (int32_t)millis % 1000;

        uint32_t vtable = FIELD(uint32_t, screen, 0);
        FIELD(uint32_t, frame, 0x10) = vtable;

        uint8_t *images = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x78);
        index = FIELD(uint32_t, frame, 0x14);
        uint32_t picture = FIELD(uint32_t, images, index * 8 + 4);
        CALL_THIS(ReadVtMethod(screen, 0x4c), screen, picture, (uint32_t)secs, (uint32_t)frac, 0, 0, 0);
        CALL_THIS(ReadVtMethod(list, 0x0c), list, 1);

        names = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x20);
        reader = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x68);
        millis = FIELD(uint32_t, names, 0x14);

        FIELD(uint32_t, frame, 0x14) = 2;
        FIELD(uint32_t, frame, 0x10) = millis;
        CALL_THIS(ReadVtMethod(reader, 0), reader, frame + 0x14);

        index = FIELD(uint32_t, frame, 0x14);
        CALL_THIS(ReadVtMethod(list, 8), list, index, 0xffffffff);

        ages = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x40);
        index = FIELD(uint32_t, frame, 0x14);
        FIELD(uint32_t, ages, index * 4) = 0;

        secs = (int32_t)millis / 1000;
        frac = (int32_t)millis % 1000;

        vtable = FIELD(uint32_t, screen, 0);
        FIELD(uint32_t, frame, 0x10) = vtable;

        images = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x78);
        index = FIELD(uint32_t, frame, 0x14);
        picture = FIELD(uint32_t, images, index * 8 + 4);
        CALL_THIS(ReadVtMethod(screen, 0x4c), screen, picture, (uint32_t)secs, (uint32_t)frac, 0, 0, 0);
        CALL_THIS(ReadVtMethod(list, 0x0c), list, 2);

        uint32_t key = FIELD(uint32_t, self, 0x10) + 7;
        names = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x20);

        FIELD(uint32_t, frame, 0x18) = key;
        FIELD(uint32_t, frame, 0x14) = key;
        millis = FIELD(uint32_t, names, key * 8 + 4);

        reader = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x68);
        FIELD(uint32_t, frame, 0x10) = millis;
        CALL_THIS(ReadVtMethod(reader, 0), reader, frame + 0x14);

        index = FIELD(uint32_t, frame, 0x14);
        CALL_THIS(ReadVtMethod(list, 8), list, index, 0xffffffff);

        ages = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x40);
        index = FIELD(uint32_t, frame, 0x14);
        FIELD(uint32_t, ages, index * 4) = 0;

        secs = (int32_t)millis / 1000;
        frac = (int32_t)millis % 1000;

        vtable = FIELD(uint32_t, screen, 0);
        FIELD(uint32_t, frame, 0x10) = vtable;

        images = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x78);
        index = FIELD(uint32_t, frame, 0x14);
        picture = FIELD(uint32_t, images, index * 8 + 4);
        CALL_THIS(ReadVtMethod(screen, 0x4c), screen, picture, (uint32_t)secs, (uint32_t)frac, 0, 0, 0);

        CALL_THIS(ReadVtMethod(list, 0x0c), list, FIELD(uint32_t, frame, 0x18));

        uint32_t handle = FIELD(uint32_t, self, 0x10) + 0x10000025;
        CALL(Sound_Play, handle, 0);
    }

    int32_t time = (int32_t)FIELD(uint32_t, self, 0x14);
    if (time < 0x10000 && time > 0x180) {
        uint32_t handle = FIELD(uint32_t, self, 0x10) + 0x10000025;
        uint32_t finished = CALL(Audio_IsFinished, handle);
        if ((uint8_t)finished != 0) {
            FIELD(uint32_t, self, 0x14) = 0x10000;
            return finished;
        }
    }

    uint32_t next = FIELD(uint32_t, self, 0x14) + 4;
    FIELD(uint32_t, self, 0x14) = next;
    return next;
}
