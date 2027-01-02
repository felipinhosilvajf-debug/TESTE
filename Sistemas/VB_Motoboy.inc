/*
    Sistema de Motoboy / App iFood (TextDraw + Inventario Real + 8 Rotas + Cooldown 5 Min)
    Virtual Boost Roleplay
*/

#if defined _VB_MOTOBOY_INCLUDED
    #endinput
#endif
#define _VB_MOTOBOY_INCLUDED

#define EMPREGO_MOTOBOY_ID      15
#define COOLDOWN_PEGAR_ESTOQUE  300 // 5 minutos em segundos
#define PAGAMENTO_PIZZA_IFOOD   125
#define BONUS_AGUA_IFOOD        135

// IDs dos Itens no InventarioInfo do seu GM
#define ITEM_ID_PIZZA           2881
#define ITEM_ID_AGUA            1668
#define ITEM_ID_SLOT_VAZIO      19382

enum eRotaIfood
{
    riLocal[40],
    Float:riX,
    Float:riY,
    Float:riZ
};

// 8 Locais de Entrega em Los Santos
new const RotasIfood[8][eRotaIfood] =
{
    {"Prefeitura (Centro)",     1504.6733, -1743.9915, 13.5469},
    {"Hospital All Saints",         1183.2850, -1323.8120, 13.5781},
    {"Estacao Unity (El Corona)",   1765.2410, -1895.4120, 13.5625},
    {"Pier de Santa Maria",         384.5120,  -2028.4510, 7.8359},
    {"Vinewood (Calcada da Fama)",  1017.4124, -940.3272, 42.1622},
    {"Grove Street (Ganton)",       2492.1240, -1668.4510, 13.3438},
    {"Aeroporto Internacional LS",  1966.1149, -2181.6543, 13.5469},
    {"Delegacia / Banco Temple",    1280.7596, -1348.6364, 13.3715}
};

// Controle por Jogador
new bool:g_IfoodAtivo[MAX_PLAYERS];
new g_IfoodRotaAtual[MAX_PLAYERS];
new g_IfoodUltimaRota1[MAX_PLAYERS];
new g_IfoodUltimaRota2[MAX_PLAYERS];
new g_CooldownPegarPizza[MAX_PLAYERS];

// PlayerTextDraws do Painel iFood
new PlayerText:p_TDIfoodBg[MAX_PLAYERS];
new PlayerText:p_TDIfoodHeader[MAX_PLAYERS];
new PlayerText:p_TDIfoodTitulo[MAX_PLAYERS];
new PlayerText:p_TDIfoodDestino[MAX_PLAYERS];
new PlayerText:p_TDIfoodEstoque[MAX_PLAYERS];
new PlayerText:p_TDIfoodDica[MAX_PLAYERS];

// =========================================================================
// FUNCOES AUXILIARES DO INVENTARIO REAL (PIZZA 2881 E AGUA 1668)
// =========================================================================
stock VB_ContarItemMochila(playerid, itemid)
{
    new total = 0;
    for(new i = 0; i < 75; i++)
    {
        if(InventarioInfo[playerid][i][iSlot] == itemid && InventarioInfo[playerid][i][iUnidades] > 0)
        {
            total += InventarioInfo[playerid][i][iUnidades];
        }
    }
    return total;
}

stock bool:VB_RemoverUnidadeMochila(playerid, itemid)
{
    for(new i = 0; i < 75; i++)
    {
        if(InventarioInfo[playerid][i][iSlot] == itemid && InventarioInfo[playerid][i][iUnidades] > 0)
        {
            InventarioInfo[playerid][i][iUnidades] -= 1;
            if(InventarioInfo[playerid][i][iUnidades] <= 0)
            {
                InventarioInfo[playerid][i][iSlot] = ITEM_ID_SLOT_VAZIO;
                InventarioInfo[playerid][i][iUnidades] = 0;
            }
            return true;
        }
    }
    return false;
}

