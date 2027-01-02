/*
    Sistema Cidade Viva (NPCs Nativos open.mp 1.6.7 - Velocidade Realista e Movimento Suave)
    Virtual Boost Roleplay
*/

#if defined _VB_CIDADE_VIVA_INCLUDED
    #endinput
#endif
#define _VB_CIDADE_VIVA_INCLUDED

#if !defined _INC_open_mp
    native NPC_Create(const name[]);
    native bool:NPC_Destroy(npcid);
    native bool:NPC_Spawn(npcid);
    native bool:NPC_SetSkin(npcid, modelid);
    native bool:NPC_SetPos(npcid, Float:x, Float:y, Float:z);
    native bool:NPC_PutInVehicle(npcid, vehicleid, seat);
    native bool:NPC_SetInvulnerable(npcid, bool:toggle);
    native bool:NPC_Move(npcid, Float:x, Float:y, Float:z, moveType, Float:moveSpeed = -1.0, Float:stopRange = 0.2);
    forward OnNPCFinishMove(npcid);

    #define NPC_MOVE_TYPE_WALK      (1)
    #define NPC_MOVE_TYPE_RUN       (2)
    #define NPC_MOVE_TYPE_SPRINT    (3)
    #define NPC_MOVE_TYPE_DRIVE     (4)
#endif

#define TOTAL_NPCS_CARROS       4
#define TOTAL_NPCS_PEDESTRES    4
#define TOTAL_PONTOS_CARRO      6
#define TOTAL_PONTOS_PED        4

// Velocidades calibradas para o open.mp (suave, sem teleporte)
#define VELOCIDADE_CARRO_NPC    0.22
#define VELOCIDADE_PED_NPC      -1.0

new g_NPCCarroID[TOTAL_NPCS_CARROS];
new g_NPCVeiculoID[TOTAL_NPCS_CARROS];
new g_NPCCarroPonto[TOTAL_NPCS_CARROS];

new g_NPCPedID[TOTAL_NPCS_PEDESTRES];
new g_NPCPedPonto[TOTAL_NPCS_PEDESTRES];

forward VB_IniciarMovimentoNPCs();

// =========================================================================
// TABELAS DE MODELOS, SKINS E COORDENADAS
// =========================================================================
stock VB_GetModeloCarroNPC()
{
    switch(random(6))
    {
        case 0: return 426; // Premier
        case 1: return 445; // Admiral
        case 2: return 560; // Sultan
        case 3: return 405; // Sentinel
        case 4: return 421; // Washington
    }
    return 580; // Stafford
}

stock VB_GetSkinPedestreNPC()
{
    switch(random(8))
    {
        case 0: return 24;
        case 1: return 46;
        case 2: return 56;
        case 3: return 93;
        case 4: return 170;
        case 5: return 211;
        case 6: return 240;
    }
    return 299;
}

stock VB_GetPontoCarroCentro(ponto, &Float:x, &Float:y, &Float:z)
{
    switch(ponto)
    {
        case 0: { x = 1312.50; y = -1355.20; z = 13.35; } // Frente Banco / Temple
        case 1: { x = 1435.80; y = -1590.40; z = 13.38; } // Avenida Praca Pershing
        case 2: { x = 1535.20; y = -1725.60; z = 13.38; } // Prefeitura / Centro
        case 3: { x = 1215.40; y = -1710.10; z = 13.38; } // Perto da Concessionaria
        case 4: { x = 1150.60; y = -1410.30; z = 13.55; } // Avenida Hospital All Saints
        default:{ x = 1245.10; y = -1315.80; z = 13.38; } // Retorno Temple
    }
}

stock VB_GetPontoPedestrePraca(ponto, &Float:x, &Float:y, &Float:z)
{
    switch(ponto)
    {
        case 0: { x = 1475.20; y = -1722.50; z = 13.54; }
        case 1: { x = 1515.80; y = -1722.50; z = 13.54; }
        case 2: { x = 1515.80; y = -1665.20; z = 13.54; }
        default:{ x = 1475.20; y = -1665.20; z = 13.54; }
    }
}

