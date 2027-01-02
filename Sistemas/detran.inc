/* ============================================================================
   SISTEMA DE TABLET OPERACIONAL - DETRAN (ORG 14)
   Parte 1: Definições, Variáveis, TextDraws e Controle de Interface (Zero Warnings)
   ============================================================================ */

#if defined _detran_tablet_included
    #endinput
#endif
#define _detran_tablet_included

// Cores do Tablet (Cinza e Azul)
#define COR_TABLET_BORDA        0x1E88E5FF // Azul vibrante para borda e barra
#define COR_TABLET_FUNDO        0x263238FF // Cinza escuro azulado (corpo)
#define COR_TABLET_ABA          0x37474FFF // Cinza médio (botões laterais)
#define COR_TABLET_BOTAO        0x455A64FF // Cinza claro (botões de ação)
#define COR_TABLET_FECHAR       0xE53935FF // Vermelho para o botão [X]
#define COR_TABLET_HOVER        0x42A5F5FF // Azul claro ao passar o mouse

// IDs de Diálogos exclusivos da Include (evita conflito com a GM)
#define DIALOG_DETRAN_PSERVICO  29850
#define DIALOG_DETRAN_ANG       29851

// TextDraws Globais (Estrutura fixa do Tablet)
new Text:TD_DetranBorda;
new Text:TD_DetranFundo;
new Text:TD_DetranBarraTopo;
new Text:TD_DetranTitulo;
new Text:TD_DetranFechar;
new Text:TD_DetranAba[4];

// PlayerTextDraws (Conteúdo dinâmico que muda conforme a aba)
new PlayerText:PTD_DetranSubtitulo[MAX_PLAYERS];
new PlayerText:PTD_DetranBotao[MAX_PLAYERS][5];

// Controle de Estado do Jogador
new bool:g_DetranTabletAberto[MAX_PLAYERS];
new g_DetranAbaAtual[MAX_PLAYERS];

// ============================================================================
// INICIALIZAÇÃO E DESTRUIÇÃO DAS TEXTDRAWS (ALS HOOKS NATIVOS)
// ============================================================================

public OnGameModeInit()
{
    // 1. Moldura Externa (Borda Azul)
    TD_DetranBorda = TextDrawCreate(158.0, 108.0, "_");
    TextDrawUseBox(TD_DetranBorda, 1);
    TextDrawBoxColor(TD_DetranBorda, COR_TABLET_BORDA);
    TextDrawTextSize(TD_DetranBorda, 482.0, 0.0);
    TextDrawLetterSize(TD_DetranBorda, 0.0, 26.4);

    // 2. Fundo Principal do Tablet (Cinza)
    TD_DetranFundo = TextDrawCreate(161.0, 111.0, "_");
    TextDrawUseBox(TD_DetranFundo, 1);
    TextDrawBoxColor(TD_DetranFundo, COR_TABLET_FUNDO);
    TextDrawTextSize(TD_DetranFundo, 479.0, 0.0);
    TextDrawLetterSize(TD_DetranFundo, 0.0, 25.7);

    // 3. Barra Superior Azul
    TD_DetranBarraTopo = TextDrawCreate(161.0, 111.0, "_");
    TextDrawUseBox(TD_DetranBarraTopo, 1);
    TextDrawBoxColor(TD_DetranBarraTopo, COR_TABLET_BORDA);
    TextDrawTextSize(TD_DetranBarraTopo, 479.0, 0.0);
    TextDrawLetterSize(TD_DetranBarraTopo, 0.0, 2.2);

    // 4. Título do Tablet
    TD_DetranTitulo = TextDrawCreate(168.0, 114.0, "DETRAN - TERMINAL OPERACIONAL");
    TextDrawFont(TD_DetranTitulo, 2);
    TextDrawLetterSize(TD_DetranTitulo, 0.24, 1.2);
    TextDrawColor(TD_DetranTitulo, -1);
    TextDrawSetOutline(TD_DetranTitulo, 1);

    // 5. Botão Fechar [X]
    TD_DetranFechar = TextDrawCreate(468.0, 114.0, "X");
    TextDrawAlignment(TD_DetranFechar, 2);
    TextDrawFont(TD_DetranFechar, 2);
    TextDrawLetterSize(TD_DetranFechar, 0.28, 1.2);
    TextDrawColor(TD_DetranFechar, COR_TABLET_FECHAR);
    TextDrawSetOutline(TD_DetranFechar, 1);
    TextDrawTextSize(TD_DetranFechar, 15.0, 18.0);
    TextDrawSetSelectable(TD_DetranFechar, 1);

    // 6. Botões das 4 Abas Laterais
    new const nomesAbas[4][] = {
        "EXPEDIENTE",
        "OFICINA",
        "GUINCHO",
        "UTILIDADES"
    };

    for(new i = 0; i < 4; i++)
    {
        new Float:posY = 148.0 + (i * 34.0);
        TD_DetranAba[i] = TextDrawCreate(215.0, posY, nomesAbas[i]);
        TextDrawAlignment(TD_DetranAba[i], 2);
        TextDrawFont(TD_DetranAba[i], 2);
        TextDrawLetterSize(TD_DetranAba[i], 0.21, 1.1);
        TextDrawColor(TD_DetranAba[i], -1);
        TextDrawSetOutline(TD_DetranAba[i], 1);
        TextDrawUseBox(TD_DetranAba[i], 1);
        TextDrawBoxColor(TD_DetranAba[i], COR_TABLET_ABA);
        TextDrawTextSize(TD_DetranAba[i], 20.0, 92.0);
        TextDrawSetSelectable(TD_DetranAba[i], 1);
    }

    #if defined Detran_OnGameModeInit
        return Detran_OnGameModeInit();
    #else
        return 1;
    #endif
}
#if defined _ALS_OnGameModeInit
    #undef OnGameModeInit
