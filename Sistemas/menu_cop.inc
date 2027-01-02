/*
    Include: Menu Policial Interativo em TextDraw (/cop)
    Aciona comandos nativos do GM no jogador próximo selecionado.
*/

#if defined _menu_cop_included
    #endinput
#endif
#define _menu_cop_included

#define MC_MAX_BG           (5)
#define MC_MAX_PROXIMOS     (6)
#define MC_MAX_ACOES        (10)
#define MC_DIALOG_SU        (9450)
#define MC_DIALOG_MULTA     (9451)

static
    Text:MenuCopBG[MC_MAX_BG],
    Text:MenuCopBtnAcao[MC_MAX_ACOES],
    PlayerText:MenuCopSlotPlayer[MAX_PLAYERS][MC_MAX_PROXIMOS],
    PlayerText:MenuCopAlvoTD[MAX_PLAYERS],
    MenuCopListaID[MAX_PLAYERS][MC_MAX_PROXIMOS],
    MenuCopAlvoSelecionado[MAX_PLAYERS],
    bool:MenuCopAberto[MAX_PLAYERS],
    bool:MenuCopCriado = false;

// Verifica se o jogador pertence a alguma corporação policial do servidor
stock IsPolicialMenuCop(playerid)
{
    new org = GetPlayerOrg(playerid);
    switch(org)
    {
        // 1: PM | 2: BOPE | 3: Exército | 12: ROTA | 13: GATE | 14: DETRAN | 17: PC | 25: PF
        case 1, 2, 3, 12, 13, 14, 17, 25: return 1;
    }
    return 0;
}

