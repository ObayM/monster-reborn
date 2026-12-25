#include "../pixels.h"

/* blends the pixel at self towards the source by the source's own alpha, and sets the alpha byte to 0xff.
 * The channels are done from the top byte down, reading each one just before it is written back */
GAME_FN(0x4edad0, THISCALL, void, Pixel32_MixOwnAlphaOpaque, (uint8_t *self, const uint8_t *src, uint32_t alpha)) {
    uint32_t level = ALPHA_OF(src[3]);

    uint8_t self2 = self[2];
    uint8_t new2 = self2 + TAB8(DIFF_TABLE, (level << 9) + src[2] - self2);
    uint8_t self1 = self[1];
    self[2] = new2;
    uint8_t new1 = self1 + TAB8(DIFF_TABLE, (level << 9) + src[1] - self1);
    uint8_t self0 = self[0];
    self[1] = new1;
    uint8_t new0 = self0 + TAB8(DIFF_TABLE, (level << 9) + src[0] - self0);

    self[3] = 0xff;
    self[0] = new0;
}
