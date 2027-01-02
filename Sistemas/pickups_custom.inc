#if defined _pickups_custom_included
    #endinput
#endif
#define _pickups_custom_included

#define MAX_CUSTOM_PICKUPS 100

enum eCustomPickup { bool:cpAtivo, cpID, cpModelo, Float:cpX, Float:cpY, Float:cpZ, cpInt, cpVW, cpPickup, Text3D:cpLabel, cpTexto[128] };
new CustomPickup[MAX_CUSTOM_PICKUPS][eCustomPickup];

stock IniciarPickupsCustom()
{
    db_free_result(db_query(Conexao, "CREATE TABLE IF NOT EXISTS pickups_custom (ID INTEGER PRIMARY KEY AUTOINCREMENT, Modelo INTEGER, PosX REAL, PosY REAL, PosZ REAL, Interior INTEGER, VirtualWorld INTEGER, Texto TEXT);"));
    for(new i = 0; i < MAX_CUSTOM_PICKUPS; i++) { CustomPickup[i][cpAtivo] = false; CustomPickup[i][cpPickup] = -1; CustomPickup[i][cpLabel] = Text3D:INVALID_3DTEXT_ID; }
    new DBResult:res = db_query(Conexao, "SELECT * FROM pickups_custom LIMIT 100;");
    if(res)
    {
        for(new r = 0, t = db_num_rows(res); r < t && r < MAX_CUSTOM_PICKUPS; r++)
        {
            new txt[128];
            db_get_field_assoc(res, "Texto", txt, sizeof(txt));
            CriarSlotCustomPickup(r, db_get_field_assoc_int(res, "ID"), db_get_field_assoc_int(res, "Modelo"), db_get_field_assoc_float(res, "PosX"), db_get_field_assoc_float(res, "PosY"), db_get_field_assoc_float(res, "PosZ"), db_get_field_assoc_int(res, "Interior"), db_get_field_assoc_int(res, "VirtualWorld"), txt);
            db_next_row(res);
        }
        db_free_result(res);
    }
    return 1;
}
stock CriarSlotCustomPickup(slot, dbid, modelo, Float:x, Float:y, Float:z, interior, vw, const texto[])
{
    CustomPickup[slot][cpAtivo] = true;
    CustomPickup[slot][cpID] = dbid;
    CustomPickup[slot][cpModelo] = modelo;
    CustomPickup[slot][cpX] = x;
    CustomPickup[slot][cpY] = y;
    CustomPickup[slot][cpZ] = z;
    CustomPickup[slot][cpInt] = interior;
    CustomPickup[slot][cpVW] = vw;
    format(CustomPickup[slot][cpTexto], 128, "%s", texto);

    // Converte "/n" em quebra de linha e "(COR)" em "{COR}"
    new labelFmt[128];
    format(labelFmt, sizeof(labelFmt), "%s", texto);
    for(new i = 0; labelFmt[i] != '\0'; i++)
    {
        if(labelFmt[i] == '/' && labelFmt[i+1] == 'n')
        {
            labelFmt[i] = ' ';
            labelFmt[i+1] = '\n';
        }
        else if(labelFmt[i] == '(' && labelFmt[i+7] == ')')
        {
            labelFmt[i] = '{';
            labelFmt[i+7] = '}';
        }
    }

    CustomPickup[slot][cpPickup] = CreateDynamicPickup(modelo, 1, x, y, z, vw, interior, -1, 50.0);
    CustomPickup[slot][cpLabel] = CreateDynamic3DTextLabel(labelFmt, 0x22D3EEFF, x, y, z + 0.35, 15.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 0, vw, interior, -1, 15.0);
}

CMD:cpickup(playerid, params[])
{
    if(PlayerInfo[playerid][pAdmin] < 1337) return 1;

    new modelo, txt[128];
    if(sscanf(params, "ds[128]", modelo, txt))
        return SendClientMessage(playerid, -1, "USE: /cpickup [ID Modelo] [Texto com /n]");

    new s = -1;
    for(new i = 0; i < MAX_CUSTOM_PICKUPS; i++)
    {
        if(!CustomPickup[i][cpAtivo]) { s = i; break; }
    }
    if(s == -1) return 1;

    new Float:px, Float:py, Float:pz, pint = GetPlayerInterior(playerid), pvw = GetPlayerVirtualWorld(playerid);
    GetPlayerPos(playerid, px, py, pz);

    new sql[256];
    format(sql, sizeof(sql), "INSERT INTO pickups_custom (Modelo, PosX, PosY, PosZ, Interior, VirtualWorld, Texto) VALUES (%d, %f, %f, %f, %d, %d, '%q');", modelo, px, py, pz, pint, pvw, txt);
    db_free_result(db_query(Conexao, sql));

    new DBResult:r = db_query(Conexao, "SELECT last_insert_rowid();");
    new id = db_get_field_int(r, 0);
    db_free_result(r);

    CriarSlotCustomPickup(s, id, modelo, px, py, pz, pint, pvw, txt);
    SendClientMessage(playerid, 0x00E676FF, "[PICKUP] Criado e salvo!");
    return 1;
}

CMD:rpickup(playerid, params[])
{
    if(PlayerInfo[playerid][pAdmin] < 1337) return 1;
    for(new idx = 0; idx < MAX_CUSTOM_PICKUPS; idx++)
    {
        if(CustomPickup[idx][cpAtivo] && IsPlayerInRangeOfPoint(playerid, 3.0, CustomPickup[idx][cpX], CustomPickup[idx][cpY], CustomPickup[idx][cpZ]))
        {
            DestroyDynamicPickup(CustomPickup[idx][cpPickup]);
            DestroyDynamic3DTextLabel(CustomPickup[idx][cpLabel]);
            new delSql[96];
            format(delSql, sizeof(delSql), "DELETE FROM pickups_custom WHERE ID = %d;", CustomPickup[idx][cpID]);
            db_free_result(db_query(Conexao, delSql));
            CustomPickup[idx][cpAtivo] = false;
            return SendClientMessage(playerid, 0x00E676FF, "[PICKUP] Removido com sucesso!"), 1;
        }
    }
    return SendClientMessage(playerid, 0xFF5252FF, "[ERRO] Nenhum pickup encontrado por perto!"), 1;
}
