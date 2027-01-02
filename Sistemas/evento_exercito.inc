/*
    Sistema de Evento: Invasão ao Cofre do Exército (Estilo One State)
    Comandos Admin: /iniciareventoexe | /parareventoexe
    Comandos Jogador: /arrombar (ou tecla Y)
*/

// ================= CONFIGURAÇÕES DO EVENTO =================
#define EV_COFRE_X          2772.9060
#define EV_COFRE_Y          -2437.6687
#define EV_COFRE_Z          13.6373

#define EV_PORTAO_X         2774.38110
#define EV_PORTAO_Y         -2493.96460
#define EV_PORTAO_Z_FECHADO 14.23780
#define EV_PORTAO_Z_ABERTO  8.23780

#define EV_MAX_MATERIAIS    200
#define EV_QTD_POR_ROUBO    20
#define EV_DISTANCIA_FUGA   350.0 // Distância para contabilizar o ponto
#define EV_TEMPO_PREPARO    300   // 5 minutos (300 segundos)
#define EV_TEMPO_EVENTO     600   // 10 minutos (600 segundos)

#define EV_PREMIO_BASE      10000 // $10.000 base por vencer
#define EV_BONUS_POR_MAT    1000  // +$1.000 por cada material saqueado pela org

#define MAX_ORGS_EVENTO     30
// ===========================================================

new EvExe_Status = 0; // 0 = Desativado | 1 = Preparação (5 min) | 2 = Em Andamento (10 min)
new EvExe_MateriaisRestantes = EV_MAX_MATERIAIS;
new EvExe_PontosOrg[MAX_ORGS_EVENTO];
new EvExe_ObjetoCofre = INVALID_OBJECT_ID;
new Text3D:EvExe_LabelCofre = Text3D:INVALID_3DTEXT_ID;
new EvExe_TimerGeral = -1;
new EvExe_TimerCheck = -1;
new Text:EvExe_TD_Aviso;

new bool:EvExe_CarregandoCofre[MAX_PLAYERS];

// ================= ORGANIZAÇÕES DO SEU SERVIDOR =================
stock IsPlayerFaccaoMafia(playerid)
{
    new org = GetPlayerOrgID(playerid);
    switch(org)
    {
        // Facções, Máfias e Mercenários da sua lista:
        case 5, 6, 8, 11, 15, 16, 18, 19, 20, 21, 22, 23, 24, 26: return 1;
    }
    return 0;
}

stock GetNomeOrgEvento(orgid)
{
    new nome[32];
    switch(orgid)
    {
        case 1:  format(nome, sizeof(nome), "Policia Militar");
        case 2:  format(nome, sizeof(nome), "BOPE");
        case 3:  format(nome, sizeof(nome), "Exercito");
        case 4:  format(nome, sizeof(nome), "Medicos");
        case 5:  format(nome, sizeof(nome), "Los Aztecas");
        case 6:  format(nome, sizeof(nome), "Taliban");
        case 7:  format(nome, sizeof(nome), "Governo");
        case 8:  format(nome, sizeof(nome), "Hitmans");
        case 9:  format(nome, sizeof(nome), "Rede Globo");
        case 10: format(nome, sizeof(nome), "Taxistas");
        case 11: format(nome, sizeof(nome), "PCC");
        case 12: format(nome, sizeof(nome), "Rota");
        case 13: format(nome, sizeof(nome), "GATE");
        case 14: format(nome, sizeof(nome), "DETRAN");
        case 15: format(nome, sizeof(nome), "Groove Street");
        case 16: format(nome, sizeof(nome), "Al'qaeda");
        case 17: format(nome, sizeof(nome), "Policia Civil");
        case 18: format(nome, sizeof(nome), "Ballas");
        case 19: format(nome, sizeof(nome), "Los Vagos");
        case 20: format(nome, sizeof(nome), "Mafia Yakuza");
        case 21: format(nome, sizeof(nome), "Sons Of Anarchy");
        case 22: format(nome, sizeof(nome), "Mafia CN");
        case 23: format(nome, sizeof(nome), "Comando Vermelho");
        case 24: format(nome, sizeof(nome), "Mayans");
        case 25: format(nome, sizeof(nome), "Policia Federal");
        case 26: format(nome, sizeof(nome), "Triads");
        default: format(nome, sizeof(nome), "Desconhecida");
    }
    return nome;
}