stock AbrirMenuCopTD(playerid)
{
    if(MenuCopAberto[playerid]) FecharMenuCopTD(playerid);

    // 1. Cria TextDraws Globais do Painel (apenas se ainda não existirem)
    if(!MenuCopCriado)
    {
        // 0: Fundo Principal
        MenuCopBG[0] = TextDrawCreate(145.0, 115.0, "_");
        TextDrawLetterSize(MenuCopBG[0], 0.0, 25.8);
        TextDrawTextSize(MenuCopBG[0], 495.0, 0.0);
        TextDrawUseBox(MenuCopBG[0], 1);
        TextDrawBoxColor(MenuCopBG[0], 0x111622F2);
        TextDrawFont(MenuCopBG[0], 1);

        // 1: Cabeçalho Azul Policial
        MenuCopBG[1] = TextDrawCreate(145.0, 115.0, "_");
        TextDrawLetterSize(MenuCopBG[1], 0.0, 2.7);
        TextDrawTextSize(MenuCopBG[1], 495.0, 0.0);
        TextDrawUseBox(MenuCopBG[1], 1);
        TextDrawBoxColor(MenuCopBG[1], 0x0D47A1FF);
        TextDrawFont(MenuCopBG[1], 1);

        // 2: Título
        MenuCopBG[2] = TextDrawCreate(155.0, 119.0, "CENTRAL DE ABORDAGEM POLICIAL");
        TextDrawLetterSize(MenuCopBG[2], 0.22, 1.10);
        TextDrawAlignment(MenuCopBG[2], 1);
        TextDrawColor(MenuCopBG[2], 0xFFFFFFFF);
        TextDrawFont(MenuCopBG[2], 2);
        TextDrawSetProportional(MenuCopBG[2], 1);
        TextDrawSetShadow(MenuCopBG[2], 0);

        // 3: Botão Fechar (X)
        MenuCopBG[3] = TextDrawCreate(483.0, 119.0, "X");
        TextDrawLetterSize(MenuCopBG[3], 0.22, 1.0);
        TextDrawTextSize(MenuCopBG[3], 14.0, 16.0);
        TextDrawAlignment(MenuCopBG[3], 2);
        TextDrawColor(MenuCopBG[3], 0xFFFFFFFF);
        TextDrawUseBox(MenuCopBG[3], 1);
        TextDrawBoxColor(MenuCopBG[3], 0xC62828FF);
        TextDrawFont(MenuCopBG[3], 2);
        TextDrawSetProportional(MenuCopBG[3], 1);
        TextDrawSetShadow(MenuCopBG[3], 0);
        TextDrawSetSelectable(MenuCopBG[3], 1);

        // 4: Subtítulo da Coluna Esquerda
        MenuCopBG[4] = TextDrawCreate(225.0, 146.0, "CIDADAOS PROXIMOS (15m)");
        TextDrawLetterSize(MenuCopBG[4], 0.15, 0.78);
        TextDrawAlignment(MenuCopBG[4], 2);
        TextDrawColor(MenuCopBG[4], 0x90CAF9FF);
        TextDrawFont(MenuCopBG[4], 2);
        TextDrawSetProportional(MenuCopBG[4], 1);
        TextDrawSetShadow(MenuCopBG[4], 0);

        // Botões de Ação (Coluna Direita - 2x5 = 10 botões)
        static const nomesAcoes[MC_MAX_ACOES][20] =
        {
            "ALGEMAR",
            "DESALGEMAR",
            "REVISTAR",
            "RETIRAR ITENS",
            "VER FICHA",
            "VOZ DE PRISAO",
            "APLICAR SU",
            "MULTAR",
            "BAFOMETRO",
            "PRENDER / CELA"
        };

        static const coresAcoes[MC_MAX_ACOES] =
        {
            0x1565C0FF, 0x00695CFF,
            0x00838FFF, 0xD84315FF,
            0x2E7D32FF, 0xEF6C00FF,
            0xC62828FF, 0xAD1457FF,
            0x4527A0FF, 0x283593FF
        };

        for(new a = 0; a < MC_MAX_ACOES; a++)
        {
            new col = a % 2;
            new lin = a / 2;
            new Float:ax = 355.0 + (col * 90.0);
            new Float:ay = 172.0 + (lin * 28.0);

            MenuCopBtnAcao[a] = TextDrawCreate(ax, ay, nomesAcoes[a]);
            TextDrawLetterSize(MenuCopBtnAcao[a], 0.145, 0.80);
            TextDrawTextSize(MenuCopBtnAcao[a], 20.0, 84.0);
            TextDrawAlignment(MenuCopBtnAcao[a], 2);
            TextDrawColor(MenuCopBtnAcao[a], 0xFFFFFFFF);
            TextDrawUseBox(MenuCopBtnAcao[a], 1);
            TextDrawBoxColor(MenuCopBtnAcao[a], coresAcoes[a]);
            TextDrawFont(MenuCopBtnAcao[a], 2);
            TextDrawSetProportional(MenuCopBtnAcao[a], 1);
            TextDrawSetShadow(MenuCopBtnAcao[a], 0);
            TextDrawSetSelectable(MenuCopBtnAcao[a], 1);
        }

        MenuCopCriado = true;
    }

    // 2. Varre até 6 jogadores próximos em um raio de 15 metros
    new Float:px, Float:py, Float:pz, Float:dist;
    GetPlayerPos(playerid, px, py, pz);

    new encontrados = 0;
    for(new s = 0; s < MC_MAX_PROXIMOS; s++) MenuCopListaID[playerid][s] = INVALID_PLAYER_ID;

    for(new i = 0; i < MAX_PLAYERS; i++)
    {
        if(i == playerid || !IsPlayerConnected(i)) continue;
        if(GetPlayerVirtualWorld(i) != GetPlayerVirtualWorld(playerid)) continue;
        if(GetPlayerInterior(i) != GetPlayerInterior(playerid)) continue;

        dist = GetPlayerDistanceFromPoint(i, px, py, pz);
        if(dist <= 15.0)
        {
            MenuCopListaID[playerid][encontrados] = i;
            encontrados++;
            if(encontrados >= MC_MAX_PROXIMOS) break;
        }
    }

    // Seleciona automaticamente o primeiro jogador próximo (se houver)
    MenuCopAlvoSelecionado[playerid] = (encontrados > 0) ? MenuCopListaID[playerid][0] : INVALID_PLAYER_ID;

    // 3. Cria os 6 Slots da Lista Esquerda
    new strSlot[MAX_PLAYER_NAME + 24];
    for(new s = 0; s < MC_MAX_PROXIMOS; s++)
    {
        new Float:sy = 160.0 + (s * 24.0);
        new alvoID = MenuCopListaID[playerid][s];

        if(alvoID != INVALID_PLAYER_ID)
        {
            dist = GetPlayerDistanceFromPoint(alvoID, px, py, pz);
            format(strSlot, sizeof(strSlot), "%s (ID %d) - %.0fm", PlayerName(alvoID), alvoID, dist);
        }
        else
        {
            format(strSlot, sizeof(strSlot), "Nenhum cidadao");
        }

        MenuCopSlotPlayer[playerid][s] = CreatePlayerTextDraw(playerid, 225.0, sy, strSlot);
        PlayerTextDrawLetterSize(playerid, MenuCopSlotPlayer[playerid][s], 0.145, 0.78);
        PlayerTextDrawTextSize(playerid, MenuCopSlotPlayer[playerid][s], 16.0, 145.0);
        PlayerTextDrawAlignment(playerid, MenuCopSlotPlayer[playerid][s], 2);
        PlayerTextDrawColor(playerid, MenuCopSlotPlayer[playerid][s], (alvoID != INVALID_PLAYER_ID) ? 0xFFFFFFFF : 0x777777FF);
        PlayerTextDrawUseBox(playerid, MenuCopSlotPlayer[playerid][s], 1);
        PlayerTextDrawBoxColor(playerid, MenuCopSlotPlayer[playerid][s], (s == 0 && alvoID != INVALID_PLAYER_ID) ? 0x1E88E5FF : 0x1E2536FF);
        PlayerTextDrawFont(playerid, MenuCopSlotPlayer[playerid][s], 1);
        PlayerTextDrawSetProportional(playerid, MenuCopSlotPlayer[playerid][s], 1);
        PlayerTextDrawSetShadow(playerid, MenuCopSlotPlayer[playerid][s], 0);
        PlayerTextDrawSetSelectable(playerid, MenuCopSlotPlayer[playerid][s], (alvoID != INVALID_PLAYER_ID) ? 1 : 0);
    }

    // 4. Texto indicador do Alvo Selecionado no topo da coluna direita
    new strAlvo[MAX_PLAYER_NAME + 32];
    if(MenuCopAlvoSelecionado[playerid] != INVALID_PLAYER_ID)
        format(strAlvo, sizeof(strAlvo), "ALVO: ~y~%s (ID %d)", PlayerName(MenuCopAlvoSelecionado[playerid]), MenuCopAlvoSelecionado[playerid]);
    else
        format(strAlvo, sizeof(strAlvo), "ALVO: ~r~NENHUM PROXIMO");

    MenuCopAlvoTD[playerid] = CreatePlayerTextDraw(playerid, 400.0, 148.0, strAlvo);
    PlayerTextDrawLetterSize(playerid, MenuCopAlvoTD[playerid], 0.17, 0.88);
    PlayerTextDrawAlignment(playerid, MenuCopAlvoTD[playerid], 2);
    PlayerTextDrawColor(playerid, MenuCopAlvoTD[playerid], 0xFFFFFFFF);
    PlayerTextDrawFont(playerid, MenuCopAlvoTD[playerid], 2);
    PlayerTextDrawSetProportional(playerid, MenuCopAlvoTD[playerid], 1);
    PlayerTextDrawSetShadow(playerid, MenuCopAlvoTD[playerid], 0);

    // 5. Mostra tudo na tela
    for(new b = 0; b < MC_MAX_BG; b++) TextDrawShowForPlayer(playerid, MenuCopBG[b]);
    for(new a = 0; a < MC_MAX_ACOES; a++) TextDrawShowForPlayer(playerid, MenuCopBtnAcao[a]);
    for(new s = 0; s < MC_MAX_PROXIMOS; s++) PlayerTextDrawShow(playerid, MenuCopSlotPlayer[playerid][s]);
    PlayerTextDrawShow(playerid, MenuCopAlvoTD[playerid]);

    MenuCopAberto[playerid] = true;
    SelectTextDraw(playerid, 0x1E88E5FF);
    return 1;
}

