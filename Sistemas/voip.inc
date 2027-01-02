#if defined _voip_sistema_included
    #endinput
#endif
#define _voip_sistema_included

#include <sampvoice>

#define VOIP_DISTANCIA_LOCAL    (30.0)
#define VOIP_TECLA_B            (0x42)
#define VOIP_COR_STREAM         (0x1E88E5FF)

new SV_LSTREAM:g_VoipStreamLocal[MAX_PLAYERS];
new bool:g_VoipInicializado[MAX_PLAYERS];
new bool:g_VoipAtivo[MAX_PLAYERS];
new bool:g_VoipMutadoAdm[MAX_PLAYERS];

public OnPlayerConnect(playerid)
{
    g_VoipStreamLocal[playerid] = SV_NULL;
    g_VoipInicializado[playerid] = false;
    g_VoipAtivo[playerid] = false;
    g_VoipMutadoAdm[playerid] = false;

    #if defined Voip_OnPlayerConnect
        return Voip_OnPlayerConnect(playerid);
    #else
        return 1;
    #endif
}
#if defined _ALS_OnPlayerConnect
    #undef OnPlayerConnect
#else
    #define _ALS_OnPlayerConnect
#endif
#define OnPlayerConnect Voip_OnPlayerConnect
#if defined Voip_OnPlayerConnect
    forward Voip_OnPlayerConnect(playerid);
#endif

public OnPlayerSpawn(playerid)
{
    if(!g_VoipInicializado[playerid])
    {
        g_VoipInicializado[playerid] = true;

        if(SvGetVersion(playerid) != 0)
        {
            g_VoipStreamLocal[playerid] = SvCreateDLStreamAtPlayer(VOIP_DISTANCIA_LOCAL, SV_INFINITY, playerid, VOIP_COR_STREAM, "Voz Local");

            if(g_VoipStreamLocal[playerid] != SV_NULL)
            {
                g_VoipAtivo[playerid] = true;
                SvAddKey(playerid, VOIP_TECLA_B);
                SendClientMessage(playerid, 0x1E88E5FF, "[VOIP] Sistema de voz ativo! Segure 'B' (ou o microfone no Android) para falar. Use /voip para ligar/desligar.");
            }
        }
    }

    #if defined Voip_OnPlayerSpawn
        return Voip_OnPlayerSpawn(playerid);
    #else
        return 1;
    #endif
}
#if defined _ALS_OnPlayerSpawn
    #undef OnPlayerSpawn
#else
    #define _ALS_OnPlayerSpawn
#endif
#define OnPlayerSpawn Voip_OnPlayerSpawn
#if defined Voip_OnPlayerSpawn
    forward Voip_OnPlayerSpawn(playerid);
#endif

public OnPlayerDisconnect(playerid, reason)
{
    if(g_VoipStreamLocal[playerid] != SV_NULL)
    {
        SvDeleteStream(g_VoipStreamLocal[playerid]);
        g_VoipStreamLocal[playerid] = SV_NULL;
    }

    g_VoipInicializado[playerid] = false;
    g_VoipAtivo[playerid] = false;
    g_VoipMutadoAdm[playerid] = false;

    #if defined Voip_OnPlayerDisconnect
        return Voip_OnPlayerDisconnect(playerid, reason);
    #else
        return 1;
    #endif
}
#if defined _ALS_OnPlayerDisconnect
    #undef OnPlayerDisconnect
#else
    #define _ALS_OnPlayerDisconnect
#endif
#define OnPlayerDisconnect Voip_OnPlayerDisconnect
#if defined Voip_OnPlayerDisconnect
    forward Voip_OnPlayerDisconnect(playerid, reason);
#endif

public SV_VOID:OnPlayerActivationKeyPress(SV_UINT:playerid, SV_UINT:keyid)
{
    if(keyid == VOIP_TECLA_B && g_VoipStreamLocal[playerid] != SV_NULL)
    {
        if(!g_VoipAtivo[playerid]) return;

        if(g_VoipMutadoAdm[playerid])
        {
            SendClientMessage(playerid, 0xE53935FF, "[VOIP] Voce esta mutado por um administrador.");
            return;
        }

        SvAttachSpeakerToStream(g_VoipStreamLocal[playerid], playerid);
    }
}

public SV_VOID:OnPlayerActivationKeyRelease(SV_UINT:playerid, SV_UINT:keyid)
{
    if(keyid == VOIP_TECLA_B && g_VoipStreamLocal[playerid] != SV_NULL)
    {
        SvDetachSpeakerFromStream(g_VoipStreamLocal[playerid], playerid);
    }
}