stock GetPlayerOrgID(playerid)
{
    if(PlayerInfo[playerid][pMembro] > 0) return PlayerInfo[playerid][pMembro];
    if(PlayerInfo[playerid][pLider] > 0) return PlayerInfo[playerid][pLider];
    return 0;
}

// ================= INICIALIZAÇÃO (TEXTDRAW) =================
stock EvExe_OnGameModeInit()
{
    EvExe_TD_Aviso = TextDrawCreate(320.000000, 380.000000, "~r~[INVASAO EXERCITO]~w~ Evento iniciado! Verifique o radar.");
    TextDrawAlignment(EvExe_TD_Aviso, 2);
    TextDrawBackgroundColor(EvExe_TD_Aviso, 255);
    TextDrawFont(EvExe_TD_Aviso, 1);
    TextDrawLetterSize(EvExe_TD_Aviso, 0.320000, 1.300000);
    TextDrawColor(EvExe_TD_Aviso, -1);
    TextDrawSetOutline(EvExe_TD_Aviso, 1);
    TextDrawSetProportional(EvExe_TD_Aviso, 1);
    TextDrawUseBox(EvExe_TD_Aviso, 1);
    TextDrawBoxColor(EvExe_TD_Aviso, 119);
    TextDrawTextSize(EvExe_TD_Aviso, 0.000000, 480.000000);
    return 1;
}

// ================= COMANDOS ADMINISTRATIVOS =================
CMD:iniciareventoexe(playerid, params[])
{
    if(PlayerInfo[playerid][pAdmin] < 3) return SendClientMessage(playerid, -1, "{FF0000}[ERRO] Você não tem permissão.");
    if(EvExe_Status != 0) return SendClientMessage(playerid, -1, "{FF0000}[ERRO] O evento do Exército já está em andamento.");

    EvExe_IniciarPreparacao();
    return 1;
}

CMD:parareventoexe(playerid, params[])
{
    if(PlayerInfo[playerid][pAdmin] < 3) return SendClientMessage(playerid, -1, "{FF0000}[ERRO] Você não tem permissão.");
    if(EvExe_Status == 0) return SendClientMessage(playerid, -1, "{FF0000}[ERRO] Nenhum evento do Exército está ativo.");

    EvExe_FinalizarEvento(true);
    SendClientMessageToAll(-1, "{FF0000}[EVENTO] Um administrador cancelou a invasão ao Exército.");
    return 1;
}

// ================= COMANDO / TECLA PARA PEGAR O COFRE =================
CMD:roubarcofre(playerid, params[])
{
    EvExe_TentarPegarCofre(playerid);
    return 1;
}

stock EvExe_OnPlayerKeyStateChange(playerid, newkeys)
{
    if(newkeys & KEY_YES)
    {
        if(IsPlayerInRangeOfPoint(playerid, 3.0, EV_COFRE_X, EV_COFRE_Y, EV_COFRE_Z))
        {
            EvExe_TentarPegarCofre(playerid);
        }
    }
    return 1;
}

