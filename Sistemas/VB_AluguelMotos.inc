/*
    Sistema de Aluguel de Motos (TextDraw + Pickup Roda + Salvamento + Timer 2 Min)
    Virtual Boost Roleplay
*/

#if defined _VB_ALUGUEL_MOTOS_INCLUDED
    #endinput
#endif
#define _VB_ALUGUEL_MOTOS_INCLUDED

#define MAX_PONTOS_ALUGUEL      30
#define ARQUIVO_ALUGUEL_MOTOS   "aluguel_motos.txt"
#define TEMPO_DESPAWN_ALUGUEL   120000 // 2 minutos em milissegundos (120.000 ms)

// Precos e Modelos
#define MODELO_FAGGIO           462
#define PRECO_FAGGIO            200

#define MODELO_BF400            581
#define PRECO_BF400             500

// Pickup Roda Girando + Tecla
#define PICKUP_RODA_ALUGUEL     1073
#define TECLA_ABRIR_ALUGUEL     KEY_SECONDARY_ATTACK // Tecla 'F' ou 'ENTER'

enum ePontoAluguel
{
    bool:paCriado,
    Float:paX,
    Float:paY,
    Float:paZ,
    paPickup,
    Text3D:paLabel
};
new PontoAluguel[MAX_PONTOS_ALUGUEL][ePontoAluguel];

// TextDraws Globais
new Text:g_TDAluguelBg;
new Text:g_TDAluguelHeader;
new Text:g_TDAluguelTitulo;
new Text:g_TDAluguelFechar;
new Text:g_TDAluguelCard1;
new Text:g_TDAluguelCard2;
new Text:g_TDAluguelNome1;
new Text:g_TDAluguelNome2;
new Text:g_TDAluguelPreco1;
new Text:g_TDAluguelPreco2;
new Text:g_TDAluguelBtn1;
new Text:g_TDAluguelBtn2;

// TextDraws por Jogador (Preview Models 3D das motos)
new PlayerText:p_TDAluguelModel1[MAX_PLAYERS];
new PlayerText:p_TDAluguelModel2[MAX_PLAYERS];

// Controle do jogador
new bool:g_MenuAluguelAberto[MAX_PLAYERS];
new g_MotoAlugadaID[MAX_PLAYERS];
new g_TimerDespawnAluguel[MAX_PLAYERS];

forward VB_TimerDestruirMoto(playerid);

// =========================================================================
// INICIALIZACAO E TEXTDRAWS
// =========================================================================
stock VB_Aluguel_Init()
{
    for(new i = 0; i < MAX_PLAYERS; i++)
    {
        g_MotoAlugadaID[i] = INVALID_VEHICLE_ID;
        g_MenuAluguelAberto[i] = false;
        g_TimerDespawnAluguel[i] = -1;
    }

    VB_CarregarPontosAluguel();
    return 1;
}