#else
    #define _ALS_OnGameModeInit
#endif
#define OnGameModeInit Detran_OnGameModeInit
#if defined Detran_OnGameModeInit
    forward Detran_OnGameModeInit();
#endif

public OnGameModeExit()
{
    TextDrawDestroy(TD_DetranBorda);
    TextDrawDestroy(TD_DetranFundo);
    TextDrawDestroy(TD_DetranBarraTopo);
    TextDrawDestroy(TD_DetranTitulo);
    TextDrawDestroy(TD_DetranFechar);
    for(new i = 0; i < 4; i++)
    {
        TextDrawDestroy(TD_DetranAba[i]);
    }

    #if defined Detran_OnGameModeExit
        return Detran_OnGameModeExit();
    #else
        return 1;
    #endif
}
#if defined _ALS_OnGameModeExit
    #undef OnGameModeExit
#else
    #define _ALS_OnGameModeExit
#endif
#define OnGameModeExit Detran_OnGameModeExit
#if defined Detran_OnGameModeExit
    forward Detran_OnGameModeExit();
#endif

public OnPlayerConnect(playerid)
{
    g_DetranTabletAberto[playerid] = false;
    g_DetranAbaAtual[playerid] = 0;

    // Subtítulo da área de conteúdo
    PTD_DetranSubtitulo[playerid] = CreatePlayerTextDraw(playerid, 275.0, 140.0, "SELECIONE UMA OPCAO:");
    PlayerTextDrawFont(playerid, PTD_DetranSubtitulo[playerid], 2);
    PlayerTextDrawLetterSize(playerid, PTD_DetranSubtitulo[playerid], 0.21, 1.1);
    PlayerTextDrawColor(playerid, PTD_DetranSubtitulo[playerid], COR_TABLET_HOVER);
    PlayerTextDrawSetOutline(playerid, PTD_DetranSubtitulo[playerid], 1);

    // 5 Botões Dinâmicos de Ação (Lado Direito do Tablet)
    for(new i = 0; i < 5; i++)
    {
        new Float:posY = 162.0 + (i * 30.0);
        PTD_DetranBotao[playerid][i] = CreatePlayerTextDraw(playerid, 370.0, posY, "_");
        PlayerTextDrawAlignment(playerid, PTD_DetranBotao[playerid][i], 2);
        PlayerTextDrawFont(playerid, PTD_DetranBotao[playerid][i], 1);
        PlayerTextDrawLetterSize(playerid, PTD_DetranBotao[playerid][i], 0.24, 1.2);
        PlayerTextDrawColor(playerid, PTD_DetranBotao[playerid][i], -1);
        PlayerTextDrawSetOutline(playerid, PTD_DetranBotao[playerid][i], 1);
        PlayerTextDrawUseBox(playerid, PTD_DetranBotao[playerid][i], 1);
        PlayerTextDrawBoxColor(playerid, PTD_DetranBotao[playerid][i], COR_TABLET_BOTAO);
        PlayerTextDrawTextSize(playerid, PTD_DetranBotao[playerid][i], 18.0, 185.0);
        PlayerTextDrawSetSelectable(playerid, PTD_DetranBotao[playerid][i], 1);
    }

    #if defined Detran_OnPlayerConnect
        return Detran_OnPlayerConnect(playerid);
    #else
        return 1;
    #endif
}
#if defined _ALS_OnPlayerConnect
    #undef OnPlayerConnect
