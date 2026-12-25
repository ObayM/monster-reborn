#include "../types/net_peer.h"

/* whole words first, then the bytes left over */
static void Text_Copy(uint32_t dest, uint32_t source, uint32_t length)
{
    for (uint32_t words = length >> 2; words != 0; words--) {
        *(volatile uint32_t *)dest = *(volatile uint32_t *)source;
        dest += 4;
        source += 4;
    }
    for (uint32_t bytes = length & 3; bytes != 0; bytes--)
        *(volatile uint8_t *)dest++ = *(volatile uint8_t *)source++;
}

static uint32_t Text_Of(const volatile String *s)
{
    uint32_t text = *(volatile uint32_t *)&s->text;
    if (text == 0)
        text = ADDR(String_Empty);
    return text;
}

/* copies one of the peer's stored player names into the String at dst */
GAME_FN(0x443970, THISCALL, uint32_t, NetPeer_GetPlayerName, (uint32_t self, uint32_t dst, uint32_t player)) {
    volatile String *src = (volatile String *)(self + offsetof(NetPeer, player_names) + player * sizeof(String));
    volatile String *copy = (volatile String *)dst;
    uint8_t alloc = src->alloc;
    copy->text = NULL;
    copy->alloc = alloc;
    copy->length = 0;
    copy->room = 0;

    uint32_t source_length = src->length;
    uint32_t npos = String_NoPosition;
    uint32_t length = source_length;
    if (npos < length)
        length = npos;

    if (dst == (uint32_t)src) {
        uint32_t erased = npos;
        if (length > 0)
            CALL(String_ThrowOutOfRange);
        CALL(Str_Unshare, dst);
        uint32_t remaining = copy->length - length;
        if (remaining < erased)
            erased = remaining;
        if (erased > 0) {
            uint32_t moved = remaining - erased;
            uint32_t at = length + (uint32_t)copy->text;
            CALL(Mem_MoveBytes, at, at + erased, moved);
            uint32_t new_length = copy->length - erased;
            uint32_t reserved = CALL(String_Reserve, dst, new_length, 0);
            if (reserved & 0xff)
                CALL(String_SetLength, dst, new_length);
        }
        CALL(Str_Unshare, dst);
        return dst;
    }

    if (length > 0 && length == source_length) {
        uint32_t text = *(volatile uint32_t *)&src->text;
        if (text == 0)
            text = ADDR(String_Empty);
        if (*(volatile uint8_t *)(text - 1) < 0xfe) {
            CALL(String_Tidy, dst, 1);
            uint32_t shared = Text_Of(src);
            copy->text = (char *)shared;
            copy->length = src->length;
            copy->room = src->room;
            uint8_t users = *(volatile uint8_t *)(shared - 1);
            users++;
            *(volatile uint8_t *)(shared - 1) = users;
            return dst;
        }
    }

    uint32_t reserved = CALL(String_Reserve, dst, length, 1);
    if (reserved & 0xff) {
        uint32_t source = Text_Of(src);
        Text_Copy((uint32_t)copy->text, source, length);
        uint32_t text = *(volatile uint32_t *)&copy->text;
        copy->length = length;
        *(volatile uint8_t *)(text + length) = 0;
    }
    return dst;
}
