
#if defined _npcs_custom_included
    #endinput
#endif
#define _npcs_custom_included

#define MAX_CUSTOM_NPCS 100

enum eCustomNpc
{
    bool:cnAtivo,
    cnID,
    cnSkin,
    Float:cnX,
    Float:cnY,
    Float:cnZ,
    Float:cnAngulo,
    cnInt,
    cnVW,
    cnActor,
    Text3D:cnLabel,
    cnTexto[128]
};

new CustomNpc[MAX_CUSTOM_NPCS][eCustomNpc];


// =====================================================
// INICIAR NPCs CUSTOMIZADOS
// =====================================================

stock IniciarNpcsCustom()
{
    db_free_result(db_query(Conexao,
        "CREATE TABLE IF NOT EXISTS npcs_custom (\
        ID INTEGER PRIMARY KEY AUTOINCREMENT,\
        Skin INTEGER,\
        PosX REAL,\
        PosY REAL,\
        PosZ REAL,\
        Angulo REAL,\
        Interior INTEGER,\
        VirtualWorld INTEGER,\
        Texto TEXT);"
    ));

    for(new i = 0; i < MAX_CUSTOM_NPCS; i++)
    {
        CustomNpc[i][cnAtivo] = false;
        CustomNpc[i][cnActor] = -1;
        CustomNpc[i][cnLabel] = Text3D:INVALID_3DTEXT_ID;
    }

    new DBResult:res = db_query(Conexao,
        "SELECT * FROM npcs_custom ORDER BY ID ASC LIMIT 100;"
    );

    if(res)
    {
        for(new r = 0, t = db_num_rows(res);
            r < t && r < MAX_CUSTOM_NPCS; r++)
        {
            new txt[128];

            db_get_field_assoc(res, "Texto", txt, sizeof(txt));

            CriarSlotCustomNpc(
                r,
                db_get_field_assoc_int(res, "ID"),
                db_get_field_assoc_int(res, "Skin"),
                db_get_field_assoc_float(res, "PosX"),
                db_get_field_assoc_float(res, "PosY"),
                db_get_field_assoc_float(res, "PosZ"),
                db_get_field_assoc_float(res, "Angulo"),
                db_get_field_assoc_int(res, "Interior"),
                db_get_field_assoc_int(res, "VirtualWorld"),
                txt
            );

            db_next_row(res);
        }

        db_free_result(res);
    }

    return 1;
}


// =====================================================
// CRIAR SLOT DO NPC
// =====================================================

stock CriarSlotCustomNpc(slot, dbid, skin,
    Float:x, Float:y, Float:z, Float:angulo,
    interior, vw, const texto[])
{
    CustomNpc[slot][cnAtivo] = true;
    CustomNpc[slot][cnID] = dbid;
    CustomNpc[slot][cnSkin] = skin;

    CustomNpc[slot][cnX] = x;
    CustomNpc[slot][cnY] = y;
    CustomNpc[slot][cnZ] = z;
    CustomNpc[slot][cnAngulo] = angulo;

    CustomNpc[slot][cnInt] = interior;
    CustomNpc[slot][cnVW] = vw;

    format(CustomNpc[slot][cnTexto], 128, "%s", texto);

    // Converte "/n" em quebra de linha
    // e "(FFFFFF)" em "{FFFFFF}"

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

    // Cria NPC dinâmico pelo Streamer
    CustomNpc[slot][cnActor] = CreateDynamicActor(
        skin,
        x,
        y,
        z,
        angulo,
        1,
        100.0,
        vw,
        interior
    );

    // Texto flutuante acima da cabeça
    CustomNpc[slot][cnLabel] = CreateDynamic3DTextLabel(
        labelFmt,
        0x22D3EEFF,
        x,
        y,
        z + 1.1,
        15.0,
        INVALID_PLAYER_ID,
        INVALID_VEHICLE_ID,
        0,
        vw,
        interior,
        -1,
        15.0
    );

    return 1;
}


// =====================================================
// COMANDO /CNPC
// =====================================================

