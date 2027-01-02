#if defined _gps_system_included
    #endinput
#endif
#define _gps_system_included

#define MAX_GPS_CATEGORIAS      15
#define MAX_GPS_LOCAIS          300
#define MAX_ITENS_POR_PAGINA    8

// Tipos de ação ao clicar no local
enum
{
    GPS_TIPO_COORD = 0,     // Coordenada fixa (X, Y, Z)
    GPS_TIPO_BIZZ,          // Usa BizzInfo[id]
    GPS_TIPO_FBIZZ,         // Lista dinâmica de Fazendas (FBizzInfo)
    GPS_TIPO_CMD_CONCE,     // Chama ForT:concessionarias
    GPS_TIPO_CMD_MURO,      // Chama ForT:locationmuro
    GPS_TIPO_PESSOAL        // Abre o menu de locais pessoais (Dialog 87 ou adaptado)
}

enum E_GPS_CATEGORIA
{
    gCatNome[32],
    gCatTipoEspecial // 0 = Normal (abre lista de locais), >0 = Ação direta
}

enum E_GPS_LOCAL
{
    gLocCatID,
    gLocNome[40],
    Float:gLocX,
    Float:gLocY,
    Float:gLocZ,
    gLocBizzID,  // Caso use BizzInfo
    gLocSBizzID  // Caso use SBizzInfo
}


// =========================================================================
// ÁREA DE CONFIGURAÇÃO FÁCIL (ADICIONE NOVAS CATEGORIAS E LOCAIS AQUI)
// =========================================================================

new const GPS_Categorias[][E_GPS_CATEGORIA] =
{
    {"Geral (Los Santos)",          0},                     // ID 0
    {"Empresas Com Interior",       0},                     // ID 1
    {"Empresas Sem Interior",       0},                     // ID 2
    {"Fazendas Com Interior",       GPS_TIPO_FBIZZ},        // ID 3 (Dinâmico)
    {"HQ Organizacoes (LS)",        0},                     // ID 4
    {"HQ Empregos",                 0},                     // ID 5
    {"Tunnings",                    0},                     // ID 6
    {"Concessionarias",             GPS_TIPO_CMD_CONCE},    // ID 7
    {"Territorios",                 0},                     // ID 8
    {"Cativeiros",                  0},                     // ID 9
    {"Locais Pessoais",             GPS_TIPO_PESSOAL},      // ID 10
    {"Locais De Roubo",             0},                     // ID 11
    {"Muros para Pichar",           GPS_TIPO_CMD_MURO}      // ID 12
};