// =========================================================================
// INICIALIZACAO DA CIDADE VIVA
// =========================================================================
stock VB_IniciarCidadeViva()
{
    new Float:x, Float:y, Float:z;
    new nome[MAX_PLAYER_NAME];

    for(new i = 0; i < TOTAL_NPCS_CARROS; i++)
    {
        format(nome, sizeof(nome), "Cidadao_Car_%d", i + 1);

        new pontoInicial = i % TOTAL_PONTOS_CARRO;
        VB_GetPontoCarroCentro(pontoInicial, x, y, z);

        new modelo = VB_GetModeloCarroNPC();
        new skin = VB_GetSkinPedestreNPC();

        g_NPCCarroID[i] = NPC_Create(nome);
        g_NPCVeiculoID[i] = CreateVehicle(modelo, x, y, z + 0.5, 0.0, random(126), random(126), -1);

        SetVehicleParamsEx(g_NPCVeiculoID[i], VEHICLE_PARAMS_ON, VEHICLE_PARAMS_ON, VEHICLE_PARAMS_OFF, VEHICLE_PARAMS_ON, VEHICLE_PARAMS_OFF, VEHICLE_PARAMS_OFF, VEHICLE_PARAMS_OFF);

        NPC_Spawn(g_NPCCarroID[i]);
        NPC_SetSkin(g_NPCCarroID[i], skin);
        NPC_SetPos(g_NPCCarroID[i], x, y, z);
        NPC_SetInvulnerable(g_NPCCarroID[i], true);

        g_NPCCarroPonto[i] = pontoInicial;
    }

    for(new p = 0; p < TOTAL_NPCS_PEDESTRES; p++)
    {
        format(nome, sizeof(nome), "Cidadao_Ped_%d", p + 1);

        new pontoInicial = p % TOTAL_PONTOS_PED;
        VB_GetPontoPedestrePraca(pontoInicial, x, y, z);

        new skin = VB_GetSkinPedestreNPC();
        g_NPCPedID[p] = NPC_Create(nome);

        NPC_Spawn(g_NPCPedID[p]);
        NPC_SetSkin(g_NPCPedID[p], skin);
        NPC_SetPos(g_NPCPedID[p], x, y, z);
        NPC_SetInvulnerable(g_NPCPedID[p], true);

        g_NPCPedPonto[p] = pontoInicial;
    }

    // Aguarda 1 segundo para o open.mp sincronizar os NPCs e coloca-los dentro dos carros antes de acelerar
    SetTimer("VB_IniciarMovimentoNPCs", 1000, false);
    return 1;
}

public VB_IniciarMovimentoNPCs()
{
    new Float:x, Float:y, Float:z;

    for(new i = 0; i < TOTAL_NPCS_CARROS; i++)
    {
        NPC_PutInVehicle(g_NPCCarroID[i], g_NPCVeiculoID[i], 0);
        g_NPCCarroPonto[i] = (g_NPCCarroPonto[i] + 1) % TOTAL_PONTOS_CARRO;
        VB_GetPontoCarroCentro(g_NPCCarroPonto[i], x, y, z);
        NPC_Move(g_NPCCarroID[i], x, y, z, NPC_MOVE_TYPE_DRIVE, VELOCIDADE_CARRO_NPC, 3.0);
    }

    for(new p = 0; p < TOTAL_NPCS_PEDESTRES; p++)
    {
        g_NPCPedPonto[p] = (g_NPCPedPonto[p] + 1) % TOTAL_PONTOS_PED;
        VB_GetPontoPedestrePraca(g_NPCPedPonto[p], x, y, z);
        NPC_Move(g_NPCPedID[p], x, y, z, NPC_MOVE_TYPE_WALK, VELOCIDADE_PED_NPC, 0.8);
    }
    return 1;
}

stock bool:VB_IsVeiculoDeNPC(vehicleid)
{
    for(new i = 0; i < TOTAL_NPCS_CARROS; i++)
    {
        if(g_NPCVeiculoID[i] == vehicleid) return true;
    }
    return false;
}

// =========================================================================
// CONTINUIDADE DAS ROTAS DOS NPCS
// =========================================================================
public OnNPCFinishMove(npcid)
{
    new Float:x, Float:y, Float:z;

    for(new i = 0; i < TOTAL_NPCS_CARROS; i++)
    {
        if(g_NPCCarroID[i] == npcid)
        {
            g_NPCCarroPonto[i] = (g_NPCCarroPonto[i] + 1) % TOTAL_PONTOS_CARRO;
            VB_GetPontoCarroCentro(g_NPCCarroPonto[i], x, y, z);
            NPC_Move(npcid, x, y, z, NPC_MOVE_TYPE_DRIVE, VELOCIDADE_CARRO_NPC, 3.0);
            return 1;
        }
    }

    for(new p = 0; p < TOTAL_NPCS_PEDESTRES; p++)
    {
        if(g_NPCPedID[p] == npcid)
        {
            g_NPCPedPonto[p] = (g_NPCPedPonto[p] + 1) % TOTAL_PONTOS_PED;
            VB_GetPontoPedestrePraca(g_NPCPedPonto[p], x, y, z);
            NPC_Move(npcid, x, y, z, NPC_MOVE_TYPE_WALK, VELOCIDADE_PED_NPC, 0.8);
            return 1;
        }
    }
    return 1;
}