CMD:cnpc(playerid, params[])
{
    if(PlayerInfo[playerid][pAdmin] < 1337)
        return 1;

    new skin;
    if(sscanf(params, "d", skin))
        return SendClientMessage(playerid, -1,
            "USE: /cnpc [Skin] [Texto]"
        );

    // Captura o texto completo, incluindo espaços
    new posTexto = strfind(params, " ", true);

    if(posTexto == -1)
        return SendClientMessage(playerid, -1,
            "USE: /cnpc [Skin] [Texto]"
        );

    new txt[128];

    strmid(
        txt,
        params,
        posTexto + 1,
        strlen(params),
        sizeof(txt)
    );

    if(!strlen(txt))
        return SendClientMessage(playerid, -1,
            "[ERRO] Informe o texto do NPC!"
        );

    // Procura slot disponível
    new s = -1;

    for(new i = 0; i < MAX_CUSTOM_NPCS; i++)
    {
        if(!CustomNpc[i][cnAtivo])
        {
            s = i;
            break;
        }
    }

    if(s == -1)
        return SendClientMessage(playerid, -1,
            "[ERRO] Limite de NPCs atingido!"
        );

    // Captura posição e informações do administrador
    new Float:px, Float:py, Float:pz, Float:angulo;

    GetPlayerPos(playerid, px, py, pz);
    GetPlayerFacingAngle(playerid, angulo);

    new pint = GetPlayerInterior(playerid);
    new pvw = GetPlayerVirtualWorld(playerid);

    // Salva no SQLite
    new sql[512];

    format(sql, sizeof(sql),
        "INSERT INTO npcs_custom \
        (Skin, PosX, PosY, PosZ, Angulo, Interior, VirtualWorld, Texto) \
        VALUES (%d, %f, %f, %f, %f, %d, %d, '%q');",
        skin,
        px,
        py,
        pz,
        angulo,
        pint,
        pvw,
        txt
    );

    db_free_result(db_query(Conexao, sql));

    // Recupera ID gerado pelo SQLite
    new DBResult:r = db_query(Conexao,
        "SELECT last_insert_rowid();"
    );

    new id = db_get_field_int(r, 0);

    db_free_result(r);

    // Cria NPC no servidor
    CriarSlotCustomNpc(
        s,
        id,
        skin,
        px,
        py,
        pz,
        angulo,
        pint,
        pvw,
        txt
    );

    SendClientMessage(playerid, 0x00E676FF,
        "[NPC] NPC criado e salvo com sucesso!"
    );

    return 1;
}


// =====================================================
// COMANDO /RNPC
// =====================================================

CMD:rnpc(playerid, params[])
{
    if(PlayerInfo[playerid][pAdmin] < 1337)
        return 1;

    for(new idx = 0; idx < MAX_CUSTOM_NPCS; idx++)
    {
        if(CustomNpc[idx][cnAtivo] &&
            IsPlayerInRangeOfPoint(
                playerid,
                3.0,
                CustomNpc[idx][cnX],
                CustomNpc[idx][cnY],
                CustomNpc[idx][cnZ]
            ))
        {
            // Remove ator
            DestroyDynamicActor(CustomNpc[idx][cnActor]);

            // Remove texto
            DestroyDynamic3DTextLabel(CustomNpc[idx][cnLabel]);

            // Exclui registro do banco
            new delSql[128];

            format(delSql, sizeof(delSql),
                "DELETE FROM npcs_custom WHERE ID = %d;",
                CustomNpc[idx][cnID]
            );

            db_free_result(db_query(Conexao, delSql));

            // Libera slot
            CustomNpc[idx][cnAtivo] = false;
            CustomNpc[idx][cnActor] = -1;
            CustomNpc[idx][cnLabel] = Text3D:INVALID_3DTEXT_ID;

            SendClientMessage(playerid, 0x00E676FF,
                "[NPC] NPC removido com sucesso!"
            );

            return 1;
        }
    }

    return SendClientMessage(playerid, 0xFF5252FF,
        "[ERRO] Nenhum NPC encontrado por perto!"
    ), 1;
}