new const GPS_Locais[][E_GPS_LOCAL] =
{
    // Categoria 0: Geral (Los Santos)
    {0, "Spawn Novatos",        1154.1556, -1768.5778, 16.5938, -1, -1},
    {0, "Prefeitura",           1480.9363, -1764.5106, 18.7958, -1, -1},
    {0, "Centro de Licencas",   0.0,       0.0,        0.0,      5, -1},
    {0, "Penitenciaria",        1800.0313, -1578.4762, 14.0753, -1, -1},
    {0, "Hospital",             1172.4507, -1323.4114, 15.4031, -1, -1},
    {0, "Banco",                0.0,       0.0,        0.0,      4, -1},
    {0, "Cartorio",             0.0,       0.0,        0.0,      7, -1},
    {0, "Loterica",             0.0,       0.0,        0.0,      7, -1},
    {0, "Aeroporto",            2038.8027, -2628.9348, 13.1473, -1, -1},
    {0, "Posto Sul",            1939.0465, -1774.6249, 12.9815, -1, -1},
    {0, "Posto Norte",          1005.1104, -939.3833,  41.7744, -1, -1},
    {0, "Motel",                928.6179,  -1716.6448, 13.1408, -1, -1},
    {0, "Puteiro",              2421.4558, -1221.6185, 25.0047, -1, -1},
    {0, "Igreja",               2220.6018, -1351.4034, 23.5651, -1, -1},
    {0, "Ginasio de Lutas",     2224.0061, -1723.6211, 13.1590, -1, -1},
    {0, "Carandiru",            1802.9835, -1575.8446, 13.4062, -1, -1},
    {0, "Estacao de Trem",      1740.2755, -1946.0559, 13.1252, -1, -1},
    {0, "Arena de Duelos",      1214.0134, -1748.3759, 13.5947, -1, -1},
    {0, "Restaurante",          1498.3601, -1583.0319, 13.5469, -1, -1},
    {0, "Loja de Moveis",       1354.9061, -1486.4117, 13.5469, -1, -1},
    {0, "Pizzaria",             2104.8491, -1806.5413, 13.5547, -1, -1},
    {0, "Mercado Negro",        1616.4362, -1498.5625, 14.2313, -1, -1},
	// Categoria 1: Empresas Com Interior
    {1, "Loja de Armas 1",          0.0, 0.0, 0.0, 0,  -1},
    {1, "Loja de Armas 2",          0.0, 0.0, 0.0, 1,  -1},
    {1, "Churrascaria",             0.0, 0.0, 0.0, 2,  -1},
    {1, "Mercado 24/7",             0.0, 0.0, 0.0, 3,  -1},
    {1, "Banco LS",                 0.0, 0.0, 0.0, 4,  -1},
    {1, "Centro de Licencas LS",    0.0, 0.0, 0.0, 5,  -1},
    {1, "Loja de Armas LV",         0.0, 0.0, 0.0, 6,  -1},
    {1, "Loterica LS",              0.0, 0.0, 0.0, 7,  -1},
    {1, "Binco LS",                 0.0, 0.0, 0.0, 8,  -1},
    {1, "Centro de Licencas LV",    0.0, 0.0, 0.0, 9,  -1},
    {1, "Cartorio",                 0.0, 0.0, 0.0, 10, -1},
    {1, "Zip LV",                   0.0, 0.0, 0.0, 11, -1},
	// Categoria 2: Empresas Sem Interior (SBizzInfo)
    {2, "Aluguel de Carros 1 (ID 0)",   0.0, 0.0, 0.0, -1, 0},
    {2, "Aluguel de Carros 2 (ID 1)",   0.0, 0.0, 0.0, -1, 1},
    {2, "Telefonia (ID 2)",             0.0, 0.0, 0.0, -1, 2},
    {2, "Gasolina (ID 3)",              0.0, 0.0, 0.0, -1, 3},
    {2, "Eletricidade (ID 4)",          0.0, 0.0, 0.0, -1, 4},
    {2, "Produtos (ID 5)",              0.0, 0.0, 0.0, -1, 5},
    {2, "Diamante (ID 6)",              0.0, 0.0, 0.0, -1, 6},
    {2, "Comunicacao (ID 7)",           0.0, 0.0, 0.0, -1, 7},
    {2, "Mecanica (ID 8)",              0.0, 0.0, 0.0, -1, 8},
    {2, "Dinamite (ID 9)",              0.0, 0.0, 0.0, -1, 9},
    {2, "PaintBall (ID 10)",            0.0, 0.0, 0.0, -1, 10},
    {2, "Bebida (ID 11)",               0.0, 0.0, 0.0, -1, 11},
    {2, "Maconha (ID 12)",              0.0, 0.0, 0.0, -1, 12},
    {2, "Funeraria (ID 13)",            0.0, 0.0, 0.0, -1, 13},
    {2, "Interiores (ID 14)",           0.0, 0.0, 0.0, -1, 14},
    {2, "Cocaina (ID 15)",              0.0, 0.0, 0.0, -1, 15},
    {2, "Crack (ID 16)",                0.0, 0.0, 0.0, -1, 16},
    {2, "Materiais (ID 17)",            0.0, 0.0, 0.0, -1, 17},
    {2, "Aluguel de Barcos (ID 18)",    0.0, 0.0, 0.0, -1, 18},
    {2, "Agua (ID 19)",                 0.0, 0.0, 0.0, -1, 19},
    {2, "Lixos (ID 20)",                0.0, 0.0, 0.0, -1, 20},
    {2, "Informatica (ID 21)",          0.0, 0.0, 0.0, -1, 21},
    {2, "Fazenda (ID 22)",              0.0, 0.0, 0.0, -1, 22},
	// Categoria 4: HQ Organizacoes (LS)
    {4, "Policia Militar",          1554.9537, -1675.6584, 16.1953, -1, -1},
    {4, "BOPE",                     328.7618,  -1511.8379, 36.0391, -1, -1},
    {4, "Exercito",                 2617.8369, -2406.2451, 13.5204, -1, -1},
    {4, "Medicos",                  1177.7130, -1323.4885, 14.0843, -1, -1},
    {4, "Los Aztecas",              2768.4495, -1942.4139, 13.3573, -1, -1},
    {4, "Taliban",                  -49.7088,  -299.7920,  5.4297,  -1, -1},
    {4, "Governo",                  1480.9232, -1772.3057, 18.7958, -1, -1},
    {4, "Hitmans",                  2322.7329, -1254.3940, 22.5000, -1, -1},
    {4, "Rede Globo",               732.4620,  -1330.7919, 13.5486, -1, -1},
    {4, "Taxistas",                 622.5601,  -1502.2522, 14.7328, -1, -1},
    {4, "PCC",                      1315.5638, -897.8167,  39.5781, -1, -1},
    {4, "Rota",                     1213.5391, -1670.1316, 27.3676, -1, -1},
    {4, "GATE",                     626.9655,  -571.7627,  17.9207, -1, -1},
    {4, "DETRAN",                   2480.8752, -1536.6949, 24.1897, -1, -1},
    {4, "Groove Street",            2495.3481, -1691.1355, 14.7656, -1, -1},
    {4, "Al'Qaeda",                 1106.5432, -299.5826,  74.5391, -1, -1},
    {4, "Policia Civil",            926.6206,  -1221.5797, 16.9583, -1, -1},
    {4, "Ballas",                   1096.4128, -1180.2238, 19.1043, -1, -1},
    {4, "Los Vagos",                2808.1106, -1189.6528, 25.3436, -1, -1},
    {4, "Mafia Yakuza",             691.5710,  -1276.1722, 13.5607, -1, -1},
    {4, "Sons of Anarchy",          681.6890,  -473.3517,  16.5363, -1, -1},
    {4, "Mafia Cosa Nostra",        1497.0920, -687.8906,  95.5633, -1, -1},
    {4, "Comando Vermelho",         2141.4468, -1801.9379, 16.1475, -1, -1},
    {4, "Mayans",                   2256.7544, -44.6466,   26.8834, -1, -1},
    {4, "Policia Federal",          -515.8712, -539.2990,  25.5234, -1, -1},
    {4, "Triads",                   1538.7150, -1477.1356, 9.5000,  -1, -1},
	// Categoria 5: HQ Empregos
    {5, "Advogados",                1657.0415, -1398.4111, 13.5469,  -1, -1},
    {5, "Caminhoneiros",            2339.3728, -2071.5564, 13.5538,  -1, -1},
    {5, "Segurancas",               2031.4399, -1330.1914, 23.9844,  -1, -1},
    {5, "Motoristas de Onibus",     1796.5217, -2344.7175, 13.4911,  -1, -1},
    {5, "Fazendeiros",              -93.6237,  -26.5389,   3.1172,   -1, -1},
    {5, "Lixeiro LS",               2200.0781, -1969.9874, 13.7841,  -1, -1},
    {5, "Agente Penitenciario",     1798.7495, -1578.9437, 14.0894,  -1, -1},
    {5, "Coveiros",                 2225.1819, 2538.0205,  11.0222,  -1, -1},
    {5, "Carteiros",                1441.7911, 2360.0532,  10.8203,  -1, -1},
    {5, "Pizzaboys",                2105.4858, -1806.4725, 13.5547,  -1, -1},

    // Categoria 6: Tunnings
    {6, "Trans Fender (LS)",        1043.0309, -1035.0177, 31.7153,  -1, -1},
    {6, "Wheel Arch Angels (SF)",   -2705.7419, 216.0190,  4.1797,   -1, -1},
    {6, "Lowrider (LS)",            2645.4229, -2030.1050, 13.5469,  -1, -1},
    {6, "Trans Fender (LV)",        2388.5637, 1036.5834,  10.8203,  -1, -1},

    // Categoria 9: Cativeiros
    {9, "Cativeiro 1",              1925.4889, 170.1802,   37.2813,  -1, -1},
    {9, "Cativeiro 2",              2355.7539, -651.5931,  128.0547, -1, -1},
    {9, "Cativeiro 3",              870.3204,  -24.9784,   63.9846,  -1, -1},
    {9, "Cativeiro 4",              33.2466,   -2649.8416, 40.7285,  -1, -1},
	    // Categoria 8: Territorios
    {8, "Morro - Gang LS (Guerra)",     2155.7847, -1010.8846, 62.9648,  -1, -1},
    {8, "Pista de Skate (Drogas)",      1919.1139, -1411.3921, 13.5703,  -1, -1},
    {8, "Parque Gleen (Drogas)",        1869.9398, -1182.6571, 23.8281,  -1, -1},
    {8, "Casarao - Mafia LS (Armas)",   1242.5569, -2036.5902, 60.0824,  -1, -1},
    {8, "Estacao - Mafia LS (Armas)",   1757.1095, -1943.4386, 13.5703,  -1, -1},
    {8, "Motel Abandonado (Especiais)", -13.5814,  -2502.1829, 36.6555,  -1, -1},
    {8, "Mata - Terroristas SF",        -718.5536, -1938.7063, 8.4195,   -1, -1},

    // Categoria 11: Locais De Roubo
    {11, "Banco (LS)",                  0.0, 0.0, 0.0, 4,  -1},
    {11, "Loterica (LS)",               0.0, 0.0, 0.0, 7,  -1},
    {11, "Cartorio (LS)",               0.0, 0.0, 0.0, 10, -1},
    {11, "Puteiro (LS)",                2421.0750, -1224.0087, 25.2284,  -1, -1},
    {11, "Motel (LS)",                  941.0887,  -1717.7104, 13.9699,  -1, -1},
    {11, "Navio",                       -1434.8153, 1479.9121, 1.8672,   -1, -1},
    {11, "Ilha Pirata",                 -2170.5261, -7721.6426, 54.0646, -1, -1},
    {11, "Loja de Armas 1 (LS)",        0.0, 0.0, 0.0, 0,  -1},
    {11, "Loja de Armas 2 (LS)",        0.0, 0.0, 0.0, 1,  -1},
    {11, "Loja de Armas 3 (LS)",        0.0, 0.0, 0.0, 6,  -1}

    // Exemplo para adicionar nas outras categorias:
    // {1, "Loja de Armas 1", X, Y, Z, -1},
    // {4, "Policia Militar", X, Y, Z, -1},
};

