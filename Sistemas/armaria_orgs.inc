#if defined _armaria_orgs_included
    #endinput
#endif
#define _armaria_orgs_included

#define MAX_ARMARIAS_ORG        50
#define ARMAS_POR_KIT           4
#define ARM_DISTANCIA           2.0
#define ARM_TECLA               KEY_SECONDARY_ATTACK // Tecla F / Enter

enum eArmariaInfo
{
    bool:armAtivo,
    armID,
    armOrgID,
    Float:armPosX,
    Float:armPosY,
    Float:armPosZ,
    armInt,
    armVW,
    armPickup,
    Text3D:armLabel
};
new ArmariaInfo[MAX_ARMARIAS_ORG][eArmariaInfo];

new bool:ArmariaAberta[MAX_PLAYERS];
new ArmariaAtualPlayer[MAX_PLAYERS];
new TempoAbriuArmaria[MAX_PLAYERS];
new ArmaEscolhidaKit[MAX_PLAYERS][ARMAS_POR_KIT];

new Text:ArmGlobalTD[16];
new PlayerText:ArmPlayerTD[MAX_PLAYERS][26];

#define AG_TD(%0) ArmGlobalTD[%0]
#define AP_TD(%0) ArmPlayerTD[playerid][%0]

stock ObterNomeOrgArmaria(orgid, dest[], len)
{
    switch(orgid)
    {
        case 1:  format(dest, len, "POLICIA MILITAR");
        case 2:  format(dest, len, "BOPE");
        case 3:  format(dest, len, "EXERCITO BRASILEIRO");
        case 4:  format(dest, len, "MEDICOS");
        case 5:  format(dest, len, "LOS AZTECAS");
        case 6:  format(dest, len, "TALIBAN");
        case 7:  format(dest, len, "GOVERNO");
        case 8:  format(dest, len, "HITMANS");
        case 9:  format(dest, len, "REDE GLOBO");
        case 10: format(dest, len, "TAXISTAS");
        case 11: format(dest, len, "PCC");
        case 12: format(dest, len, "ROTA");
        case 13: format(dest, len, "GATE");
        case 14: format(dest, len, "DETRAN");
        case 15: format(dest, len, "GROOVE STREET");
        case 16: format(dest, len, "AL'QAEDA");
        case 17: format(dest, len, "POLICIA CIVIL");
        case 18: format(dest, len, "BALLAS");
        case 19: format(dest, len, "LOS VAGOS");
        case 20: format(dest, len, "MAFIA YAKUZA");
        case 21: format(dest, len, "SONS OF ANARCHY");
        case 22: format(dest, len, "MAFIA CN");
        case 23: format(dest, len, "COMANDO VERMELHO");
        case 24: format(dest, len, "MAYANS");
        case 25: format(dest, len, "POLICIA FEDERAL");
        case 26: format(dest, len, "TRIADS");
        default: format(dest, len, "ORGANIZACAO %d", orgid);
    }
}

stock bool:IsOrgPolicialArmaria(orgid)
{
    switch(orgid)
    {
        case 1, 2, 3, 7, 12, 13, 14, 17, 25: return true;
    }
    return false;
}

stock ObterKitOrg(orgid, armas[], municao[])
{
    if(IsOrgPolicialArmaria(orgid))
    {
        armas[0] = 3;  municao[0] = 1;    // Cassetete
        armas[1] = 24; municao[1] = 25;  // Desert Eagle
        armas[2] = 29; municao[2] = 100;  // MP5
        armas[3] = 31; municao[3] = 200;  // M4
    }
    else if(orgid == 4 || orgid == 9 || orgid == 10) // Medicos, Globo, Taxistas
    {
        armas[0] = 41; municao[0] = 500;  // Spray
        armas[1] = 43; municao[1] = 50;   // Camera
        armas[2] = 14; municao[2] = 1;    // Flores
        armas[3] = 0;  municao[3] = 0;
    }
    else // Mafias, Gangues, Hitmans
    {
        armas[0] = 4;  municao[0] = 1;    // Faca
        armas[1] = 24; municao[1] = 150;  // Desert Eagle
        armas[2] = 25; municao[2] = 80;   // Shotgun
        armas[3] = 30; municao[3] = 400;  // AK-47
    }
}

