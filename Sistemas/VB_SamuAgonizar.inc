/*
    Sistema de Agonia (1 Minuto) + Chamado SAMU (Org 4) + Reanimacao
    Virtual Boost Roleplay
*/

#if defined _VB_SAMU_AGONIZAR_INCLUDED
    #endinput
#endif
#define _VB_SAMU_AGONIZAR_INCLUDED

#define ORG_SAMU_ID             4
#define TEMPO_AGONIA_SEGUNDOS   120
#define HOSPITAL_PORTA_X        1177.2600
#define HOSPITAL_PORTA_Y        -1323.8200
#define HOSPITAL_PORTA_Z        14.0700
#define HOSPITAL_PORTA_ANG      270.0000
#define VALOR_CONSULTA_MEDICA   400


// Variaveis de Controle
new bool:g_PlayerAgonizando[MAX_PLAYERS];
new g_TempoAgoniaRestante[MAX_PLAYERS];
new g_TimerAgonia[MAX_PLAYERS];
new bool:g_ChamadoSamuAtivo[MAX_PLAYERS];
new g_MedicoAtendendo[MAX_PLAYERS];
new g_PacienteDoMedico[MAX_PLAYERS];
new bool:g_ReanimandoAlguem[MAX_PLAYERS];
new g_TimerReanimar[MAX_PLAYERS];
forward VB_ConcluirReanimacao(medicoid, targetid);
new Text3D:g_LabelFerido[MAX_PLAYERS];
new Float:g_AgoniaPosX[MAX_PLAYERS];
new Float:g_AgoniaPosY[MAX_PLAYERS];
new Float:g_AgoniaPosZ[MAX_PLAYERS];
new Float:g_AgoniaPosA[MAX_PLAYERS];
new g_AgoniaInt[MAX_PLAYERS];
new g_AgoniaVW[MAX_PLAYERS];


// PlayerTextDraws (Canto Inferior Esquerdo - Criadas sob demanda)
new PlayerText:p_TDFeridoBg[MAX_PLAYERS];
new PlayerText:p_TDFeridoTitulo[MAX_PLAYERS];
new PlayerText:p_TDFeridoTempo[MAX_PLAYERS];
new PlayerText:p_TDFeridoDica[MAX_PLAYERS];

forward VB_ContagemAgonia(playerid);

// =========================================================================
// VERIFICACAO DE EVENTOS / ARENAS
// =========================================================================
stock bool:VB_EstaEmEventoOuArena(playerid)
{
    if(NaPorraDoEvento[playerid]) return true;
    if(TDM[playerid] == 1) return true;
    if(emduelo[playerid] == 1) return true;
    if(TaNoQuarentena[playerid] == 1) return true;
    if(TanoWarZone[playerid] == 1) return true;
    if(TanoEventoJogosVorazes[playerid] == 1) return true;
    if(PlayerInfo[playerid][pTiroteio] > 0) return true;
    if(PlayerInfo[playerid][pJailed] > 0) return true;
    return false;
}

// =========================================================================
// TEXTDRAWS (CANTO INFERIOR ESQUERDO)
// =========================================================================
stock VB_ResetarVarsTDFerido(playerid)
{
    p_TDFeridoBg[playerid] = PlayerText:INVALID_TEXT_DRAW;
    p_TDFeridoTitulo[playerid] = PlayerText:INVALID_TEXT_DRAW;
    p_TDFeridoTempo[playerid] = PlayerText:INVALID_TEXT_DRAW;
    p_TDFeridoDica[playerid] = PlayerText:INVALID_TEXT_DRAW;
}