#else
    #define _ALS_OnPlayerConnect
#endif
#define OnPlayerConnect Detran_OnPlayerConnect
#if defined Detran_OnPlayerConnect
    forward Detran_OnPlayerConnect(playerid);
#endif

public OnPlayerDisconnect(playerid, reason)
{
    g_DetranTabletAberto[playerid] = false;
    PlayerTextDrawDestroy(playerid, PTD_DetranSubtitulo[playerid]);
    for(new i = 0; i < 5; i++)
    {
        PlayerTextDrawDestroy(playerid, PTD_DetranBotao[playerid][i]);
    }

    #if defined Detran_OnPlayerDisconnect
        return Detran_OnPlayerDisconnect(playerid, reason);
    #else
        return 1;
    #endif
}
#if defined _ALS_OnPlayerDisconnect
    #undef OnPlayerDisconnect
#else
    #define _ALS_OnPlayerDisconnect
#endif
#define OnPlayerDisconnect Detran_OnPlayerDisconnect
#if defined Detran_OnPlayerDisconnect
    forward Detran_OnPlayerDisconnect(playerid, reason);
#endif

// ============================================================================
// FUNÇÕES DE CONTROLE VISUAL (ABRIR, FECHAR E ATUALIZAR ABAS)
// ============================================================================

stock AbrirTabletDetran(playerid)
{
    g_DetranTabletAberto[playerid] = true;

    TextDrawShowForPlayer(playerid, TD_DetranBorda);
    TextDrawShowForPlayer(playerid, TD_DetranFundo);
    TextDrawShowForPlayer(playerid, TD_DetranBarraTopo);
    TextDrawShowForPlayer(playerid, TD_DetranTitulo);
    TextDrawShowForPlayer(playerid, TD_DetranFechar);

    for(new i = 0; i < 4; i++)
    {
        TextDrawShowForPlayer(playerid, TD_DetranAba[i]);
    }

    PlayerTextDrawShow(playerid, PTD_DetranSubtitulo[playerid]);
    AtualizarAbaDetran(playerid, 0);
    SelectTextDraw(playerid, COR_TABLET_HOVER);
    return 1;
}

stock FecharTabletDetran(playerid)
{
    if(!g_DetranTabletAberto[playerid]) return 0;

    g_DetranTabletAberto[playerid] = false;

    TextDrawHideForPlayer(playerid, TD_DetranBorda);
    TextDrawHideForPlayer(playerid, TD_DetranFundo);
    TextDrawHideForPlayer(playerid, TD_DetranBarraTopo);
    TextDrawHideForPlayer(playerid, TD_DetranTitulo);
    TextDrawHideForPlayer(playerid, TD_DetranFechar);

    for(new i = 0; i < 4; i++)
    {
        TextDrawHideForPlayer(playerid, TD_DetranAba[i]);
    }

    PlayerTextDrawHide(playerid, PTD_DetranSubtitulo[playerid]);
    for(new i = 0; i < 5; i++)
    {
        PlayerTextDrawHide(playerid, PTD_DetranBotao[playerid][i]);
    }

    CancelSelectTextDraw(playerid);
    return 1;
}

