/*
    Sistema de Concessionaria Virtual Boost (TextDraw Arredondada + Preview 360 + Cores + Placa VB-XXXX)
    Virtual Boost Roleplay
*/

#if defined _VB_CONCESSIONARIA_INCLUDED
    #endinput
#endif
#define _VB_CONCESSIONARIA_INCLUDED

// Coordenadas de entrega do veiculo comprado (LS)
#define CONCE_SPAWN_X       1134.7218
#define CONCE_SPAWN_Y       -1689.7115
#define CONCE_SPAWN_Z       13.7722
#define CONCE_SPAWN_ANG     1.4368

enum eConceVeiculo
{
    cvNome[32],
    cvModelo,
    cvPreco
};

// Catalogo Completo da Concessionaria (34 Veiculos)
new const ConceCatalogo[][eConceVeiculo] =
{
    {"Blista Compact",      496, 180000},
    {"Parati",              561, 90000},
    {"Burrito",             482, 500000},
    {"Sabre",               475, 120000},
    {"Virgo",               491, 50000},
    {"Sentinel",            405, 200000},
    {"Landstalker",         400, 350000},
    {"R1",                  522, 3500000},
    {"BF-400",              581, 2500000},
    {"Wayfarer",            586, 2800000},
    {"Quad",                471, 4900000},
    {"CRF",                 468, 1000000},
    {"Faggio",              462, 10000},
    {"Freeway",             463, 800000},
    {"PCJ-600",             461, 1000000},
    {"Admiral",             445, 380000},
    {"Premier",             426, 380000},
    {"Previon",             436, 500000},
    {"Rancher",             489, 1000000},
    {"Regina",              479, 900000},
    {"Washington",          421, 900000},
    {"Esperanto",           419, 295000},
    {"Solair",              458, 380000},
    {"Bravura",             401, 400000},
    {"Manana",              410, 150000},
    {"Tampa",               549, 30000},
    {"Picador",             600, 30000},
    {"Stretch (Limousine)", 409, 200000000},
    {"Monster Truck",       556, 5800000},
    {"Elegy",               562, 1200000},
    {"ZR-350",              477, 8000000},
    {"Bullet",              541, 3000000},
    {"Hotring Racer",       494, 1500000},
    {"Hotknife",            434, 3000000}
};

// Paleta de 8 Cores (ID SA-MP + Cor RGBA para o botao na TD)
new const ConceCoresID[8]   = {1, 0, 79, 3, 6, 86, 126, 15};
new const ConceCoresRGBA[8] = {0xFFFFFFFF, 0x111111FF, 0x00B4D8FF, 0xE53935FF, 0xFDD835FF, 0x2E7D32FF, 0x8E24AAFF, 0x757575FF};

// Controle por Jogador
new bool:g_ConceAberta[MAX_PLAYERS];
new g_ConceIndice[MAX_PLAYERS];
new g_ConceCorIdx[MAX_PLAYERS];
new Float:g_ConceRotZ[MAX_PLAYERS];

// PlayerTextDraws (Sob demanda - zero conflito com Login)
new PlayerText:p_ConceBase[MAX_PLAYERS][16];
new PlayerText:p_ConceUI[MAX_PLAYERS][14];
new PlayerText:p_ConceCores[MAX_PLAYERS][8];

// =========================================================================
// RESET E DESTRUICAO DE TEXTDRAWS
// =========================================================================
stock VB_ResetarVarsConce(playerid)
{
    for(new i = 0; i < 16; i++) p_ConceBase[playerid][i] = PlayerText:INVALID_TEXT_DRAW;
    for(new i = 0; i < 14; i++) p_ConceUI[playerid][i] = PlayerText:INVALID_TEXT_DRAW;
    for(new i = 0; i < 8; i++)  p_ConceCores[playerid][i] = PlayerText:INVALID_TEXT_DRAW;
}