// =========================================================================
// VARIÁVEIS DO SISTEMA DE TEXTDRAW
// =========================================================================

new PlayerText:GPS_TD_Fundo[MAX_PLAYERS];
new PlayerText:GPS_TD_Header[MAX_PLAYERS];
new PlayerText:GPS_TD_Titulo[MAX_PLAYERS];
new PlayerText:GPS_TD_Fechar[MAX_PLAYERS];
new PlayerText:GPS_TD_Voltar[MAX_PLAYERS];
new PlayerText:GPS_TD_PagAnt[MAX_PLAYERS];
new PlayerText:GPS_TD_PagProx[MAX_PLAYERS];
new PlayerText:GPS_TD_PagTexto[MAX_PLAYERS];
new PlayerText:GPS_TD_ItemBG[MAX_PLAYERS][MAX_ITENS_POR_PAGINA];
new PlayerText:GPS_TD_ItemTxt[MAX_PLAYERS][MAX_ITENS_POR_PAGINA];

new bool:GPS_Aberto[MAX_PLAYERS];
new GPS_Modo[MAX_PLAYERS];          // 0 = Categorias | 1 = Locais | 2 = Fazendas Dinâmicas
new GPS_CatSelecionada[MAX_PLAYERS];
new GPS_Pagina[MAX_PLAYERS];
new GPS_ItemMapeado[MAX_PLAYERS][MAX_ITENS_POR_PAGINA];

