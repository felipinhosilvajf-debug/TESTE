/*
    Include: Sistema de Som Automotivo via Dialog (Raio 30m que segue o veículo)
    Requer: a_samp, zcmd (ou Pawn.CMD)
*/

#if defined _som_veiculo_included
    #endinput
#endif
#define _som_veiculo_included

// Configurações
#define DISTANCIA_SOM_VEICULO   (30.0)
#define TEMPO_ATUALIZACAO_SOM   (1000)
#define DIALOG_SOM_VEICULO      (29845) // ID único para não conflitar com outras dialogs

static 
    sv_LinkMusica[MAX_VEHICLES][256],
    bool:sv_TocandoMusica[MAX_VEHICLES],
    sv_OuvindoVeiculo[MAX_PLAYERS],
    sv_TimerID;

// ============================================================================
// HOOKS (OnGameModeInit, OnGameModeExit, OnPlayerConnect, OnVehicleSpawn, OnDialogResponse)
// ============================================================================

public OnGameModeInit()
{
    sv_TimerID = SetTimer("SV_AtualizarSom", TEMPO_ATUALIZACAO_SOM, true);
    
    #if defined SV_OnGameModeInit
        return SV_OnGameModeInit();
    #else
        return 1;
    #endif
}
#if defined _ALS_OnGameModeInit
    #undef OnGameModeInit
#else
    #define _ALS_OnGameModeInit
#endif
#define OnGameModeInit SV_OnGameModeInit
#if defined SV_OnGameModeInit
    forward SV_OnGameModeInit();
#endif

public OnGameModeExit()
{
    KillTimer(sv_TimerID);

    #if defined SV_OnGameModeExit
        return SV_OnGameModeExit();
    #else
        return 1;
    #endif
}
#if defined _ALS_OnGameModeExit
    #undef OnGameModeExit
#else
    #define _ALS_OnGameModeExit
#endif
#define OnGameModeExit SV_OnGameModeExit
#if defined SV_OnGameModeExit
    forward SV_OnGameModeExit();
#endif

public OnPlayerConnect(playerid)
{
    sv_OuvindoVeiculo[playerid] = INVALID_VEHICLE_ID;

    #if defined SV_OnPlayerConnect
        return SV_OnPlayerConnect(playerid);
    #else
        return 1;
    #endif
}
#if defined _ALS_OnPlayerConnect
    #undef OnPlayerConnect
#else
    #define _ALS_OnPlayerConnect
#endif
#define OnPlayerConnect SV_OnPlayerConnect
#if defined SV_OnPlayerConnect
    forward SV_OnPlayerConnect(playerid);
#endif

public OnVehicleSpawn(vehicleid)
{
    SV_PararSomVeiculo(vehicleid);

    #if defined SV_OnVehicleSpawn
        return SV_OnVehicleSpawn(vehicleid);
    #else
        return 1;
    #endif
}
#if defined _ALS_OnVehicleSpawn
    #undef OnVehicleSpawn
#else
    #define _ALS_OnVehicleSpawn
#endif
#define OnVehicleSpawn SV_OnVehicleSpawn
#if defined SV_OnVehicleSpawn
    forward SV_OnVehicleSpawn(vehicleid);
#endif

public OnDialogResponse(playerid, dialogid, response, listitem, inputtext[])
{
    if(dialogid == DIALOG_SOM_VEICULO)
    {
        if(!response) return 1; // Clicou em Fechar/Cancelar

        if(!IsPlayerInAnyVehicle(playerid)) 
            return SendClientMessage(playerid, -1, "{FF0000}[ERRO] {FFFFFF}Você precisa estar dentro de um veículo.");

        if(strlen(inputtext) < 10)
            return SendClientMessage(playerid, -1, "{FF0000}[ERRO] {FFFFFF}Link inválido ou muito curto.");

        new vehicleid = GetPlayerVehicleID(playerid);
        new linkFormatado[256];
        format(linkFormatado, sizeof(linkFormatado), "%s", inputtext);

        // Truque automático: Se for link do Dropbox com dl=0, muda para dl=1 para tocar direto
        new pos = strfind(linkFormatado, "dl=0", true);
        if(pos != -1)
        {
            linkFormatado[pos + 3] = '1';
        }

        // Reseta caso já estivesse tocando algo antes
        SV_PararSomVeiculo(vehicleid);

        format(sv_LinkMusica[vehicleid], 256, "%s", linkFormatado);
        sv_TocandoMusica[vehicleid] = true;

        SendClientMessage(playerid, -1, "{00FF00}[SOM] {FFFFFF}Som ligado! Use /pmusic para desligar.");
        return 1;
    }

    #if defined SV_OnDialogResponse
        return SV_OnDialogResponse(playerid, dialogid, response, listitem, inputtext);
    #else
        return 0;
    #endif
}
#if defined _ALS_OnDialogResponse
    #undef OnDialogResponse