stock VB_FecharConcessionaria(playerid)
{
    g_ConceAberta[playerid] = false;

    for(new i = 0; i < 16; i++)
    {
        if(p_ConceBase[playerid][i] != PlayerText:INVALID_TEXT_DRAW)
        {
            PlayerTextDrawDestroy(playerid, p_ConceBase[playerid][i]);
            p_ConceBase[playerid][i] = PlayerText:INVALID_TEXT_DRAW;
        }
    }
    for(new i = 0; i < 14; i++)
    {
        if(p_ConceUI[playerid][i] != PlayerText:INVALID_TEXT_DRAW)
        {
            PlayerTextDrawDestroy(playerid, p_ConceUI[playerid][i]);
            p_ConceUI[playerid][i] = PlayerText:INVALID_TEXT_DRAW;
        }
    }
    for(new i = 0; i < 8; i++)
    {
        if(p_ConceCores[playerid][i] != PlayerText:INVALID_TEXT_DRAW)
        {
            PlayerTextDrawDestroy(playerid, p_ConceCores[playerid][i]);
            p_ConceCores[playerid][i] = PlayerText:INVALID_TEXT_DRAW;
        }
    }
    CancelSelectTextDraw(playerid);
}

// =========================================================================
// ABRIR CONCESSIONARIA ARREDONDADA (AZUL CIANO -> ESCURO)
// =========================================================================
stock VB_AbrirConcessionaria(playerid)
{
    if(g_ConceAberta[playerid]) VB_FecharConcessionaria(playerid);

    g_ConceAberta[playerid] = true;
    g_ConceIndice[playerid] = 0;
    g_ConceCorIdx[playerid] = 0;
    g_ConceRotZ[playerid]   = -45.0;

        // --- BASE DA CONCESSIONARIA (p_ConceBase) ---
    p_ConceBase[playerid][0] = CreatePlayerTextDraw(playerid, 148.0, 93.0, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, p_ConceBase[playerid][0], 26.0, 26.0);
    PlayerTextDrawColor(playerid, p_ConceBase[playerid][0], 0x00B4D8FF);
    PlayerTextDrawFont(playerid, p_ConceBase[playerid][0], 4);

    p_ConceBase[playerid][1] = CreatePlayerTextDraw(playerid, 466.0, 93.0, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, p_ConceBase[playerid][1], 26.0, 26.0);
    PlayerTextDrawColor(playerid, p_ConceBase[playerid][1], 0x0077B6FF);
    PlayerTextDrawFont(playerid, p_ConceBase[playerid][1], 4);

    p_ConceBase[playerid][2] = CreatePlayerTextDraw(playerid, 148.0, 351.0, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, p_ConceBase[playerid][2], 26.0, 26.0);
    PlayerTextDrawColor(playerid, p_ConceBase[playerid][2], 0x03045EFF);
    PlayerTextDrawFont(playerid, p_ConceBase[playerid][2], 4);

    p_ConceBase[playerid][3] = CreatePlayerTextDraw(playerid, 466.0, 351.0, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, p_ConceBase[playerid][3], 26.0, 26.0);
    PlayerTextDrawColor(playerid, p_ConceBase[playerid][3], 0x03045EFF);
    PlayerTextDrawFont(playerid, p_ConceBase[playerid][3], 4);

    // Barras da Borda Degrade
    p_ConceBase[playerid][4] = CreatePlayerTextDraw(playerid, 161.0, 95.0, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, p_ConceBase[playerid][4], 318.0, 140.0);
    PlayerTextDrawColor(playerid, p_ConceBase[playerid][4], 0x0096C7FF);
    PlayerTextDrawFont(playerid, p_ConceBase[playerid][4], 4);

    p_ConceBase[playerid][5] = CreatePlayerTextDraw(playerid, 161.0, 235.0, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, p_ConceBase[playerid][5], 318.0, 140.0);
    PlayerTextDrawColor(playerid, p_ConceBase[playerid][5], 0x03045EFF);
    PlayerTextDrawFont(playerid, p_ConceBase[playerid][5], 4);

    p_ConceBase[playerid][6] = CreatePlayerTextDraw(playerid, 150.0, 106.0, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, p_ConceBase[playerid][6], 340.0, 129.0);
    PlayerTextDrawColor(playerid, p_ConceBase[playerid][6], 0x0096C7FF);
    PlayerTextDrawFont(playerid, p_ConceBase[playerid][6], 4);

    p_ConceBase[playerid][7] = CreatePlayerTextDraw(playerid, 150.0, 235.0, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, p_ConceBase[playerid][7], 340.0, 129.0);
    PlayerTextDrawColor(playerid, p_ConceBase[playerid][7], 0x03045EFF);
    PlayerTextDrawFont(playerid, p_ConceBase[playerid][7], 4);

    // --- MIOLO ESCURO ARREDONDADO (X: 153..487, Y: 98..372) ---
    p_ConceBase[playerid][8] = CreatePlayerTextDraw(playerid, 151.0, 96.0, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, p_ConceBase[playerid][8], 22.0, 22.0);
    PlayerTextDrawColor(playerid, p_ConceBase[playerid][8], 0x0D1117FF);
    PlayerTextDrawFont(playerid, p_ConceBase[playerid][8], 4);

    p_ConceBase[playerid][9] = CreatePlayerTextDraw(playerid, 467.0, 96.0, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, p_ConceBase[playerid][9], 22.0, 22.0);
    PlayerTextDrawColor(playerid, p_ConceBase[playerid][9], 0x0D1117FF);
    PlayerTextDrawFont(playerid, p_ConceBase[playerid][9], 4);

    p_ConceBase[playerid][10] = CreatePlayerTextDraw(playerid, 151.0, 352.0, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, p_ConceBase[playerid][10], 22.0, 22.0);
    PlayerTextDrawColor(playerid, p_ConceBase[playerid][10], 0x0D1117FF);
    PlayerTextDrawFont(playerid, p_ConceBase[playerid][10], 4);

    p_ConceBase[playerid][11] = CreatePlayerTextDraw(playerid, 467.0, 352.0, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, p_ConceBase[playerid][11], 22.0, 22.0);
    PlayerTextDrawColor(playerid, p_ConceBase[playerid][11], 0x0D1117FF);
    PlayerTextDrawFont(playerid, p_ConceBase[playerid][11], 4);

    p_ConceBase[playerid][12] = CreatePlayerTextDraw(playerid, 162.0, 98.0, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, p_ConceBase[playerid][12], 316.0, 274.0);
    PlayerTextDrawColor(playerid, p_ConceBase[playerid][12], 0x0D1117FF);
    PlayerTextDrawFont(playerid, p_ConceBase[playerid][12], 4);

    p_ConceBase[playerid][13] = CreatePlayerTextDraw(playerid, 153.0, 107.0, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, p_ConceBase[playerid][13], 334.0, 256.0);
    PlayerTextDrawColor(playerid, p_ConceBase[playerid][13], 0x59677AFF);
    PlayerTextDrawFont(playerid, p_ConceBase[playerid][13], 4);

    // Cabecalho Azul Ciano Escuro
    p_ConceBase[playerid][14] = CreatePlayerTextDraw(playerid, 160.0, 103.0, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, p_ConceBase[playerid][14], 320.0, 24.0);
    PlayerTextDrawColor(playerid, p_ConceBase[playerid][14], 0x005F73FF);
    PlayerTextDrawFont(playerid, p_ConceBase[playerid][14], 4);

    // Palco Escuro do Veiculo 3D
    p_ConceBase[playerid][15] = CreatePlayerTextDraw(playerid, 165.0, 134.0, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, p_ConceBase[playerid][15], 310.0, 145.0);
    PlayerTextDrawColor(playerid, p_ConceBase[playerid][15], 0x161B22FF);
    PlayerTextDrawFont(playerid, p_ConceBase[playerid][15], 4);

    for(new i = 0; i < 16; i++)
    {
        PlayerTextDrawSetShadow(playerid, p_ConceBase[playerid][i], 0);
        PlayerTextDrawSetOutline(playerid, p_ConceBase[playerid][i], 0);
        PlayerTextDrawShow(playerid, p_ConceBase[playerid][i]);
    }

    // --- ELEMENTOS INTERATIVOS (p_ConceUI) ---
    // 0: Titulo
    p_ConceUI[playerid][0] = CreatePlayerTextDraw(playerid, 168.0, 108.0, "CONCESSIONARIA VIRTUAL BOOST");
    PlayerTextDrawFont(playerid, p_ConceUI[playerid][0], 2);
    PlayerTextDrawLetterSize(playerid, p_ConceUI[playerid][0], 0.25, 1.25);
    PlayerTextDrawColor(playerid, p_ConceUI[playerid][0], -1);
    PlayerTextDrawSetShadow(playerid, p_ConceUI[playerid][0], 0);
    PlayerTextDrawSetOutline(playerid, p_ConceUI[playerid][0], 0);

    // 1: Botao Fechar [X]
    p_ConceUI[playerid][1] = CreatePlayerTextDraw(playerid, 468.0, 107.0, "X");
    PlayerTextDrawAlignment(playerid, p_ConceUI[playerid][1], 2);
    PlayerTextDrawFont(playerid, p_ConceUI[playerid][1], 2);
    PlayerTextDrawLetterSize(playerid, p_ConceUI[playerid][1], 0.28, 1.30);
    PlayerTextDrawTextSize(playerid, p_ConceUI[playerid][1], 16.0, 18.0);
    PlayerTextDrawColor(playerid, p_ConceUI[playerid][1], 0xFF5252FF);
    PlayerTextDrawUseBox(playerid, p_ConceUI[playerid][1], 1);
    PlayerTextDrawBoxColor(playerid, p_ConceUI[playerid][1], 0x00000055);
    PlayerTextDrawSetShadow(playerid, p_ConceUI[playerid][1], 0);
    PlayerTextDrawSetOutline(playerid, p_ConceUI[playerid][1], 0);
    PlayerTextDrawSetSelectable(playerid, p_ConceUI[playerid][1], 1);

    // 2: Preview 3D do Veiculo
    p_ConceUI[playerid][2] = CreatePlayerTextDraw(playerid, 235.0, 138.0, "");
    PlayerTextDrawFont(playerid, p_ConceUI[playerid][2], 5);
    PlayerTextDrawTextSize(playerid, p_ConceUI[playerid][2], 170.0, 125.0);
    PlayerTextDrawBackgroundColor(playerid, p_ConceUI[playerid][2], 0x00000000);
    PlayerTextDrawColor(playerid, p_ConceUI[playerid][2], -1);
    PlayerTextDrawSetShadow(playerid, p_ConceUI[playerid][2], 0);
    PlayerTextDrawSetOutline(playerid, p_ConceUI[playerid][2], 0);

    // 3: Nome do Veiculo + Contador (1/34)
    p_ConceUI[playerid][3] = CreatePlayerTextDraw(playerid, 172.0, 140.0, "Blista Compact (1/34)");
    PlayerTextDrawFont(playerid, p_ConceUI[playerid][3], 2);
    PlayerTextDrawLetterSize(playerid, p_ConceUI[playerid][3], 0.24, 1.15);
    PlayerTextDrawColor(playerid, p_ConceUI[playerid][3], 0x90E0EFFF);
    PlayerTextDrawSetShadow(playerid, p_ConceUI[playerid][3], 0);
    PlayerTextDrawSetOutline(playerid, p_ConceUI[playerid][3], 0);

    // 4: Preco do Veiculo
    p_ConceUI[playerid][4] = CreatePlayerTextDraw(playerid, 468.0, 140.0, "~g~$180000");
    PlayerTextDrawAlignment(playerid, p_ConceUI[playerid][4], 3);
    PlayerTextDrawFont(playerid, p_ConceUI[playerid][4], 2);
    PlayerTextDrawLetterSize(playerid, p_ConceUI[playerid][4], 0.26, 1.20);
    PlayerTextDrawColor(playerid, p_ConceUI[playerid][4], -1);
    PlayerTextDrawSetShadow(playerid, p_ConceUI[playerid][4], 0);
    PlayerTextDrawSetOutline(playerid, p_ConceUI[playerid][4], 0);

    // 5: Botao < ANTERIOR
    p_ConceUI[playerid][5] = CreatePlayerTextDraw(playerid, 198.0, 200.0, "< ANTERIOR");
    PlayerTextDrawAlignment(playerid, p_ConceUI[playerid][5], 2);
    PlayerTextDrawFont(playerid, p_ConceUI[playerid][5], 2);
    PlayerTextDrawLetterSize(playerid, p_ConceUI[playerid][5], 0.19, 1.05);
    PlayerTextDrawTextSize(playerid, p_ConceUI[playerid][5], 16.0, 56.0);
    PlayerTextDrawColor(playerid, p_ConceUI[playerid][5], -1);
    PlayerTextDrawUseBox(playerid, p_ConceUI[playerid][5], 1);
    PlayerTextDrawBoxColor(playerid, p_ConceUI[playerid][5], 0x0077B6AA);
    PlayerTextDrawSetShadow(playerid, p_ConceUI[playerid][5], 0);
    PlayerTextDrawSetOutline(playerid, p_ConceUI[playerid][5], 0);
    PlayerTextDrawSetSelectable(playerid, p_ConceUI[playerid][5], 1);

        // 6: Botao PROXIMO >
    p_ConceUI[playerid][6] = CreatePlayerTextDraw(playerid, 442.0, 200.0, "PROXIMO >");
    PlayerTextDrawAlignment(playerid, p_ConceUI[playerid][6], 2);
    PlayerTextDrawFont(playerid, p_ConceUI[playerid][6], 2);
    PlayerTextDrawLetterSize(playerid, p_ConceUI[playerid][6], 0.19, 1.05);
    PlayerTextDrawTextSize(playerid, p_ConceUI[playerid][6], 16.0, 56.0);
    PlayerTextDrawColor(playerid, p_ConceUI[playerid][6], -1);
    PlayerTextDrawUseBox(playerid, p_ConceUI[playerid][6], 1);
    PlayerTextDrawBoxColor(playerid, p_ConceUI[playerid][6], 0x0077B6AA);
    PlayerTextDrawSetShadow(playerid, p_ConceUI[playerid][6], 0);
    PlayerTextDrawSetOutline(playerid, p_ConceUI[playerid][6], 0);
    PlayerTextDrawSetSelectable(playerid, p_ConceUI[playerid][6], 1);

    // 7: Botao < GIRAR 360
    p_ConceUI[playerid][7] = CreatePlayerTextDraw(playerid, 275.0, 260.0, "< GIRAR");
    PlayerTextDrawAlignment(playerid, p_ConceUI[playerid][7], 2);
    PlayerTextDrawFont(playerid, p_ConceUI[playerid][7], 2);
    PlayerTextDrawLetterSize(playerid, p_ConceUI[playerid][7], 0.18, 0.95);
    PlayerTextDrawTextSize(playerid, p_ConceUI[playerid][7], 14.0, 55.0);
    PlayerTextDrawColor(playerid, p_ConceUI[playerid][7], 0xCAF0F8FF);
    PlayerTextDrawUseBox(playerid, p_ConceUI[playerid][7], 1);
    PlayerTextDrawBoxColor(playerid, p_ConceUI[playerid][7], 0x00000088);
    PlayerTextDrawSetShadow(playerid, p_ConceUI[playerid][7], 0);
    PlayerTextDrawSetOutline(playerid, p_ConceUI[playerid][7], 0);
    PlayerTextDrawSetSelectable(playerid, p_ConceUI[playerid][7], 1);

    // 8: Botao GIRAR 360 >
    p_ConceUI[playerid][8] = CreatePlayerTextDraw(playerid, 365.0, 260.0, "GIRAR >");
    PlayerTextDrawAlignment(playerid, p_ConceUI[playerid][8], 2);
    PlayerTextDrawFont(playerid, p_ConceUI[playerid][8], 2);
    PlayerTextDrawLetterSize(playerid, p_ConceUI[playerid][8], 0.18, 0.95);
    PlayerTextDrawTextSize(playerid, p_ConceUI[playerid][8], 14.0, 55.0);
    PlayerTextDrawColor(playerid, p_ConceUI[playerid][8], 0xCAF0F8FF);
    PlayerTextDrawUseBox(playerid, p_ConceUI[playerid][8], 1);
    PlayerTextDrawBoxColor(playerid, p_ConceUI[playerid][8], 0x00000088);
    PlayerTextDrawSetShadow(playerid, p_ConceUI[playerid][8], 0);
    PlayerTextDrawSetOutline(playerid, p_ConceUI[playerid][8], 0);
    PlayerTextDrawSetSelectable(playerid, p_ConceUI[playerid][8], 1);

    // 9: Label ESCOLHA A COR
    p_ConceUI[playerid][9] = CreatePlayerTextDraw(playerid, 168.0, 286.0, "ESCOLHA A COR DA PINTURA:");
    PlayerTextDrawFont(playerid, p_ConceUI[playerid][9], 2);
    PlayerTextDrawLetterSize(playerid, p_ConceUI[playerid][9], 0.19, 0.95);
    PlayerTextDrawColor(playerid, p_ConceUI[playerid][9], 0x90E0EFFF);
    PlayerTextDrawSetShadow(playerid, p_ConceUI[playerid][9], 0);
    PlayerTextDrawSetOutline(playerid, p_ConceUI[playerid][9], 0);

    // 10: Info Placa VB-XXXX
    p_ConceUI[playerid][10] = CreatePlayerTextDraw(playerid, 472.0, 286.0, "PLACA: ~b~VB-XXXX");
    PlayerTextDrawAlignment(playerid, p_ConceUI[playerid][10], 3);
    PlayerTextDrawFont(playerid, p_ConceUI[playerid][10], 2);
    PlayerTextDrawLetterSize(playerid, p_ConceUI[playerid][10], 0.19, 0.95);
    PlayerTextDrawColor(playerid, p_ConceUI[playerid][10], -1);
    PlayerTextDrawSetShadow(playerid, p_ConceUI[playerid][10], 0);
    PlayerTextDrawSetOutline(playerid, p_ConceUI[playerid][10], 0);

    // 11: Botao COMPRAR VEICULO
    p_ConceUI[playerid][11] = CreatePlayerTextDraw(playerid, 320.0, 336.0, "COMPRAR VEICULO");
    PlayerTextDrawAlignment(playerid, p_ConceUI[playerid][11], 2);
    PlayerTextDrawFont(playerid, p_ConceUI[playerid][11], 2);
    PlayerTextDrawLetterSize(playerid, p_ConceUI[playerid][11], 0.25, 1.30);
    PlayerTextDrawTextSize(playerid, p_ConceUI[playerid][11], 18.0, 150.0);
    PlayerTextDrawColor(playerid, p_ConceUI[playerid][11], -1);
    PlayerTextDrawUseBox(playerid, p_ConceUI[playerid][11], 1);
    PlayerTextDrawBoxColor(playerid, p_ConceUI[playerid][11], 0x0096C7FF);
    PlayerTextDrawSetShadow(playerid, p_ConceUI[playerid][11], 0);
    PlayerTextDrawSetOutline(playerid, p_ConceUI[playerid][11], 0);
    PlayerTextDrawSetSelectable(playerid, p_ConceUI[playerid][11], 1);

    // --- 8 BOTOES DE CORES CLICAVEIS ---
    for(new c = 0; c < 8; c++)
    {
        new Float:cx = 168.0 + (c * 38.0);
        p_ConceCores[playerid][c] = CreatePlayerTextDraw(playerid, cx, 302.0, "LD_SPAC:white");
        PlayerTextDrawTextSize(playerid, p_ConceCores[playerid][c], 28.0, 18.0);
        PlayerTextDrawColor(playerid, p_ConceCores[playerid][c], ConceCoresRGBA[c]);
        PlayerTextDrawFont(playerid, p_ConceCores[playerid][c], 4);
        PlayerTextDrawSetShadow(playerid, p_ConceCores[playerid][c], 0);
        PlayerTextDrawSetOutline(playerid, p_ConceCores[playerid][c], 0);
        PlayerTextDrawSetSelectable(playerid, p_ConceCores[playerid][c], 1);
        PlayerTextDrawShow(playerid, p_ConceCores[playerid][c]);
    }

	VB_AtualizarPreviewConce(playerid);
	for(new i = 0; i < 12; i++)
	{
	PlayerTextDrawShow(playerid, p_ConceUI[playerid][i]);
	}
	SelectTextDraw(playerid, 0x00B4D8FF);
	}
	// =========================================================================
	// ATUALIZA MODELO 3D, ROTACAO, COR E PRECO EM TEMPO REAL
	// =========================================================================
	stock VB_AtualizarPreviewConce(playerid)
	{
	new idx = g_ConceIndice[playerid];
	new corID = ConceCoresID[g_ConceCorIdx[playerid]];
	new total = sizeof(ConceCatalogo);
	new strNome[64], strPreco[32];
	format(strNome, sizeof(strNome), "%s (%d/%d)", ConceCatalogo[idx][cvNome], idx + 1, total);
	format(strPreco, sizeof(strPreco), "~g~$%d", ConceCatalogo[idx][cvPreco]);
	PlayerTextDrawSetString(playerid, p_ConceUI[playerid][3], strNome);
	PlayerTextDrawSetString(playerid, p_ConceUI[playerid][4], strPreco);
	PlayerTextDrawSetPreviewModel(playerid, p_ConceUI[playerid][2], ConceCatalogo[idx][cvModelo]);
	PlayerTextDrawSetPreviewRot(playerid, p_ConceUI[playerid][2], -12.0, 0.0, g_ConceRotZ[playerid], 1.0);
	PlayerTextDrawSetPreviewVehCol(playerid, p_ConceUI[playerid][2], corID, corID);
	PlayerTextDrawShow(playerid, p_ConceUI[playerid][2]);
	}
	// =========================================================================
	// COMPRA E ENTREGA DO VEICULO COM PLACA VB-XXXX
	// =========================================================================