stock VB_MostrarTDFerido(playerid)
{
    VB_EsconderTDFerido(playerid);

    p_TDFeridoBg[playerid] = CreatePlayerTextDraw(playerid, 25.000000, 285.000000, "_");
    PlayerTextDrawFont(playerid, p_TDFeridoBg[playerid], 1);
    PlayerTextDrawLetterSize(playerid, p_TDFeridoBg[playerid], 0.500000, 5.200000);
    PlayerTextDrawUseBox(playerid, p_TDFeridoBg[playerid], 1);
    PlayerTextDrawBoxColor(playerid, p_TDFeridoBg[playerid], 0x12141CDD);
    PlayerTextDrawTextSize(playerid, p_TDFeridoBg[playerid], 155.000000, 0.000000);

    p_TDFeridoTitulo[playerid] = CreatePlayerTextDraw(playerid, 30.000000, 288.000000, "~r~Voce esta ferido!");
    PlayerTextDrawFont(playerid, p_TDFeridoTitulo[playerid], 2);
    PlayerTextDrawLetterSize(playerid, p_TDFeridoTitulo[playerid], 0.250000, 1.200000);
    PlayerTextDrawColor(playerid, p_TDFeridoTitulo[playerid], -1);
    PlayerTextDrawSetShadow(playerid, p_TDFeridoTitulo[playerid], 1);

    p_TDFeridoTempo[playerid] = CreatePlayerTextDraw(playerid, 30.000000, 303.000000, "~w~Tempo restante: ~y~01:00");
    PlayerTextDrawFont(playerid, p_TDFeridoTempo[playerid], 1);
    PlayerTextDrawLetterSize(playerid, p_TDFeridoTempo[playerid], 0.230000, 1.150000);
    PlayerTextDrawColor(playerid, p_TDFeridoTempo[playerid], -1);
    PlayerTextDrawSetShadow(playerid, p_TDFeridoTempo[playerid], 1);

    p_TDFeridoDica[playerid] = CreatePlayerTextDraw(playerid, 30.000000, 318.000000, "~w~Digite ~g~/socorro ~w~para chamar o SAMU");
    PlayerTextDrawFont(playerid, p_TDFeridoDica[playerid], 1);
    PlayerTextDrawLetterSize(playerid, p_TDFeridoDica[playerid], 0.200000, 1.050000);
    PlayerTextDrawColor(playerid, p_TDFeridoDica[playerid], -1);
    PlayerTextDrawSetShadow(playerid, p_TDFeridoDica[playerid], 1);

    PlayerTextDrawShow(playerid, p_TDFeridoBg[playerid]);
    PlayerTextDrawShow(playerid, p_TDFeridoTitulo[playerid]);
    PlayerTextDrawShow(playerid, p_TDFeridoTempo[playerid]);
    PlayerTextDrawShow(playerid, p_TDFeridoDica[playerid]);
}

stock VB_AtualizarTempoTDFerido(playerid, segundos)
{
    if(p_TDFeridoTempo[playerid] == PlayerText:INVALID_TEXT_DRAW) return 0;

    new min = segundos / 60;
    new seg = segundos % 60;
    new str[64];
    format(str, sizeof(str), "~w~Tempo restante: ~y~%02d:%02d", min, seg);
    PlayerTextDrawSetString(playerid, p_TDFeridoTempo[playerid], str);
    return 1;
}

stock VB_EsconderTDFerido(playerid)
{
    if(p_TDFeridoBg[playerid] != PlayerText:INVALID_TEXT_DRAW) PlayerTextDrawDestroy(playerid, p_TDFeridoBg[playerid]);
    if(p_TDFeridoTitulo[playerid] != PlayerText:INVALID_TEXT_DRAW) PlayerTextDrawDestroy(playerid, p_TDFeridoTitulo[playerid]);
    if(p_TDFeridoTempo[playerid] != PlayerText:INVALID_TEXT_DRAW) PlayerTextDrawDestroy(playerid, p_TDFeridoTempo[playerid]);
    if(p_TDFeridoDica[playerid] != PlayerText:INVALID_TEXT_DRAW) PlayerTextDrawDestroy(playerid, p_TDFeridoDica[playerid]);
    VB_ResetarVarsTDFerido(playerid);
}

// =========================================================================
// LOGICA PRINCIPAL DA AGONIA
// =========================================================================
stock VB_IniciarAgonia(playerid)
{
    if(g_PlayerAgonizando[playerid]) return 0;

    if(IsPlayerInAnyVehicle(playerid))
    {
        RemovePlayerFromVehicle(playerid);
    }

    g_PlayerAgonizando[playerid] = true;
    g_TempoAgoniaRestante[playerid] = TEMPO_AGONIA_SEGUNDOS;
    g_ChamadoSamuAtivo[playerid] = false;
    g_MedicoAtendendo[playerid] = INVALID_PLAYER_ID;

    SetPlayerHealth(playerid, 15.0);
    TogglePlayerControllable(playerid, 0);
    ApplyAnimation(playerid, "CRACK", "crckdeth2", 4.1, 1, 0, 0, 1, 0, 1);

    new Float:x, Float:y, Float:z;
    GetPlayerPos(playerid, x, y, z);
	
	g_AgoniaPosX[playerid] = x;
    g_AgoniaPosY[playerid] = y;
    g_AgoniaPosZ[playerid] = z;
    GetPlayerFacingAngle(playerid, g_AgoniaPosA[playerid]);
    g_AgoniaInt[playerid] = GetPlayerInterior(playerid);
    g_AgoniaVW[playerid] = GetPlayerVirtualWorld(playerid);

    if(g_LabelFerido[playerid] != Text3D:INVALID_3DTEXT_ID)
    {
        DestroyDynamic3DTextLabel(g_LabelFerido[playerid]);
    }
    g_LabelFerido[playerid] = CreateDynamic3DTextLabel("{FF5252}[JOGADOR FERIDO]\n{FFFFFF}Aguardando atendimento do SAMU", -1, x, y, z + 0.3, 15.0);

    VB_MostrarTDFerido(playerid);

    if(g_TimerAgonia[playerid] != -1) KillTimer(g_TimerAgonia[playerid]);
    g_TimerAgonia[playerid] = SetTimerEx("VB_ContagemAgonia", 1000, true, "d", playerid);

    SendClientMessage(playerid, 0xFF5252FF, "[FERIDO] {FFFFFF}Voce esta gravemente ferido! Digite {4CAF50}/socorro {FFFFFF}para chamar o SAMU.");
    return 1;
}

