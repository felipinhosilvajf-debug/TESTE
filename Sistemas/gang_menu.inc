#if defined _gang_menu_included
    #endinput
#endif
#define _gang_menu_included

// Configurações de distância e Dialog ID (mude o ID se der conflito no seu GM)
#define GANG_PROXIMIDADE_DIST       4.0
#define DIALOG_GANG_SEQUESTRO       19850

// Tipos de Menu
enum {
    MENU_TIPO_NENHUM = 0,
    MENU_TIPO_GANG,
    MENU_TIPO_MAFIA,
    MENU_TIPO_TRIADS
};

// Variáveis internas por jogador
static PlayerText:pGangTD[MAX_PLAYERS][12];
static bool:pGangMenuAberto[MAX_PLAYERS];
static pGangMenuTipo[MAX_PLAYERS];
static pGangAlvoProximo[MAX_PLAYERS];

// =========================================================================
// FUNÇÕES AUXILIARES
// =========================================================================

stock GetJogadorMaisProximoGang(playerid, Float:raio = GANG_PROXIMIDADE_DIST)
{
    new Float:x, Float:y, Float:z;
    GetPlayerPos(playerid, x, y, z);

    new alvo = INVALID_PLAYER_ID;
    new Float:menorDist = raio;

    for(new i = 0, j = GetPlayerPoolSize(); i <= j; i++)
    {
        if(!IsPlayerConnected(i) || i == playerid) continue;
        if(GetPlayerVirtualWorld(i) != GetPlayerVirtualWorld(playerid)) continue;
        if(GetPlayerInterior(i) != GetPlayerInterior(playerid)) continue;

        new Float:dist = GetPlayerDistanceFromPoint(i, x, y, z);
        if(dist <= menorDist)
        {
            menorDist = dist;
            alvo = i;
        }
    }
    return alvo;
}

stock CriarTextDrawsGangMenu(playerid)
{
    // 0 = Caixa de Fundo Cinza Limpa (Cobrindo todas as opções com margem)
    pGangTD[playerid][0] = CreatePlayerTextDraw(playerid, 470.0, 145.0, "_");
    PlayerTextDrawUseBox(playerid, pGangTD[playerid][0], 1);
    PlayerTextDrawBoxColor(playerid, pGangTD[playerid][0], 0x2C2F33E6);
    PlayerTextDrawTextSize(playerid, pGangTD[playerid][0], 628.0, 0.0);
    PlayerTextDrawLetterSize(playerid, pGangTD[playerid][0], 0.0, 19.2);

    // 1 = Cabeçalho (Título sem contorno e sem sombra)
    pGangTD[playerid][1] = CreatePlayerTextDraw(playerid, 478.0, 150.0, "MENU GANG - VB");
    PlayerTextDrawFont(playerid, pGangTD[playerid][1], 2);
    PlayerTextDrawLetterSize(playerid, pGangTD[playerid][1], 0.25, 1.15);
    PlayerTextDrawColor(playerid, pGangTD[playerid][1], 0xFF4757FF);
    PlayerTextDrawSetOutline(playerid, pGangTD[playerid][1], 0);
    PlayerTextDrawSetShadow(playerid, pGangTD[playerid][1], 0);

    // 2 = Subtítulo (Alvo Próximo sem contorno e sem sombra)
    pGangTD[playerid][2] = CreatePlayerTextDraw(playerid, 478.0, 166.0, "Alvo: Nenhum");
    PlayerTextDrawFont(playerid, pGangTD[playerid][2], 1);
    PlayerTextDrawLetterSize(playerid, pGangTD[playerid][2], 0.21, 0.95);
    PlayerTextDrawColor(playerid, pGangTD[playerid][2], 0xDCDDE1FF);
    PlayerTextDrawSetOutline(playerid, pGangTD[playerid][2], 0);
    PlayerTextDrawSetShadow(playerid, pGangTD[playerid][2], 0);

    // 3..10 = Botões Clicáveis (8 opções limpas, sem contorno e sem sombra)
    new Float:posY = 185.0;
    for(new idx = 3; idx <= 10; idx++)
    {
        pGangTD[playerid][idx] = CreatePlayerTextDraw(playerid, 478.0, posY, "Opcao");
        PlayerTextDrawFont(playerid, pGangTD[playerid][idx], 1);
        PlayerTextDrawLetterSize(playerid, pGangTD[playerid][idx], 0.23, 1.1);
        PlayerTextDrawColor(playerid, pGangTD[playerid][idx], 0xF5F6FAFF);
        PlayerTextDrawSetOutline(playerid, pGangTD[playerid][idx], 0);
        PlayerTextDrawSetShadow(playerid, pGangTD[playerid][idx], 0);
        PlayerTextDrawTextSize(playerid, pGangTD[playerid][idx], 624.0, 12.0);
        PlayerTextDrawSetSelectable(playerid, pGangTD[playerid][idx], 1);
        posY += 16.0;
    }

    // 11 = Botão Fechar X (sem contorno e sem sombra)
    pGangTD[playerid][11] = CreatePlayerTextDraw(playerid, 610.0, 150.0, "X");
    PlayerTextDrawFont(playerid, pGangTD[playerid][11], 2);
    PlayerTextDrawLetterSize(playerid, pGangTD[playerid][11], 0.25, 1.15);
    PlayerTextDrawColor(playerid, pGangTD[playerid][11], 0xFF4757FF);
    PlayerTextDrawSetOutline(playerid, pGangTD[playerid][11], 0);
    PlayerTextDrawSetShadow(playerid, pGangTD[playerid][11], 0);
    PlayerTextDrawTextSize(playerid, pGangTD[playerid][11], 624.0, 12.0);
    PlayerTextDrawSetSelectable(playerid, pGangTD[playerid][11], 1);
}