// =========================================================================
// TEXTDRAWS DO PAINEL IFOOD (CANTO INFERIOR ESQUERDO)
// =========================================================================
stock VB_ResetarVarsTDIfood(playerid)
{
    p_TDIfoodBg[playerid]      = PlayerText:INVALID_TEXT_DRAW;
    p_TDIfoodHeader[playerid]  = PlayerText:INVALID_TEXT_DRAW;
    p_TDIfoodTitulo[playerid]  = PlayerText:INVALID_TEXT_DRAW;
    p_TDIfoodDestino[playerid] = PlayerText:INVALID_TEXT_DRAW;
    p_TDIfoodEstoque[playerid] = PlayerText:INVALID_TEXT_DRAW;
    p_TDIfoodDica[playerid]    = PlayerText:INVALID_TEXT_DRAW;
}

stock VB_MostrarTDIfood(playerid)
{
    VB_EsconderTDIfood(playerid);

    // Fundo Escuro
    p_TDIfoodBg[playerid] = CreatePlayerTextDraw(playerid, 22.0, 272.0, "_");
    PlayerTextDrawFont(playerid, p_TDIfoodBg[playerid], 1);
    PlayerTextDrawLetterSize(playerid, p_TDIfoodBg[playerid], 0.50, 6.60);
    PlayerTextDrawUseBox(playerid, p_TDIfoodBg[playerid], 1);
    PlayerTextDrawBoxColor(playerid, p_TDIfoodBg[playerid], 0x12141CE5);
    PlayerTextDrawTextSize(playerid, p_TDIfoodBg[playerid], 172.0, 0.0);

    // Barra Vermelha iFood
    p_TDIfoodHeader[playerid] = CreatePlayerTextDraw(playerid, 22.0, 272.0, "_");
    PlayerTextDrawFont(playerid, p_TDIfoodHeader[playerid], 1);
    PlayerTextDrawLetterSize(playerid, p_TDIfoodHeader[playerid], 0.50, 1.45);
    PlayerTextDrawUseBox(playerid, p_TDIfoodHeader[playerid], 1);
    PlayerTextDrawBoxColor(playerid, p_TDIfoodHeader[playerid], 0xEA1D2CFF);
    PlayerTextDrawTextSize(playerid, p_TDIfoodHeader[playerid], 172.0, 0.0);

    // Titulo
    p_TDIfoodTitulo[playerid] = CreatePlayerTextDraw(playerid, 27.0, 273.0, "iFOOD ENTREGAS ~w~[ONLINE]");
    PlayerTextDrawFont(playerid, p_TDIfoodTitulo[playerid], 2);
    PlayerTextDrawLetterSize(playerid, p_TDIfoodTitulo[playerid], 0.21, 1.05);
    PlayerTextDrawColor(playerid, p_TDIfoodTitulo[playerid], -1);
    PlayerTextDrawSetShadow(playerid, p_TDIfoodTitulo[playerid], 0);

    // Destino
    p_TDIfoodDestino[playerid] = CreatePlayerTextDraw(playerid, 27.0, 290.0, "~w~Local: ~y~Calculando...");
    PlayerTextDrawFont(playerid, p_TDIfoodDestino[playerid], 1);
    PlayerTextDrawLetterSize(playerid, p_TDIfoodDestino[playerid], 0.19, 0.95);
    PlayerTextDrawColor(playerid, p_TDIfoodDestino[playerid], -1);
    PlayerTextDrawSetShadow(playerid, p_TDIfoodDestino[playerid], 1);

    // Estoque Bag (Pizzas e Aguas)
    p_TDIfoodEstoque[playerid] = CreatePlayerTextDraw(playerid, 27.0, 304.0, "~w~Bag: ~g~0 Pizzas ~w~| ~b~0 Aguas");
    PlayerTextDrawFont(playerid, p_TDIfoodEstoque[playerid], 1);
    PlayerTextDrawLetterSize(playerid, p_TDIfoodEstoque[playerid], 0.19, 0.95);
    PlayerTextDrawColor(playerid, p_TDIfoodEstoque[playerid], -1);
    PlayerTextDrawSetShadow(playerid, p_TDIfoodEstoque[playerid], 1);

    // Dica /ifoodoff
    p_TDIfoodDica[playerid] = CreatePlayerTextDraw(playerid, 27.0, 318.0, "~w~Use ~r~/ifoodoff ~w~para encerrar");
    PlayerTextDrawFont(playerid, p_TDIfoodDica[playerid], 1);
    PlayerTextDrawLetterSize(playerid, p_TDIfoodDica[playerid], 0.18, 0.90);
    PlayerTextDrawColor(playerid, p_TDIfoodDica[playerid], -1);
    PlayerTextDrawSetShadow(playerid, p_TDIfoodDica[playerid], 1);

    PlayerTextDrawShow(playerid, p_TDIfoodBg[playerid]);
    PlayerTextDrawShow(playerid, p_TDIfoodHeader[playerid]);
    PlayerTextDrawShow(playerid, p_TDIfoodTitulo[playerid]);
    PlayerTextDrawShow(playerid, p_TDIfoodDestino[playerid]);
    PlayerTextDrawShow(playerid, p_TDIfoodEstoque[playerid]);
    PlayerTextDrawShow(playerid, p_TDIfoodDica[playerid]);
}