stock EvExe_TentarPegarCofre(playerid)
{
    if(EvExe_Status != 2) return SendClientMessage(playerid, -1, "{FF0000}[EVENTO] O cofre ainda não está liberado para saque!");
    if(!IsPlayerFaccaoMafia(playerid)) return SendClientMessage(playerid, -1, "{FF0000}[EVENTO] Apenas membros de Facções ou Máfias podem saquear o cofre!");
    if(IsPlayerInAnyVehicle(playerid)) return SendClientMessage(playerid, -1, "{FF0000}[EVENTO] Saia do veículo para pegar o cofre!");
    if(EvExe_CarregandoCofre[playerid]) return SendClientMessage(playerid, -1, "{FF0000}[EVENTO] Você já está carregando uma caixa do cofre!");
    if(EvExe_MateriaisRestantes <= 0) return SendClientMessage(playerid, -1, "{FF0000}[EVENTO] O cofre já foi totalmente saqueado!");

    if(!IsPlayerInRangeOfPoint(playerid, 3.0, EV_COFRE_X, EV_COFRE_Y, EV_COFRE_Z))
        return SendClientMessage(playerid, -1, "{FF0000}[EVENTO] Você precisa estar próximo ao cofre do Exército.");

    EvExe_MateriaisRestantes -= EV_QTD_POR_ROUBO;
    if(EvExe_MateriaisRestantes < 0) EvExe_MateriaisRestantes = 0;
    EvExe_AtualizarLabel();

    EvExe_CarregandoCofre[playerid] = true;
    SetPlayerAttachedObject(playerid, 9, 2919, 1, -0.05, -0.22, 0.0, 0.0, 90.0, 0.0, 0.55, 0.55, 0.55);

    new nome[MAX_PLAYER_NAME], msg[144];
    GetPlayerName(playerid, nome, sizeof(nome));
    format(msg, sizeof(msg), "{FFA500}[INVASÃO EXÉRCITO] {FFFFFF}%s (%s) pegou %d materiais do cofre! Restam: {FFFF00}%d/%d", nome, GetNomeOrgEvento(GetPlayerOrgID(playerid)), EV_QTD_POR_ROUBO, EvExe_MateriaisRestantes, EV_MAX_MATERIAIS);
    SendClientMessageToAll(-1, msg);

    SendClientMessage(playerid, -1, "{00FF00}[DICA] Corra para longe da base (350m) pelo portão! Não entre na água ou perderá a carga.");
    return 1;
}

// ================= FLUXO DO EVENTO =================
stock EvExe_IniciarPreparacao()
{
    EvExe_Status = 1;
    EvExe_MateriaisRestantes = EV_MAX_MATERIAIS;
    for(new i = 0; i < MAX_ORGS_EVENTO; i++) EvExe_PontosOrg[i] = 0;
    for(new i = 0; i < MAX_PLAYERS; i++) EvExe_CarregandoCofre[i] = false;

    TextDrawSetString(EvExe_TD_Aviso, "~r~[INVASAO EXERCITO]~w~ Portoes abrem em 5 minutos! Preparem-se!");
    for(new i = 0; i < MAX_PLAYERS; i++)
    {
        if(IsPlayerConnected(i))
        {
            TextDrawShowForPlayer(i, EvExe_TD_Aviso);
            SetPlayerMapIcon(i, 98, EV_COFRE_X, EV_COFRE_Y, EV_COFRE_Z, 19, 0, MAPICON_GLOBAL);
        }
    }
    SetTimer("EvExe_EsconderTD", 8000, false);

    SendClientMessageToAll(-1, "====================================================================");
    SendClientMessageToAll(-1, "{FF0000}[INVASÃO AO EXÉRCITO] {FFFFFF}O evento começou! Posicionem-se!");
    SendClientMessageToAll(-1, "{FFFFFF}O portão da base será aberto em {FFFF00}5 minutos{FFFFFF}. Local marcado no radar!");
    SendClientMessageToAll(-1, "====================================================================");

    EvExe_TimerGeral = SetTimer("EvExe_LiberarInvasao", EV_TEMPO_PREPARO * 1000, false);
	if(EvExe_TimerCheck != -1) KillTimer(EvExe_TimerCheck);
    EvExe_TimerCheck = SetTimer("EvExe_ChecarJogadores", 1000, true);
}