stock DestruirTextDrawsGangMenu(playerid)
{
    for(new i = 0; i <= 11; i++)
    {
        if(pGangTD[playerid][i] != PlayerText:INVALID_TEXT_DRAW)
        {
            PlayerTextDrawDestroy(playerid, pGangTD[playerid][i]);
            pGangTD[playerid][i] = PlayerText:INVALID_TEXT_DRAW;
        }
    }
    pGangMenuAberto[playerid] = false;
    pGangMenuTipo[playerid] = MENU_TIPO_NENHUM;
    pGangAlvoProximo[playerid] = INVALID_PLAYER_ID;
}

stock AbrirMenuFaccao(playerid, tipoMenu)
{
    new alvo = GetJogadorMaisProximoGang(playerid);
    pGangAlvoProximo[playerid] = alvo;
    pGangMenuTipo[playerid] = tipoMenu;
    pGangMenuAberto[playerid] = true;

    new strAlvo[64];
    if(alvo != INVALID_PLAYER_ID)
    {
        new nomeAlvo[MAX_PLAYER_NAME];
        GetPlayerName(alvo, nomeAlvo, sizeof(nomeAlvo));
        format(strAlvo, sizeof(strAlvo), "Alvo: ~g~%s (%d)", nomeAlvo, alvo);
    }
    else
    {
        format(strAlvo, sizeof(strAlvo), "Alvo: ~r~Ninguem perto");
    }
    PlayerTextDrawSetString(playerid, pGangTD[playerid][2], strAlvo);

    if(tipoMenu == MENU_TIPO_GANG)
    {
        PlayerTextDrawSetString(playerid, pGangTD[playerid][1], "MENU GANG - VB");
        PlayerTextDrawSetString(playerid, pGangTD[playerid][3], (alvo != INVALID_PLAYER_ID) ? ("~w~1. Sequestrar Alvo") : ("~w~~h~1. Sequestrar (Longe)"));
        PlayerTextDrawSetString(playerid, pGangTD[playerid][4], (alvo != INVALID_PLAYER_ID) ? ("~w~2. Desamarrar Alvo") : ("~w~~h~2. Desamarrar (Longe)"));
        PlayerTextDrawSetString(playerid, pGangTD[playerid][5], (alvo != INVALID_PLAYER_ID) ? ("~w~3. Assaltar Alvo") : ("~w~~h~3. Assaltar (Longe)"));
        PlayerTextDrawSetString(playerid, pGangTD[playerid][6], (alvo != INVALID_PLAYER_ID) ? ("~w~4. Enjaular Refem") : ("~w~~h~4. Enjaular (Longe)"));
        PlayerTextDrawSetString(playerid, pGangTD[playerid][7], "~w~5. Dominar Territorio (/do)");
        PlayerTextDrawSetString(playerid, pGangTD[playerid][8], "~w~6. Roubar Local (/roubar)");
        PlayerTextDrawSetString(playerid, pGangTD[playerid][9], "~w~7. Barreira de Lixo (/bqgg)");
        PlayerTextDrawSetString(playerid, pGangTD[playerid][10], "~w~8. Sistema Drogas (/sdrogas)");
    }
    else if(tipoMenu == MENU_TIPO_MAFIA)
    {
        PlayerTextDrawSetString(playerid, pGangTD[playerid][1], "MENU MAFIA - VB");
        PlayerTextDrawSetString(playerid, pGangTD[playerid][3], (alvo != INVALID_PLAYER_ID) ? ("~w~1. Sequestrar Alvo") : ("~w~~h~1. Sequestrar (Longe)"));
        PlayerTextDrawSetString(playerid, pGangTD[playerid][4], (alvo != INVALID_PLAYER_ID) ? ("~w~2. Desamarrar Alvo") : ("~w~~h~2. Desamarrar (Longe)"));
        PlayerTextDrawSetString(playerid, pGangTD[playerid][5], (alvo != INVALID_PLAYER_ID) ? ("~w~3. Assaltar Alvo") : ("~w~~h~3. Assaltar (Longe)"));
        PlayerTextDrawSetString(playerid, pGangTD[playerid][6], "~w~4. Menu Vendas (/mafia)");
        PlayerTextDrawSetString(playerid, pGangTD[playerid][7], "~w~5. Equipamentos (/equiparm)");
        PlayerTextDrawSetString(playerid, pGangTD[playerid][8], "~w~6. Dominar / Roubar");
        PlayerTextDrawSetString(playerid, pGangTD[playerid][9], "~w~7. Barreira de Lixo (/bqgg)");
        PlayerTextDrawSetString(playerid, pGangTD[playerid][10], "~w~8. Materiais (/esconder)");
    }
    else if(tipoMenu == MENU_TIPO_TRIADS)
    {
        PlayerTextDrawSetString(playerid, pGangTD[playerid][1], "MENU TRIADS - VB");
        PlayerTextDrawSetString(playerid, pGangTD[playerid][3], (alvo != INVALID_PLAYER_ID) ? ("~w~1. Sequestrar Alvo") : ("~w~~h~1. Sequestrar (Longe)"));
        PlayerTextDrawSetString(playerid, pGangTD[playerid][4], (alvo != INVALID_PLAYER_ID) ? ("~w~2. Desamarrar Alvo") : ("~w~~h~2. Desamarrar (Longe)"));
        PlayerTextDrawSetString(playerid, pGangTD[playerid][5], (alvo != INVALID_PLAYER_ID) ? ("~w~3. Assaltar Alvo") : ("~w~~h~3. Assaltar (Longe)"));
        PlayerTextDrawSetString(playerid, pGangTD[playerid][6], "~w~4. Ligar Laptop (/laptop)");
        PlayerTextDrawSetString(playerid, pGangTD[playerid][7], "~w~5. Contratos ESC (/esc)");
        PlayerTextDrawSetString(playerid, pGangTD[playerid][8], "~w~6. Arrombar Casa (/arrombar)");
        PlayerTextDrawSetString(playerid, pGangTD[playerid][9], "~w~7. Roubar Local (/roubar)");
        PlayerTextDrawSetString(playerid, pGangTD[playerid][10], "~w~8. Portao HQ (/pass)");
    }

    for(new i = 0; i <= 11; i++)
    {
        PlayerTextDrawShow(playerid, pGangTD[playerid][i]);
    }
    SelectTextDraw(playerid, 0xFF4757FF);
}