stock VB_CriarTextDrawsGlobais()
{
    // Fundo Principal
    g_TDAluguelBg = TextDrawCreate(320.000000, 135.000000, "_");
    TextDrawAlignment(g_TDAluguelBg, 2);
    TextDrawBackgroundColor(g_TDAluguelBg, 255);
    TextDrawFont(g_TDAluguelBg, 1);
    TextDrawLetterSize(g_TDAluguelBg, 0.500000, 21.500000);
    TextDrawColor(g_TDAluguelBg, -1);
    TextDrawSetOutline(g_TDAluguelBg, 0);
    TextDrawSetProportional(g_TDAluguelBg, 1);
    TextDrawSetShadow(g_TDAluguelBg, 1);
    TextDrawUseBox(g_TDAluguelBg, 1);
    TextDrawBoxColor(g_TDAluguelBg, 0x12141CEE);
    TextDrawTextSize(g_TDAluguelBg, 0.000000, 270.000000);

    // Barra Superior
    g_TDAluguelHeader = TextDrawCreate(320.000000, 135.000000, "_");
    TextDrawAlignment(g_TDAluguelHeader, 2);
    TextDrawFont(g_TDAluguelHeader, 1);
    TextDrawLetterSize(g_TDAluguelHeader, 0.500000, 2.300000);
    TextDrawUseBox(g_TDAluguelHeader, 1);
    TextDrawBoxColor(g_TDAluguelHeader, 0x1E88E5FF);
    TextDrawTextSize(g_TDAluguelHeader, 0.000000, 270.000000);

    // Titulo Virtual Boost
    g_TDAluguelTitulo = TextDrawCreate(192.000000, 139.000000, "ALUGUEL DE VEICULOS - VIRTUAL BOOST");
    TextDrawBackgroundColor(g_TDAluguelTitulo, 255);
    TextDrawFont(g_TDAluguelTitulo, 2);
    TextDrawLetterSize(g_TDAluguelTitulo, 0.240000, 1.200000);
    TextDrawColor(g_TDAluguelTitulo, -1);
    TextDrawSetOutline(g_TDAluguelTitulo, 0);
    TextDrawSetProportional(g_TDAluguelTitulo, 1);
    TextDrawSetShadow(g_TDAluguelTitulo, 1);

    // Botao Fechar [X]
    g_TDAluguelFechar = TextDrawCreate(443.000000, 138.000000, "X");
    TextDrawAlignment(g_TDAluguelFechar, 2);
    TextDrawBackgroundColor(g_TDAluguelFechar, 255);
    TextDrawFont(g_TDAluguelFechar, 2);
    TextDrawLetterSize(g_TDAluguelFechar, 0.300000, 1.300000);
    TextDrawColor(g_TDAluguelFechar, 0xFF5252FF);
    TextDrawSetOutline(g_TDAluguelFechar, 1);
    TextDrawSetProportional(g_TDAluguelFechar, 1);
    TextDrawUseBox(g_TDAluguelFechar, 1);
    TextDrawBoxColor(g_TDAluguelFechar, 0x00000055);
    TextDrawTextSize(g_TDAluguelFechar, 15.000000, 18.000000);
    TextDrawSetSelectable(g_TDAluguelFechar, 1);

    // Card Esquerdo (Faggio)
    g_TDAluguelCard1 = TextDrawCreate(255.000000, 168.000000, "_");
    TextDrawAlignment(g_TDAluguelCard1, 2);
    TextDrawFont(g_TDAluguelCard1, 1);
    TextDrawLetterSize(g_TDAluguelCard1, 0.500000, 16.500000);
    TextDrawUseBox(g_TDAluguelCard1, 1);
    TextDrawBoxColor(g_TDAluguelCard1, 0x1C202CFF);
    TextDrawTextSize(g_TDAluguelCard1, 0.000000, 115.000000);

    // Card Direito (BF-400)
    g_TDAluguelCard2 = TextDrawCreate(385.000000, 168.000000, "_");
    TextDrawAlignment(g_TDAluguelCard2, 2);
    TextDrawFont(g_TDAluguelCard2, 1);
    TextDrawLetterSize(g_TDAluguelCard2, 0.500000, 16.500000);
    TextDrawUseBox(g_TDAluguelCard2, 1);
    TextDrawBoxColor(g_TDAluguelCard2, 0x1C202CFF);
    TextDrawTextSize(g_TDAluguelCard2, 0.000000, 115.000000);

    // Nome Moto 1
    g_TDAluguelNome1 = TextDrawCreate(255.000000, 172.000000, "FAGGIO");
    TextDrawAlignment(g_TDAluguelNome1, 2);
    TextDrawFont(g_TDAluguelNome1, 2);
    TextDrawLetterSize(g_TDAluguelNome1, 0.270000, 1.200000);
    TextDrawColor(g_TDAluguelNome1, -1);
    TextDrawSetShadow(g_TDAluguelNome1, 1);

    // Nome Moto 2
    g_TDAluguelNome2 = TextDrawCreate(385.000000, 172.000000, "BF-400");
    TextDrawAlignment(g_TDAluguelNome2, 2);
    TextDrawFont(g_TDAluguelNome2, 2);
    TextDrawLetterSize(g_TDAluguelNome2, 0.270000, 1.200000);
    TextDrawColor(g_TDAluguelNome2, -1);
    TextDrawSetShadow(g_TDAluguelNome2, 1);

    // Preco Moto 1
    g_TDAluguelPreco1 = TextDrawCreate(255.000000, 272.000000, "~g~$200");
    TextDrawAlignment(g_TDAluguelPreco1, 2);
    TextDrawFont(g_TDAluguelPreco1, 2);
    TextDrawLetterSize(g_TDAluguelPreco1, 0.300000, 1.300000);
    TextDrawColor(g_TDAluguelPreco1, -1);
    TextDrawSetShadow(g_TDAluguelPreco1, 1);

    // Preco Moto 2
    g_TDAluguelPreco2 = TextDrawCreate(385.000000, 272.000000, "~g~$500");
    TextDrawAlignment(g_TDAluguelPreco2, 2);
    TextDrawFont(g_TDAluguelPreco2, 2);
    TextDrawLetterSize(g_TDAluguelPreco2, 0.300000, 1.300000);
    TextDrawColor(g_TDAluguelPreco2, -1);
    TextDrawSetShadow(g_TDAluguelPreco2, 1);

    // Botao Selecionar 1
    g_TDAluguelBtn1 = TextDrawCreate(255.000000, 294.000000, "SELECIONAR");
    TextDrawAlignment(g_TDAluguelBtn1, 2);
    TextDrawFont(g_TDAluguelBtn1, 2);
    TextDrawLetterSize(g_TDAluguelBtn1, 0.250000, 1.300000);
    TextDrawColor(g_TDAluguelBtn1, -1);
    TextDrawSetShadow(g_TDAluguelBtn1, 0);
    TextDrawUseBox(g_TDAluguelBtn1, 1);
    TextDrawBoxColor(g_TDAluguelBtn1, 0x2E7D32FF);
    TextDrawTextSize(g_TDAluguelBtn1, 16.000000, 95.000000);
    TextDrawSetSelectable(g_TDAluguelBtn1, 1);

    // Botao Selecionar 2
    g_TDAluguelBtn2 = TextDrawCreate(385.000000, 294.000000, "SELECIONAR");
    TextDrawAlignment(g_TDAluguelBtn2, 2);
    TextDrawFont(g_TDAluguelBtn2, 2);
    TextDrawLetterSize(g_TDAluguelBtn2, 0.250000, 1.300000);
    TextDrawColor(g_TDAluguelBtn2, -1);
    TextDrawSetShadow(g_TDAluguelBtn2, 0);
    TextDrawUseBox(g_TDAluguelBtn2, 1);
    TextDrawBoxColor(g_TDAluguelBtn2, 0x2E7D32FF);
    TextDrawTextSize(g_TDAluguelBtn2, 16.000000, 95.000000);
    TextDrawSetSelectable(g_TDAluguelBtn2, 1);
}

