#if defined _sistema_voip_included
    #endinput
#endif
#define _sistema_voip_included

#include <sampvoice>

static SV_DLSTREAM:sv_lstream[MAX_PLAYERS] = { SV_NULL, ... };

public SV_VOID:OnPlayerActivationKeyPress(SV_UINT:playerid, SV_UINT:keyid)
{
    if (keyid == 0x42 && sv_lstream[playerid] != SV_NULL) // 0x42 = Tecla B
    {
        SvAttachSpeakerToStream(sv_lstream[playerid], playerid);
    }
    #if defined VOIP_OnPlayerActivationKeyPress
        return VOIP_OnPlayerActivationKeyPress(playerid, keyid);
    #else
        return 1;
    #endif
}
#if defined _ALS_OnPlayerActivationKeyPress
    #undef OnPlayerActivationKeyPress
#else
    #define _ALS_OnPlayerActivationKeyPress
#endif
#define OnPlayerActivationKeyPress VOIP_OnPlayerActivationKeyPress
#if defined VOIP_OnPlayerActivationKeyPress
    forward SV_VOID:VOIP_OnPlayerActivationKeyPress(SV_UINT:playerid, SV_UINT:keyid);
#endif

public SV_VOID:OnPlayerActivationKeyRelease(SV_UINT:playerid, SV_UINT:keyid)
{
    if (keyid == 0x42 && sv_lstream[playerid] != SV_NULL) // 0x42 = Tecla B
    {
        SvDetachSpeakerFromStream(sv_lstream[playerid], playerid);
    }
    #if defined VOIP_OnPlayerActivationKeyRelease
        return VOIP_OnPlayerActivationKeyRelease(playerid, keyid);
    #else
        return 1;
    #endif
}
#if defined _ALS_OnPlayerActivationKeyRelease
    #undef OnPlayerActivationKeyRelease
#else
    #define _ALS_OnPlayerActivationKeyRelease
#endif
#define OnPlayerActivationKeyRelease VOIP_OnPlayerActivationKeyRelease
#if defined VOIP_OnPlayerActivationKeyRelease
    forward SV_VOID:VOIP_OnPlayerActivationKeyRelease(SV_UINT:playerid, SV_UINT:keyid);
#endif

public OnPlayerConnect(playerid)
{
    if (SvGetVersion(playerid) == SV_NULL)
    {
        SendClientMessage(playerid, -1, "{FF0000}[VOIP]:{FFFFFF} Plugin SampVoice nao detectado no seu GTA.");
    }
    else if (SvHasMicro(playerid) == SV_FALSE)
    {
        SendClientMessage(playerid, -1, "{FFAA00}[VOIP]:{FFFFFF} Nenhum microfone foi detectado no seu PC.");
    }
    else if ((sv_lstream[playerid] = SvCreateDLStreamAtPlayer(40.0, SV_INFINITY, playerid, 0xff0000ff, "Local")) != SV_NULL)
    {
        SendClientMessage(playerid, -1, "{00FF00}[VOIP]:{FFFFFF} Conectado! Segure a tecla {FFFF00}B{FFFFFF} para falar.");
        SvAddKey(playerid, 0x42);
    }

    #if defined VOIP_OnPlayerConnect
        return VOIP_OnPlayerConnect(playerid);
    #else
        return 1;
    #endif
}
#if defined _ALS_OnPlayerConnect
    #undef OnPlayerConnect
#else
    #define _ALS_OnPlayerConnect
#endif
#define OnPlayerConnect VOIP_OnPlayerConnect
#if defined VOIP_OnPlayerConnect
    forward VOIP_OnPlayerConnect(playerid);
#endif

public OnPlayerDisconnect(playerid, reason)
{
    if (sv_lstream[playerid] != SV_NULL)
    {
        SvDeleteStream(sv_lstream[playerid]);
        sv_lstream[playerid] = SV_NULL;
    }

    #if defined VOIP_OnPlayerDisconnect
        return VOIP_OnPlayerDisconnect(playerid, reason);
    #else
        return 1;
    #endif
}
#if defined _ALS_OnPlayerDisconnect
    #undef OnPlayerDisconnect
#else
    #define _ALS_OnPlayerDisconnect
#endif
#define OnPlayerDisconnect VOIP_OnPlayerDisconnect
#if defined VOIP_OnPlayerDisconnect
    forward VOIP_OnPlayerDisconnect(playerid, reason);
#endif