stock IniciarArmariasOrg()
{
    db_free_result(db_query(Conexao, "CREATE TABLE IF NOT EXISTS armarias_orgs (\
        ID INTEGER PRIMARY KEY AUTOINCREMENT,\
        OrgID INTEGER NOT NULL,\
        PosX REAL NOT NULL,\
        PosY REAL NOT NULL,\
        PosZ REAL NOT NULL,\
        Interior INTEGER DEFAULT 0,\
        VirtualWorld INTEGER DEFAULT 0\
    );"));

    for(new i = 0; i < MAX_ARMARIAS_ORG; i++)
    {
        ArmariaInfo[i][armAtivo] = false;
        ArmariaInfo[i][armPickup] = -1;
        ArmariaInfo[i][armLabel] = Text3D:INVALID_3DTEXT_ID;
    }

    CriarTextDrawsGlobaisArmaria();
    CarregarArmariasSQLite();
    return 1;
}

stock CarregarArmariasSQLite()
{
    new DBResult:res = db_query(Conexao, "SELECT ID, OrgID, PosX, PosY, PosZ, Interior, VirtualWorld FROM armarias_orgs LIMIT 50;");
    if(res)
    {
        new total = db_num_rows(res);
        for(new row = 0; row < total && row < MAX_ARMARIAS_ORG; row++)
        {
            new id = db_get_field_assoc_int(res, "ID");
            new orgid = db_get_field_assoc_int(res, "OrgID");
            new Float:x = db_get_field_assoc_float(res, "PosX");
            new Float:y = db_get_field_assoc_float(res, "PosY");
            new Float:z = db_get_field_assoc_float(res, "PosZ");
            new interior = db_get_field_assoc_int(res, "Interior");
            new vw = db_get_field_assoc_int(res, "VirtualWorld");

            CriarSlotArmaria(row, id, orgid, x, y, z, interior, vw);
            db_next_row(res);
        }
        db_free_result(res);
    }
}

stock CriarSlotArmaria(slot, dbid, orgid, Float:x, Float:y, Float:z, interior, vw)
{
    ArmariaInfo[slot][armAtivo] = true;
    ArmariaInfo[slot][armID] = dbid;
    ArmariaInfo[slot][armOrgID] = orgid;
    ArmariaInfo[slot][armPosX] = x;
    ArmariaInfo[slot][armPosY] = y;
    ArmariaInfo[slot][armPosZ] = z;
    ArmariaInfo[slot][armInt] = interior;
    ArmariaInfo[slot][armVW] = vw;

    ArmariaInfo[slot][armPickup] = CreateDynamicPickup(1239, 1, x, y, z, vw, interior, -1, 50.0);

    new nomeOrg[32], labelStr[128];
    ObterNomeOrgArmaria(orgid, nomeOrg, sizeof(nomeOrg));
    format(labelStr, sizeof(labelStr), "{22D3EE}[ARMARIA - %s]\n{FFFFFF}Aperte {00E676}F {FFFFFF}para abrir o arsenal", nomeOrg);
    ArmariaInfo[slot][armLabel] = CreateDynamic3DTextLabel(labelStr, 0xFFFFFFFF, x, y, z + 0.35, 15.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 0, vw, interior, -1, 15.0);
}
stock ObterModeloArma(armaid)
{
    switch(armaid)
    {
        case 3:  return 334; // Cassetete
        case 4:  return 335; // Faca
        case 14: return 325; // Flores
        case 24: return 348; // Desert Eagle
        case 25: return 349; // Shotgun
        case 29: return 353; // MP5
        case 30: return 355; // AK-47
        case 31: return 356; // M4
        case 41: return 365; // Spray
        case 43: return 367; // Camera
    }
    return 1239;
}