stock Voip_CmdVoip(playerid)
{
    if(SvGetVersion(playerid) == 0 || g_VoipStreamLocal[playerid] == SV_NULL)
        return SendClientMessage(playerid, 0xE53935FF, "[VOIP] Seu cliente (PC ou Android) nao esta com o plugin de voz ativo.");

    if(g_VoipAtivo[playerid])
    {
        g_VoipAtivo[playerid] = false;
        SvDetachSpeakerFromStream(g_VoipStreamLocal[playerid], playerid);
        SvMutePlayerEnable(playerid);
        SendClientMessage(playerid, 0xE53935FF, "[VOIP] Voce DESATIVOU o sistema de voz.");
    }
    else
    {
        g_VoipAtivo[playerid] = true;
        SvMutePlayerDisable(playerid);
        SendClientMessage(playerid, 0x43A047FF, "[VOIP] Voce ATIVOU o sistema de voz.");
    }
    return 1;
}

stock Voip_CmdMutar(playerid, const params[])
{
    if(PlayerInfo[playerid][pAdmin] < 1)
        return SendClientMessage(playerid, 0xE53935FF, "[ERRO] Voce nao tem permissao para usar este comando.");

    new alvo;
    if(sscanf(params, "u", alvo))
        return SendClientMessage(playerid, 0xBDBDBDFF, "USE: /mutarvoip [ID / Nome]");

    if(!IsPlayerConnected(alvo))
        return SendClientMessage(playerid, 0xE53935FF, "[ERRO] Jogador nao conectado.");

    if(g_VoipMutadoAdm[alvo])
        return SendClientMessage(playerid, 0xE53935FF, "[VOIP] Este jogador ja esta mutado.");

    g_VoipMutadoAdm[alvo] = true;

    if(g_VoipStreamLocal[alvo] != SV_NULL)
        SvDetachSpeakerFromStream(g_VoipStreamLocal[alvo], alvo);

    new msg[128], nomeAdm[MAX_PLAYER_NAME], nomeAlvo[MAX_PLAYER_NAME];
    GetPlayerName(playerid, nomeAdm, sizeof(nomeAdm));
    GetPlayerName(alvo, nomeAlvo, sizeof(nomeAlvo));

    format(msg, sizeof(msg), "[VOIP] O Administrador %s mutou o microfone de %s.", nomeAdm, nomeAlvo);
    SendClientMessageToAll(0xE53935FF, msg);
    return 1;
}

stock Voip_CmdDesmutar(playerid, const params[])
{
    if(PlayerInfo[playerid][pAdmin] < 1)
        return SendClientMessage(playerid, 0xE53935FF, "[ERRO] Voce nao tem permissao para usar este comando.");

    new alvo;
    if(sscanf(params, "u", alvo))
        return SendClientMessage(playerid, 0xBDBDBDFF, "USE: /desmutarvoip [ID / Nome]");

    if(!IsPlayerConnected(alvo))
        return SendClientMessage(playerid, 0xE53935FF, "[ERRO] Jogador nao conectado.");

    if(!g_VoipMutadoAdm[alvo])
        return SendClientMessage(playerid, 0xE53935FF, "[VOIP] Este jogador nao esta mutado.");

    g_VoipMutadoAdm[alvo] = false;

    new msg[128], nomeAdm[MAX_PLAYER_NAME], nomeAlvo[MAX_PLAYER_NAME];
    GetPlayerName(playerid, nomeAdm, sizeof(nomeAdm));
    GetPlayerName(alvo, nomeAlvo, sizeof(nomeAlvo));

    format(msg, sizeof(msg), "[VOIP] O Administrador %s desmutou o microfone de %s.", nomeAdm, nomeAlvo);
    SendClientMessageToAll(0x43A047FF, msg);
    return 1;
}

forward SetarMuteVoipSequestro(playerid, bool:mutar);
public SetarMuteVoipSequestro(playerid, bool:mutar)
{
    g_VoipMutadoAdm[playerid] = mutar;
    if(g_VoipStreamLocal[playerid] != SV_NULL)
    {
        if(mutar) SvDetachSpeakerFromStream(g_VoipStreamLocal[playerid], playerid);
        else SvAttachSpeakerToStream(g_VoipStreamLocal[playerid], playerid);
    }
    return 1;
}