// =========================================================================
// HOOKS DE PROTECAO CONTRA ARRAY OUT OF BOUNDS PARA NPCS
// =========================================================================
public OnPlayerConnect(playerid)
{
    if(IsPlayerNPC(playerid)) return 1;
    #if defined VBCid_OnPlayerConnect
        return VBCid_OnPlayerConnect(playerid);
    #else
        return 1;
    #endif
}
#if defined _ALS_OnPlayerConnect
    #undef OnPlayerConnect
#else
    #define _ALS_OnPlayerConnect
#endif
#define OnPlayerConnect VBCid_OnPlayerConnect
#if defined VBCid_OnPlayerConnect
    forward VBCid_OnPlayerConnect(playerid);
#endif

public OnPlayerDisconnect(playerid, reason)
{
    if(IsPlayerNPC(playerid)) return 1;
    #if defined VBCid_OnPlayerDisconnect
        return VBCid_OnPlayerDisconnect(playerid, reason);
    #else
        return 1;
    #endif
}
#if defined _ALS_OnPlayerDisconnect
    #undef OnPlayerDisconnect
#else
    #define _ALS_OnPlayerDisconnect
#endif
#define OnPlayerDisconnect VBCid_OnPlayerDisconnect
#if defined VBCid_OnPlayerDisconnect
    forward VBCid_OnPlayerDisconnect(playerid, reason);
#endif

public OnPlayerSpawn(playerid)
{
    if(IsPlayerNPC(playerid)) return 1;
    #if defined VBCid_OnPlayerSpawn
        return VBCid_OnPlayerSpawn(playerid);
    #else
        return 1;
    #endif
}
#if defined _ALS_OnPlayerSpawn
    #undef OnPlayerSpawn
#else
    #define _ALS_OnPlayerSpawn
#endif
#define OnPlayerSpawn VBCid_OnPlayerSpawn
#if defined VBCid_OnPlayerSpawn
    forward VBCid_OnPlayerSpawn(playerid);
#endif

public OnPlayerUpdate(playerid)
{
    if(IsPlayerNPC(playerid)) return 1;
    #if defined VBCid_OnPlayerUpdate
        return VBCid_OnPlayerUpdate(playerid);
    #else
        return 1;
    #endif
}
#if defined _ALS_OnPlayerUpdate
    #undef OnPlayerUpdate
#else
    #define _ALS_OnPlayerUpdate
#endif
#define OnPlayerUpdate VBCid_OnPlayerUpdate
#if defined VBCid_OnPlayerUpdate
    forward VBCid_OnPlayerUpdate(playerid);
#endif

public OnPlayerStateChange(playerid, newstate, oldstate)
{
    if(IsPlayerNPC(playerid)) return 1;
    #if defined VBCid_OnPlayerStateChange
        return VBCid_OnPlayerStateChange(playerid, newstate, oldstate);
    #else
        return 1;
    #endif
}
#if defined _ALS_OnPlayerStateChange
    #undef OnPlayerStateChange
#else
    #define _ALS_OnPlayerStateChange
#endif
#define OnPlayerStateChange VBCid_OnPlayerStateChange
#if defined VBCid_OnPlayerStateChange
    forward VBCid_OnPlayerStateChange(playerid, newstate, oldstate);
#endif

public OnPlayerEnterVehicle(playerid, vehicleid, ispassenger)
{
    if(IsPlayerNPC(playerid)) return 1;

    if(VB_IsVeiculoDeNPC(vehicleid))
    {
        ClearAnimations(playerid, 1);
        SendClientMessage(playerid, 0xFF5252FF, "[AVISO] Este veiculo pertence a um cidadao local e esta trancado.");
        return 0;
    }

    #if defined VBCid_OnPlayerEnterVehicle
        return VBCid_OnPlayerEnterVehicle(playerid, vehicleid, ispassenger);
    #else
	return 1;
	#endif
	}
	#if defined _ALS_OnPlayerEnterVehicle
	#undef OnPlayerEnterVehicle
	#else
	#define _ALS_OnPlayerEnterVehicle
	#endif
	#define OnPlayerEnterVehicle VBCid_OnPlayerEnterVehicle
	#if defined VBCid_OnPlayerEnterVehicle
	forward VBCid_OnPlayerEnterVehicle(playerid, vehicleid, ispassenger);
	#endif
	public OnGameModeInit()
	{
	VB_IniciarCidadeViva();
	#if defined VBCid_OnGameModeInit
	return VBCid_OnGameModeInit();
	#else
	return 1;
	#endif
	}
	#if defined _ALS_OnGameModeInit
	#undef OnGameModeInit
	#else
	#define _ALS_OnGameModeInit
	#endif
	#define OnGameModeInit VBCid_OnGameModeInit
	#if defined VBCid_OnGameModeInit
	forward VBCid_OnGameModeInit();
	#endif