stock VB_LimparEstadoAgonia(playerid)
{
    g_PlayerAgonizando[playerid] = false;
    g_TempoAgoniaRestante[playerid] = 0;
    g_ChamadoSamuAtivo[playerid] = false;

    if(g_TimerAgonia[playerid] != -1)
    {
        KillTimer(g_TimerAgonia[playerid]);
        g_TimerAgonia[playerid] = -1;
    }

    if(g_LabelFerido[playerid] != Text3D:INVALID_3DTEXT_ID)
    {
        DestroyDynamic3DTextLabel(g_LabelFerido[playerid]);
        g_LabelFerido[playerid] = Text3D:INVALID_3DTEXT_ID;
    }

    new med = g_MedicoAtendendo[playerid];
    if(med != INVALID_PLAYER_ID && IsPlayerConnected(med))
    {
        if(g_PacienteDoMedico[med] == playerid)
        {
            g_PacienteDoMedico[med] = INVALID_PLAYER_ID;
            DisablePlayerCheckpoint(med);
        }
    }
    g_MedicoAtendendo[playerid] = INVALID_PLAYER_ID;

    VB_EsconderTDFerido(playerid);
}


stock VB_EncaminharHospital(playerid, bool:finalizado = false)
{
    if(!IsPlayerConnected(playerid) || !g_PlayerAgonizando[playerid])
        return 0;

    VB_LimparEstadoAgonia(playerid);

    TogglePlayerControllable(playerid, 1);
    ClearAnimations(playerid, 1);

    if(PlayerInfo[playerid][pSkin] > 0)
    {
        SetPlayerSkin(playerid, PlayerInfo[playerid][pSkin]);
    }

    SetPlayerHealth(playerid, 100.0);
    SetPlayerArmour(playerid, 0.0);

    ResetPlayerWeaponsEx(playerid);

    GivePlayerMoneyEx(playerid, -VALOR_CONSULTA_MEDICA);

    SetarHospital[playerid] = 1;
    RemoverUltimaPosicao(playerid);
    SetarHospital[playerid] = 0;

    SetPlayerInterior(playerid, 0);
    SetPlayerVirtualWorld(playerid, 0);

    SetPlayerPos(playerid, HOSPITAL_PORTA_X, HOSPITAL_PORTA_Y, HOSPITAL_PORTA_Z);
    SetPlayerFacingAngle(playerid, HOSPITAL_PORTA_ANG);
    SetCameraBehindPlayer(playerid);

    if(finalizado)
    {
        SendClientMessage(playerid, 0xFF5252FF,
            "[SAMU] {FFFFFF}Voce foi finalizado enquanto estava ferido! Foi encaminhado ao hospital e pagou {4CAF50}$400{FFFFFF}.");
    }
    else
    {
        SendClientMessage(playerid, 0xFF5252FF,
            "[SAMU] {FFFFFF}O tempo de socorro acabou! Voce foi encaminhado ao hospital e pagou {4CAF50}$400{FFFFFF}.");
    }

    return 1;
}