// =========================================================================
// FUNÇÕES DE INTERFACE (TEXTDRAWS)
// =========================================================================

stock GPS_CriarTextDraws(playerid)
{
    // Fundo Principal (Escuro Translúcido)
    GPS_TD_Fundo[playerid] = CreatePlayerTextDraw(playerid, 230.000000, 120.000000, "_");
    PlayerTextDrawBackgroundColor(playerid, GPS_TD_Fundo[playerid], 255);
    PlayerTextDrawFont(playerid, GPS_TD_Fundo[playerid], 1);
    PlayerTextDrawLetterSize(playerid, GPS_TD_Fundo[playerid], 0.500000, 24.500000);
    PlayerTextDrawColor(playerid, GPS_TD_Fundo[playerid], -1);
    PlayerTextDrawSetOutline(playerid, GPS_TD_Fundo[playerid], 0);
    PlayerTextDrawSetProportional(playerid, GPS_TD_Fundo[playerid], 1);
    PlayerTextDrawSetShadow(playerid, GPS_TD_Fundo[playerid], 0);
    PlayerTextDrawUseBox(playerid, GPS_TD_Fundo[playerid], 1);
    PlayerTextDrawBoxColor(playerid, GPS_TD_Fundo[playerid], 0x121214EE);
    PlayerTextDrawTextSize(playerid, GPS_TD_Fundo[playerid], 410.000000, 0.000000);

    // Barra Superior (Azul Destaque)
    GPS_TD_Header[playerid] = CreatePlayerTextDraw(playerid, 230.000000, 120.000000, "_");
    PlayerTextDrawLetterSize(playerid, GPS_TD_Header[playerid], 0.500000, 2.200000);
    PlayerTextDrawSetShadow(playerid, GPS_TD_Header[playerid], 0);
    PlayerTextDrawUseBox(playerid, GPS_TD_Header[playerid], 1);
    PlayerTextDrawBoxColor(playerid, GPS_TD_Header[playerid], 0x1E88E5FF);
    PlayerTextDrawTextSize(playerid, GPS_TD_Header[playerid], 410.000000, 0.000000);

    // Título
    GPS_TD_Titulo[playerid] = CreatePlayerTextDraw(playerid, 236.000000, 123.000000, "GPS - CATEGORIAS");
    PlayerTextDrawFont(playerid, GPS_TD_Titulo[playerid], 2);
    PlayerTextDrawLetterSize(playerid, GPS_TD_Titulo[playerid], 0.220000, 1.200000);
    PlayerTextDrawColor(playerid, GPS_TD_Titulo[playerid], -1);
    PlayerTextDrawSetOutline(playerid, GPS_TD_Titulo[playerid], 0);
    PlayerTextDrawSetShadow(playerid, GPS_TD_Titulo[playerid], 0);

    // Botão Fechar (X)
    GPS_TD_Fechar[playerid] = CreatePlayerTextDraw(playerid, 398.000000, 123.000000, "X");
    PlayerTextDrawFont(playerid, GPS_TD_Fechar[playerid], 2);
    PlayerTextDrawLetterSize(playerid, GPS_TD_Fechar[playerid], 0.240000, 1.200000);
    PlayerTextDrawColor(playerid, GPS_TD_Fechar[playerid], 0xFF5252FF);
    PlayerTextDrawSetOutline(playerid, GPS_TD_Fechar[playerid], 0);
    PlayerTextDrawSetShadow(playerid, GPS_TD_Fechar[playerid], 0);
    PlayerTextDrawSetSelectable(playerid, GPS_TD_Fechar[playerid], 1);
    PlayerTextDrawTextSize(playerid, GPS_TD_Fechar[playerid], 408.000000, 14.000000);

    // Slots dos Itens (0 a 7)
    new Float:posY = 148.0;
    for(new i = 0; i < MAX_ITENS_POR_PAGINA; i++)
    {
        GPS_TD_ItemBG[playerid][i] = CreatePlayerTextDraw(playerid, 235.000000, posY, "_");
        PlayerTextDrawLetterSize(playerid, GPS_TD_ItemBG[playerid][i], 0.500000, 1.800000);
        PlayerTextDrawSetShadow(playerid, GPS_TD_ItemBG[playerid][i], 0);
        PlayerTextDrawUseBox(playerid, GPS_TD_ItemBG[playerid][i], 1);
        PlayerTextDrawBoxColor(playerid, GPS_TD_ItemBG[playerid][i], 0x222226FF);
        PlayerTextDrawTextSize(playerid, GPS_TD_ItemBG[playerid][i], 405.000000, 12.000000);
        PlayerTextDrawSetSelectable(playerid, GPS_TD_ItemBG[playerid][i], 1);

        GPS_TD_ItemTxt[playerid][i] = CreatePlayerTextDraw(playerid, 240.000000, posY + 2.0, "Item");
        PlayerTextDrawFont(playerid, GPS_TD_ItemTxt[playerid][i], 1);
        PlayerTextDrawLetterSize(playerid, GPS_TD_ItemTxt[playerid][i], 0.210000, 1.100000);
        PlayerTextDrawColor(playerid, GPS_TD_ItemTxt[playerid][i], 0xE0E0E0FF);
        PlayerTextDrawSetOutline(playerid, GPS_TD_ItemTxt[playerid][i], 0);
        PlayerTextDrawSetShadow(playerid, GPS_TD_ItemTxt[playerid][i], 0);

        posY += 21.0;
    }

    // Rodapé: Paginação e Voltar
    GPS_TD_Voltar[playerid] = CreatePlayerTextDraw(playerid, 236.000000, 322.000000, "<< VOLTAR");
    PlayerTextDrawFont(playerid, GPS_TD_Voltar[playerid], 2);
    PlayerTextDrawLetterSize(playerid, GPS_TD_Voltar[playerid], 0.190000, 1.000000);
    PlayerTextDrawColor(playerid, GPS_TD_Voltar[playerid], 0xFFB74DFF);
    PlayerTextDrawSetOutline(playerid, GPS_TD_Voltar[playerid], 0);
    PlayerTextDrawSetShadow(playerid, GPS_TD_Voltar[playerid], 0);
    PlayerTextDrawSetSelectable(playerid, GPS_TD_Voltar[playerid], 1);
    PlayerTextDrawTextSize(playerid, GPS_TD_Voltar[playerid], 285.000000, 12.000000);

    GPS_TD_PagAnt[playerid] = CreatePlayerTextDraw(playerid, 345.000000, 321.000000, "<");
    PlayerTextDrawFont(playerid, GPS_TD_PagAnt[playerid], 2);
    PlayerTextDrawLetterSize(playerid, GPS_TD_PagAnt[playerid], 0.240000, 1.200000);
    PlayerTextDrawColor(playerid, GPS_TD_PagAnt[playerid], -1);
    PlayerTextDrawSetOutline(playerid, GPS_TD_PagAnt[playerid], 0);
    PlayerTextDrawSetShadow(playerid, GPS_TD_PagAnt[playerid], 0);
    PlayerTextDrawSetSelectable(playerid, GPS_TD_PagAnt[playerid], 1);
    PlayerTextDrawTextSize(playerid, GPS_TD_PagAnt[playerid], 357.000000, 12.000000);

    GPS_TD_PagTexto[playerid] = CreatePlayerTextDraw(playerid, 362.000000, 322.000000, "1/1");
    PlayerTextDrawFont(playerid, GPS_TD_PagTexto[playerid], 2);
    PlayerTextDrawLetterSize(playerid, GPS_TD_PagTexto[playerid], 0.190000, 1.000000);
    PlayerTextDrawColor(playerid, GPS_TD_PagTexto[playerid], 0xAAAAAAFF);
    PlayerTextDrawSetOutline(playerid, GPS_TD_PagTexto[playerid], 0);
    PlayerTextDrawSetShadow(playerid, GPS_TD_PagTexto[playerid], 0);

    GPS_TD_PagProx[playerid] = CreatePlayerTextDraw(playerid, 392.000000, 321.000000, ">");
    PlayerTextDrawFont(playerid, GPS_TD_PagProx[playerid], 2);
    PlayerTextDrawLetterSize(playerid, GPS_TD_PagProx[playerid], 0.240000, 1.200000);
    PlayerTextDrawColor(playerid, GPS_TD_PagProx[playerid], -1);
    PlayerTextDrawSetOutline(playerid, GPS_TD_PagProx[playerid], 0);
    PlayerTextDrawSetShadow(playerid, GPS_TD_PagProx[playerid], 0);
    PlayerTextDrawSetSelectable(playerid, GPS_TD_PagProx[playerid], 1);
    PlayerTextDrawTextSize(playerid, GPS_TD_PagProx[playerid], 404.000000, 12.000000);
	
	GPS_Aberto[playerid] = true; // Força a limpeza inicial
	GPS_Fechar(playerid);
}