stock AtualizarAbaDetran(playerid, aba)
{
    g_DetranAbaAtual[playerid] = aba;

    for(new i = 0; i < 5; i++)
    {
        PlayerTextDrawHide(playerid, PTD_DetranBotao[playerid][i]);
    }

    switch(aba)
    {
        case 0: // EXPEDIENTE
        {
            PlayerTextDrawSetString(playerid, PTD_DetranSubtitulo[playerid], "EXPEDIENTE & CHAMADOS:");
            PlayerTextDrawSetString(playerid, PTD_DetranBotao[playerid][0], "Bater Cartao (Servico)");
            PlayerTextDrawSetString(playerid, PTD_DetranBotao[playerid][1], "Clientes Aguardando");
            PlayerTextDrawSetString(playerid, PTD_DetranBotao[playerid][2], "Localizar Cliente");
            PlayerTextDrawSetString(playerid, PTD_DetranBotao[playerid][3], "Anunciar na Radio");

            for(new i = 0; i < 4; i++) PlayerTextDrawShow(playerid, PTD_DetranBotao[playerid][i]);
        }
        case 1: // OFICINA
        {
            PlayerTextDrawSetString(playerid, PTD_DetranSubtitulo[playerid], "OFICINA & MANUTENCAO:");
            PlayerTextDrawSetString(playerid, PTD_DetranBotao[playerid][0], "Reparar Veiculo");
            PlayerTextDrawSetString(playerid, PTD_DetranBotao[playerid][1], "Abastecer Veiculo");
            PlayerTextDrawSetString(playerid, PTD_DetranBotao[playerid][2], "Blindar Veiculo");
            PlayerTextDrawSetString(playerid, PTD_DetranBotao[playerid][3], "Tunar Veiculo");

            for(new i = 0; i < 4; i++) PlayerTextDrawShow(playerid, PTD_DetranBotao[playerid][i]);
        }
        case 2: // GUINCHO
        {
            PlayerTextDrawSetString(playerid, PTD_DetranSubtitulo[playerid], "GUINCHO & PATIO:");
            PlayerTextDrawSetString(playerid, PTD_DetranBotao[playerid][0], "Guinchar Veiculo");
            PlayerTextDrawSetString(playerid, PTD_DetranBotao[playerid][1], "Salvar / Fixar Carro");
            PlayerTextDrawSetString(playerid, PTD_DetranBotao[playerid][2], "Liberar / Desfixar");
            PlayerTextDrawSetString(playerid, PTD_DetranBotao[playerid][3], "Reorganizar Carro");
			PlayerTextDrawSetString(playerid, PTD_DetranBotao[playerid][4], "Respawnar Veiculo");
			for(new i = 0; i < 5; i++) PlayerTextDrawShow(playerid, PTD_DetranBotao[playerid][i]);
		}
		case 3: // UTILIDADES (Sem /pcr)
		{
		PlayerTextDrawSetString(playerid, PTD_DetranSubtitulo[playerid], "BASE & UTILIDADES:");
		PlayerTextDrawSetString(playerid, PTD_DetranBotao[playerid][0], "Portao Base LV");
		PlayerTextDrawSetString(playerid, PTD_DetranBotao[playerid][1], "Visualizar IDs (/dl)");
		for(new i = 0; i < 2; i++) PlayerTextDrawShow(playerid, PTD_DetranBotao[playerid][i]);
		}
	}
	return 1;
}
/* ============================================================================
   SISTEMA DE TABLET OPERACIONAL - DETRAN (ORG 14)
   Parte 2: Cliques, Detecção de Veículo, Diálogos e Comandos (Pawn.CMD)
   ============================================================================ */

#define DIALOG_DETRAN_CARROID   29852

// Detecta automaticamente o veículo que o jogador está dirigindo ou o mais próximo (10m)
stock ObterVeiculoProximoDetran(playerid, Float:raio = 10.0)
{
    if(IsPlayerInAnyVehicle(playerid))
        return GetPlayerVehicleID(playerid);

    new Float:px, Float:py, Float:pz;
    GetPlayerPos(playerid, px, py, pz);

    new veiculoProximo = INVALID_VEHICLE_ID;
    new Float:menorDist = raio;

    for(new v = 1; v < MAX_VEHICLES; v++)
    {
        if(!IsValidVehicle(v)) continue;

        new Float:dist = GetVehicleDistanceFromPoint(v, px, py, pz);
        if(dist < menorDist)
        {
            menorDist = dist;
            veiculoProximo = v;
        }
    }
    return veiculoProximo;
}