stock FecharMenuFaccao(playerid)
{
    if(!pGangMenuAberto[playerid]) return 0;
    for(new i = 0; i <= 11; i++)
    {
        PlayerTextDrawHide(playerid, pGangTD[playerid][i]);
    }
    pGangMenuAberto[playerid] = false;
    pGangMenuTipo[playerid] = MENU_TIPO_NENHUM;
    CancelSelectTextDraw(playerid);
    return 1;
}

// =========================================================================
// COMANDOS (/mgang e /mmafia)
// =========================================================================

CMD:mgang(playerid, params[])
{
    new org = GetPlayerOrg(playerid);

    if(org == 26)
    {
        AbrirMenuFaccao(playerid, MENU_TIPO_TRIADS);
        return 1;
    }
    if(org == 20 || org == 22)
    {
        AbrirMenuFaccao(playerid, MENU_TIPO_MAFIA);
        return 1;
    }
    if(IsAGangster(playerid) && org != 8 && org != 26 && org != 20 && org != 22 && org != 6 && org != 30 && org != 16 && org != 21 && org != 24)
    {
        AbrirMenuFaccao(playerid, MENU_TIPO_GANG);
        return 1;
    }

    SendClientMessage(playerid, -1, "{FF0000}[ERRO]{FFFFFF} Voce nao faz parte de uma Gang, Mafia ou Triads!");
    return 1;
}