stock GPS_Abrir(playerid)
{
    GPS_Modo[playerid] = 0;
    GPS_Pagina[playerid] = 0;
    GPS_Aberto[playerid] = true;

    PlayerTextDrawShow(playerid, GPS_TD_Fundo[playerid]);
    PlayerTextDrawShow(playerid, GPS_TD_Header[playerid]);
    PlayerTextDrawShow(playerid, GPS_TD_Titulo[playerid]);
    PlayerTextDrawShow(playerid, GPS_TD_Fechar[playerid]);
    PlayerTextDrawShow(playerid, GPS_TD_PagAnt[playerid]);
    PlayerTextDrawShow(playerid, GPS_TD_PagTexto[playerid]);
    PlayerTextDrawShow(playerid, GPS_TD_PagProx[playerid]);

    GPS_AtualizarLista(playerid);
    SelectTextDraw(playerid, 0x1E88E5FF); // Cor do hover ao passar o mouse
}

stock GPS_Fechar(playerid)
{
    if(!GPS_Aberto[playerid]) return;
    GPS_Aberto[playerid] = false;

    PlayerTextDrawHide(playerid, GPS_TD_Fundo[playerid]);
    PlayerTextDrawHide(playerid, GPS_TD_Header[playerid]);
    PlayerTextDrawHide(playerid, GPS_TD_Titulo[playerid]);
    PlayerTextDrawHide(playerid, GPS_TD_Fechar[playerid]);
    PlayerTextDrawHide(playerid, GPS_TD_Voltar[playerid]);
    PlayerTextDrawHide(playerid, GPS_TD_PagAnt[playerid]);
    PlayerTextDrawHide(playerid, GPS_TD_PagTexto[playerid]);
    PlayerTextDrawHide(playerid, GPS_TD_PagProx[playerid]);

    for(new i = 0; i < MAX_ITENS_POR_PAGINA; i++)
    {
        PlayerTextDrawHide(playerid, GPS_TD_ItemBG[playerid][i]);
        PlayerTextDrawHide(playerid, GPS_TD_ItemTxt[playerid][i]);
    }
    CancelSelectTextDraw(playerid);
}