public VB_ContagemAgonia(playerid)
{
    if(!IsPlayerConnected(playerid) || !g_PlayerAgonizando[playerid])
    {
        VB_LimparEstadoAgonia(playerid);
        return 0;
    }

    SetPlayerHealth(playerid, 15.0);
    ApplyAnimation(playerid, "CRACK", "crckdeth2", 4.1, 1, 0, 0, 1, 0, 1);

    g_TempoAgoniaRestante[playerid]--;
    VB_AtualizarTempoTDFerido(playerid, g_TempoAgoniaRestante[playerid]);

    new med = g_MedicoAtendendo[playerid];
    if(med != INVALID_PLAYER_ID && IsPlayerConnected(med) && g_PacienteDoMedico[med] == playerid)
    {
        new Float:px, Float:py, Float:pz;
        GetPlayerPos(playerid, px, py, pz);
        SetPlayerCheckpoint(med, px, py, pz, 3.0);
    }

    if(g_TempoAgoniaRestante[playerid] <= 0)
	{
		VB_EncaminharHospital(playerid);
		return 0;
	}
    return 1;
}

// =========================================================================
// COMANDOS (PACIENTE E SAMU ORG 4)
// =========================================================================
CMD:socorro(playerid, params[])
{
    if(!g_PlayerAgonizando[playerid])
        return SendClientMessage(playerid, 0xFF5252FF, "[ERRO] Voce nao esta ferido no momento.");

    if(g_ChamadoSamuAtivo[playerid])
        return SendClientMessage(playerid, 0xFFEB3BFF, "[SAMU] Voce ja enviou um pedido de socorro! Aguarde uma ambulancia.");

    g_ChamadoSamuAtivo[playerid] = true;

    new medicosOnline = 0;
    new msg[160];
    format(msg, sizeof(msg), "{FF5252}[EMERGENCIA SAMU] {FFFFFF}O cidadao {FFEB3B}%s (ID: %d) {FFFFFF}precisa de socorro! Digite {4CAF50}/aceitarsamu %d", PlayerName(playerid), playerid, playerid);

    foreach(new i : Player)
    {
        if(PlayerInfo[i][pMembro] == ORG_SAMU_ID || PlayerInfo[i][pLider] == ORG_SAMU_ID)
        {
            SendClientMessage(i, -1, msg);
            medicosOnline++;
        }
    }

    if(medicosOnline == 0)
        SendClientMessage(playerid, 0xFF9800FF, "[SAMU] Nenhum socorrista do SAMU esta disponivel no momento.");
    else
        SendClientMessage(playerid, 0x4CAF50FF, "[SAMU] Seu pedido de emergencia foi enviado para todas as unidades do SAMU!");

    return 1;
}

CMD:aceitarsamu(playerid, params[])
{
    if(PlayerInfo[playerid][pMembro] != ORG_SAMU_ID && PlayerInfo[playerid][pLider] != ORG_SAMU_ID)
        return SendClientMessage(playerid, 0xFF5252FF, "[ERRO] Apenas membros do SAMU podem usar este comando.");

    new targetid;
    if(sscanf(params, "u", targetid))
        return SendClientMessage(playerid, 0xFFEB3BFF, "[USO] /aceitarsamu [ID do Paciente]");

    if(!IsPlayerConnected(targetid) || !g_PlayerAgonizando[targetid])
        return SendClientMessage(playerid, 0xFF5252FF, "[ERRO] Este jogador nao esta ferido ou desconectou.");

    if(!g_ChamadoSamuAtivo[targetid])
        return SendClientMessage(playerid, 0xFF5252FF, "[ERRO] Este jogador ainda nao solicitou socorro.");

    if(g_MedicoAtendendo[targetid] != INVALID_PLAYER_ID)
        return SendClientMessage(playerid, 0xFF5252FF, "[SAMU] Essa emergencia ja foi atendida!");

    g_MedicoAtendendo[targetid] = playerid;
    g_PacienteDoMedico[playerid] = targetid;

    new Float:px, Float:py, Float:pz;
    GetPlayerPos(targetid, px, py, pz);
    SetPlayerCheckpoint(playerid, px, py, pz, 3.0);

    new msg[144];
    format(msg, sizeof(msg), "{4CAF50}[SAMU] {FFFFFF}Voce aceitou o chamado de {FFEB3B}%s (ID: %d){FFFFFF}. Siga o ponto vermelho no GPS!", PlayerName(targetid), targetid);
    SendClientMessage(playerid, -1, msg);

    format(msg, sizeof(msg), "{4CAF50}[SAMU] {FFFFFF}O socorrista {FFEB3B}%s {FFFFFF}aceitou seu chamado e esta a caminho!", PlayerName(playerid));
    SendClientMessage(targetid, -1, msg);
    return 1;
}

