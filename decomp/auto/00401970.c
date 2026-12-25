#include "../types/session.h"

/* a method of a COM interface, by its offset in the table */
#define COM_CALL(object, slot, ...) CALL_STD(FIELD(uint32_t, FIELD(uint32_t, object, 0), slot), object, ##__VA_ARGS__)

/* DPN_PLAYER_INFO */
typedef struct {
    uint32_t size;
    uint32_t flags;
    uint32_t name;
    uint32_t data;
    uint32_t data_size;
    uint32_t player_flags;
} PlayerInfo;
_Static_assert(sizeof(PlayerInfo) == 0x18, "PlayerInfo");

/* DPN_APPLICATION_DESC */
typedef struct {
    uint32_t size;
    uint32_t flags;
    uint32_t instance_guid[4];
    uint32_t app_guid[4];
    uint32_t max_players;
    uint32_t current_players;
    uint32_t session_name;
    uint32_t password;
    uint32_t reserved_data;
    uint32_t reserved_data_size;
    uint32_t app_reserved_data;
    uint32_t app_reserved_data_size;
} AppDesc;
_Static_assert(sizeof(AppDesc) == 0x48, "AppDesc");

static int Guid_Equals(const uint32_t *left, uint32_t right)
{
    const uint32_t *other = (const uint32_t *)right;
    return left[0] == other[0] && left[1] == other[1] && left[2] == other[2] && left[3] == other[3];
}

/* Hosts a game under the player's name. Returns the HRESULT of the step that failed, or of hosting. */
GAME_FN(0x401970, THISCALL, uint32_t, Session_HostGame, (Session *self))
{
    volatile uint32_t address = 0;
    int32_t hr;
    uint32_t object;
    uint16_t name[0x104];
    PlayerInfo info = {0};
    AppDesc desc = {0};

    self->hosting = 1;

    hr = WIN32(CoCreateInstance, ADDR(Net_ClsidDplay8Address), 0, 7, ADDR(Net_IidDplay8Address), &address);
    if (hr < 0)
        goto cleanup;

    object = address;
    hr = COM_CALL(object, ADDRESS_SET_SP, self->provider);
    if (hr < 0)
        goto cleanup;

    if (self->port != 0
        && !Guid_Equals(self->provider, ADDR(Net_Dp8SpIpxGuid))
        && !Guid_Equals(self->provider, ADDR(Net_Dp8SpModemGuid))
        && !Guid_Equals(self->provider, ADDR(Net_Dp8SpSerialGuid))) {
        object = address;
        hr = COM_CALL(object, ADDRESS_ADD_COMPONENT, ADDR(Session_HostAddress), &self->port, 4, 2);
        if (hr < 0)
            goto cleanup;
    }

    CALL(String_AnsiToWideChecked, name, self->player_name, 0x104);

    info.size = sizeof(info);
    info.flags = 1;
    info.name = (uint32_t)name;

    hr = COM_CALL(self->peer, PEER_SET_PEER_INFO, &info, 0, 0, 0x80000000);
    if (hr < 0)
        goto cleanup;

    desc.size = sizeof(desc);
    desc.flags = 0;
    desc.app_guid[0] = self->app_guid[0];
    desc.app_guid[1] = self->app_guid[1];
    desc.app_guid[2] = self->app_guid[2];
    desc.app_guid[3] = self->app_guid[3];
    desc.max_players = self->max_players;
    desc.session_name = (uint32_t)name;

    hr = COM_CALL(self->peer, PEER_HOST, &desc, &address, 1, 0, 0, 0, 1);

cleanup:
    if (address != 0) {
        object = address;
        COM_CALL(object, 8);    /* IUnknown::Release */
    }
    return hr;
}