stock GPS_AtualizarLista(playerid)
{
    new totalItens = 0;
    new itensFiltrados[MAX_GPS_LOCAIS];
    new str[80];

    if(GPS_Modo[playerid] == 0) // Categorias
    {
        PlayerTextDrawSetString(playerid, GPS_TD_Titulo[playerid], "GPS - CATEGORIAS");
        PlayerTextDrawHide(playerid, GPS_TD_Voltar[playerid]);
        totalItens = sizeof(GPS_Categorias);
        for(new i = 0; i < totalItens; i++) itensFiltrados[i] = i;
    }
    else if(GPS_Modo[playerid] == 1) // Locais da Categoria
    {
        format(str, sizeof(str), "GPS - %s", GPS_Categorias[GPS_CatSelecionada[playerid]][gCatNome]);
        PlayerTextDrawSetString(playerid, GPS_TD_Titulo[playerid], str);
        PlayerTextDrawShow(playerid, GPS_TD_Voltar[playerid]);

        for(new i = 0; i < sizeof(GPS_Locais); i++)
        {
            if(GPS_Locais[i][gLocCatID] == GPS_CatSelecionada[playerid])
            {
                itensFiltrados[totalItens++] = i;
            }
        }
    }
    else if(GPS_Modo[playerid] == 2) // Fazendas Dinâmicas (FBizzInfo)
    {
        PlayerTextDrawSetString(playerid, GPS_TD_Titulo[playerid], "GPS - FAZENDAS");
        PlayerTextDrawShow(playerid, GPS_TD_Voltar[playerid]);
        totalItens = sizeof(FBizzInfo);
        for(new i = 0; i < totalItens; i++) itensFiltrados[i] = i;
    }

    new totalPaginas = (totalItens == 0) ? 1 : ((totalItens - 1) / MAX_ITENS_POR_PAGINA) + 1;
    if(GPS_Pagina[playerid] >= totalPaginas) GPS_Pagina[playerid] = totalPaginas - 1;
    if(GPS_Pagina[playerid] < 0) GPS_Pagina[playerid] = 0;

    format(str, sizeof(str), "%d/%d", GPS_Pagina[playerid] + 1, totalPaginas);
    PlayerTextDrawSetString(playerid, GPS_TD_PagTexto[playerid], str);

    new inicio = GPS_Pagina[playerid] * MAX_ITENS_POR_PAGINA;

    for(new slot = 0; slot < MAX_ITENS_POR_PAGINA; slot++)
    {
        new idx = inicio + slot;
        if(idx < totalItens)
        {
            new realID = itensFiltrados[idx];
            GPS_ItemMapeado[playerid][slot] = realID;

            if(GPS_Modo[playerid] == 0)
                PlayerTextDrawSetString(playerid, GPS_TD_ItemTxt[playerid][slot], GPS_Categorias[realID][gCatNome]);
            else if(GPS_Modo[playerid] == 1)
                PlayerTextDrawSetString(playerid, GPS_TD_ItemTxt[playerid][slot], GPS_Locais[realID][gLocNome]);
            else if(GPS_Modo[playerid] == 2)
            {
                format(str, sizeof(str), "Fazenda (ID %d)", realID);
                PlayerTextDrawSetString(playerid, GPS_TD_ItemTxt[playerid][slot], str);
            }

            PlayerTextDrawShow(playerid, GPS_TD_ItemBG[playerid][slot]);
            PlayerTextDrawShow(playerid, GPS_TD_ItemTxt[playerid][slot]);
        }
        else
        {
            GPS_ItemMapeado[playerid][slot] = -1;
            PlayerTextDrawHide(playerid, GPS_TD_ItemBG[playerid][slot]);
            PlayerTextDrawHide(playerid, GPS_TD_ItemTxt[playerid][slot]);
        }
    }
}