CMD:mmafia(playerid, params[])
{
    return cmd_mgang(playerid, params);
}

// =========================================================================
// HOOKS DAS CALLBACKS (ALS - COMPATÍVEL COM OPEN.MP)
// =========================================================================

public OnPlayerConnect(playerid)
{
    CriarTextDrawsGangMenu(playerid);
    pGangMenuAberto[playerid] = false;
    pGangMenuTipo[playerid] = MENU_TIPO_NENHUM;
    pGangAlvoProximo[playerid] = INVALID_PLAYER_ID;

    #if defined GM_OnPlayerConnect
        return GM_OnPlayerConnect(playerid);
    #else
        return 1;
    #endif
}
#if defined _ALS_OnPlayerConnect
    #undef OnPlayerConnect
#else
    #define _ALS_OnPlayerConnect
#endif
#define OnPlayerConnect GM_OnPlayerConnect
#if defined GM_OnPlayerConnect
    forward GM_OnPlayerConnect(playerid);
#endif

public OnPlayerDisconnect(playerid, reason)
{
    DestruirTextDrawsGangMenu(playerid);

    #if defined GM_OnPlayerDisconnect
        return GM_OnPlayerDisconnect(playerid, reason);
    #else
        return 1;
    #endif
}
#if defined _ALS_OnPlayerDisconnect
    #undef OnPlayerDisconnect
#else
    #define _ALS_OnPlayerDisconnect
#endif
#define OnPlayerDisconnect GM_OnPlayerDisconnect
#if defined GM_OnPlayerDisconnect
    forward GM_OnPlayerDisconnect(playerid, reason);
#endif

public OnPlayerClickTextDraw(playerid, Text:clickedid)
{
    // Fecha o menu se o jogador apertar ESC
    if(pGangMenuAberto[playerid] && clickedid == Text:INVALID_TEXT_DRAW)
    {
        FecharMenuFaccao(playerid);
        return 1;
    }

    #if defined GM_OnPlayerClickTextDraw
        return GM_OnPlayerClickTextDraw(playerid, clickedid);
    #else
        return 0;
    #endif
}
#if defined _ALS_OnPlayerClickTextDraw
    #undef OnPlayerClickTextDraw
#else
    #define _ALS_OnPlayerClickTextDraw
#endif
#define OnPlayerClickTextDraw GM_OnPlayerClickTextDraw
#if defined GM_OnPlayerClickTextDraw
    forward GM_OnPlayerClickTextDraw(playerid, Text:clickedid);
#endif