CMD:reanimar(playerid, params[])
{
    if(PlayerInfo[playerid][pMembro] != ORG_SAMU_ID && PlayerInfo[playerid][pLider] != ORG_SAMU_ID)
        return SendClientMessage(playerid, 0xFF5252FF, "[ERRO] Apenas membros do SAMU podem usar este comando.");

    if(g_ReanimandoAlguem[playerid])
        return SendClientMessage(playerid, 0xFFEB3BFF, "[SAMU] Voce ja esta realizando uma reanimacao! Aguarde concluir.");

    new targetid;
    if(sscanf(params, "u", targetid))
        return SendClientMessage(playerid, 0xFFEB3BFF, "[USO] /reanimar [ID do Paciente]");

    if(!IsPlayerConnected(targetid) || !g_PlayerAgonizando[targetid])
        return SendClientMessage(playerid, 0xFF5252FF, "[ERRO] Este jogador nao esta ferido.");

    new Float:px, Float:py, Float:pz;
    GetPlayerPos(targetid, px, py, pz);
    if(!IsPlayerInRangeOfPoint(playerid, 3.0, px, py, pz))
        return SendClientMessage(playerid, 0xFF5252FF, "[ERRO] Chegue mais perto do paciente para reanima-lo!");

    // Trava o medico na animacao abaixado fazendo CPR por 10 segundos
    g_ReanimandoAlguem[playerid] = true;
    TogglePlayerControllable(playerid, 0);
	ApplyAnimation(playerid, "MEDIC", "CPR", 4.1, 1, 0, 0, 0, 0, 1);
	ApplyAnimation(playerid, "MEDIC", "CPR", 4.1, 1, 0, 0, 0, 0, 1);

    // Pausa a contagem regressiva de morte do paciente enquanto esta sendo atendido
    if(g_TimerAgonia[targetid] != -1)
    {
        KillTimer(g_TimerAgonia[targetid]);
        g_TimerAgonia[targetid] = -1;
    }

    GameTextForPlayer(playerid, "~g~REANIMANDO PACIENTE...~n~~w~AGUARDE 10 SEGUNDOS", 10000, 3);
    GameTextForPlayer(targetid, "~g~RECEBENDO PRIMEIROS SOCORROS...~n~~w~AGUARDE 10 SEGUNDOS", 10000, 3);

    SendClientMessage(playerid, 0x1E88E5FF, "[SAMU] Voce iniciou os procedimentos de reanimacao. Aguarde 10 segundos...");
    SendClientMessage(targetid, 0x1E88E5FF, "[SAMU] O socorrista iniciou sua reanimacao. Aguarde 10 segundos...");

    g_TimerReanimar[playerid] = SetTimerEx("VB_ConcluirReanimacao", 10000, false, "dd", playerid, targetid);
    return 1;
}

CMD:admreanimar(playerid, params[])
{
    if(PlayerInfo[playerid][pAdmin] < 4)
        return SendClientMessage(playerid, 0xFF5252FF, "[ERRO] Apenas administradores podem usar este comando.");

    new targetid;
    if(sscanf(params, "u", targetid))
        return SendClientMessage(playerid, 0xFFEB3BFF, "[USO] /admreanimar [ID ou Nome do Jogador]");

    if(!IsPlayerConnected(targetid))
        return SendClientMessage(playerid, 0xFF5252FF, "[ERRO] Jogador nao conectado.");

    if(!g_PlayerAgonizando[targetid])
        return SendClientMessage(playerid, 0xFF5252FF, "[ERRO] Este jogador nao esta ferido/agonizando.");

    // Limpa label do chao, timers, TextDraws e reseta o estado de agonia
    VB_LimparEstadoAgonia(targetid);

    // Destrava o jogador, limpa a animacao e restaura 50% de vida
    TogglePlayerControllable(targetid, 1);
    ClearAnimations(targetid, 1);
    SetPlayerHealth(targetid, 50.0);

    // Avisos na tela e no chat
    new str[128];
    GameTextForPlayer(targetid, "~g~REANIMADO POR UM ADMIN!", 4000, 3);

    format(str, sizeof(str), "[ADMIN] Voce reanimou %s (ID: %d) com 50%% de vida.", PlayerName(targetid), targetid);
    SendClientMessage(playerid, 0x00E676FF, str);

    format(str, sizeof(str), "[ADMIN] O administrador %s reanimou voce!", PlayerName(playerid));
    SendClientMessage(targetid, 0x00E676FF, str);

    return 1;
}