stock VB_CriarPlayerTextDraws(playerid)
{
    // Foto 3D Faggio
    p_TDAluguelModel1[playerid] = CreatePlayerTextDraw(playerid, 205.000000, 185.000000, "");
    PlayerTextDrawFont(playerid, p_TDAluguelModel1[playerid], 5);
    PlayerTextDrawLetterSize(playerid, p_TDAluguelModel1[playerid], 0.500000, 1.000000);
    PlayerTextDrawTextSize(playerid, p_TDAluguelModel1[playerid], 100.000000, 85.000000);
    PlayerTextDrawBackgroundColor(playerid, p_TDAluguelModel1[playerid], 0x00000000);
    PlayerTextDrawColor(playerid, p_TDAluguelModel1[playerid], -1);
    PlayerTextDrawSetPreviewModel(playerid, p_TDAluguelModel1[playerid], MODELO_FAGGIO);
    PlayerTextDrawSetPreviewRot(playerid, p_TDAluguelModel1[playerid], -15.000000, 0.000000, -45.000000, 1.000000);
    PlayerTextDrawSetPreviewVehCol(playerid, p_TDAluguelModel1[playerid], 1, 1);

    // Foto 3D BF-400
    p_TDAluguelModel2[playerid] = CreatePlayerTextDraw(playerid, 335.000000, 185.000000, "");
    PlayerTextDrawFont(playerid, p_TDAluguelModel2[playerid], 5);
    PlayerTextDrawLetterSize(playerid, p_TDAluguelModel2[playerid], 0.500000, 1.000000);
    PlayerTextDrawTextSize(playerid, p_TDAluguelModel2[playerid], 100.000000, 85.000000);
    PlayerTextDrawBackgroundColor(playerid, p_TDAluguelModel2[playerid], 0x00000000);
    PlayerTextDrawColor(playerid, p_TDAluguelModel2[playerid], -1);
    PlayerTextDrawSetPreviewModel(playerid, p_TDAluguelModel2[playerid], MODELO_BF400);
    PlayerTextDrawSetPreviewRot(playerid, p_TDAluguelModel2[playerid], -15.000000, 0.000000, -45.000000, 1.000000);
    PlayerTextDrawSetPreviewVehCol(playerid, p_TDAluguelModel2[playerid], 3, 1);
}