forward EvExe_LiberarInvasao();
public EvExe_LiberarInvasao()
{
    if(EvExe_Status != 1) return 1;
    EvExe_Status = 2;

    // Abre o portão principal do Exército (portaoexercito)
    SetDynamicObjectPos(portaoexercito, 2619.6086, -2405.1840, 8.5805);
    MoveDynamicObject(portaoexercito, 2619.6086, -2405.1840, 8.5805, 3.0);
    for(new i = 0; i < MAX_PLAYERS; i++)
    {
        if(IsPlayerConnected(i)) Streamer_Update(i);
    }

    EvExe_ObjetoCofre = CreateDynamicObject(2332, EV_COFRE_X, EV_COFRE_Y, EV_COFRE_Z - 0.5, 0.0, 0.0, 90.4859);
    EvExe_LabelCofre = CreateDynamic3DTextLabel("Cofre Exército 200/200\nAperte Y ou /roubarcofre", 0xFFFF00FF, EV_COFRE_X, EV_COFRE_Y, EV_COFRE_Z + 0.5, 25.0);

    TextDrawSetString(EvExe_TD_Aviso, "~r~[INVASAO LIBERADA]~w~ Portao aberto! 10 minutos para saquear o cofre!");
    for(new i = 0; i < MAX_PLAYERS; i++)
    {
        if(IsPlayerConnected(i)) TextDrawShowForPlayer(i, EvExe_TD_Aviso);
    }
    SetTimer("EvExe_EsconderTD", 8000, false);

    SendClientMessageToAll(-1, "====================================================================");
    SendClientMessageToAll(-1, "{00FF00}[PORTÃO ABERTO] {FFFFFF}A invasão ao Exército foi liberada! Duração: {FFFF00}10 minutos{FFFFFF}.");
    SendClientMessageToAll(-1, "{FFFFFF}Saia da base com o cofre pelo portão para pontuar. Entrar na água devolve a carga!");
    SendClientMessageToAll(-1, "====================================================================");

    if(EvExe_TimerCheck != -1) KillTimer(EvExe_TimerCheck);
    EvExe_TimerCheck = SetTimer("EvExe_ChecarJogadores", 1000, true);
    EvExe_TimerGeral = SetTimer("EvExe_TempoEsgotado", EV_TEMPO_EVENTO * 1000, false);
    return 1;
}

forward EvExe_ChecarJogadores();
public EvExe_ChecarJogadores()
{
    if(EvExe_Status == 0) return 1;

    for(new i = 0; i < MAX_PLAYERS; i++)
    {
        if(!IsPlayerConnected(i)) continue;

        // Mantém o ícone no radar ativo mesmo para quem logou no meio do evento
        SetPlayerMapIcon(i, 98, EV_COFRE_X, EV_COFRE_Y, EV_COFRE_Z, 19, 0, MAPICON_GLOBAL);

        if(EvExe_Status != 2 || !EvExe_CarregandoCofre[i]) continue;

        new anim = GetPlayerAnimationIndex(i);
        new Float:x, Float:y, Float:z;
        GetPlayerPos(i, x, y, z);

        if(anim == 1538 || anim == 1539 || anim == 1543 || z < 0.2)
        {
            EvExe_DevolverCofre(i, "entrou na água");
            continue;
        }

        if(!IsPlayerInRangeOfPoint(i, EV_DISTANCIA_FUGA, EV_COFRE_X, EV_COFRE_Y, EV_COFRE_Z))
        {
            new org = GetPlayerOrgID(i);
            EvExe_CarregandoCofre[i] = false;
            RemovePlayerAttachedObject(i, 9);

            if(org > 0 && org < MAX_ORGS_EVENTO)
            {
                EvExe_PontosOrg[org] += EV_QTD_POR_ROUBO;
            }

            new nome[MAX_PLAYER_NAME], msg[144];
            GetPlayerName(i, nome, sizeof(nome));
            format(msg, sizeof(msg), "{00FF00}[PONTO CONFIRMADO] {FFFFFF}%s (%s) fugiu com sucesso e garantiu {FFFF00}+%d materiais{FFFFFF}!", nome, GetNomeOrgEvento(org), EV_QTD_POR_ROUBO);
            SendClientMessageToAll(-1, msg);

            if(EvExe_MateriaisRestantes <= 0 && !EvExe_AlguemCarregando())
            {
                EvExe_FinalizarEvento(false);
                return 1;
            }
        }
    }
    return 1;
}


forward EvExe_TempoEsgotado();
public EvExe_TempoEsgotado()
{
    if(EvExe_Status == 2)
    {
        EvExe_FinalizarEvento(false);
    }
    return 1;
}