public VB_ConcluirReanimacao(medicoid, targetid)
{
    g_TimerReanimar[medicoid] = -1;
    g_ReanimandoAlguem[medicoid] = false;

    if(IsPlayerConnected(medicoid))
    {
        TogglePlayerControllable(medicoid, 1);
        ClearAnimations(medicoid, 1);
    }

    if(!IsPlayerConnected(targetid) || !g_PlayerAgonizando[targetid])
    {
        if(IsPlayerConnected(medicoid))
            SendClientMessage(medicoid, 0xFF5252FF, "[SAMU] O paciente desconectou antes de concluir o atendimento.");
        return 0;
    }

    VB_LimparEstadoAgonia(targetid);

    TogglePlayerControllable(targetid, 1);
    ClearAnimations(targetid, 1);
    SetPlayerHealth(targetid, 50.0);

    // Deposita $250 na conta bancaria do medico
    PlayerInfo[medicoid][pConta] += 250;

    new msg[144];
    format(msg, sizeof(msg), "{4CAF50}[SAMU] {FFFFFF}Voce reanimou o cidadao {FFEB3B}%s {FFFFFF}e recebeu {4CAF50}$250 {FFFFFF}na sua conta pelo trabalho!", PlayerName(targetid));
    SendClientMessage(medicoid, -1, msg);

    format(msg, sizeof(msg), "{4CAF50}[SAMU] {FFFFFF}Voce foi reanimado pelo socorrista {FFEB3B}%s{FFFFFF}!", PlayerName(medicoid));
    SendClientMessage(targetid, -1, msg);
    return 1;
}

// =========================================================================
// HOOKS AUTOMATICOS
// =========================================================================
public OnPlayerConnect(playerid)
{
    g_PlayerAgonizando[playerid] = false;
    g_TempoAgoniaRestante[playerid] = 0;
    g_TimerAgonia[playerid] = -1;
    g_ChamadoSamuAtivo[playerid] = false;
    g_MedicoAtendendo[playerid] = INVALID_PLAYER_ID;
    g_PacienteDoMedico[playerid] = INVALID_PLAYER_ID;
    g_LabelFerido[playerid] = Text3D:INVALID_3DTEXT_ID;
    VB_ResetarVarsTDFerido(playerid);
	ApplyAnimation(playerid, "MEDIC", "null", 4.1, 0, 0, 0, 0, 0, 1);
	ApplyAnimation(playerid, "CRACK", "null", 4.1, 0, 0, 0, 0, 0, 1);
	g_ReanimandoAlguem[playerid] = false;
	if(g_TimerReanimar[playerid] != -1)
	{
		KillTimer(g_TimerReanimar[playerid]);
		g_TimerReanimar[playerid] = -1;
	}

    #if defined VBSamu_OnPlayerConnect
        return VBSamu_OnPlayerConnect(playerid);
    #else
        return 1;
    #endif
}
#if defined _ALS_OnPlayerConnect
    #undef OnPlayerConnect
#else
    #define _ALS_OnPlayerConnect
#endif
#define OnPlayerConnect VBSamu_OnPlayerConnect
#if defined VBSamu_OnPlayerConnect
    forward VBSamu_OnPlayerConnect(playerid);
#endif

public OnPlayerDisconnect(playerid, reason)
{
    VB_LimparEstadoAgonia(playerid);

    if(g_PacienteDoMedico[playerid] != INVALID_PLAYER_ID)
    {
        new pac = g_PacienteDoMedico[playerid];
        if(IsPlayerConnected(pac) && g_MedicoAtendendo[pac] == playerid)
        {
            g_MedicoAtendendo[pac] = INVALID_PLAYER_ID;
            g_ChamadoSamuAtivo[pac] = false;
            SendClientMessage(pac, 0xFF9800FF, "[SAMU] O socorrista que vinha te atender desconectou. Digite /socorro novamente!");
        }
        g_PacienteDoMedico[playerid] = INVALID_PLAYER_ID;
    }
	g_ReanimandoAlguem[playerid] = false;
	if(g_TimerReanimar[playerid] != -1)
	{
		KillTimer(g_TimerReanimar[playerid]);
		g_TimerReanimar[playerid] = -1;
	}

    #if defined VBSamu_OnPlayerDisconnect
        return VBSamu_OnPlayerDisconnect(playerid, reason);
    #else
        return 1;
    #endif
}
#if defined _ALS_OnPlayerDisconnect
    #undef OnPlayerDisconnect
#else
    #define _ALS_OnPlayerDisconnect
#endif
#define OnPlayerDisconnect VBSamu_OnPlayerDisconnect
#if defined VBSamu_OnPlayerDisconnect
    forward VBSamu_OnPlayerDisconnect(playerid, reason);
#endif

