#include "../pictures.h"

/* advances a counter and refreshes several viewport/state records on the object */
GAME_FN(0x458ee0, THISCALL, void, Ending_Update, (uint8_t *self, uint8_t *arg))
{
    uint8_t *frame = (uint8_t *)guest_frame();
    int32_t frames = (int32_t)(FIELD(uint32_t, self, 0xa0) + 1u);
    FIELD(uint32_t, self, 0xa0) = (uint32_t)frames;

    FIELD(uint32_t, frame, 0x2c) = 600u;
    int32_t scroll1 = (frames / 2) % 600;

    uint8_t *view = FIELD(uint8_t *, frame, 0x64);
    uint8_t *view_vt = FIELD(uint8_t *, view, 0);

    FIELD(uint32_t, frame, 0x30) = 0u;
    FIELD(uint32_t, frame, 0x38) = 800u;
    FIELD(uint32_t, frame, 0x28) = 800u;
    FIELD(uint32_t, frame, 0x34) = 0u;
    FIELD(uint32_t, frame, 0x20) = 0u;
    FIELD(uint32_t, frame, 0x18) = (uint32_t)scroll1;
    FIELD(uint32_t, frame, 0x3c) = (uint32_t)scroll1;
    FIELD(uint32_t, frame, 0x24) = (uint32_t)scroll1;

    uint32_t picture = CALL(ImageList_Get, self + 0x10, 0u);
    uint32_t fn = FIELD(uint32_t, view_vt, 0xc);
    CALL_THIS(fn, view, picture, 0u, 0u, frame + 0x20, 0u, 0u);

    view_vt = FIELD(uint8_t *, view, 0);
    picture = CALL(ImageList_Get, self + 0x10, 0u);
    fn = FIELD(uint32_t, view_vt, 0xc);
    CALL_THIS(fn, view, picture, 0u, (uint32_t)(600 - scroll1), frame + 0x30, 0u, 0u);

    FIELD(uint32_t, frame, 0x4c) = 600u;
    FIELD(uint32_t, frame, 0x64) = 1u;

    int32_t tri = (int32_t)(FIELD(uint32_t, self, 0xa0) * 3u);
    int32_t scroll2 = (tri / 2) % 600;

    FIELD(uint32_t, frame, 0x58) = 800u;
    FIELD(uint32_t, frame, 0x48) = 800u;
    uint8_t *generator = FIELD(uint8_t *, self, 0x60);
    FIELD(uint32_t, frame, 0x50) = 0u;
    FIELD(uint32_t, frame, 0x54) = 0u;
    FIELD(uint32_t, frame, 0x40) = 0u;
    uint8_t *generator_vt = FIELD(uint8_t *, generator, 0);
    FIELD(uint32_t, frame, 0x5c) = (uint32_t)scroll2;
    FIELD(uint32_t, frame, 0x44) = (uint32_t)scroll2;
    FIELD(uint32_t, frame, 0x1c) = (uint32_t)scroll2;

    fn = FIELD(uint32_t, generator_vt, 0);
    CALL_THIS(fn, generator, frame + 0x64);

    uint32_t index = FIELD(uint32_t, frame, 0x64);
    uint8_t *list_vt = FIELD(uint8_t *, self + 0x10, 0);
    fn = FIELD(uint32_t, list_vt, 8);
    CALL_THIS(fn, self + 0x10, index, 0xffffffffu);

    index = FIELD(uint32_t, frame, 0x64);
    uint8_t *drawn = FIELD(uint8_t *, self, 0x38);
    FIELD(uint32_t, drawn, index * 4u) = 0u;

    uint8_t *tiles = FIELD(uint8_t *, self, 0x70);
    uint8_t *view_vt2 = FIELD(uint8_t *, view, 0);
    uint32_t tile = FIELD(uint32_t, tiles, index * 8u + 4u);
    fn = FIELD(uint32_t, view_vt2, 8);
    CALL_THIS(fn, view, tile, 0u, 0u, frame + 0x40, 0u, 0u);

    FIELD(uint32_t, frame, 0x64) = 1u;
    generator = FIELD(uint8_t *, self, 0x60);
    generator_vt = FIELD(uint8_t *, generator, 0);
    fn = FIELD(uint32_t, generator_vt, 0);
    CALL_THIS(fn, generator, frame + 0x64);

    index = FIELD(uint32_t, frame, 0x64);
    list_vt = FIELD(uint8_t *, self + 0x10, 0);
    fn = FIELD(uint32_t, list_vt, 8);
    CALL_THIS(fn, self + 0x10, index, 0xffffffffu);

    drawn = FIELD(uint8_t *, self, 0x38);
    index = FIELD(uint32_t, frame, 0x64);
    FIELD(uint32_t, drawn, index * 4u) = 0u;

    tiles = FIELD(uint8_t *, self, 0x70);
    view_vt2 = FIELD(uint8_t *, view, 0);
    tile = FIELD(uint32_t, tiles, index * 8u + 4u);
    fn = FIELD(uint32_t, view_vt2, 8);
    CALL_THIS(fn, view, tile, 0u, (uint32_t)(600 - scroll2), frame + 0x50, 0u, 0u);

    FIELD(int32_t, frame, 0x10) = 2;
    FIELD(int32_t, frame, 0x14) = 0;

    for (;;) {
        uint32_t offset = FIELD(uint32_t, frame, 0x14);
        uint8_t *records = FIELD(uint8_t *, self, 0x18);
        int32_t entry = FIELD(int32_t, records, offset + 0x14u);
        int32_t step = entry / 1000;
        int32_t remainder = entry % 1000;

        FIELD(int32_t, frame, 0x18) = step;
        int32_t y = remainder - FIELD(int32_t, frame, 0x1c);

        if (y < 0) {
            int32_t kind = FIELD(int32_t, frame, 0x10);
            generator = FIELD(uint8_t *, self, 0x60);
            FIELD(uint32_t, frame, 0x64) = (uint32_t)kind;
            generator_vt = FIELD(uint8_t *, generator, 0);
            fn = FIELD(uint32_t, generator_vt, 0);
            CALL_THIS(fn, generator, frame + 0x64);

            index = FIELD(uint32_t, frame, 0x64);
            list_vt = FIELD(uint8_t *, self + 0x10, 0);
            fn = FIELD(uint32_t, list_vt, 8);
            CALL_THIS(fn, self + 0x10, index, 0xffffffffu);

            drawn = FIELD(uint8_t *, self, 0x38);
            index = FIELD(uint32_t, frame, 0x64);
            FIELD(uint32_t, drawn, index * 4u) = 0u;

            uint32_t value = FIELD(uint32_t, frame, 0x18);
            tiles = FIELD(uint8_t *, self, 0x70);
            view_vt2 = FIELD(uint8_t *, view, 0);
            index = FIELD(uint32_t, frame, 0x64);
            tile = FIELD(uint32_t, tiles, index * 8u + 4u);
            fn = FIELD(uint32_t, view_vt2, 0x4c);
            CALL_THIS(fn, view, tile, value, (uint32_t)y, 0u, 0u, 0u);

            y += 600;
        }

        int32_t kind = FIELD(int32_t, frame, 0x10);
        generator = FIELD(uint8_t *, self, 0x60);
        FIELD(uint32_t, frame, 0x64) = (uint32_t)kind;
        generator_vt = FIELD(uint8_t *, generator, 0);
        fn = FIELD(uint32_t, generator_vt, 0);
        CALL_THIS(fn, generator, frame + 0x64);

        index = FIELD(uint32_t, frame, 0x64);
        list_vt = FIELD(uint8_t *, self + 0x10, 0);
        fn = FIELD(uint32_t, list_vt, 8);
        CALL_THIS(fn, self + 0x10, index, 0xffffffffu);

        drawn = FIELD(uint8_t *, self, 0x38);
        index = FIELD(uint32_t, frame, 0x64);
        FIELD(uint32_t, drawn, index * 4u) = 0u;

        uint32_t value = FIELD(uint32_t, frame, 0x18);
        tiles = FIELD(uint8_t *, self, 0x70);
        view_vt2 = FIELD(uint8_t *, view, 0);
        index = FIELD(uint32_t, frame, 0x64);
        tile = FIELD(uint32_t, tiles, index * 8u + 4u);
        fn = FIELD(uint32_t, view_vt2, 0x4c);
        CALL_THIS(fn, view, tile, value, (uint32_t)y, 0u, 0u, 0u);

        uint32_t cur_offset = FIELD(uint32_t, frame, 0x14);
        int32_t cur_kind = FIELD(int32_t, frame, 0x10);
        FIELD(uint32_t, frame, 0x14) = cur_offset + 8u;
        cur_kind++;
        FIELD(int32_t, frame, 0x10) = cur_kind;
        if (!((cur_kind - 2) < 4)) {
            break;
        }
    }

    uint8_t *duel = FIELD(uint8_t *, self, 0xc);
    uint8_t *checker = FIELD(uint8_t *, duel, 0x248);
    fn = FIELD(uint32_t, checker, 0x28);
    uint32_t result = CALL_THIS(fn, duel + 0x248);
    if ((result & 0xffu) != 0u) {
        uint8_t *scene = FIELD(uint8_t *, self, 4);
        uint8_t *scene_vt = FIELD(uint8_t *, scene, 0);
        fn = FIELD(uint32_t, scene_vt, 0);
        CALL_THIS(fn, scene, 2u);
    }
}