// Chama diretamente a função do Pawn.CMD da GM (pc_cmd_nome)
stock ExecutarComandoPawnCMD(playerid, const nomeCmd[], const params[] = "")
{
    new funcName[40];
    format(funcName, sizeof(funcName), "cmd_%s", nomeCmd);
    return CallLocalFunction(funcName, "is", playerid, params);
}

// Executa comandos de veículo passando automaticamente o ID do carro próximo
stock ExecutarCmdVeiculoDetran(playerid, const nomeCmd[])
{
    new carro = ObterVeiculoProximoDetran(playerid, 10.0);
    if(carro == INVALID_VEHICLE_ID)
        return SendClientMessage(playerid, 0xE53935FF, "[DETRAN] Nenhum veiculo encontrado num raio de 10 metros.");

    new paramStr[16];
    format(paramStr, sizeof(paramStr), "%d", carro);
    return ExecutarComandoPawnCMD(playerid, nomeCmd, paramStr);
}

// ============================================================================
// DETECÇÃO DE CLIQUES NAS ABAS E BOTÕES
// ============================================================================

public OnPlayerClickTextDraw(playerid, Text:clickedid)
{
    if(g_DetranTabletAberto[playerid])
    {
        if(clickedid == Text:INVALID_TEXT_DRAW || clickedid == TD_DetranFechar)
        {
            FecharTabletDetran(playerid);
            return 1;
        }

        for(new i = 0; i < 4; i++)
        {
            if(clickedid == TD_DetranAba[i])
            {
                AtualizarAbaDetran(playerid, i);
                return 1;
            }
        }
    }

    #if defined Detran_OnPlayerClickTextDraw
        return Detran_OnPlayerClickTextDraw(playerid, clickedid);
    #else
        return 0;
    #endif
}
#if defined _ALS_OnPlayerClickTextDraw
    #undef OnPlayerClickTextDraw
#else
    #define _ALS_OnPlayerClickTextDraw
#endif
#define OnPlayerClickTextDraw Detran_OnPlayerClickTextDraw
#if defined Detran_OnPlayerClickTextDraw
    forward Detran_OnPlayerClickTextDraw(playerid, Text:clickedid);
#endif

public OnPlayerClickPlayerTextDraw(playerid, PlayerText:playertextid)
{
    if(g_DetranTabletAberto[playerid])
    {
        new botaoClicado = -1;
        for(new i = 0; i < 5; i++)
        {
            if(playertextid == PTD_DetranBotao[playerid][i])
            {
                botaoClicado = i;
                break;
            }
        }

        if(botaoClicado != -1)
        {
            switch(g_DetranAbaAtual[playerid])
            {
                case 0: // ABA EXPEDIENTE
                {
                    switch(botaoClicado)
                    {
                        case 0: ExecutarComandoPawnCMD(playerid, "batercartao");
                        case 1:
                        {
                            FecharTabletDetran(playerid);
                            ExecutarComandoPawnCMD(playerid, "servicos");
                        }
                        case 2:
                        {
                            FecharTabletDetran(playerid);
                            ShowPlayerDialog(playerid, DIALOG_DETRAN_PSERVICO, DIALOG_STYLE_INPUT,
                                "DETRAN - Localizar Cliente",
                                "{FFFFFF}Digite o {1E88E5}ID{FFFFFF} do cliente que deseja localizar no GPS:",
                                "Localizar", "Cancelar"
                            );
                        }
                        case 3:
                        {
                            FecharTabletDetran(playerid);
                            ShowPlayerDialog(playerid, DIALOG_DETRAN_ANG, DIALOG_STYLE_INPUT,
                                "DETRAN - Anuncio Oficial",
                                "{FFFFFF}Digite a mensagem que deseja anunciar para todo o servidor:",
                                "Anunciar", "Cancelar"
                            );
                        }
                    }
                }
                case 1: // ABA OFICINA
                {
                    switch(botaoClicado)
                    {
                        case 0: ExecutarCmdVeiculoDetran(playerid, "reparar");
                        case 1: ExecutarCmdVeiculoDetran(playerid, "abastecercarro");
                        case 2: ExecutarCmdVeiculoDetran(playerid, "blindar");
                        case 3:
                        {
                            FecharTabletDetran(playerid);
                            ExecutarComandoPawnCMD(playerid, "tunar");
                        }
                    }
                }
                case 2: // ABA GUINCHO
                {
                    switch(botaoClicado)
                    {
                        case 0: ExecutarComandoPawnCMD(playerid, "guinchar");
                        case 1: ExecutarCmdVeiculoDetran(playerid, "fixar");
                        case 2: ExecutarCmdVeiculoDetran(playerid, "desfixar");
                        case 3: ExecutarCmdVeiculoDetran(playerid, "refixar");
                        case 4: ExecutarCmdVeiculoDetran(playerid, "darrespawn");
                    }
                }
                case 3: // ABA UTILIDADES (Sem /pcr)
                {
                    switch(botaoClicado)
                    {
                        case 0: ExecutarComandoPawnCMD(playerid, "pmec");
                        case 1: ExecutarComandoPawnCMD(playerid, "dl");
                    }
                }
            }
            return 1;
        }
    }

    #if defined Detran_OnPlayerClickPlayerTD
        return Detran_OnPlayerClickPlayerTD(playerid, playertextid);
    #else
        return 0;
    #endif
}
#if defined _ALS_OnPlayerClickPlayerTD
    #undef OnPlayerClickPlayerTextDraw