public OnPlayerClickPlayerTextDraw(playerid, PlayerText:playertextid)
{
    if(pGangMenuAberto[playerid])
    {
        // Botão X de fechar
        if(playertextid == pGangTD[playerid][11])
        {
            FecharMenuFaccao(playerid);
            return 1;
        }

        new alvo = pGangAlvoProximo[playerid];
        new strParams[16];
        format(strParams, sizeof(strParams), "%d", alvo);

        // 1. Sequestrar (Executa direto sem pedir valor de resgate)
        if(playertextid == pGangTD[playerid][3])
        {
            if(alvo == INVALID_PLAYER_ID || !IsPlayerConnected(alvo))
                return SendClientMessage(playerid, -1, "{FF0000}[ERRO]{FFFFFF} Nenhum jogador proximo!");

            FecharMenuFaccao(playerid);
            return cmd_sequestrar(playerid, strParams);
        }

        // 2. Desamarrar
        if(playertextid == pGangTD[playerid][4])
        {
            if(alvo == INVALID_PLAYER_ID || !IsPlayerConnected(alvo))
                return SendClientMessage(playerid, -1, "{FF0000}[ERRO]{FFFFFF} Nenhum jogador proximo!");

            FecharMenuFaccao(playerid);
            return cmd_desamarrar(playerid, strParams);
        }

        // 3. Assaltar
        if(playertextid == pGangTD[playerid][5])
        {
            if(alvo == INVALID_PLAYER_ID || !IsPlayerConnected(alvo))
                return SendClientMessage(playerid, -1, "{FF0000}[ERRO]{FFFFFF} Nenhum jogador proximo!");

            FecharMenuFaccao(playerid);
            return cmd_assaltar(playerid, strParams);
        }

        if(pGangMenuTipo[playerid] == MENU_TIPO_GANG)
        {
            if(playertextid == pGangTD[playerid][6])
            {
                if(alvo == INVALID_PLAYER_ID || !IsPlayerConnected(alvo))
                    return SendClientMessage(playerid, -1, "{FF0000}[ERRO]{FFFFFF} Nenhum jogador proximo!");

                FecharMenuFaccao(playerid);
                return cmd_jaula(playerid, strParams);
            }
            if(playertextid == pGangTD[playerid][7]) { FecharMenuFaccao(playerid); return cmd_do(playerid, ""); }
            if(playertextid == pGangTD[playerid][8]) { FecharMenuFaccao(playerid); return cmd_roubar(playerid); }
            if(playertextid == pGangTD[playerid][9]) { FecharMenuFaccao(playerid); return cmd_bqgg(playerid, ""); }
            if(playertextid == pGangTD[playerid][10]) { FecharMenuFaccao(playerid); return cmd_sdrogas(playerid, ""); }
        }
        else if(pGangMenuTipo[playerid] == MENU_TIPO_MAFIA)
        {
            if(playertextid == pGangTD[playerid][6]) { FecharMenuFaccao(playerid); return cmd_mafia(playerid, ""); }
            if(playertextid == pGangTD[playerid][7]) { FecharMenuFaccao(playerid); return cmd_equiparm(playerid, ""); }
            if(playertextid == pGangTD[playerid][8]) { FecharMenuFaccao(playerid); return cmd_do(playerid, ""); }
            if(playertextid == pGangTD[playerid][9]) { FecharMenuFaccao(playerid); return cmd_bqgg(playerid, ""); }
            if(playertextid == pGangTD[playerid][10]) { FecharMenuFaccao(playerid); return cmd_esconder(playerid, "materiais"); }
        }
        else if(pGangMenuTipo[playerid] == MENU_TIPO_TRIADS)
        {
            if(playertextid == pGangTD[playerid][6]) { FecharMenuFaccao(playerid); return cmd_laptop(playerid, ""); }
            if(playertextid == pGangTD[playerid][7]) { FecharMenuFaccao(playerid); return cmd_esc(playerid, ""); }
            if(playertextid == pGangTD[playerid][8]) { FecharMenuFaccao(playerid); return cmd_arrombar(playerid, ""); }
            if(playertextid == pGangTD[playerid][9]) { FecharMenuFaccao(playerid); return cmd_roubar(playerid); }
            if(playertextid == pGangTD[playerid][10])
            {
                FecharMenuFaccao(playerid);
                if(funcidx("cmd_pass") != -1) return CallLocalFunction("cmd_pass", "is", playerid, "");
                return SendClientMessage(playerid, -1, "{FF0000}[ERRO]{FFFFFF} Comando /pass nao encontrado no GM!");
            }
        }
        return 1;
    }

    #if defined GM_OnPlayerClickPlayerTextDraw
        return GM_OnPlayerClickPlayerTextDraw(playerid, playertextid);
    #else
        return 0;
    #endif
}
#if defined _ALS_OnPlayerClickPlayerTextDraw
    #undef OnPlayerClickPlayerTextDraw