stock CriarTextDrawsGlobaisArmaria()
{
    // Fundo principal
    AG_TD(0) = TextDrawCreate(150.0, 98.0, "_");
    TextDrawFont(AG_TD(0), 1);
    TextDrawLetterSize(AG_TD(0), 0.6, 39.5);
    TextDrawTextSize(AG_TD(0), 490.0, 0.0);
    TextDrawUseBox(AG_TD(0), 1);
    TextDrawBoxColor(AG_TD(0), 0x1E293BF5);

    // Barra superior
    AG_TD(1) = TextDrawCreate(150.0, 110.0, "_");
    TextDrawFont(AG_TD(1), 1);
    TextDrawLetterSize(AG_TD(1), 0.6, 3.2);
    TextDrawTextSize(AG_TD(1), 490.0, 0.0);
    TextDrawUseBox(AG_TD(1), 1);
    TextDrawBoxColor(AG_TD(1), 0x0F172AFF);

    // Subtitulo
    AG_TD(2) = TextDrawCreate(160.0, 102.0, "ARSENAL DA ORGANIZACAO");
    TextDrawFont(AG_TD(2), 1);
    TextDrawLetterSize(AG_TD(2), 0.16, 0.75);
    TextDrawColor(AG_TD(2), 0x22D3EEFF);

    // Botao Fechar (X)
    AG_TD(3) = TextDrawCreate(465.0, 105.0, "FECHAR");
    TextDrawFont(AG_TD(3), 2);
    TextDrawLetterSize(AG_TD(3), 0.17, 0.9);
    TextDrawTextSize(AG_TD(3), 18.0, 42.0);
    TextDrawAlignment(AG_TD(3), 2);
    TextDrawColor(AG_TD(3), 0xF87171FF);
    TextDrawUseBox(AG_TD(3), 1);
    TextDrawBoxColor(AG_TD(3), 0x334155FF);
    TextDrawSetSelectable(AG_TD(3), 1);

    // Botao Pegar Tudo
    AG_TD(4) = TextDrawCreate(320.0, 283.0, "PEGAR EQUIPAMENTO COMPLETO");
    TextDrawFont(AG_TD(4), 2);
    TextDrawLetterSize(AG_TD(4), 0.22, 1.15);
    TextDrawTextSize(AG_TD(4), 20.0, 220.0);
    TextDrawAlignment(AG_TD(4), 2);
    TextDrawColor(AG_TD(4), 0xFFFFFFFF);
    TextDrawUseBox(AG_TD(4), 1);
    TextDrawBoxColor(AG_TD(4), 0x059669FF);
    TextDrawSetSelectable(AG_TD(4), 1);

    // Botao Pegar Colete Individual
    AG_TD(7) = TextDrawCreate(320.0, 314.0, "PEGAR COLETE INDIVIDUAL");
    TextDrawFont(AG_TD(7), 2);
    TextDrawLetterSize(AG_TD(7), 0.20, 1.05);
    TextDrawTextSize(AG_TD(7), 18.0, 220.0);
    TextDrawAlignment(AG_TD(7), 2);
    TextDrawColor(AG_TD(7), 0xFFFFFFFF);
    TextDrawUseBox(AG_TD(7), 1);
    TextDrawBoxColor(AG_TD(7), 0x0D9488FF);
    TextDrawSetSelectable(AG_TD(7), 1);

    // Botao Arma de Shock (somente organizacoes policiais)
    AG_TD(8) = TextDrawCreate(320.0, 345.0, "PEGAR ARMA DE SHOCK");
    TextDrawFont(AG_TD(8), 2);
    TextDrawLetterSize(AG_TD(8), 0.20, 1.05);
    TextDrawTextSize(AG_TD(8), 18.0, 220.0);
    TextDrawAlignment(AG_TD(8), 2);
    TextDrawColor(AG_TD(8), 0xFFFFFFFF);
    TextDrawUseBox(AG_TD(8), 1);
    TextDrawBoxColor(AG_TD(8), 0x7C3AEDFF);
    TextDrawSetSelectable(AG_TD(8), 1);

    // Botao Escudo (somente organizacoes policiais)
    AG_TD(9) = TextDrawCreate(320.0, 376.0, "EQUIPAR / RETIRAR ESCUDO");
    TextDrawFont(AG_TD(9), 2);
    TextDrawLetterSize(AG_TD(9), 0.20, 1.05);
    TextDrawTextSize(AG_TD(9), 18.0, 220.0);
    TextDrawAlignment(AG_TD(9), 2);
    TextDrawColor(AG_TD(9), 0xFFFFFFFF);
    TextDrawUseBox(AG_TD(9), 1);
    TextDrawBoxColor(AG_TD(9), 0xB45309FF);
    TextDrawSetSelectable(AG_TD(9), 1);

    // Aviso Anti-Abuso (Caixa vermelha/alerta)
    AG_TD(5) = TextDrawCreate(320.0, 409.0, "~r~AVISO: ~w~Uso exclusivo em servico. Abuso de arsenal ou venda~n~de armas resulta em punicao administrativa.");
    TextDrawFont(AG_TD(5), 1);
    TextDrawLetterSize(AG_TD(5), 0.155, 0.78);
    TextDrawAlignment(AG_TD(5), 2);
    TextDrawColor(AG_TD(5), 0xF87171FF);
    TextDrawUseBox(AG_TD(5), 1);
    TextDrawBoxColor(AG_TD(5), 0x7F1D1D66);
    TextDrawTextSize(AG_TD(5), 0.0, 320.0);
	
	// Botao Bater Cartao (Servico)
    AG_TD(6) = TextDrawCreate(320.0, 258.0, "BATER CARTAO (SERVICO)");
    TextDrawFont(AG_TD(6), 2);
    TextDrawLetterSize(AG_TD(6), 0.20, 1.05);
    TextDrawTextSize(AG_TD(6), 18.0, 220.0);
    TextDrawAlignment(AG_TD(6), 2);
    TextDrawColor(AG_TD(6), 0xFFFFFFFF);
    TextDrawUseBox(AG_TD(6), 1);
    TextDrawBoxColor(AG_TD(6), 0x0284C7FF); // Azul destaque
    TextDrawSetSelectable(AG_TD(6), 1);

    for(new i = 0; i < 10; i++)
    {
        TextDrawSetOutline(AG_TD(i), 0);
        TextDrawSetShadow(AG_TD(i), 0);
        TextDrawSetProportional(AG_TD(i), 1);
    }
}