stock VB_AtualizarTDIfood(playerid)
{
    if(!g_IfoodAtivo[playerid] || p_TDIfoodDestino[playerid] == PlayerText:INVALID_TEXT_DRAW) return 0;

    new idx = g_IfoodRotaAtual[playerid];
    new strDest[64], strEst[64];

    if(idx >= 0 && idx < 8)
        format(strDest, sizeof(strDest), "~w~Local: ~y~%s", RotasIfood[idx][riLocal]);
    else
        format(strDest, sizeof(strDest), "~r~Sem pizza! Volte a Pizzaria");

    new qtdPizza = VB_ContarItemMochila(playerid, ITEM_ID_PIZZA);
    new qtdAgua  = VB_ContarItemMochila(playerid, ITEM_ID_AGUA);

    format(strEst, sizeof(strEst), "~w~Bag: ~g~%d Pizzas ~w~| ~b~%d Aguas", qtdPizza, qtdAgua);

    PlayerTextDrawSetString(playerid, p_TDIfoodDestino[playerid], strDest);
    PlayerTextDrawSetString(playerid, p_TDIfoodEstoque[playerid], strEst);
    return 1;
}

stock VB_EsconderTDIfood(playerid)
{
    if(p_TDIfoodBg[playerid] != PlayerText:INVALID_TEXT_DRAW) PlayerTextDrawDestroy(playerid, p_TDIfoodBg[playerid]);
    if(p_TDIfoodHeader[playerid] != PlayerText:INVALID_TEXT_DRAW) PlayerTextDrawDestroy(playerid, p_TDIfoodHeader[playerid]);
    if(p_TDIfoodTitulo[playerid] != PlayerText:INVALID_TEXT_DRAW) PlayerTextDrawDestroy(playerid, p_TDIfoodTitulo[playerid]);
    if(p_TDIfoodDestino[playerid] != PlayerText:INVALID_TEXT_DRAW) PlayerTextDrawDestroy(playerid, p_TDIfoodDestino[playerid]);
    if(p_TDIfoodEstoque[playerid] != PlayerText:INVALID_TEXT_DRAW) PlayerTextDrawDestroy(playerid, p_TDIfoodEstoque[playerid]);
    if(p_TDIfoodDica[playerid] != PlayerText:INVALID_TEXT_DRAW) PlayerTextDrawDestroy(playerid, p_TDIfoodDica[playerid]);
    VB_ResetarVarsTDIfood(playerid);
}