public OnPlayerTakeDamage(playerid, issuerid, Float:amount, weaponid, bodypart)
{
    if(g_PlayerAgonizando[playerid])
	{
		if(issuerid != INVALID_PLAYER_ID &&
		   issuerid != playerid &&
		   IsPlayerConnected(issuerid))
		{
			VB_EncaminharHospital(playerid, true);
			return 0;
		}

		SetPlayerHealth(playerid, 15.0);
		return 0;
	}

    if(!VB_EstaEmEventoOuArena(playerid))
    {
        new Float:hp, Float:arm;
        GetPlayerHealth(playerid, hp);
        GetPlayerArmour(playerid, arm);

        new Float:danoReal = amount - arm;
        if(danoReal < 0.0) danoReal = 0.0;

        // Se o tiro deixar com 10% (10.0) ou menos, restaura na hora para 15.0 e entra em agonia SEM morrer
        if((hp - danoReal) <= 10.0 || hp <= 15.0)
        {
            SetPlayerHealth(playerid, 15.0);
            VB_IniciarAgonia(playerid);
            return 0; // Cancela o dano no open.mp para a camera nao subir!
        }
    }

    #if defined VBSamu_OnPlayerTakeDamage
        return VBSamu_OnPlayerTakeDamage(playerid, issuerid, amount, weaponid, bodypart);
    #else
        return 1;
    #endif
}
#if defined _ALS_OnPlayerTakeDamage
    #undef OnPlayerTakeDamage
#else
    #define _ALS_OnPlayerTakeDamage
#endif
#define OnPlayerTakeDamage VBSamu_OnPlayerTakeDamage
#if defined VBSamu_OnPlayerTakeDamage
    forward VBSamu_OnPlayerTakeDamage(playerid, issuerid, Float:amount, weaponid, bodypart);
#endif

public OnPlayerEnterCheckpoint(playerid)
{
    if(g_PacienteDoMedico[playerid] != INVALID_PLAYER_ID)
    {
        new pac = g_PacienteDoMedico[playerid];
        if(IsPlayerConnected(pac) && g_PlayerAgonizando[pac])
        {
            DisablePlayerCheckpoint(playerid);
            new msg[128];
            format(msg, sizeof(msg), "{4CAF50}[SAMU] {FFFFFF}Voce chegou ao paciente! Use {FFEB3B}/reanimar %d", pac);
            SendClientMessage(playerid, -1, msg);
        }
    }

    #if defined VBSamu_OnPlayerEnterCheckpoint
        return VBSamu_OnPlayerEnterCheckpoint(playerid);
    #else
        return 1;
    #endif
}
#if defined _ALS_OnPlayerEnterCheckpoint
    #undef OnPlayerEnterCheckpoint
#else
    #define _ALS_OnPlayerEnterCheckpoint
#endif
#define OnPlayerEnterCheckpoint VBSamu_OnPlayerEnterCheckpoint
#if defined VBSamu_OnPlayerEnterCheckpoint
    forward VBSamu_OnPlayerEnterCheckpoint(playerid);
#endif

public OnPlayerDeath(playerid, killerid, reason)
{
    // Se ainda nao entrou em agonia, inicia agora e salva o local exato
    if(!g_PlayerAgonizando[playerid] && !VB_EstaEmEventoOuArena(playerid))
    {
        VB_IniciarAgonia(playerid);
    }

    // Se esta agonizando, bloqueia o OnPlayerDeath do GM para nao mandar pro hospital nem criar corpo duplo
    if(g_PlayerAgonizando[playerid])
    {
        if(PlayerInfo[playerid][pSkin] > 0)
        {
            SetSpawnInfo(playerid, GetPlayerTeam(playerid), PlayerInfo[playerid][pSkin], g_AgoniaPosX[playerid], g_AgoniaPosY[playerid], g_AgoniaPosZ[playerid], g_AgoniaPosA[playerid], 0, 0, 0, 0, 0, 0);
        }
        return 1;
    }

    #if defined VBSamu_OnPlayerDeath
        return VBSamu_OnPlayerDeath(playerid, killerid, reason);
    #else
        return 1;
    #endif
}
#if defined _ALS_OnPlayerDeath
    #undef OnPlayerDeath
#else
    #define _ALS_OnPlayerDeath
#endif
#define OnPlayerDeath VBSamu_OnPlayerDeath
#if defined VBSamu_OnPlayerDeath
    forward VBSamu_OnPlayerDeath(playerid, killerid, reason);
#endif