stock EvExe_FinalizarEvento(bool:cancelado)
{
    if(EvExe_TimerGeral != -1) { KillTimer(EvExe_TimerGeral); EvExe_TimerGeral = -1; }
    if(EvExe_TimerCheck != -1) { KillTimer(EvExe_TimerCheck); EvExe_TimerCheck = -1; }
    EvExe_Status = 0;

    // Fecha o portão do Exército imediatamente
    SetDynamicObjectPos(portaoexercito, 2619.6086, -2405.1840, 16.5805);
    MoveDynamicObject(portaoexercito, 2619.6086, -2405.1840, 16.5805, 3.0);



    if(IsValidDynamicObject(EvExe_ObjetoCofre)) DestroyDynamicObject(EvExe_ObjetoCofre);
    if(IsValidDynamic3DTextLabel(EvExe_LabelCofre)) DestroyDynamic3DTextLabel(EvExe_LabelCofre);
    EvExe_ObjetoCofre = INVALID_OBJECT_ID;
    EvExe_LabelCofre = Text3D:INVALID_3DTEXT_ID;

    for(new i = 0; i < MAX_PLAYERS; i++)
    {
        if(IsPlayerConnected(i))
        {
            RemovePlayerMapIcon(i, 98);
            Streamer_Update(i); // Atualiza o fechamento do portão imediatamente
            if(EvExe_CarregandoCofre[i])
            {
                EvExe_CarregandoCofre[i] = false;
                RemovePlayerAttachedObject(i, 9);
            }
        }
    }

    if(cancelado) return 1;

    // Soma o total roubado por TODAS as facções e máfias juntas
    new totalRoubado = 0;
    for(new org = 1; org < MAX_ORGS_EVENTO; org++)
    {
        totalRoubado += EvExe_PontosOrg[org];
    }

    new metaVitoria = EV_MAX_MATERIAIS / 2; // 100 materiais (50%)

    SendClientMessageToAll(-1, "====================================================================");
    if(totalRoubado > metaVitoria)
    {
        // VITÓRIA DOS FACCIONADOS (Mais de 50% roubado)
        SendClientMessageToAll(-1, "{00FF00}[EVENTO FINALIZADO] {FFFFFF}Os Faccionados venceram o evento do Cofre do Exército com mais materiais roubados!");

        // Monta o placar detalhado das organizações que pontuaram
        new placar[256], item[64];
        format(placar, sizeof(placar), "{FFFF00}Materiais %d/%d", totalRoubado, EV_MAX_MATERIAIS);

        for(new org = 1; org < MAX_ORGS_EVENTO; org++)
        {
            if(EvExe_PontosOrg[org] > 0)
            {
                format(item, sizeof(item), " - %s: %d", GetNomeOrgEvento(org), EvExe_PontosOrg[org]);
                strcat(placar, item);
            }
        }
                // Exibe o placar linha por linha para não estourar o limite de 144 caracteres do SA-MP
        new msgPlacar[128];
        format(msgPlacar, sizeof(msgPlacar), "{FFFF00}Materiais Roubados: %d/%d", totalRoubado, EV_MAX_MATERIAIS);
        SendClientMessageToAll(-1, msgPlacar);

        for(new org = 1; org < MAX_ORGS_EVENTO; org++)
        {
            if(EvExe_PontosOrg[org] > 0)
            {
                format(msgPlacar, sizeof(msgPlacar), "{FFFFFF}- %s: {FFFF00}%d materiais", GetNomeOrgEvento(org), EvExe_PontosOrg[org]);
                SendClientMessageToAll(-1, msgPlacar);
            }
        }

        // Entrega $10.000 base + $1.000 por material roubado aos membros online das orgs que pontuaram
        for(new i = 0; i < MAX_PLAYERS; i++)
        {
            if(!IsPlayerConnected(i)) continue;
            new org = GetPlayerOrgID(i);

            if(org > 0 && org < MAX_ORGS_EVENTO && EvExe_PontosOrg[org] > 0)
            {
                new bonus = EvExe_PontosOrg[org] * EV_BONUS_POR_MAT;
                new premioTotal = EV_PREMIO_BASE + bonus;

                GivePlayerMoney(i, premioTotal); // Troque se usar função própria de dinheiro

                new msgPremio[144];
                format(msgPremio, sizeof(msgPremio), "{00FF00}[RECOMPENSA] {FFFFFF}Sua facção saqueou %d materiais! Você ganhou {00FF00}$%d {FFFFFF}($10.000 + $%d de bônus)!", EvExe_PontosOrg[org], premioTotal, bonus);
                SendClientMessage(i, -1, msgPremio);
            }
        }
    }
    else
    {
        // VITÓRIA DO EXÉRCITO (Manteve 50% ou mais dos materiais)
        new matsExercito = EV_MAX_MATERIAIS - totalRoubado;
        new msgExe[144];
        format(msgExe, sizeof(msgExe), "{00BFFF}[EVENTO FINALIZADO] {FFFFFF}O Exército venceu e protegeu o cofre mantendo {FFFF00}%d/%d {FFFFFF}materiais!", matsExercito, EV_MAX_MATERIAIS);
        SendClientMessageToAll(-1, msgExe);

        // Entrega $10.000 para cada membro online do Exército (ID 3)
        for(new i = 0; i < MAX_PLAYERS; i++)
        {
            if(IsPlayerConnected(i) && GetPlayerOrgID(i) == 3)
            {
                GivePlayerMoney(i, EV_PREMIO_BASE);
                SendClientMessage(i, -1, "{00BFFF}[RECOMPENSA] {FFFFFF}Você recebeu {00FF00}$10.000 {FFFFFF}por defender o Cofre do Exército com sucesso!");
            }
        }
    }
    SendClientMessageToAll(-1, "{FFFFFF}O portão da base militar foi fechado novamente.");
    SendClientMessageToAll(-1, "====================================================================");
    return 1;
}