// =========================================================================
// SORTEIO SEM REPETIR NAS ULTIMAS 2 RODADAS
// =========================================================================
stock VB_GerarNovaEntregaIfood(playerid)
{
    if(VB_ContarItemMochila(playerid, ITEM_ID_PIZZA) <= 0)
    {
        g_IfoodRotaAtual[playerid] = -1;
        DisablePlayerCheckpoint(playerid);
        VB_AtualizarTDIfood(playerid);
        SendClientMessage(playerid, 0xFF9800FF, "[iFOOD] Sua bag de pizzas acabou! Volte a Pizzaria e use /pegarpizza para continuar.");
        return 0;
    }

    new novaRota;
    do
    {
        novaRota = random(8);
    }
    while(novaRota == g_IfoodUltimaRota1[playerid] || novaRota == g_IfoodUltimaRota2[playerid]);

    g_IfoodUltimaRota2[playerid] = g_IfoodUltimaRota1[playerid];
    g_IfoodUltimaRota1[playerid] = novaRota;
    g_IfoodRotaAtual[playerid]   = novaRota;

    SetPlayerCheckpoint(playerid, RotasIfood[novaRota][riX], RotasIfood[novaRota][riY], RotasIfood[novaRota][riZ], 3.5);
    VB_AtualizarTDIfood(playerid);

    new msg[144];
    format(msg, sizeof(msg), "{EA1D2C}[iFOOD] {FFFFFF}Novo pedido! Entregue a pizza em: {FFEB3B}%s {FFFFFF}(marcado no mapa).", RotasIfood[novaRota][riLocal]);
    SendClientMessage(playerid, -1, msg);
    return 1;
}