#else
    #define _ALS_OnDialogResponse
#endif
#define OnDialogResponse SV_OnDialogResponse
#if defined SV_OnDialogResponse
    forward SV_OnDialogResponse(playerid, dialogid, response, listitem, inputtext[]);
#endif

// ============================================================================
// FUNÇÕES INTERNAS
// ============================================================================

stock SV_PararSomVeiculo(vehicleid)
{
    if(vehicleid < 1 || vehicleid >= MAX_VEHICLES) return 0;

    sv_TocandoMusica[vehicleid] = false;
    sv_LinkMusica[vehicleid][0] = EOS;

    for(new pid = 0; pid < MAX_PLAYERS; pid++)
    {
        if(IsPlayerConnected(pid) && sv_OuvindoVeiculo[pid] == vehicleid)
        {
            StopAudioStreamForPlayer(pid);
            sv_OuvindoVeiculo[pid] = INVALID_VEHICLE_ID;
        }
    }
    return 1;
}

forward SV_AtualizarSom();
public SV_AtualizarSom()
{
    new Float:vX, Float:vY, Float:vZ;

    for(new pid = 0; pid < MAX_PLAYERS; pid++)
    {
        if(!IsPlayerConnected(pid)) continue;

        new bool:achouCarro = false;

        for(new vehid = 1; vehid < MAX_VEHICLES; vehid++)
        {
            if(sv_TocandoMusica[vehid])
            {
                GetVehiclePos(vehid, vX, vY, vZ);
                if(IsPlayerInRangeOfPoint(pid, DISTANCIA_SOM_VEICULO, vX, vY, vZ))
                {
                    achouCarro = true;
                    if(sv_OuvindoVeiculo[pid] != vehid)
                    {
                        sv_OuvindoVeiculo[pid] = vehid;
                        PlayAudioStreamForPlayer(pid, sv_LinkMusica[vehid]);
                    }
                    break;
                }
            }
        }

        if(!achouCarro && sv_OuvindoVeiculo[pid] != INVALID_VEHICLE_ID)
        {
            StopAudioStreamForPlayer(pid);
            sv_OuvindoVeiculo[pid] = INVALID_VEHICLE_ID;
        }
    }
    return 1;
}

// ============================================================================
// COMANDOS
// ============================================================================

CMD:music(playerid, params[])
{
    if(!IsPlayerInAnyVehicle(playerid)) 
        return SendClientMessage(playerid, -1, "{FF0000}[ERRO] {FFFFFF}Você precisa estar dentro de um veículo.");

    ShowPlayerDialog(playerid, DIALOG_SOM_VEICULO, DIALOG_STYLE_INPUT, 
        "{00FF00}Som Automotivo", 
        "{FFFFFF}Cole abaixo o link direto da música (.mp3 / Dropbox):\n{AAAAAA}Dica: Use CTRL + V para colar o link completo.", 
        "Tocar", "Cancelar"
    );
    return 1;
}

CMD:pmusic(playerid, params[])
{
    if(!IsPlayerInAnyVehicle(playerid)) 
        return SendClientMessage(playerid, -1, "{FF0000}[ERRO] {FFFFFF}Você precisa estar dentro de um veículo.");

    new vehicleid = GetPlayerVehicleID(playerid);
    
    if(!sv_TocandoMusica[vehicleid])
        return SendClientMessage(playerid, -1, "{FF0000}[ERRO] {FFFFFF}Não há música tocando neste veículo.");

    SV_PararSomVeiculo(vehicleid);
    SendClientMessage(playerid, -1, "{FFFF00}[SOM] {FFFFFF}Som desligado.");
    return 1;
}