#else
    #define _ALS_OnPlayerClickPlayerTD
#endif
#define OnPlayerClickPlayerTextDraw Detran_OnPlayerClickPlayerTD
#if defined Detran_OnPlayerClickPlayerTD
    forward Detran_OnPlayerClickPlayerTD(playerid, PlayerText:playertextid);
#endif

// ============================================================================
// RESPOSTA DOS DIÁLOGOS DE INPUT (/pservico e /ang)
// ============================================================================

public OnDialogResponse(playerid, dialogid, response, listitem, inputtext[])
{
    if(dialogid == DIALOG_DETRAN_PSERVICO)
    {
        if(response && strlen(inputtext) > 0)
        {
            ExecutarComandoPawnCMD(playerid, "pservico", inputtext);
        }
        return 1;
    }

    if(dialogid == DIALOG_DETRAN_ANG)
    {
        if(response && strlen(inputtext) > 0)
        {
            ExecutarComandoPawnCMD(playerid, "ang", inputtext);
        }
        return 1;
    }

    #if defined Detran_OnDialogResponse
        return Detran_OnDialogResponse(playerid, dialogid, response, listitem, inputtext);
    #else
        return 0;
    #endif
}
#if defined _ALS_OnDialogResponse
    #undef OnDialogResponse
#else
    #define _ALS_OnDialogResponse
#endif
#define OnDialogResponse Detran_OnDialogResponse
#if defined Detran_OnDialogResponse
    forward Detran_OnDialogResponse(playerid, dialogid, response, listitem, inputtext[]);
#endif

// ============================================================================
// COMANDOS PARA ABRIR / FECHAR O TABLET (PAWN.CMD)
// ============================================================================

CMD:detran(playerid, params[])
{
    if(PlayerInfo[playerid][pMembro] != 14 && PlayerInfo[playerid][pLider] != 14)
        return SendClientMessage(playerid, 0xE53935FF, "[DETRAN] Voce nao pertence ao DETRAN.");

    if(g_DetranTabletAberto[playerid])
        FecharTabletDetran(playerid);
    else
        AbrirTabletDetran(playerid);

    return 1;
}

CMD:tablet(playerid, params[])
{
    if(PlayerInfo[playerid][pMembro] != 14 && PlayerInfo[playerid][pLider] != 14)
        return SendClientMessage(playerid, 0xE53935FF, "[DETRAN] Voce nao pertence ao DETRAN.");

    if(g_DetranTabletAberto[playerid])
        FecharTabletDetran(playerid);
    else
        AbrirTabletDetran(playerid);

    return 1;
}