stock VB_ComprarVeiculoConce(playerid)
{
    new idx   = g_ConceIndice[playerid];
    new preco = ConceCatalogo[idx][cvPreco];
    new model = ConceCatalogo[idx][cvModelo];
    new corID = ConceCoresID[g_ConceCorIdx[playerid]];

    if(GetPlayerMoneyEx(playerid) < preco)
    {
        SendClientMessage(playerid, COR_OBS, "ERRO: {ffffff}Voce nao tem dinheiro suficiente, va ate um caixa mais proximo para sacar!");
        return 0;
    }

    new slot = GetSlotVeiculoLivre(playerid);
    if(slot == -1)
    {
        SendClientMessage(playerid, 0xfa4c4cff, "{fa4c4c}ERRO: {ffffff}Voce ja possui o limite maximo de 2 veiculos!");
        return 0;
    }

    VB_FecharConcessionaria(playerid);
    GivePlayerMoneyEx(playerid, -preco);
    SetPlayerPos(playerid, CONCE_SPAWN_X, CONCE_SPAWN_Y, CONCE_SPAWN_Z);

    VeiculoInfo[playerid][slot][vCor1]       = corID;
    VeiculoInfo[playerid][slot][vCor2]       = corID;
    VeiculoInfo[playerid][slot][vModelo]     = model;
    VeiculoInfo[playerid][slot][vEstacionou] = 1;
    VeiculoInfo[playerid][slot][vDono]       = 1;
    VeiculoInfo[playerid][slot][vPos1]       = CONCE_SPAWN_X;
    VeiculoInfo[playerid][slot][vPos2]       = CONCE_SPAWN_Y;
    VeiculoInfo[playerid][slot][vPos3]       = CONCE_SPAWN_Z;
    VeiculoInfo[playerid][slot][vRot]        = CONCE_SPAWN_ANG;
    VeiculoInfo[playerid][slot][vGas]        = 80;

    // Placa personalizada VB-XXXX
    new stringplaca[32];
    new RandomNumeros = 1000 + random(9000);
    format(stringplaca, sizeof(stringplaca), "VB-%04d", RandomNumeros);
    strmid(VeiculoInfo[playerid][slot][vPlaca], stringplaca, 0, strlen(stringplaca), 32);

    VeiculoPessoal[playerid][slot] = AddStaticVehicleEx(
        VeiculoInfo[playerid][slot][vModelo],
        VeiculoInfo[playerid][slot][vPos1],
        VeiculoInfo[playerid][slot][vPos2],
        VeiculoInfo[playerid][slot][vPos3],
        VeiculoInfo[playerid][slot][vRot],
        VeiculoInfo[playerid][slot][vCor1],
        VeiculoInfo[playerid][slot][vCor2],
        80000000
    );
    Gas[VeiculoPessoal[playerid][slot]] = VeiculoInfo[playerid][slot][vGas];
    SetVehicleNumberPlate(VeiculoPessoal[playerid][slot], VeiculoInfo[playerid][slot][vPlaca]);
    PutPlayerInVehicle(playerid, VeiculoPessoal[playerid][slot], 0);

    SalvarVeiculosConce(playerid);

    new msg[144];
    format(msg, sizeof(msg), "{00B4D8}[Concessionaria VB] {ffffff}Voce comprou um {00B4D8}%s {ffffff}(Placa: {FFD166}%s{ffffff} | Slot %d)! Use /veiculo ou o celular para acessar e estacionar.", ConceCatalogo[idx][cvNome], stringplaca, slot + 1);
    SendClientMessage(playerid, -1, msg);
    return 1;
}
	// =========================================================================
	// HOOKS AUTOMATICOS
	// =========================================================================
	public OnPlayerConnect(playerid)
	{
	g_ConceAberta[playerid] = false;
	VB_ResetarVarsConce(playerid);
	#if defined VBConce_OnPlayerConnect
	return VBConce_OnPlayerConnect(playerid);
	#else
	return 1;
	#endif
	}
	#if defined _ALS_OnPlayerConnect
	#undef OnPlayerConnect
	#else
	#define _ALS_OnPlayerConnect
	#endif
	#define OnPlayerConnect VBConce_OnPlayerConnect
	#if defined VBConce_OnPlayerConnect
	forward VBConce_OnPlayerConnect(playerid);
	#endif
	public OnPlayerClickTextDraw(playerid, Text:clickedid)
	{
	if(g_ConceAberta[playerid] && clickedid == Text:INVALID_TEXT_DRAW)
	{
	VB_FecharConcessionaria(playerid);
	return 1;
	}
	#if defined VBConce_OnPlayerClickTextDraw
	return VBConce_OnPlayerClickTextDraw(playerid, clickedid);
	#else
	return 0;
	#endif
	}
	#if defined _ALS_OnPlayerClickTextDraw
	#undef OnPlayerClickTextDraw
	#else
	#define _ALS_OnPlayerClickTextDraw
	#endif
	#define OnPlayerClickTextDraw VBConce_OnPlayerClickTextDraw
	#if defined VBConce_OnPlayerClickTextDraw
	forward VBConce_OnPlayerClickTextDraw(playerid, Text:clickedid);
	#endif
	public OnPlayerClickPlayerTextDraw(playerid, PlayerText:playertextid)
	{
	if(g_ConceAberta[playerid])
	{
	// Fechar [X]
	if(playertextid == p_ConceUI[playerid][1])
	{
	VB_FecharConcessionaria(playerid);
	return 1;
	}
	// < ANTERIOR
	if(playertextid == p_ConceUI[playerid][5])
	{
	g_ConceIndice[playerid]--;
	if(g_ConceIndice[playerid] < 0) g_ConceIndice[playerid] = sizeof(ConceCatalogo) - 1;
	VB_AtualizarPreviewConce(playerid);
	return 1;
	}
	// PROXIMO >
	if(playertextid == p_ConceUI[playerid][6])
	{
	g_ConceIndice[playerid]++;
	if(g_ConceIndice[playerid] >= sizeof(ConceCatalogo)) g_ConceIndice[playerid] = 0;
	VB_AtualizarPreviewConce(playerid);
	return 1;
	}
	// < GIRAR 360
	if(playertextid == p_ConceUI[playerid][7])
	{
	g_ConceRotZ[playerid] -= 30.0;
	if(g_ConceRotZ[playerid] < -360.0) g_ConceRotZ[playerid] += 360.0;
	VB_AtualizarPreviewConce(playerid);
	return 1;
	}
	// GIRAR 360 >
	if(playertextid == p_ConceUI[playerid][8])
	{
	g_ConceRotZ[playerid] += 30.0;
	if(g_ConceRotZ[playerid] > 360.0) g_ConceRotZ[playerid] -= 360.0;
	VB_AtualizarPreviewConce(playerid);
	return 1;
	}
	// COMPRAR VEICULO
	if(playertextid == p_ConceUI[playerid][11])
	{
	VB_ComprarVeiculoConce(playerid);
	return 1;
	}
	// Clique em uma das 8 cores
	for(new c = 0; c < 8; c++)
	{
	if(playertextid == p_ConceCores[playerid][c])
	{
	g_ConceCorIdx[playerid] = c;
	VB_AtualizarPreviewConce(playerid);
	return 1;
	}
	}
	}
	#if defined VBConce_OnPlayerClickPlayerTD
	return VBConce_OnPlayerClickPlayerTD(playerid, playertextid);
	#else
	return 0;
	#endif
	}
	#if defined _ALS_OnPlayerClickPlayerTextDraw
	#undef OnPlayerClickPlayerTextDraw
	#else
	#define _ALS_OnPlayerClickPlayerTextDraw
	#endif
	#define OnPlayerClickPlayerTextDraw VBConce_OnPlayerClickPlayerTD
	#if defined VBConce_OnPlayerClickPlayerTD
	forward VBConce_OnPlayerClickPlayerTD(playerid, PlayerText:playertextid);
	#endif