// =========================================================================
// TRAVA DE 5 MINUTOS PARA O CMD:pegarpizza
// =========================================================================
stock bool:VB_PodePegarEstoquePizza(playerid)
{
    new agora = gettime();
    if(agora < g_CooldownPegarPizza[playerid])
    {
        new restante = g_CooldownPegarPizza[playerid] - agora;
        new min = restante / 60;
        new seg = restante % 60;
        new msg[128];
		format(msg, sizeof(msg), "{FF5252}[PIZZARIA] {FFFFFF}Aguarde {FFEB3B}%02d:%02d {FFFFFF}para pegar mais pizzas e aguas novamente!", min, seg);
		SendClientMessage(playerid, -1, msg);
		return false;
	}
	g_CooldownPegarPizza[playerid] = agora + COOLDOWN_PEGAR_ESTOQUE;
	return true;
}
	// =========================================================================
	// COMANDOS /ifoodon E /ifoodoff
	// =========================================================================
	CMD:ifoodon(playerid, params[])
	{
	if(PlayerInfo[playerid][pEmprego] != EMPREGO_MOTOBOY_ID)
	return SendClientMessage(playerid, 0xFF5252FF, "[ERRO] Voce nao trabalha como Motoboy / Pizzaboy.");
	if(g_IfoodAtivo[playerid])
	return SendClientMessage(playerid, 0xFFEB3BFF, "[iFOOD] O seu aplicativo de entregas ja esta ligado!");
	if(VB_ContarItemMochila(playerid, ITEM_ID_PIZZA) <= 0)
	return SendClientMessage(playerid, 0xFF5252FF, "[iFOOD] Voce nao tem nenhuma pizza no inventario! Va ate a Pizzaria e use /pegarpizza.");
	g_IfoodAtivo[playerid] = true;
	VB_MostrarTDIfood(playerid);
	SendClientMessage(playerid, 0xEA1D2CFF, "[iFOOD] {FFFFFF}Aplicativo ativado! Siga ate o ponto marcado para entregar a pizza.");
	VB_GerarNovaEntregaIfood(playerid);
	return 1;
	}
	CMD:ifoodoff(playerid, params[])
	{
	if(!g_IfoodAtivo[playerid])
	return SendClientMessage(playerid, 0xFF5252FF, "[iFOOD] O seu aplicativo de entregas ja esta desligado.");
	g_IfoodAtivo[playerid] = false;
	g_IfoodRotaAtual[playerid] = -1;
	DisablePlayerCheckpoint(playerid);
	VB_EsconderTDIfood(playerid);
	SendClientMessage(playerid, 0xEA1D2CFF, "[iFOOD] {FFFFFF}Voce encerrou seu turno no aplicativo de entregas.");
	return 1;
	}
	// =========================================================================
	// HOOKS AUTOMATICOS
	// =========================================================================
	public OnPlayerConnect(playerid)
	{
	g_IfoodAtivo[playerid]         = false;
	g_IfoodRotaAtual[playerid]     = -1;
	g_IfoodUltimaRota1[playerid]   = -1;
	g_IfoodUltimaRota2[playerid]   = -1;
	g_CooldownPegarPizza[playerid] = 0;
	VB_ResetarVarsTDIfood(playerid);
	#if defined VBIfood_OnPlayerConnect
	return VBIfood_OnPlayerConnect(playerid);
	#else
	return 1;
	#endif
	}
	#if defined _ALS_OnPlayerConnect
	#undef OnPlayerConnect
	#else
	#define _ALS_OnPlayerConnect
	#endif
	#define OnPlayerConnect VBIfood_OnPlayerConnect
	#if defined VBIfood_OnPlayerConnect
	forward VBIfood_OnPlayerConnect(playerid);
	#endif
	public OnPlayerEnterCheckpoint(playerid)
	{
	if(g_IfoodAtivo[playerid] && g_IfoodRotaAtual[playerid] != -1)
	{
	new idx = g_IfoodRotaAtual[playerid];
	if(IsPlayerInRangeOfPoint(playerid, 5.0, RotasIfood[idx][riX], RotasIfood[idx][riY], RotasIfood[idx][riZ]))
	{
	if(!VB_RemoverUnidadeMochila(playerid, ITEM_ID_PIZZA))
	{
	DisablePlayerCheckpoint(playerid);
	g_IfoodRotaAtual[playerid] = -1;
	VB_AtualizarTDIfood(playerid);
	SendClientMessage(playerid, 0xFF5252FF, "[iFOOD] Voce esta sem pizzas no inventario! Volte a Pizzaria.");
	return 1;
	}
	PlayerPlaySound(playerid, 1058, 0.0, 0.0, 0.0);
	if(VB_RemoverUnidadeMochila(playerid, ITEM_ID_AGUA))
	{
	new total = PAGAMENTO_PIZZA_IFOOD + BONUS_AGUA_IFOOD;
	GivePlayerMoneyEx(playerid, total);
	SendClientMessage(playerid, 0x4CAF50FF, "[iFOOD] {FFFFFF}Voce entregou a {FFEB3B}Pizza + Garrafa d'Agua {FFFFFF}e teve bonus de {4CAF50}$135 {FFFFFF}(Total: {4CAF50}$260{FFFFFF})!");
	}
	else
	{
	GivePlayerMoneyEx(playerid, PAGAMENTO_PIZZA_IFOOD);
	SendClientMessage(playerid, 0x4CAF50FF, "[iFOOD] {FFFFFF}Voce entregou a {FFEB3B}Pizza {FFFFFF}no local e ganhou {4CAF50}$125{FFFFFF}!");
	}
	VB_GerarNovaEntregaIfood(playerid);
	return 1;
	}
	}
	#if defined VBIfood_OnPlayerEnterCheckpoint
	return VBIfood_OnPlayerEnterCheckpoint(playerid);
	#else
	return 1;
	#endif
	}
	#if defined _ALS_OnPlayerEnterCheckpoint
	#undef OnPlayerEnterCheckpoint
	#else
	#define _ALS_OnPlayerEnterCheckpoint
	#endif
	#define OnPlayerEnterCheckpoint VBIfood_OnPlayerEnterCheckpoint
	#if defined VBIfood_OnPlayerEnterCheckpoint
	forward VBIfood_OnPlayerEnterCheckpoint(playerid);
	#endif