// =========================================================================
// CALLBACKS (INTEGRAÇÃO COM O GAMEMODE)
// =========================================================================

stock GPS_OnPlayerClickTextDraw(playerid, PlayerText:playertextid)
{
    if(!GPS_Aberto[playerid]) return 0;

    if(playertextid == GPS_TD_Fechar[playerid])
    {
        GPS_Fechar(playerid);
        return 1;
    }
    if(playertextid == GPS_TD_Voltar[playerid])
    {
        GPS_Modo[playerid] = 0;
        GPS_Pagina[playerid] = 0;
        GPS_AtualizarLista(playerid);
        return 1;
    }
    if(playertextid == GPS_TD_PagAnt[playerid])
    {
        if(GPS_Pagina[playerid] > 0)
        {
            GPS_Pagina[playerid]--;
            GPS_AtualizarLista(playerid);
        }
        return 1;
    }
    if(playertextid == GPS_TD_PagProx[playerid])
    {
        GPS_Pagina[playerid]++;
        GPS_AtualizarLista(playerid);
        return 1;
    }

    for(new slot = 0; slot < MAX_ITENS_POR_PAGINA; slot++)
    {
        if(playertextid == GPS_TD_ItemBG[playerid][slot])
        {
            new id = GPS_ItemMapeado[playerid][slot];
            if(id == -1) return 1;

            if(GPS_Modo[playerid] == 0) // Clicou numa Categoria
            {
                new tipo = GPS_Categorias[id][gCatTipoEspecial];
                if(tipo == GPS_TIPO_FBIZZ)
                {
                    GPS_Modo[playerid] = 2;
                    GPS_Pagina[playerid] = 0;
                    GPS_AtualizarLista(playerid);
                }
                else if(tipo == GPS_TIPO_CMD_CONCE)
                {
                    GPS_Fechar(playerid);
                    ForT:concessionarias(playerid, #);
                }
                else if(tipo == GPS_TIPO_CMD_MURO)
                {
                    GPS_Fechar(playerid);
                    ForT:locationmuro(playerid, #);
                }
                else if(tipo == GPS_TIPO_PESSOAL)
                {
                    GPS_Fechar(playerid);
                    if(PlayerInfo[playerid][pPHousekey] == 999)
                        return SendClientMessage(playerid, COR_GRAD1, "Voce nao tem nenhum requisito desta categoria !");
                    ShowPlayerDialog(playerid, 87, DIALOG_STYLE_LIST, "Menu Locais Pessoais", "Mapa Casa\nAchar Carro da Casa\nAchar Carro VIP\nMapa Empresa\nLoja de Carros VIPs", "Confirmar", "Voltar");
                }
                else
                {
                    GPS_CatSelecionada[playerid] = id;
                    GPS_Modo[playerid] = 1;
                    GPS_Pagina[playerid] = 0;
                    GPS_AtualizarLista(playerid);
                }
            }
            else if(GPS_Modo[playerid] == 1) // Clicou num Local
            {
                new str[96], bID = GPS_Locais[id][gLocBizzID], sbID = GPS_Locais[id][gLocSBizzID];
                if(bID != -1)
                    SetPlayerCheckpoint(playerid, BizzInfo[bID][bEntranceX], BizzInfo[bID][bEntranceY], BizzInfo[bID][bEntranceZ], 8.0);
                else if(sbID != -1)
                    SetPlayerCheckpoint(playerid, SBizzInfo[sbID][sbEntranceX], SBizzInfo[sbID][sbEntranceY], SBizzInfo[sbID][sbEntranceZ], 8.0);
                else
                    SetPlayerCheckpoint(playerid, GPS_Locais[id][gLocX], GPS_Locais[id][gLocY], GPS_Locais[id][gLocZ], 8.0);

                format(str, sizeof(str), "[GPS]:{FFFFFF} Voce marcou %s no mapa!", GPS_Locais[id][gLocNome]);
                SendClientMessage(playerid, COR_LIGHTBLUE, str);
                GPS_Fechar(playerid);
            }
            else if(GPS_Modo[playerid] == 2) // Clicou numa Fazenda (FBizzInfo)
            {
                new str[96];
                SetPlayerCheckpoint(playerid, FBizzInfo[id][fbEntranceX], FBizzInfo[id][fbEntranceY], FBizzInfo[id][fbEntranceZ], 8.0);
                format(str, sizeof(str), "[GPS]:{FFFFFF} Voce marcou a Fazenda (ID %d) no mapa!", id);
                SendClientMessage(playerid, COR_LIGHTBLUE, str);
                GPS_Fechar(playerid);
            }
            return 1;
        }
    }
    return 0;
}

	