#else
    #define _ALS_OnPlayerClickPlayerTextDraw
#endif
#define OnPlayerClickPlayerTextDraw GM_OnPlayerClickPlayerTextDraw
#if defined GM_OnPlayerClickPlayerTextDraw
    forward GM_OnPlayerClickPlayerTextDraw(playerid, PlayerText:playertextid);
#endif


public OnDialogResponse(playerid, dialogid, response, listitem, inputtext[])
{
    if(dialogid == DIALOG_GANG_SEQUESTRO)
    {
        if(!response) return 1;

        new alvo = pGangAlvoProximo[playerid];
        if(alvo == INVALID_PLAYER_ID || !IsPlayerConnected(alvo))
            return SendClientMessage(playerid, -1, "{FF0000}[ERRO]{FFFFFF} O alvo desconectou!");

        new valor = strval(inputtext);
        if(valor <= 0)
            return SendClientMessage(playerid, -1, "{FF0000}[ERRO]{FFFFFF} Digite um valor valido maior que zero!");

        new strSequestrar[32];
        format(strSequestrar, sizeof(strSequestrar), "%d %d", alvo, valor);
        return cmd_sequestrar(playerid, strSequestrar);
    }

    #if defined GM_OnDialogResponse
        return GM_OnDialogResponse(playerid, dialogid, response, listitem, inputtext);
    #else
        return 0;
    #endif
}
#if defined _ALS_OnDialogResponse
    #undef OnDialogResponse
#else
    #define _ALS_OnDialogResponse
#endif
#define OnDialogResponse GM_OnDialogResponse
#if defined GM_OnDialogResponse
    forward GM_OnDialogResponse(playerid, dialogid, response, listitem, inputtext[]);
#endif

CMD:sequestrar(playerid, params[])
{
    new org = GetPlayerOrg(playerid);
    if(org != 5 && org != 6 && org != 8 && org != 11 && org != 15 && org != 16 && org != 18 && org != 19 && org != 20 && org != 21 && org != 22 && org != 23 && org != 24 && org != 26)
        return SendClientMessage(playerid, COR_GREY, "Voce nao e um Gangster!");

    if(psequestrar == 1)
        return SendClientMessage(playerid, COR_GRAD2, "Sequestraram recentemente, so pode sequestrar a cada 4 minutos!");

    if(PlayerInfo[playerid][pCargo] < 1)
        return SendClientMessage(playerid, COR_GRAD2, "Voce precisa ser cargo 1 ou superior para usar este comando!");

    if(PlayerInfo[playerid][pLevel] < 4)
        return SendClientMessage(playerid, COR_LIGHTBLUE, "Voce precisa ser level 4+ para usar este comando!");

    new targetid;
    if(sscanf(params, "u", targetid))
        return SendClientMessage(playerid, COR_GRAD2, "{df5454}VIRTUAL BOOST:{ffffff} USE: /sequestrar [id]");

    if(!IsPlayerConnected(targetid))
        return SendClientMessage(playerid, 0xfa4c4cff, "{fa4c4c}ERRO: {ffffff}Nao ha nenhum jogador on-line com esse ID/Nick!");

    if(targetid == playerid)
        return SendClientMessage(playerid, COR_GREY, "Voce nao pode se sequestrar!");

    if(PlayerInfo[targetid][pLevel] < 2)
        return SendClientMessage(playerid, COR_GRAD1, "Voce nao pode sequestrar jogadores abaixo do level 2!");

    if(GetPlayerOrg(targetid) == org)
        return SendClientMessage(playerid, COR_GRAD1, "Voce nao pode usar este comando na sua propria org!");

    if(Sequestrado[targetid] == 1 || Algemado[targetid] == 1 || SendoSequestradoPor[targetid] != INVALID_PLAYER_ID)
        return SendClientMessage(playerid, COR_GREY, "Este jogador ja esta algemado ou sendo sequestrado!");

    if(GetDistanceBetweenPlayers(playerid, targetid) > 5.0)
        return SendClientMessage(playerid, COR_GREY, "Voce precisa estar a menos de 5 metros da vitima!");

    SendoSequestradoPor[targetid] = playerid;
    psequestrar = 1;
    TempoSequestrar = SetTimer("Sequestrar", 240000, false);

    GetPlayerName(targetid, giveplayerZCMD, sizeof(giveplayerZCMD));

    SendClientMessage(targetid, 0xFF3333FF, "[SEQUESTRO] Voce esta sendo sequestrado! Caso nao fuja sera vendado!");
    SendClientMessage(targetid, -1, "Verifique as regras do RolePlay! Voce tem 10 segundos para fugir!");
    GameTextForPlayer(targetid, "~r~SEQUESTRO! FUJA EM 10s!", 4000, 3);

    format(stringZCMD, sizeof(stringZCMD), "* Voce rendeu %s! Mantenha-se perto por 10 segundos para algemar e vendar.", giveplayerZCMD);
    SendClientMessage(playerid, COR_LIGHTBLUE, stringZCMD);

    if(TimerInicioSequestro[targetid] != -1) KillTimer(TimerInicioSequestro[targetid]);
    TimerInicioSequestro[targetid] = SetTimerEx("ConfirmarSequestro", 10000, false, "ii", playerid, targetid);

    return 1;
}

