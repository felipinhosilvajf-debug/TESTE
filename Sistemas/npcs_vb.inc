#if defined _npcs_vb_included
    #endinput
#endif
#define _npcs_vb_included

enum E_NPC_DATA
{
    npcNome[MAX_PLAYER_NAME],
    npcSkin,
    Float:npcX,
    Float:npcY,
    Float:npcZ,
    Float:npcAngle
};

new const ListaNPCs[10][E_NPC_DATA] =
{
    { "Julio_05", 141, 1481.03, -1771.25, 18.79, 180.0 }, // 1. Prefeitura LS
    { "Almirante_junior",    150, 1173.25, -1323.31, 15.19, 270.0 }, // 2. Auto Escola / DETRAN
    { "Medico_Plantao",      274, 1178.40, -1324.80, 14.10, 90.0  }, // 3. Hospital All Saints
    { "Duda_P4z",    280, 1553.50, -1675.60, 16.19, 90.0  }, // 4. Delegacia LSPD
    { "Bope_armado",       187, 1462.30, -1012.50, 26.84, 180.0 }, // 5. Banco Central LS
    { "jucaaaa_oitao",    172, 1411.80, -1699.90, 13.53, 270.0 }, // 6. Agencia de Empregos
    { "otaldo_r7",          211, 1315.40, -898.80,  39.57, 0.0   }, // 7. Loja 24/7 Mulholland
    { "Mecanico_Chefe",      50,  1025.10, -1024.50, 32.10, 180.0 }, // 8. Oficina Temple
    { "Juliana_Barra",       164, 1480.20, -1768.50, 18.79, 180.0 }, // 9. Seguranca Prefeitura
    { "Julio_cocielo",       61,  1956.80, -2183.40, 13.54, 90.0  }  // 10. Aeroporto LS
};

// --- HOOK OnGameModeInit: Conecta os 10 NPCs ---
public OnGameModeInit()
{
    for(new i = 0; i < sizeof(ListaNPCs); i++)
    {
        ConnectNPC(ListaNPCs[i][npcNome], "meu_bot");
    }
    #if defined NPCVB_OnGameModeInit
        return NPCVB_OnGameModeInit();
    #else
        return 1;
    #endif
}
#if defined _ALS_OnGameModeInit
    #undef OnGameModeInit
#else
    #define _ALS_OnGameModeInit
#endif
#define OnGameModeInit NPCVB_OnGameModeInit
#if defined NPCVB_OnGameModeInit
    forward NPCVB_OnGameModeInit();
#endif

// --- HOOK OnPlayerConnect: Pula Login para os NPCs ---
public OnPlayerConnect(playerid)
{
    if(IsPlayerNPC(playerid))
    {
        SpawnPlayer(playerid);
        return 1;
    }
    #if defined NPCVB_OnPlayerConnect
        return NPCVB_OnPlayerConnect(playerid);
    #else
        return 1;
    #endif
}
#if defined _ALS_OnPlayerConnect
    #undef OnPlayerConnect
#else
    #define _ALS_OnPlayerConnect
#endif
#define OnPlayerConnect NPCVB_OnPlayerConnect
#if defined NPCVB_OnPlayerConnect
    forward NPCVB_OnPlayerConnect(playerid);
#endif

// --- HOOK OnPlayerSpawn: Posiciona cada NPC pelo Nome ---
public OnPlayerSpawn(playerid)
{
    if(IsPlayerNPC(playerid))
    {
        new nome[MAX_PLAYER_NAME];
        GetPlayerName(playerid, nome, sizeof(nome));

        for(new i = 0; i < sizeof(ListaNPCs); i++)
        {
            if(!strcmp(nome, ListaNPCs[i][npcNome], true))
            {
                SetPlayerSkin(playerid, ListaNPCs[i][npcSkin]);
                SetPlayerPos(playerid, ListaNPCs[i][npcX], ListaNPCs[i][npcY], ListaNPCs[i][npcZ]);
                SetPlayerFacingAngle(playerid, ListaNPCs[i][npcAngle]);
                SetPlayerColor(playerid, 0x00E5FF00); // Invisivel no radar
                break;
            }
        }
        return 1;
    }
    #if defined NPCVB_OnPlayerSpawn
        return NPCVB_OnPlayerSpawn(playerid);
    #else
        return 1;
    #endif
}
#if defined _ALS_OnPlayerSpawn
    #undef OnPlayerSpawn
#else
    #define _ALS_OnPlayerSpawn
#endif
#define OnPlayerSpawn NPCVB_OnPlayerSpawn
#if defined NPCVB_OnPlayerSpawn
    forward NPCVB_OnPlayerSpawn(playerid);
#endif
