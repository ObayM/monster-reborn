#include "../decomp.h"

/* copies one of the peer's stored player names into the String at dst */
GAME_FN(0x443970, THISCALL, uint32_t, NetPeer_GetPlayerName, (uint32_t self, uint32_t dst, uint32_t player)) {
    uint32_t src = self + ((player + 5u) << 4); /* player_names is at 0x50, each String is 0x10 bytes */
    uint8_t refCount = *(volatile uint8_t *)(src);

    *(volatile uint32_t *)(dst + 4) = 0;
    *(volatile uint8_t *)(dst) = refCount;
    *(volatile uint32_t *)(dst + 8) = 0;
    *(volatile uint32_t *)(dst + 0xc) = 0;

    uint32_t srcLength = *(volatile uint32_t *)(src + 8);
    uint32_t noPosition = String_NoPosition;
    uint32_t length = srcLength;
    if (noPosition < length) length = noPosition;

    if (dst == src) {
        uint32_t limit = noPosition;
        if (length > 0) {
            CALL(String_ThrowOutOfRange);
        }
        CALL(Str_Unshare, dst);

        uint32_t remaining = *(volatile uint32_t *)(dst + 8);
        remaining -= length;
        if (remaining < limit) limit = remaining;

        if (limit > 0) {
            uint32_t moveCount = remaining - limit;
            uint32_t text = *(volatile uint32_t *)(dst + 4);
            uint32_t eraseAt = length + text;
            CALL(Mem_MoveBytes, eraseAt, eraseAt + limit, moveCount);

            uint32_t newLength = *(volatile uint32_t *)(dst + 8);
            newLength -= limit;
            uint32_t reserved = CALL(String_Reserve, dst, newLength, 0);
            if (reserved & 0xffu) {
                CALL(String_SetLength, dst, newLength);
            }
        }

        CALL(Str_Unshare, dst);
        return dst;
    }

    if (length > 0 && length == srcLength) {
        uint32_t text = *(volatile uint32_t *)(src + 4);
        if (text == 0) text = ADDR(String_Empty);

        if (*(volatile uint8_t *)(text - 1) < 0xfe) {
            CALL(String_Tidy, dst, 1);

            uint32_t sharedText = *(volatile uint32_t *)(src + 4);
            if (sharedText == 0) sharedText = ADDR(String_Empty);

            *(volatile uint32_t *)(dst + 4) = sharedText;
            *(volatile uint32_t *)(dst + 8) = *(volatile uint32_t *)(src + 8);
            *(volatile uint32_t *)(dst + 0xc) = *(volatile uint32_t *)(src + 0xc);

            uint8_t users = *(volatile uint8_t *)(sharedText - 1);
            users = (uint8_t)(users + 1u);
            *(volatile uint8_t *)(sharedText - 1) = users;
            return dst;
        }
    }

    uint32_t reserved = CALL(String_Reserve, dst, length, 1);
    if (reserved & 0xffu) {
        uint32_t source = *(volatile uint32_t *)(src + 4);
        if (source == 0) source = ADDR(String_Empty);
        uint32_t dest = *(volatile uint32_t *)(dst + 4);

        uint32_t copyLength = length;
        uint32_t blocks = copyLength >> 2;
        while (blocks != 0) {
            *(volatile uint32_t *)(dest) = *(volatile uint32_t *)(source);
            dest += 4;
            source += 4;
            blocks--;
        }

        uint32_t tailBytes = copyLength & 3u;
        while (tailBytes != 0) {
            *(volatile uint8_t *)(dest) = *(volatile uint8_t *)(source);
            dest++;
            source++;
            tailBytes--;
        }

        uint32_t finalText = *(volatile uint32_t *)(dst + 4);
        *(volatile uint32_t *)(dst + 8) = length;
        *(volatile uint8_t *)(finalText + length) = 0;
    }

    return dst;
}