stock FecharMenuCopTD(playerid)
{
    if(!MenuCopAberto[playerid]) return 1;

    MenuCopAberto[playerid] = false;
    CancelSelectTextDraw(playerid);

    for(new s = 0; s < MC_MAX_PROXIMOS; s++) PlayerTextDrawDestroy(playerid, MenuCopSlotPlayer[playerid][s]);
    PlayerTextDrawDestroy(playerid, MenuCopAlvoTD[playerid]);

    new bool:alguemUsando = false;
    for(new i = 0; i < MAX_PLAYERS; i++)
    {
        if(IsPlayerConnected(i) && MenuCopAberto[i])
        {
            alguemUsando = true;
            break;
        }
    }

    if(!alguemUsando && MenuCopCriado)
    {
        for(new b = 0; b < MC_MAX_BG; b++) TextDrawDestroy(MenuCopBG[b]);
        for(new a = 0; a < MC_MAX_ACOES; a++) TextDrawDestroy(MenuCopBtnAcao[a]);
        MenuCopCriado = false;
    }
    else if(MenuCopCriado)
    {
        for(new b = 0; b < MC_MAX_BG; b++) TextDrawHideForPlayer(playerid, MenuCopBG[b]);
        for(new a = 0; a < MC_MAX_ACOES; a++) TextDrawHideForPlayer(playerid, MenuCopBtnAcao[a]);
    }
    return 1;
}