stock DestruirTextDrawsPlayerArmaria(playerid)
{
    for(new i = 0; i < 10; i++)
    {
        if(AP_TD(i) != PlayerText:INVALID_TEXT_DRAW)
        {
            PlayerTextDrawDestroy(playerid, AP_TD(i));
            AP_TD(i) = PlayerText:INVALID_TEXT_DRAW;
        }
    }
}

stock CriarTextDrawsPlayerArmaria(playerid, orgid)
{
    DestruirTextDrawsPlayerArmaria(playerid);

    new nomeOrg[32], armas[ARMAS_POR_KIT], municao[ARMAS_POR_KIT];
    ObterNomeOrgArmaria(orgid, nomeOrg, sizeof(nomeOrg));
    ObterKitOrg(orgid, armas, municao);

    AP_TD(0) = CreatePlayerTextDraw(playerid, 160.0, 111.0, nomeOrg);
    PlayerTextDrawFont(playerid, AP_TD(0), 2);
    PlayerTextDrawLetterSize(playerid, AP_TD(0), 0.30, 1.3);
    PlayerTextDrawColor(playerid, AP_TD(0), 0xFFFFFFFF);

    for(new s = 0; s < ARMAS_POR_KIT; s++)
    {
        ArmaEscolhidaKit[playerid][s] = armas[s];
        new Float:posX = 162.0 + (s * 80.0);

        AP_TD(1 + s) = CreatePlayerTextDraw(playerid, posX, 148.0, "_");
        PlayerTextDrawFont(playerid, AP_TD(1 + s), 5);
        PlayerTextDrawTextSize(playerid, AP_TD(1 + s), 72.0, 95.0);
        PlayerTextDrawUseBox(playerid, AP_TD(1 + s), 1);
        PlayerTextDrawBoxColor(playerid, AP_TD(1 + s), 0x334155FF);
        PlayerTextDrawBackgroundColor(playerid, AP_TD(1 + s), 0x334155FF);
        PlayerTextDrawColor(playerid, AP_TD(1 + s), 0xFFFFFFFF);
        PlayerTextDrawSetPreviewModel(playerid, AP_TD(1 + s), ObterModeloArma(armas[s]));
        PlayerTextDrawSetPreviewRot(playerid, AP_TD(1 + s), 0.0, 0.0, -35.0, 1.0);
        PlayerTextDrawSetSelectable(playerid, AP_TD(1 + s), (armas[s] > 0) ? 1 : 0);

        new infoStr[32];
        if(armas[s] > 0) format(infoStr, sizeof(infoStr), "Municao: %d", municao[s]);
        else format(infoStr, sizeof(infoStr), "Vazio");

        AP_TD(5 + s) = CreatePlayerTextDraw(playerid, posX + 36.0, 248.0, infoStr);
        PlayerTextDrawFont(playerid, AP_TD(5 + s), 1);
        PlayerTextDrawLetterSize(playerid, AP_TD(5 + s), 0.16, 0.8);
        PlayerTextDrawAlignment(playerid, AP_TD(5 + s), 2);
        PlayerTextDrawColor(playerid, AP_TD(5 + s), 0xE2E8F0FF);
    }

    for(new i = 0; i < 9; i++)
    {
        if(AP_TD(i) != PlayerText:INVALID_TEXT_DRAW)
        {
            PlayerTextDrawSetOutline(playerid, AP_TD(i), 0);
            PlayerTextDrawSetShadow(playerid, AP_TD(i), 0);
            PlayerTextDrawSetProportional(playerid, AP_TD(i), 1);
        }
    }
}
new TimerDistanciaArmaria[MAX_PLAYERS];
forward VerificarDistanciaArmaria(playerid);

