#include "../pixels.h"

/* mixes the word at pOut using a table lookup unless the key word matches *this */
GAME_FN(0x51dd60, THISCALL, void, Keyed565_SubFaded, (uint32_t self, uint16_t *pOut, uint16_t *pKey))
{
    uint16_t key = pKey[0];
    if (key == *(uint16_t *)self)
        return;

    uint32_t nibble = ((const uint8_t *)pKey)[2] & 0xFu;
    uint32_t out = *pOut;
    uint32_t index = (nibble << 16) + key;
    uint32_t dst = (self & 0xFFFF0000u) | out;
    uint32_t tableWord = ((const uint16_t *)0x62ee04u)[index];
    uint32_t src = (index & 0xFFFF0000u) | tableWord;

    uint32_t notDst = ~dst;
    uint32_t mix = (notDst >> 1) | (notDst & 0x80000000u);
    mix = (mix & 0x7befu) ^ ((src >> 1) & 0x7befu);
    mix += notDst & src;
    mix &= 0xffff8410u;

    uint32_t ax = (mix & 0xffffu) + 0x3df0u;
    ax &= 0xffffu;
    ax = (ax >> 5) | ((ax & 0x8000u) ? 0xf800u : 0u);
    mix = (mix & 0xffff0000u) | ax;
    mix &= 0x0000fbffu;
    mix += 0x200u;
    mix ^= 0x3efu;

    *pOut = (uint16_t)((mix | dst) - (mix | src));
}
