#if defined _VB_CASAS_DB_INCLUDED
    #endinput
#endif
#define _VB_CASAS_DB_INCLUDED

new DB:g_DBCasas;

// =========================================================================
// INICIALIZA O BANCO E MIGRA OS .INI AUTOMATICAMENTE SE ESTIVER VAZIO
// =========================================================================
stock VB_IniciarCasasDB()
{
    g_DBCasas = db_open("casas.db");
    if(g_DBCasas == DB:0)
    {
        print("[ERRO] Nao foi possivel abrir/criar o arquivo casas.db!");
        return 0;
    }

    // Cria tabela principal das casas
    db_free_result(db_query(g_DBCasas, "CREATE TABLE IF NOT EXISTS casas (\
        id INTEGER PRIMARY KEY, \
        hEntx REAL, hEnty REAL, hEntz REAL, \
        hExitx REAL, hExity REAL, hExitz REAL, \
        hHx INTEGER, hHy INTEGER, hHz INTEGER, \
        hAx INTEGER, hAy INTEGER, hAz INTEGER, \
        Dono TEXT, Descricao TEXT, Tipo TEXT, VerData TEXT, \
        Valor INTEGER, Hel INTEGER, Arm INTEGER, Interior INTEGER, \
        Lock INTEGER, TemDono INTEGER, Rooms INTEGER, Rent INTEGER, \
        Rentabil INTEGER, Takings INTEGER, Veiculo INTEGER, \
        color1 INTEGER, color2 INTEGER, Data INTEGER, Nivel INTEGER, \
        Carrox REAL, Carroy REAL, Carroz REAL, Carroa REAL\
    )"));

    // Cria tabela dos moveis (55 por casa)
    db_free_result(db_query(g_DBCasas, "CREATE TABLE IF NOT EXISTS casas_moveis (\
        casa_id INTEGER, \
        slot INTEGER, \
        created INTEGER, \
        model INTEGER, \
        x REAL, y REAL, z REAL, \
        rx REAL, ry REAL, rz REAL, \
        PRIMARY KEY (casa_id, slot)\
    )"));

    // Verifica se o banco ja tem casas migradas
    new DBResult:res = db_query(g_DBCasas, "SELECT COUNT(*) FROM casas");
    new total = 0;
    if(res)
    {
        if(db_num_rows(res) > 0) total = db_get_field_int(res, 0);
        db_free_result(res);
    }

    if(total == 0)
    {
        print("[Casas DB] Banco vazio detectado! Iniciando migracao automatica dos .ini...");
        VB_MigrarCasasINIparaDB();
    }
    return 1;
}

stock VB_FecharCasasDB()
{
    if(g_DBCasas != DB:0)
    {
        db_close(g_DBCasas);
        g_DBCasas = DB:0;
    }
}

// =========================================================================
// MIGRACAO UNICA DOS .INI ANTIGOS PARA O SQLITE
// =========================================================================
stock VB_MigrarCasasINIparaDB()
{
    new files[64], query[2048], keyfile[24], strMovel[128], strCoords[8][25];
    new dono[64], desc[64], tipo[64], verdata[90];
    new migradas = 0;

    db_free_result(db_query(g_DBCasas, "BEGIN TRANSACTION"));

    for(new idx = 0; idx < MAX_HOUSES; idx++)
    {
        format(files, sizeof(files), Pasta_Casas, idx);
        if(!DOF2_FileExists(files)) continue;

        format(dono, sizeof(dono), "%q", DOF2_GetString(files, "Dono"));
        format(desc, sizeof(desc), "%q", DOF2_GetString(files, "Descricao"));
        format(tipo, sizeof(tipo), "%q", DOF2_GetString(files, "Tipo"));
        format(verdata, sizeof(verdata), "%q", DOF2_GetString(files, "VerData"));


        format(query, sizeof(query), "INSERT OR REPLACE INTO casas VALUES (\
            %d, %f, %f, %f, %f, %f, %f, %d, %d, %d, %d, %d, %d, \
            '%s', '%s', '%s', '%s', \
            %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, \
            %f, %f, %f, %f)",
            idx,
            DOF2_GetFloat(files, "hEntx"), DOF2_GetFloat(files, "hEnty"), DOF2_GetFloat(files, "hEntz"),
            DOF2_GetFloat(files, "hExitx"), DOF2_GetFloat(files, "hExity"), DOF2_GetFloat(files, "hExitz"),
            DOF2_GetInt(files, "hHx"), DOF2_GetInt(files, "hHy"), DOF2_GetInt(files, "hHz"),
            DOF2_GetInt(files, "hAx"), DOF2_GetInt(files, "hAy"), DOF2_GetInt(files, "hAz"),
            dono, desc, tipo, verdata,
            DOF2_GetInt(files, "Valor"), DOF2_GetInt(files, "Hel"), DOF2_GetInt(files, "Arm"), DOF2_GetInt(files, "Interior"),
            DOF2_GetInt(files, "Lock"), DOF2_GetInt(files, "TemDono"), DOF2_GetInt(files, "Rooms"), DOF2_GetInt(files, "Rent"),
            DOF2_GetInt(files, "Rentabil"), DOF2_GetInt(files, "Takings"), DOF2_GetInt(files, "Veiculo"),
            DOF2_GetInt(files, "color1"), DOF2_GetInt(files, "color2"), DOF2_GetInt(files, "Data"), DOF2_GetInt(files, "Nivel"),
            DOF2_GetFloat(files, "Carrox"), DOF2_GetFloat(files, "Carroy"), DOF2_GetFloat(files, "Carroz"), DOF2_GetFloat(files, "Carroa")
        );
        db_free_result(db_query(g_DBCasas, query));

        // Migra os 55 moveis da casa
        for(new x = 0; x < MAX_MOVEIS; x++)
        {
            format(keyfile, sizeof(keyfile), "Movel_%d", x);
            format(strMovel, sizeof(strMovel), "%s", DOF2_GetString(files, keyfile));
            if(strlen(strMovel) > 0)
            {
                split(strMovel, strCoords, '|');
                format(query, sizeof(query), "INSERT OR REPLACE INTO casas_moveis VALUES (%d, %d, %d, %d, %f, %f, %f, %f, %f, %f)",
                    idx, x,
                    strval(strCoords[0]), strval(strCoords[1]),
                    floatstr(strCoords[2]), floatstr(strCoords[3]), floatstr(strCoords[4]),
                    floatstr(strCoords[5]), floatstr(strCoords[6]), floatstr(strCoords[7])
                );
                db_free_result(db_query(g_DBCasas, query));
            }
        }
        migradas++;
    }

    db_free_result(db_query(g_DBCasas, "COMMIT"));
    printf("[Casas DB] Migracao concluida! %d casas e seus moveis foram salvos em casas.db.", migradas);
    return migradas;
}