// ================= PROTEÇÕES E CALLBACKS DE JOGADOR =================
stock EvExe_DevolverCofre(playerid, const motivo[])
{
    if(!EvExe_CarregandoCofre[playerid]) return 0;

    EvExe_CarregandoCofre[playerid] = false;
    RemovePlayerAttachedObject(playerid, 9);

    EvExe_MateriaisRestantes += EV_QTD_POR_ROUBO;
    if(EvExe_MateriaisRestantes > EV_MAX_MATERIAIS) EvExe_MateriaisRestantes = EV_MAX_MATERIAIS;
    EvExe_AtualizarLabel();

    new nome[MAX_PLAYER_NAME], msg[144];
    GetPlayerName(playerid, nome, sizeof(nome));
    format(msg, sizeof(msg), "{FF6347}[COFRE DEVOLVIDO] {FFFFFF}%s %s e perdeu a carga! Cofre agora: {FFFF00}%d/%d", nome, motivo, EvExe_MateriaisRestantes, EV_MAX_MATERIAIS);
    SendClientMessageToAll(-1, msg);
    return 1;
}

stock EvExe_OnPlayerStateChange(playerid, newstate)
{
    if(newstate == PLAYER_STATE_DRIVER && EvExe_CarregandoCofre[playerid])
    {
        RemovePlayerFromVehicle(playerid);
        SendClientMessage(playerid, -1, "{FF0000}[EVENTO] Você não pode dirigir carregando o cofre! Entre de carona (G) ou corra a pé.");
    }
    return 1;
}

stock EvExe_OnPlayerDeath(playerid)
{
    if(EvExe_CarregandoCofre[playerid])
    {
        EvExe_DevolverCofre(playerid, "morreu");
    }
    return 1;
}

stock EvExe_OnPlayerDisconnect(playerid)
{
    if(EvExe_CarregandoCofre[playerid])
    {
        EvExe_DevolverCofre(playerid, "desconectou");
    }
    return 1;
}

// ================= AUXILIARES =================
stock EvExe_AtualizarLabel()
{
    if(!IsValidDynamic3DTextLabel(EvExe_LabelCofre)) return 0;
    new str[128];
    format(str, sizeof(str), "Cofre Exército %d/%d\nAperte Y ou /arrombar", EvExe_MateriaisRestantes, EV_MAX_MATERIAIS);
    UpdateDynamic3DTextLabelText(EvExe_LabelCofre, 0xFFFF00FF, str);
    return 1;
}

stock EvExe_AlguemCarregando()
{
    for(new i = 0; i < MAX_PLAYERS; i++)
    {
        if(IsPlayerConnected(i) && EvExe_CarregandoCofre[i]) return 1;
    }
    return 0;
}

forward EvExe_EsconderTD();
public EvExe_EsconderTD()
{
    for(new i = 0; i < MAX_PLAYERS; i++)
    {
        if(IsPlayerConnected(i)) TextDrawHideForPlayer(i, EvExe_TD_Aviso);
    }
    return 1;
}
