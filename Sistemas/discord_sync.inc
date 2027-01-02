#if defined _discord_sync_included
    #endinput
#endif
#define _discord_sync_included

#include <a_sampdb>

#define PASTA_CONTAS_DOF2 "Players/%s.ini"

static DB:dbDiscord;
static bool:PlayerVinculado[MAX_PLAYERS];
static PlayerDiscordID[MAX_PLAYERS][24];

stock IniciarSyncDiscord()
{
    dbDiscord = db_open("Discords/discord_sync.db");
    db_query(dbDiscord, "CREATE TABLE IF NOT EXISTS vinculos (\
        nick TEXT PRIMARY KEY, \
        codigo TEXT, \
        discord_id TEXT DEFAULT '', \
        atualizar_nick INTEGER DEFAULT 0)");

    SetTimer("VerificarVinculosDiscord", 5000, true);
    return 1;
}

stock FecharSyncDiscord()
{
    db_close(dbDiscord);
    return 1;
}

stock ResetarSyncDiscord(playerid)
{
    PlayerVinculado[playerid] = false;
    PlayerDiscordID[playerid][0] = EOS;
    return 1;
}

stock CarregarSyncDiscord(playerid)
{
    new nick[MAX_PLAYER_NAME], arquivo[64];
    GetPlayerName(playerid, nick, sizeof(nick));
    format(arquivo, sizeof(arquivo), PASTA_CONTAS_DOF2, nick);

    if(DOF2_FileExists(arquivo) && DOF2_IsSet(arquivo, "DiscordID"))
    {
        new d_id[24];
        format(d_id, sizeof(d_id), "%s", DOF2_GetString(arquivo, "DiscordID"));
        if(strlen(d_id) > 5)
        {
            PlayerVinculado[playerid] = true;
            format(PlayerDiscordID[playerid], 24, "%s", d_id);
            SincronizarNickDiscord(playerid);
        }
    }
    return 1;
}

stock SincronizarNickDiscord(playerid)
{
    if(!PlayerVinculado[playerid]) return 0;

    new nick[MAX_PLAYER_NAME], query[200];
    GetPlayerName(playerid, nick, sizeof(nick));

    format(query, sizeof(query),
        "UPDATE vinculos SET nick = '%q', atualizar_nick = 1 WHERE discord_id = '%q'",
        nick, PlayerDiscordID[playerid]);
    db_query(dbDiscord, query);
    return 1;
}

CMD:vincular(playerid, params[])
{
    if(PlayerVinculado[playerid])
        return SendClientMessage(playerid, -1, "{FF0000}[ERRO] {FFFFFF}Sua conta já está vinculada ao Discord!");

    new nick[MAX_PLAYER_NAME], codigo[12], query[256];
    GetPlayerName(playerid, nick, sizeof(nick));

    format(codigo, sizeof(codigo), "VB-%04d", random(9000) + 1000);

    format(query, sizeof(query),
        "INSERT OR REPLACE INTO vinculos (nick, codigo, discord_id, atualizar_nick) VALUES ('%q', '%q', '', 0)",
        nick, codigo);
    db_query(dbDiscord, query);

    new msg[144];
    format(msg, sizeof(msg), "{00FFFF}[DISCORD] {FFFFFF}Vá até o Discord e clique em Vincular Conta usando o código: {00FFFF}%s", codigo);
    SendClientMessage(playerid, -1, msg);
    return 1;
}

forward VerificarVinculosDiscord();
public VerificarVinculosDiscord()
{
    new nick[MAX_PLAYER_NAME], query[180], DBResult:res;

    for(new i = 0; i < MAX_PLAYERS; i++)
    {
        if(!IsPlayerConnected(i) || PlayerVinculado[i]) continue;

        GetPlayerName(i, nick, sizeof(nick));
        format(query, sizeof(query), "SELECT discord_id FROM vinculos WHERE nick = '%q' AND discord_id != ''", nick);
        res = db_query(dbDiscord, query);

        if(db_num_rows(res) > 0)
        {
            db_get_field_assoc(res, "discord_id", PlayerDiscordID[i], 24);
            PlayerVinculado[i] = true;

            new arquivo[64];
            format(arquivo, sizeof(arquivo), PASTA_CONTAS_DOF2, nick);
            if(DOF2_FileExists(arquivo))
            {
                DOF2_SetString(arquivo, "DiscordID", PlayerDiscordID[i]);
                DOF2_SaveFile();
            }

            SendClientMessage(i, -1, "{00FF00}[DISCORD] {FFFFFF}Conta sincronizada com sucesso!");
        }
        db_free_result(res);
    }
    return 1;
}