stock AbrirMenuArmaria(playerid, slot)
{
    new orgid = ArmariaInfo[slot][armOrgID];
    if(PlayerInfo[playerid][pMembro] != orgid && PlayerInfo[playerid][pLider] != orgid)
        return SendClientMessage(playerid, 0xFF5252FF, "[ERRO] Voce nao pertence a esta organizacao!");

    CriarTextDrawsPlayerArmaria(playerid, orgid);

    for(new i = 0; i < 6; i++) TextDrawShowForPlayer(playerid, AG_TD(i));
    if(IsOrgPolicialArmaria(orgid))
    {
        TextDrawShowForPlayer(playerid, AG_TD(6));
        TextDrawShowForPlayer(playerid, AG_TD(8));
        TextDrawShowForPlayer(playerid, AG_TD(9));
    }
    TextDrawShowForPlayer(playerid, AG_TD(7));

    for(new i = 0; i < 9; i++) PlayerTextDrawShow(playerid, AP_TD(i));

    ArmariaAberta[playerid] = true;
    ArmariaAtualPlayer[playerid] = slot;
    TempoAbriuArmaria[playerid] = GetTickCount();

    KillTimer(TimerDistanciaArmaria[playerid]);
    TimerDistanciaArmaria[playerid] = SetTimerEx("VerificarDistanciaArmaria", 1000, true, "i", playerid);

    SelectTextDraw(playerid, 0x22D3EEFF);
    return 1;
}

stock FecharMenuArmaria(playerid)
{
    if(TimerDistanciaArmaria[playerid] != -1)
    {
        KillTimer(TimerDistanciaArmaria[playerid]);
        TimerDistanciaArmaria[playerid] = -1;
    }

    for(new i = 0; i < 10; i++) TextDrawHideForPlayer(playerid, AG_TD(i));
    DestruirTextDrawsPlayerArmaria(playerid);
    ArmariaAberta[playerid] = false;
    ArmariaAtualPlayer[playerid] = -1;
    CancelSelectTextDraw(playerid);
    return 1;
}

public VerificarDistanciaArmaria(playerid)
{
    if(!IsPlayerConnected(playerid) || !ArmariaAberta[playerid])
    {
        KillTimer(TimerDistanciaArmaria[playerid]);
        TimerDistanciaArmaria[playerid] = -1;
        return 0;
    }

    new slot = ArmariaAtualPlayer[playerid];
    if(slot == -1 || !ArmariaInfo[slot][armAtivo] || !IsPlayerInRangeOfPoint(playerid, ARM_DISTANCIA + 1.5, ArmariaInfo[slot][armPosX], ArmariaInfo[slot][armPosY], ArmariaInfo[slot][armPosZ]))
    {
        SendClientMessage(playerid, 0x94A3B8FF, "[ARMARIA] Menu fechado pois voce se afastou do ponto.");
        FecharMenuArmaria(playerid);
    }
    return 1;
}