stock VB_AbrirMenuAluguel(playerid)
{
    static bool:td_criadas = false;
    if(!td_criadas)
    {
        VB_CriarTextDrawsGlobais();
        td_criadas = true;
    }

    g_MenuAluguelAberto[playerid] = true;

    TextDrawShowForPlayer(playerid, g_TDAluguelBg);
    TextDrawShowForPlayer(playerid, g_TDAluguelHeader);
    TextDrawShowForPlayer(playerid, g_TDAluguelTitulo);
    TextDrawShowForPlayer(playerid, g_TDAluguelFechar);
    TextDrawShowForPlayer(playerid, g_TDAluguelCard1);
    TextDrawShowForPlayer(playerid, g_TDAluguelCard2);
    TextDrawShowForPlayer(playerid, g_TDAluguelNome1);
    TextDrawShowForPlayer(playerid, g_TDAluguelNome2);
    TextDrawShowForPlayer(playerid, g_TDAluguelPreco1);
    TextDrawShowForPlayer(playerid, g_TDAluguelPreco2);
    TextDrawShowForPlayer(playerid, g_TDAluguelBtn1);
    TextDrawShowForPlayer(playerid, g_TDAluguelBtn2);

    PlayerTextDrawShow(playerid, p_TDAluguelModel1[playerid]);
    PlayerTextDrawShow(playerid, p_TDAluguelModel2[playerid]);

    SelectTextDraw(playerid, 0x4FC3F7FF);
}

