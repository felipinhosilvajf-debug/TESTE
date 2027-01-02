/*
    Sistema de Logs em Tempo Real (Discord Webhooks)
    - Canal 1: Comandos da Staff (Automático)
    - Canal 2: Avisos de Roubo (Chamado via EnviarLogRouboDiscord)
*/

#if defined _logs_staff_included
    #endinput
#endif
#define _logs_staff_included

#include <requests>

// ================= CONFIGURAÇÃO =================
#define WEBHOOK_LOGS_STAFF  "https://discord.com/api/webhooks/1584664705992097912/6Pk9JpPbH-jCiCrIJ_TXmN3PfDUtnLBMbm7U_mslWERMYBE_Fpw5Z00hsGDiOs6irO8u"
#define WEBHOOK_LOGS_ROUBOS "https://discord.com/api/webhooks/1584667163086688368/2QQtg5i-z2hPprI09Tf30-9PpufLJkO22ay-0W7arF9sK73ac8B-AjgFrrW5TdCu49Ku"

#define NIVEL_MINIMO_STAFF  1 // Nível mínimo de pAdmin para gerar log da staff
// ================================================

new RequestsClient:DiscordStaffClient;
new bool:DiscordClientIniciado = false;

new RequestsClient:DiscordRoubosClient;
new bool:DiscordRoubosIniciado = false;

// ---------------- ENVIO PARA CANAL STAFF ----------------
stock EnviarLogStaffDiscord(playerid, const comando_completo[])
{
    if(!DiscordClientIniciado)
    {
        DiscordStaffClient = RequestsClient(WEBHOOK_LOGS_STAFF);
        DiscordClientIniciado = true;
    }

    if(strfind(comando_completo, "/logar", true) != -1 || strfind(comando_completo, "/senha", true) != -1)
        return 0;

    new nome[MAX_PLAYER_NAME], msg[256];
    GetPlayerName(playerid, nome, sizeof(nome));

    format(msg, sizeof(msg), "🛡️ **[LOG STAFF]** `%s` (ID: %d | Admin Nível: %d) usou: `%s`",
        nome, playerid, PlayerInfo[playerid][pAdmin], comando_completo);

    RequestJSON(
        DiscordStaffClient,
        "",
        HTTP_METHOD_POST,
        "OnDiscordLogStaffSent",
        JsonObject("content", JsonString(msg))
    );
    return 1;
}

// ---------------- ENVIO PARA CANAL ROUBOS ----------------
stock EnviarLogRouboDiscord(const mensagem_roubo[])
{
    if(!DiscordRoubosIniciado)
    {
        DiscordRoubosClient = RequestsClient(WEBHOOK_LOGS_ROUBOS);
        DiscordRoubosIniciado = true;
    }

    new msg[256];
    format(msg, sizeof(msg), "🚨 **%s**", mensagem_roubo);

    RequestJSON(
        DiscordRoubosClient,
        "",
        HTTP_METHOD_POST,
        "OnDiscordLogStaffSent",
        JsonObject("content", JsonString(msg))
    );
    return 1;
}

forward OnDiscordLogStaffSent(Request:id, E_HTTP_STATUS:status, Node:node);
public OnDiscordLogStaffSent(Request:id, E_HTTP_STATUS:status, Node:node)
{
    if(status != HTTP_STATUS_NO_CONTENT && status != HTTP_STATUS_OK)
    {
        printf("[LOG DISCORD ERRO] Falha ao enviar log (Status HTTP: %d)", _:status);
    }
    return 1;
}

// ================= HOOK AUTOMÁTICO (PAWN.CMD OU ZCMD) =================

#if defined _pawncmd_included

    public OnPlayerCommandPerformed(playerid, cmd[], params[], result, flags)
    {
        if(result != -1 && PlayerInfo[playerid][pAdmin] >= NIVEL_MINIMO_STAFF)
        {
            new cmd_completo[144];
            if(isnull(params))
                format(cmd_completo, sizeof(cmd_completo), "/%s", cmd);
            else
                format(cmd_completo, sizeof(cmd_completo), "/%s %s", cmd, params);

            EnviarLogStaffDiscord(playerid, cmd_completo);
        }

        #if defined LogStaff_OnPlayerCmdPerf
            return LogStaff_OnPlayerCmdPerf(playerid, cmd, params, result, flags);
        #else
            return 1;
        #endif
    }

    #if defined _ALS_OnPlayerCommandPerformed
        #undef OnPlayerCommandPerformed
    #else
        #define _ALS_OnPlayerCommandPerformed
    #endif
    #define OnPlayerCommandPerformed LogStaff_OnPlayerCmdPerf
    #if defined LogStaff_OnPlayerCmdPerf
        forward LogStaff_OnPlayerCmdPerf(playerid, cmd[], params[], result, flags);
    #endif

#else // Caso use ZCMD

    public OnPlayerCommandPerformed(playerid, cmdtext[], success)
    {
        if(success && PlayerInfo[playerid][pAdmin] >= NIVEL_MINIMO_STAFF)
        {
            EnviarLogStaffDiscord(playerid, cmdtext);
        }

        #if defined LogStaff_OnPlayerCmdPerf
            return LogStaff_OnPlayerCmdPerf(playerid, cmdtext, success);
        #else
            return 1;
        #endif
    }

    #if defined _ALS_OnPlayerCommandPerformed
        #undef OnPlayerCommandPerformed
    #else
        #define _ALS_OnPlayerCommandPerformed
    #endif
    #define OnPlayerCommandPerformed LogStaff_OnPlayerCmdPerf
    #if defined LogStaff_OnPlayerCmdPerf
        forward LogStaff_OnPlayerCmdPerf(playerid, cmdtext[], success);
    #endif

#endif