public OnPlayerSpawn(playerid)
{
    if(g_PlayerAgonizando[playerid])
    {
        SetPlayerPos(playerid, g_AgoniaPosX[playerid], g_AgoniaPosY[playerid], g_AgoniaPosZ[playerid]);
        SetPlayerFacingAngle(playerid, g_AgoniaPosA[playerid]);
        SetPlayerInterior(playerid, g_AgoniaInt[playerid]);
        SetPlayerVirtualWorld(playerid, g_AgoniaVW[playerid]);
        if(PlayerInfo[playerid][pSkin] > 0)
        {
            SetPlayerSkin(playerid, PlayerInfo[playerid][pSkin]);
        }
        SetPlayerHealth(playerid, 15.0);
        TogglePlayerControllable(playerid, 0);
        ApplyAnimation(playerid, "CRACK", "crckdeth2", 4.1, 1, 0, 0, 1, 0, 1);
        return 1; // Bloqueia o spawn na casa/org enquanto agoniza!
    }

    #if defined VBSamu_OnPlayerSpawn
        return VBSamu_OnPlayerSpawn(playerid);
    #else
        return 1;
    #endif
}
#if defined _ALS_OnPlayerSpawn
    #undef OnPlayerSpawn
#else
    #define _ALS_OnPlayerSpawn
#endif
#define OnPlayerSpawn VBSamu_OnPlayerSpawn
#if defined VBSamu_OnPlayerSpawn
    forward VBSamu_OnPlayerSpawn(playerid);
#endif


public OnPlayerWeaponShot(playerid, weaponid, hittype, hitid, Float:fX, Float:fY, Float:fZ)
{
	if(hittype == BULLET_HIT_TYPE_PLAYER && IsPlayerConnected(hitid))
    {
        // Sistema de Taser (Pistola Silenciada ID 23 usada por Policial)
        if(weaponid == 23 && IsACop(playerid))
        {
            if(!g_PlayerAgonizando[hitid] && pimobilizado[hitid] == 0)
            {
                new vid = GetPlayerVehicleID(hitid);
                if(vid == 0 || !IsPlayerInVehicle(playerid, vid))
                {
                    pimobilizado[hitid] = 1;
                    ApplyAnimation(hitid, "CRACK", "crckdeth2", 4.1, 1, 0, 0, 1, 0, 1);
					ApplyAnimation(hitid, "CRACK", "crckdeth2", 4.1, 1, 0, 0, 1, 0, 1);
					TogglePlayerControllable(hitid, 0);

                    new strTaser[128];
                    format(strTaser, sizeof(strTaser), "[TASER] Voce imobilizou %s por 10 segundos.", PlayerName(hitid));
                    SendClientMessage(playerid, 0x1E88E5FF, strTaser);

                    format(strTaser, sizeof(strTaser), "[TASER] Voce foi imobilizado pelo Oficial %s por 10 segundos.", PlayerName(playerid));
                    SendClientMessage(hitid, 0x1E88E5FF, strTaser);

                    SetTimerEx("TempoImobilizado", 10000, false, "i", hitid);
                    GameTextForPlayer(hitid, "~b~IMOBILIZADO (10s)", 10000, 3);
                }
            }
            return 0; // Cancela a bala no open.mp para NAO tirar vida nem colete!
        }
	}
    if(hittype == BULLET_HIT_TYPE_PLAYER && IsPlayerConnected(hitid))
    {
        if(g_PlayerAgonizando[hitid])
		{
			VB_EncaminharHospital(hitid, true);
			return 0;
		}

        if(!VB_EstaEmEventoOuArena(hitid))
        {
            new Float:hp, Float:arm;
            GetPlayerHealth(hitid, hp);
            GetPlayerArmour(hitid, arm);

            // Se a vida + colete ja estiver baixa (ex: <= 35.0), cancela o tiro fatal antes de zerar o HP!
            if((hp + arm) <= 35.0)
            {
                VB_IniciarAgonia(hitid);
                return 0; // Cancela a bala no servidor antes que o GTA mate o jogador!
            }
        }
    }

    #if defined VBSamu_OnPlayerWeaponShot
        return VBSamu_OnPlayerWeaponShot(playerid, weaponid, hittype, hitid, fX, fY, fZ);
    #else
        return 1;
    #endif
}
#if defined _ALS_OnPlayerWeaponShot
    #undef OnPlayerWeaponShot
#else
    #define _ALS_OnPlayerWeaponShot
#endif
#define OnPlayerWeaponShot VBSamu_OnPlayerWeaponShot
#if defined VBSamu_OnPlayerWeaponShot
    forward VBSamu_OnPlayerWeaponShot(playerid, weaponid, hittype, hitid, Float:fX, Float:fY, Float:fZ);
#endif