// ============================================================================
// COMANDO /COP
// ============================================================================

CMD:cop(playerid, params[])
{
	if(!IsPolicialMenuCop(playerid))
	return SendClientMessage(playerid, 0xAFAFAFAA, "Voce nao pertence a uma corporacao policial.");
	AbrirMenuCopTD(playerid);
	return 1;
	}
	// ============================================================================
	// CALLBACKS (CLIQUES NAS TEXTDRAWS E DIALOGS DE SU/MULTA)
	// ============================================================================
	public OnPlayerDisconnect(playerid, reason)
	{
	if(MenuCopAberto[playerid]) FecharMenuCopTD(playerid);
	#if defined MC_OnPlayerDisconnect
	return MC_OnPlayerDisconnect(playerid, reason);
	#else
	return 1;
	#endif
	}
	#if defined _ALS_OnPlayerDisconnect
	#undef OnPlayerDisconnect
	#else
	#define _ALS_OnPlayerDisconnect
	#endif
	#define OnPlayerDisconnect MC_OnPlayerDisconnect
	#if defined MC_OnPlayerDisconnect
	forward MC_OnPlayerDisconnect(playerid, reason);
	#endif
	public OnPlayerClickTextDraw(playerid, Text:clickedid)
	{
	if(MenuCopAberto[playerid])
	{
	if(clickedid == Text:INVALID_TEXT_DRAW || clickedid == MenuCopBG[3])
	{
	FecharMenuCopTD(playerid);
	return 1;
	}
	for(new a = 0; a < MC_MAX_ACOES; a++)
	{
	if(clickedid == MenuCopBtnAcao[a])
	{
	new alvo = MenuCopAlvoSelecionado[playerid];
	if(alvo == INVALID_PLAYER_ID || !IsPlayerConnected(alvo))
	{
	SendClientMessage(playerid, 0xFF5252FF, "Selecione um cidadao proximo valido primeiro!");
	return 1;
	}
	new paramsID[16];
	format(paramsID, sizeof(paramsID), "%d", alvo);
	FecharMenuCopTD(playerid);
	switch(a)
	{
	case 0: CallLocalFunction("cmd_algemar", "is", playerid, paramsID);
	case 1: CallLocalFunction("cmd_desalgemar", "is", playerid, paramsID);
	case 2: CallLocalFunction("cmd_revistar", "is", playerid, paramsID);
	case 3: CallLocalFunction("cmd_retirar", "is", playerid, paramsID);
	case 4: CallLocalFunction("cmd_ficha", "is", playerid, paramsID);
	case 5: CallLocalFunction("cmd_vozdeprisao", "is", playerid, paramsID);
	case 6:
	{
	SetPVarInt(playerid, "MenuCopAlvo", alvo);
	ShowPlayerDialog(playerid, MC_DIALOG_SU, DIALOG_STYLE_INPUT,
	"Aplicar Suspeito (/su)",
	"Digite o motivo do crime para aplicar nivel de procurado no suspeito:",
	"Aplicar", "Cancelar");
	}
	case 7:
	{
	SetPVarInt(playerid, "MenuCopAlvo", alvo);
	ShowPlayerDialog(playerid, MC_DIALOG_MULTA, DIALOG_STYLE_INPUT,
	"Aplicar Multa (/multar)",
	"Digite o VALOR e o MOTIVO separados por espaco (Ex: 1500 Direcao Perigosa):",
	"Multar", "Cancelar");
	}
	case 8: CallLocalFunction("cmd_bafoxmetro", "is", playerid, paramsID);
	case 9:
	{
	if(IsPlayerInAnyVehicle(playerid))
	CallLocalFunction("cmd_cela", "is", playerid, paramsID);
	else
	CallLocalFunction("cmd_prender", "is", playerid, paramsID);
	}
	}
	return 1;
	}
	}
	return 1;
	}
	#if defined MC_OnPlayerClickTextDraw
	return MC_OnPlayerClickTextDraw(playerid, clickedid);
	#else
	return 0;
	#endif
	}
	#if defined _ALS_OnPlayerClickTextDraw
	#undef OnPlayerClickTextDraw
	#else
	#define _ALS_OnPlayerClickTextDraw
	#endif
	#define OnPlayerClickTextDraw MC_OnPlayerClickTextDraw
	#if defined MC_OnPlayerClickTextDraw
	forward MC_OnPlayerClickTextDraw(playerid, Text:clickedid);
	#endif
	public OnPlayerClickPlayerTextDraw(playerid, PlayerText:playertextid)
	{
	if(MenuCopAberto[playerid])
	{
	for(new s = 0; s < MC_MAX_PROXIMOS; s++)
	{
	if(playertextid == MenuCopSlotPlayer[playerid][s])
	{
	new alvo = MenuCopListaID[playerid][s];
	if(alvo != INVALID_PLAYER_ID && IsPlayerConnected(alvo))
	{
	MenuCopAlvoSelecionado[playerid] = alvo;
	// Destaca o slot selecionado em azul claro
	for(new k = 0; k < MC_MAX_PROXIMOS; k++)
	{
	PlayerTextDrawBoxColor(playerid, MenuCopSlotPlayer[playerid][k], (k == s) ? 0x1E88E5FF : 0x1E2536FF);
	PlayerTextDrawShow(playerid, MenuCopSlotPlayer[playerid][k]);
	}
	new strAlvo[MAX_PLAYER_NAME + 32];
	format(strAlvo, sizeof(strAlvo), "ALVO: ~y~%s (ID %d)", PlayerName(alvo), alvo);
	PlayerTextDrawSetString(playerid, MenuCopAlvoTD[playerid], strAlvo);
	PlayerTextDrawShow(playerid, MenuCopAlvoTD[playerid]);
	}
	return 1;
	}
	}
	return 1;
	}
	#if defined MC_OnPlayerClickPlayerTextDraw
	return MC_OnPlayerClickPlayerTextDraw(playerid, playertextid);
	#else
	return 0;
	#endif
	}
	#if defined _ALS_OnPlayerClickPlayerTextDraw
	#undef OnPlayerClickPlayerTextDraw
	#else
	#define _ALS_OnPlayerClickPlayerTextDraw
	#endif
	#define OnPlayerClickPlayerTextDraw MC_OnPlayerClickPlayerTextDraw
	#if defined MC_OnPlayerClickPlayerTextDraw
	forward MC_OnPlayerClickPlayerTextDraw(playerid, PlayerText:playertextid);
	#endif
	public OnDialogResponse(playerid, dialogid, response, listitem, inputtext[])
	{
	if(dialogid == MC_DIALOG_SU)
	{
	if(response && strlen(inputtext) > 1)
	{
	new alvo = GetPVarInt(playerid, "MenuCopAlvo");
	new cmdParams[144];
	format(cmdParams, sizeof(cmdParams), "%d %s", alvo, inputtext);
	CallLocalFunction("cmd_su", "is", playerid, cmdParams);
	}
	DeletePVar(playerid, "MenuCopAlvo");
	return 1;
	}
	if(dialogid == MC_DIALOG_MULTA)
	{
	if(response && strlen(inputtext) > 1)
	{
	new alvo = GetPVarInt(playerid, "MenuCopAlvo");
	new cmdParams[144];
	format(cmdParams, sizeof(cmdParams), "%d %s", alvo, inputtext);
	CallLocalFunction("cmd_multar", "is", playerid, cmdParams);
	}
	DeletePVar(playerid, "MenuCopAlvo");
	return 1;
	}
	#if defined MC_OnDialogResponse
	return MC_OnDialogResponse(playerid, dialogid, response, listitem, inputtext);
	#else
	return 0;
	#endif
	}
	#if defined _ALS_OnDialogResponse
	#undef OnDialogResponse
	#else
	#define _ALS_OnDialogResponse
	#endif
	#define OnDialogResponse MC_OnDialogResponse
	#if defined MC_OnDialogResponse
	forward MC_OnDialogResponse(playerid, dialogid, response, listitem, inputtext[]);
	#endif