stock EntregarEquipamentoOrg(playerid, slot, itemIndex = -1)
{
    new orgid = ArmariaInfo[slot][armOrgID];

    if(IsOrgPolicialArmaria(orgid) && OnDuty[playerid] != 1)
    {
        SendClientMessage(playerid, 0xFF5252FF, "[ERRO] Voce precisa bater o cartao de servico antes de pegar equipamentos!");
        return 1;
    }

    // Shock e escudo sao exclusivos das organizacoes policiais.
    if((itemIndex == -3 || itemIndex == -4) && !IsOrgPolicialArmaria(orgid))
    {
        SendClientMessage(playerid, 0xFF5252FF, "[ERRO] Este equipamento e exclusivo das organizacoes policiais!");
        return 1;
    }

    new armas[ARMAS_POR_KIT], municao[ARMAS_POR_KIT];
    ObterKitOrg(orgid, armas, municao);

    new bool:recebeuAlgo = false;

    if(itemIndex == -3) // Botao: Arma de shock
    {
        GivePlayerWeaponEx(playerid, 23, 10);
        SendClientMessage(playerid, 0xFF5252FF, "Voce equipou sua arma de shock!");
        SendClientMessage(playerid, 0xFF5252FF, "Obs: Use no procurado somente se ele tentar fugir. Uso indevido pode gerar punicao!");
        TogglePlayerControllable(playerid, 1);
    }
    else if(itemIndex == -4) // Botao: Alternar escudo
    {
        if(escudocop[playerid] == 0)
        {
            SetPlayerAttachedObject(playerid, 9, 18637, 13, 0.35, 0.0, 0.0, 0.0, 0.0, 180.0);
            TogglePlayerControllable(playerid, 1);
            SendClientMessage(playerid, 0xFF5252FF, "Voce colocou o escudo de batalha!");
            escudocop[playerid] = 1;
        }
        else
        {
            RemovePlayerAttachedObject(playerid, 9);
            SendClientMessage(playerid, 0xFF5252FF, "Voce retirou seu escudo de batalha!");
            escudocop[playerid] = 0;
        }
    }
    else if(itemIndex == -2) // Botao: Pegar somente colete
    {
        new Float:coleteAtual;
        GetPlayerArmour(playerid, coleteAtual);
        if(coleteAtual >= 100.0)
            SendClientMessage(playerid, 0xFF5252FF, "[AVISO] Voce ja esta com o colete no maximo!");
        else
        {
            SetPlayerArmour(playerid, 100.0);
            SendClientMessage(playerid, 0x00E676FF, "[ARMARIA] Colete individual equipado com sucesso!");
        }
    }
    else if(itemIndex == -1) // Botao: Pegar Equipamento Completo
    {
        for(new s = 0; s < ARMAS_POR_KIT; s++)
        {
            if(armas[s] > 0)
            {
                new armaAtual, ammoAtual;
                GetPlayerWeaponData(playerid, GetWeaponSlot(armas[s]), armaAtual, ammoAtual);

                if(armaAtual != armas[s])
                {
                    GivePlayerWeapon(playerid, armas[s], municao[s]);
                    recebeuAlgo = true;
                }
                else if(ammoAtual < municao[s])
                {
                    GivePlayerWeapon(playerid, armas[s], municao[s] - ammoAtual);
                    recebeuAlgo = true;
                }
            }
        }

        new Float:colete, Float:vida;
        GetPlayerArmour(playerid, colete);
        GetPlayerHealth(playerid, vida);

        if(colete < 100.0 || vida < 100.0)
        {
            SetPlayerArmour(playerid, 100.0);
            SetPlayerHealth(playerid, 100.0);
            recebeuAlgo = true;
        }

        if(!recebeuAlgo)
            SendClientMessage(playerid, 0xFF5252FF, "[AVISO] Voce ja esta com o equipamento e municao no maximo!");
        else
            SendClientMessage(playerid, 0x00E676FF, "[ARMARIA] Equipamento completado ate o limite maximo!");
    }
    else if(itemIndex >= 0 && itemIndex < ARMAS_POR_KIT && armas[itemIndex] > 0) // Clique individual na arma
    {
        new armaAtual, ammoAtual;
        GetPlayerWeaponData(playerid, GetWeaponSlot(armas[itemIndex]), armaAtual, ammoAtual);

        if(armaAtual != armas[itemIndex])
        {
            GivePlayerWeapon(playerid, armas[itemIndex], municao[itemIndex]);
            SendClientMessage(playerid, 0x00E676FF, "[ARMARIA] Armamento equipado com municao maxima!");
        }
        else if(ammoAtual < municao[itemIndex])
        {
            GivePlayerWeapon(playerid, armas[itemIndex], municao[itemIndex] - ammoAtual);
            SendClientMessage(playerid, 0x00E676FF, "[ARMARIA] Municao completada ate o limite maximo!");
        }
        else
        {
            SendClientMessage(playerid, 0xFF5252FF, "[AVISO] Voce ja esta com a municao maxima dessa arma!");
        }
    }

    FecharMenuArmaria(playerid);
    return 1;
}


