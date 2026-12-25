#include "../types/match.h"
#include "../pictures.h"

/* advances the spark's clock and draws it, its size following how far the clock is from its middle */
GAME_FN(0x445170, THISCALL, uint32_t, Spark_Draw, (Spark *spark, uint8_t *screen)) {
    int32_t time = spark->time + 0x10;
    spark->time = time;
    spark->active = time < 0x100;

    int32_t offset = time - 0x80;
    uint32_t distance = offset < 0 ? -offset : offset;
    int32_t alpha = (int32_t)((0x80u - distance) << 1);

    Surface *picture = (Surface *)spark->picture;
    uint32_t width, height;
    VCALL(picture, SURFACE_GET_SIZE, &width, &height);

    int32_t size[2];
    size[0] = (int32_t)(width * (uint32_t)alpha) / 256;
    size[1] = (int32_t)(height * (uint32_t)alpha) / 256;
    if (alpha > 0xff) {
        alpha = 0xff;
    }

    uint32_t y = spark->y - (uint32_t)(size[1] / 2);
    uint32_t x = spark->x - (uint32_t)(size[0] / 2);

    return VCALL(screen, 0x10, spark->picture, x, y, alpha, 0u, size, 0u);
}