forward ConfirmarSequestro(playerid, targetid);
public ConfirmarSequestro(playerid, targetid)
{
    TimerInicioSequestro[targetid] = -1;

    if(!IsPlayerConnected(playerid) || !IsPlayerConnected(targetid))
    {
        if(IsPlayerConnected(targetid)) SendoSequestradoPor[targetid] = INVALID_PLAYER_ID;
        return 1;
    }

    if(GetDistanceBetweenPlayers(playerid, targetid) > 8.0)
    {
        SendoSequestradoPor[targetid] = INVALID_PLAYER_ID;
        SendClientMessage(playerid, COR_GREY, "* A vitima conseguiu fugir antes que voce pudesse algema-la!");
        SendClientMessage(targetid, 0x2ECC71FF, "* Voce conseguiu fugir do sequestro!");
        return 1;
    }

    GetPlayerName(targetid, giveplayerZCMD, sizeof(giveplayerZCMD));
    GetPlayerName(playerid, sendername, sizeof(sendername));

    Sequestrado[targetid] = 1;
    PlayerCuffed[targetid] = 2;
    PlayerMutado[targetid] = 1;
    CallLocalFunction("SetarMuteVoipSequestro", "ii", targetid, 1);
    PlayerTextDrawShow(targetid, TD_VendaPreta[targetid]);

    Algemado[targetid] = 1;
    SeRendeu[targetid] = 0;
    SetPlayerAttachedObject(targetid, 9, 19418, 6, -0.031999, 0.024000, -0.024000, -7.900000, -32.000011, -72.299987, 1.115998, 1.322000, 1.406000);
    SetPlayerSpecialAction(targetid, SPECIAL_ACTION_CUFFED);

    SeguindoPolicial[targetid] = playerid;
    AlgemadoSaiuVeiculo[targetid] = 0;
    KillTimer(TimerSeguir[targetid]);
    TimerSeguir[targetid] = SetTimerEx("AtualizarSeguirAlgemado", 400, true, "i", targetid);

    GameTextForPlayer(targetid, "~r~VENDADO E ALGEMADO", 3000, 3);
    SendClientMessage(targetid, COR_LIGHTBLUE, "* Voce foi algemado, vendado e amordacado! Esta sendo conduzido.");
    SendClientMessage(playerid, COR_LIGHTBLUE, "* Vitima algemada e vendada! Leve-a ate o cativeiro (/jaula para prender na cela).");

    format(stringZCMD, sizeof(stringZCMD), "[Sequestro %s]: %s sequestrou %s[%d]!", NomeORG(playerid), sendername, giveplayerZCMD, targetid);
    SendClientMessageToAll(GetPlayerColor(playerid), stringZCMD);

    PlayerInfo[playerid][pSequestros]++;
    return 1;
}