public OnPlayerClickTextDraw(playerid, Text:clickedid)
{
    if(ArmariaAberta[playerid])
    {
        if((GetTickCount() - TempoAbriuArmaria[playerid]) < 500) return 1;

        if(clickedid == AG_TD(3) || clickedid == Text:INVALID_TEXT_DRAW)
        {
            FecharMenuArmaria(playerid);
            return 1;
        }

        if(clickedid == AG_TD(4))
        {
            EntregarEquipamentoOrg(playerid, ArmariaAtualPlayer[playerid], -1);
            return 1;
        }
		if(clickedid == AG_TD(6))
        {
            FecharMenuArmaria(playerid);
            ForT:batercartao(playerid, #);
            return 1;
        }
        if(clickedid == AG_TD(7))
        {
            EntregarEquipamentoOrg(playerid, ArmariaAtualPlayer[playerid], -2);
            return 1;
        }
        if(clickedid == AG_TD(8))
        {
            EntregarEquipamentoOrg(playerid, ArmariaAtualPlayer[playerid], -3);
            return 1;
        }
        if(clickedid == AG_TD(9))
        {
            EntregarEquipamentoOrg(playerid, ArmariaAtualPlayer[playerid], -4);
            return 1;
        }
    }

    #if defined ARM_OnPlayerClickTextDraw
        return ARM_OnPlayerClickTextDraw(playerid, clickedid);
    #else
        return 0;
    #endif
}

#if defined _ALS_OnPlayerClickTextDraw
    #undef OnPlayerClickTextDraw
#else
    #define _ALS_OnPlayerClickTextDraw
#endif
#define OnPlayerClickTextDraw ARM_OnPlayerClickTextDraw

#if defined ARM_OnPlayerClickTextDraw
    forward ARM_OnPlayerClickTextDraw(playerid, Text:clickedid);
#endif

public OnPlayerClickPlayerTextDraw(playerid, PlayerText:playertextid)
{
    if(ArmariaAberta[playerid])
    {
        for(new s = 0; s < ARMAS_POR_KIT; s++)
        {
            if(playertextid == AP_TD(1 + s))
            {
                EntregarEquipamentoOrg(playerid, ArmariaAtualPlayer[playerid], s);
                return 1;
            }
        }
    }

    #if defined ARM_OnPlayerClickPlayerTD
        return ARM_OnPlayerClickPlayerTD(playerid, playertextid);
    #else
        return 0;
    #endif
}

#if defined _ALS_OnPlayerClickPlayerTD
    #undef OnPlayerClickPlayerTextDraw
#else
    #define _ALS_OnPlayerClickPlayerTD
#endif
#define OnPlayerClickPlayerTextDraw ARM_OnPlayerClickPlayerTD

#if defined ARM_OnPlayerClickPlayerTD
    forward ARM_OnPlayerClickPlayerTD(playerid, PlayerText:playertextid);
#endif


CMD:menuorg(playerid, params[])
{
    if(PlayerInfo[playerid][pAdmin] < 1337)
        return SendClientMessage(playerid, 0xFF5252FF, "[ERRO] Sem permissao!");

    new orgid;
    if(sscanf(params, "d", orgid) || orgid < 1 || orgid > 26)
        return SendClientMessage(playerid, 0x94A3B8FF, "USE: /menuorg [ID da Org 1-26]");

    new slot = -1;
    for(new i = 0; i < MAX_ARMARIAS_ORG; i++)
    {
        if(!ArmariaInfo[i][armAtivo]) { slot = i; break; }
    }
    if(slot == -1) return SendClientMessage(playerid, 0xFF5252FF, "[ERRO] Limite de armarias atingido!");

    new Float:x, Float:y, Float:z, interior = GetPlayerInterior(playerid), vw = GetPlayerVirtualWorld(playerid);
    GetPlayerPos(playerid, x, y, z);

    new query[256];
    format(query, sizeof(query), "INSERT INTO armarias_orgs (OrgID, PosX, PosY, PosZ, Interior, VirtualWorld) VALUES (%d, %f, %f, %f, %d, %d);", orgid, x, y, z, interior, vw);
    db_free_result(db_query(Conexao, query));

    new DBResult:res = db_query(Conexao, "SELECT last_insert_rowid();");
    new dbid = db_get_field_int(res, 0);
    db_free_result(res);

    CriarSlotArmaria(slot, dbid, orgid, x, y, z, interior, vw);
    SendClientMessage(playerid, 0x00E676FF, "[ARMARIA] Ponto de equipamento criado e salvo!");
    return 1;
}

CMD:rmenuorg(playerid, params[])
{
    if(PlayerInfo[playerid][pAdmin] < 1337)
        return SendClientMessage(playerid, 0xFF5252FF, "[ERRO] Sem permissao!");

    for(new i = 0; i < MAX_ARMARIAS_ORG; i++)
    {
        if(ArmariaInfo[i][armAtivo] && IsPlayerInRangeOfPoint(playerid, 3.0, ArmariaInfo[i][armPosX], ArmariaInfo[i][armPosY], ArmariaInfo[i][armPosZ]))
        {
            DestroyDynamicPickup(ArmariaInfo[i][armPickup]);
            DestroyDynamic3DTextLabel(ArmariaInfo[i][armLabel]);

            new query[128];
            format(query, sizeof(query), "DELETE FROM armarias_orgs WHERE ID = %d;", ArmariaInfo[i][armID]);
            db_free_result(db_query(Conexao, query));

            ArmariaInfo[i][armAtivo] = false;
            return SendClientMessage(playerid, 0x00E676FF, "[ARMARIA] Ponto removido do mapa e do banco!"), 1;
        }
    }
    return SendClientMessage(playerid, 0xFF5252FF, "[ERRO] Voce nao esta perto de nenhuma armaria!"), 1;
}

stock VerificarTeclaArmaria(playerid, newkeys, oldkeys)
{
    if((newkeys & ARM_TECLA) && !(oldkeys & ARM_TECLA) && !IsPlayerInAnyVehicle(playerid))
    {
        for(new i = 0; i < MAX_ARMARIAS_ORG; i++)
        {
            if(ArmariaInfo[i][armAtivo] && IsPlayerInRangeOfPoint(playerid, ARM_DISTANCIA, ArmariaInfo[i][armPosX], ArmariaInfo[i][armPosY], ArmariaInfo[i][armPosZ]))
            {
                if(GetPlayerInterior(playerid) == ArmariaInfo[i][armInt] && GetPlayerVirtualWorld(playerid) == ArmariaInfo[i][armVW])
                {
                    AbrirMenuArmaria(playerid, i);
                    return 1;
                }
            }
        }
    }
    return 0;
}

CMD:armaria(playerid, params[])
{
    for(new i = 0; i < MAX_ARMARIAS_ORG; i++)
    {
        if(ArmariaInfo[i][armAtivo] && IsPlayerInRangeOfPoint(playerid, ARM_DISTANCIA, ArmariaInfo[i][armPosX], ArmariaInfo[i][armPosY], ArmariaInfo[i][armPosZ]))
        {
            if(GetPlayerInterior(playerid) == ArmariaInfo[i][armInt] && GetPlayerVirtualWorld(playerid) == ArmariaInfo[i][armVW])
            {
                return AbrirMenuArmaria(playerid, i), 1;
            }
        }
    }
    return SendClientMessage(playerid, 0xFF5252FF, "[ERRO] Voce nao esta perto de nenhuma armaria!"), 1;
}

stock bool:EstaPertoArmariaOrg(playerid)
{
    for(new i = 0; i < MAX_ARMARIAS_ORG; i++)
    {
        if(ArmariaInfo[i][armAtivo] && IsPlayerInRangeOfPoint(playerid, 4.0, ArmariaInfo[i][armPosX], ArmariaInfo[i][armPosY], ArmariaInfo[i][armPosZ]))
        {
            if(PlayerInfo[playerid][pMembro] == ArmariaInfo[i][armOrgID] || PlayerInfo[playerid][pLider] == ArmariaInfo[i][armOrgID])
                return true;
        }
    }
    return false;
}