stock VB_FecharMenuAluguel(playerid)
{
    g_MenuAluguelAberto[playerid] = false;

	TextDrawHideForPlayer(playerid, g_TDAluguelBg);
	TextDrawHideForPlayer(playerid, g_TDAluguelHeader);
	TextDrawHideForPlayer(playerid, g_TDAluguelTitulo);
	TextDrawHideForPlayer(playerid, g_TDAluguelFechar);
	TextDrawHideForPlayer(playerid, g_TDAluguelCard1);
	TextDrawHideForPlayer(playerid, g_TDAluguelCard2);
	TextDrawHideForPlayer(playerid, g_TDAluguelNome1);
	TextDrawHideForPlayer(playerid, g_TDAluguelNome2);
	TextDrawHideForPlayer(playerid, g_TDAluguelPreco1);
	TextDrawHideForPlayer(playerid, g_TDAluguelPreco2);
	TextDrawHideForPlayer(playerid, g_TDAluguelBtn1);
	TextDrawHideForPlayer(playerid, g_TDAluguelBtn2);
	PlayerTextDrawHide(playerid, p_TDAluguelModel1[playerid]);
	PlayerTextDrawHide(playerid, p_TDAluguelModel2[playerid]);
	CancelSelectTextDraw(playerid);
}
// =========================================================================
// CRIACAO, SALVAMENTO E TIMER DE 2 MINUTOS
// =========================================================================
stock VB_CancelarTimerAluguel(playerid)
{
if(g_TimerDespawnAluguel[playerid] != -1)
{
KillTimer(g_TimerDespawnAluguel[playerid]);
g_TimerDespawnAluguel[playerid] = -1;
}
}
public VB_TimerDestruirMoto(playerid)
{
g_TimerDespawnAluguel[playerid] = -1;
if(g_MotoAlugadaID[playerid] != INVALID_VEHICLE_ID)
{
DestroyVehicle(g_MotoAlugadaID[playerid]);
g_MotoAlugadaID[playerid] = INVALID_VEHICLE_ID;
if(IsPlayerConnected(playerid))
{
SendClientMessage(playerid, 0xFF9800FF, "[ALUGUEL] Sua moto alugada foi recolhida por ficar mais de 2 minutos abandonada.");
}
}
return 1;
}
stock VB_CriarPontoAluguel(Float:x, Float:y, Float:z, bool:salvar = true)
{
for(new i = 0; i < MAX_PONTOS_ALUGUEL; i++)
{
if(!PontoAluguel[i][paCriado])
{
PontoAluguel[i][paCriado] = true;
PontoAluguel[i][paX] = x;
PontoAluguel[i][paY] = y;
PontoAluguel[i][paZ] = z;
PontoAluguel[i][paPickup] = CreateDynamicPickup(PICKUP_RODA_ALUGUEL, 1, x, y, z, 0, 0);
PontoAluguel[i][paLabel] = CreateDynamic3DTextLabel("{1E88E5}ALUGUEL DE VEICULOS\n{FFFFFF}Pressione '{FFEB3B}F{FFFFFF}' para acessar", -1, x, y, z + 0.65, 15.0);
if(salvar) VB_SalvarPontosAluguel();
return i;
}
}
return -1;
}
stock VB_SalvarPontosAluguel()
{
new File:arq = fopen(ARQUIVO_ALUGUEL_MOTOS, io_write);
if(!arq) return 0;
new linha[128];
for(new i = 0; i < MAX_PONTOS_ALUGUEL; i++)
{
if(PontoAluguel[i][paCriado])
{
format(linha, sizeof(linha), "%f|%f|%f\r\n", PontoAluguel[i][paX], PontoAluguel[i][paY], PontoAluguel[i][paZ]);
fwrite(arq, linha);
}
}
fclose(arq);
return 1;
}
stock VB_CarregarPontosAluguel()
{
if(!fexist(ARQUIVO_ALUGUEL_MOTOS)) return 0;
new File:arq = fopen(ARQUIVO_ALUGUEL_MOTOS, io_read);
if(!arq) return 0;
new linha[128], Float:x, Float:y, Float:z;
while(fread(arq, linha))
{
if(sscanf(linha, "p<|>fff", x, y, z) == 0)
{
VB_CriarPontoAluguel(x, y, z, false);
}
}
fclose(arq);
return 1;
}
stock VB_ProcessarAluguel(playerid, modelo, preco, const nome_moto[])
{
if(GetPlayerMoneyEx(playerid) < preco)
{
SendClientMessage(playerid, 0xFF5252FF, "[ALUGUEL] Voce nao tem dinheiro suficiente para alugar esta moto!");
return 0;
}
VB_CancelarTimerAluguel(playerid);
if(g_MotoAlugadaID[playerid] != INVALID_VEHICLE_ID)
{
DestroyVehicle(g_MotoAlugadaID[playerid]);
g_MotoAlugadaID[playerid] = INVALID_VEHICLE_ID;
}
GivePlayerMoneyEx(playerid, -preco);
new Float:x, Float:y, Float:z, Float:ang;
GetPlayerPos(playerid, x, y, z);
GetPlayerFacingAngle(playerid, ang);
g_MotoAlugadaID[playerid] = CreateVehicle(modelo, x, y, z + 0.5, ang, 1, 1, -1);
PutPlayerInVehicle(playerid, g_MotoAlugadaID[playerid], 0);
new msg[144];
format(msg, sizeof(msg), "{1E88E5}[VIRTUAL BOOST] {FFFFFF}Voce alugou uma {FFEB3B}%s {FFFFFF}por {4CAF50}$%d{FFFFFF}! Se sair dela por mais de 2 min, sera recolhida.", nome_moto, preco);
SendClientMessage(playerid, -1, msg);
return 1;
}
// =========================================================================
// COMANDOS
// =========================================================================
CMD:vbalugar(playerid, params[])
{
if(PlayerInfo[playerid][pAdmin] < 1342)
return SendClientMessage(playerid, 0xFF5252FF, "[ERRO] Voce nao tem permissao (Admin 1342+) para usar este comando.");
new Float:x, Float:y, Float:z;
GetPlayerPos(playerid, x, y, z);
new id = VB_CriarPontoAluguel(x, y, z, true);
if(id == -1)
return SendClientMessage(playerid, 0xFF5252FF, "[ERRO] Limite maximo de pontos de aluguel atingido!");
new msg[128];
format(msg, sizeof(msg), "{4CAF50}[SUCESSO] {FFFFFF}Ponto de Aluguel de Motos #%d criado e salvo nesta posicao!", id);
SendClientMessage(playerid, -1, msg);
return 1;
}
CMD:vbdeletar(playerid, params[])
{
    if(PlayerInfo[playerid][pAdmin] < 1342)
        return SendClientMessage(playerid, 0xFF5252FF, "[ERRO] Voce nao tem permissao (Admin 1342+) para usar este comando.");

    for(new i = 0; i < MAX_PONTOS_ALUGUEL; i++)
    {
        if(PontoAluguel[i][paCriado] && IsPlayerInRangeOfPoint(playerid, 3.0, PontoAluguel[i][paX], PontoAluguel[i][paY], PontoAluguel[i][paZ]))
        {
            PontoAluguel[i][paCriado] = false;
            DestroyDynamicPickup(PontoAluguel[i][paPickup]);
            DestroyDynamic3DTextLabel(PontoAluguel[i][paLabel]);
            
            VB_SalvarPontosAluguel();

            new msg[96];
            format(msg, sizeof(msg), "{4CAF50}[SUCESSO] {FFFFFF}Ponto de Aluguel de Motos #%d removido e salvo!", i);
            return SendClientMessage(playerid, -1, msg);
        }
    }

    SendClientMessage(playerid, 0xFF5252FF, "[ERRO] Voce nao esta perto de nenhum ponto de aluguel (chegue a menos de 3 metros).");
    return 1;
}
CMD:vbdesalugar(playerid, params[])
{
if(g_MotoAlugadaID[playerid] == INVALID_VEHICLE_ID)
return SendClientMessage(playerid, 0xFF5252FF, "[ALUGUEL] Voce nao possui nenhuma moto alugada no momento.");
VB_CancelarTimerAluguel(playerid);
DestroyVehicle(g_MotoAlugadaID[playerid]);
g_MotoAlugadaID[playerid] = INVALID_VEHICLE_ID;
SendClientMessage(playerid, 0x1E88E5FF, "[ALUGUEL] Voce devolveu sua moto alugada.");
return 1;
}
// =========================================================================
// HOOKS AUTOMATICOS
// =========================================================================
public OnGameModeInit()
{
VB_Aluguel_Init();
#if defined VBAlug_OnGameModeInit
return VBAlug_OnGameModeInit();
#else
return 1;
#endif
}
#if defined _ALS_OnGameModeInit
#undef OnGameModeInit
#else
#define _ALS_OnGameModeInit
#endif
#define OnGameModeInit VBAlug_OnGameModeInit
#if defined VBAlug_OnGameModeInit
forward VBAlug_OnGameModeInit();
#endif
public OnPlayerConnect(playerid)
{
g_MotoAlugadaID[playerid] = INVALID_VEHICLE_ID;
g_MenuAluguelAberto[playerid] = false;
g_TimerDespawnAluguel[playerid] = -1;
VB_CriarPlayerTextDraws(playerid);
#if defined VBAlug_OnPlayerConnect
return VBAlug_OnPlayerConnect(playerid);
#else
return 1;
#endif
}
#if defined _ALS_OnPlayerConnect
#undef OnPlayerConnect
#else
#define _ALS_OnPlayerConnect
#endif
#define OnPlayerConnect VBAlug_OnPlayerConnect
#if defined VBAlug_OnPlayerConnect
forward VBAlug_OnPlayerConnect(playerid);
#endif
public OnPlayerDisconnect(playerid, reason)
{
VB_CancelarTimerAluguel(playerid);
if(g_MotoAlugadaID[playerid] != INVALID_VEHICLE_ID)
{
DestroyVehicle(g_MotoAlugadaID[playerid]);
g_MotoAlugadaID[playerid] = INVALID_VEHICLE_ID;
}
#if defined VBAlug_OnPlayerDisconnect
return VBAlug_OnPlayerDisconnect(playerid, reason);
#else
return 1;
#endif
}
#if defined _ALS_OnPlayerDisconnect
#undef OnPlayerDisconnect
#else
#define _ALS_OnPlayerDisconnect
#endif
#define OnPlayerDisconnect VBAlug_OnPlayerDisconnect
#if defined VBAlug_OnPlayerDisconnect
forward VBAlug_OnPlayerDisconnect(playerid, reason);
#endif
public OnPlayerStateChange(playerid, newstate, oldstate)
{
// Saiu da moto alugada -> Inicia contagem de 2 minutos
if(oldstate == PLAYER_STATE_DRIVER && newstate == PLAYER_STATE_ONFOOT)
{
if(g_MotoAlugadaID[playerid] != INVALID_VEHICLE_ID)
{
VB_CancelarTimerAluguel(playerid);
g_TimerDespawnAluguel[playerid] = SetTimerEx("VB_TimerDestruirMoto", TEMPO_DESPAWN_ALUGUEL, false, "d", playerid);
SendClientMessage(playerid, 0xFFEB3BFF, "[ALUGUEL] Voce desceu da moto. Se nao voltar em 2 minutos, ela sera recolhida!");
}
}
// Voltou para a moto alugada -> Cancela o timer
else if(newstate == PLAYER_STATE_DRIVER)
{
if(GetPlayerVehicleID(playerid) == g_MotoAlugadaID[playerid])
{
VB_CancelarTimerAluguel(playerid);
}
}
#if defined VBAlug_OnPlayerStateChange
return VBAlug_OnPlayerStateChange(playerid, newstate, oldstate);
#else
return 1;
#endif
}
#if defined _ALS_OnPlayerStateChange
#undef OnPlayerStateChange
#else
#define _ALS_OnPlayerStateChange
#endif
#define OnPlayerStateChange VBAlug_OnPlayerStateChange
#if defined VBAlug_OnPlayerStateChange
forward VBAlug_OnPlayerStateChange(playerid, newstate, oldstate);
#endif
public OnPlayerKeyStateChange(playerid, newkeys, oldkeys)
{
if((newkeys & TECLA_ABRIR_ALUGUEL) && !(oldkeys & TECLA_ABRIR_ALUGUEL) && !IsPlayerInAnyVehicle(playerid))
{
for(new i = 0; i < MAX_PONTOS_ALUGUEL; i++)
{
if(PontoAluguel[i][paCriado] && IsPlayerInRangeOfPoint(playerid, 2.0, PontoAluguel[i][paX], PontoAluguel[i][paY], PontoAluguel[i][paZ]))
{
VB_AbrirMenuAluguel(playerid);
break;
}
}
}
#if defined VBAlug_OnPlayerKeyStateChange
return VBAlug_OnPlayerKeyStateChange(playerid, newkeys, oldkeys);
#else
return 1;
#endif
}
#if defined _ALS_OnPlayerKeyStateChange
#undef OnPlayerKeyStateChange
#else
#define _ALS_OnPlayerKeyStateChange
#endif
#define OnPlayerKeyStateChange VBAlug_OnPlayerKeyStateChange
#if defined VBAlug_OnPlayerKeyStateChange
forward VBAlug_OnPlayerKeyStateChange(playerid, newkeys, oldkeys);
#endif
public OnPlayerClickTextDraw(playerid, Text:clickedid)
{
if(g_MenuAluguelAberto[playerid])
{
if(clickedid == Text:INVALID_TEXT_DRAW || clickedid == g_TDAluguelFechar)
{
VB_FecharMenuAluguel(playerid);
return 1;
}
if(clickedid == g_TDAluguelBtn1)
{
VB_FecharMenuAluguel(playerid);
VB_ProcessarAluguel(playerid, MODELO_FAGGIO, PRECO_FAGGIO, "Faggio");
return 1;
}
if(clickedid == g_TDAluguelBtn2)
{
VB_FecharMenuAluguel(playerid);
VB_ProcessarAluguel(playerid, MODELO_BF400, PRECO_BF400, "BF-400");
return 1;
}
}
#if defined VBAlug_OnPlayerClickTextDraw
return VBAlug_OnPlayerClickTextDraw(playerid, clickedid);
#else
return 0;
#endif
}
#if defined _ALS_OnPlayerClickTextDraw
#undef OnPlayerClickTextDraw
#else
#define _ALS_OnPlayerClickTextDraw
#endif
#define OnPlayerClickTextDraw VBAlug_OnPlayerClickTextDraw
#if defined VBAlug_OnPlayerClickTextDraw
forward VBAlug_OnPlayerClickTextDraw(playerid, Text:clickedid);
#endif