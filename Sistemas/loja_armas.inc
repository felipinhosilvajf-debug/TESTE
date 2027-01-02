enum e_LojaArmaData
{
    laNome[32],
    laArmaID,
    laModelo3D,
    laMunicao,
    laPreco,
    laVip
};

static const LojaArmas[][e_LojaArmaData] =
{
    { "Kit VIP",          0,  1240, 1,   0,     1 },
    { "Desert Eagle",     24, 348,  10,  10500, 0 },
    { "Pistola Silenc.",  23, 347,  10,  8500,  0 },
    { "Shotgun",          25, 349,  10,  14000, 0 },
    { "MP5",              29, 353,  30,  17000, 0 },
    { "M4",               31, 356,  50,  32000, 0 },
    { "AK-47",            30, 355,  50,  45000, 0 },
    { "Rifle",            33, 357,  10,  28000, 0 },
    { "Sniper",           34, 358,  10,  65000, 0 },
    { "Paraquedas",       46, 371,  1,   10000, 0 },
    { "Cassetete",        3,  334,  1,   5000,  0 },
    { "Taco de Baseball", 5,  336,  1,   3000,  0 },
    { "Taco de Golfe",    2,  333,  1,   4000,  0 },
    { "Pa",               6,  337,  1,   2000,  0 },
    { "Taco de Sinuca",   7,  338,  1,   1500,  0 },
    { "Camera",           43, 367,  5,   8000,  0 }
};

#define ITENS_POR_PAGINA 8

static
    Text:gTdAmmuFundo = Text:INVALID_TEXT_DRAW,
    Text:gTdAmmuTitulo = Text:INVALID_TEXT_DRAW,
    Text:gTdAmmuFechar = Text:INVALID_TEXT_DRAW,
    Text:gTdAmmuPagAnt = Text:INVALID_TEXT_DRAW,
    Text:gTdAmmuPagProx = Text:INVALID_TEXT_DRAW,
    Text:gTdAmmuComprar = Text:INVALID_TEXT_DRAW,
    PlayerText:tdAmmuInfo[MAX_PLAYERS],
    PlayerText:tdAmmuSlotBox[MAX_PLAYERS][ITENS_POR_PAGINA],
    PlayerText:tdAmmuSlotModel[MAX_PLAYERS][ITENS_POR_PAGINA],
    PlayerText:tdAmmuSlotTexto[MAX_PLAYERS][ITENS_POR_PAGINA],
    bool:pLojaAmmuAberta[MAX_PLAYERS],
    pLojaAmmuPagina[MAX_PLAYERS],
    pLojaAmmuSelecionado[MAX_PLAYERS];

// Chame esta funcao uma unica vez em OnGameModeInit no BPS.pwn
stock LojaArmas_Init()
{
    if(gTdAmmuFundo != Text:INVALID_TEXT_DRAW) return 1;

    gTdAmmuFundo = TextDrawCreate(320.0, 115.0, "_");
    TextDrawAlignment(gTdAmmuFundo, 2);
    TextDrawFont(gTdAmmuFundo, 1);
    TextDrawLetterSize(gTdAmmuFundo, 0.5, 23.5);
    TextDrawUseBox(gTdAmmuFundo, 1);
    TextDrawBoxColor(gTdAmmuFundo, 0x141619F0);
    TextDrawTextSize(gTdAmmuFundo, 0.0, 390.0);

    gTdAmmuTitulo = TextDrawCreate(132.0, 118.0, "~r~AMMU-NATION ~w~- LOJA DE ARMAS");
    TextDrawBackgroundColor(gTdAmmuTitulo, 255);
    TextDrawFont(gTdAmmuTitulo, 2);
    TextDrawLetterSize(gTdAmmuTitulo, 0.24, 1.1);
    TextDrawColor(gTdAmmuTitulo, -1);
    TextDrawSetShadow(gTdAmmuTitulo, 0);

    gTdAmmuFechar = TextDrawCreate(505.0, 118.0, "X");
    TextDrawAlignment(gTdAmmuFechar, 2);
    TextDrawBackgroundColor(gTdAmmuFechar, 255);
    TextDrawFont(gTdAmmuFechar, 2);
    TextDrawLetterSize(gTdAmmuFechar, 0.26, 1.1);
    TextDrawColor(gTdAmmuFechar, 0xDF5454FF);
    TextDrawSetShadow(gTdAmmuFechar, 0);
    TextDrawTextSize(gTdAmmuFechar, 15.0, 15.0);
    TextDrawSetSelectable(gTdAmmuFechar, 1);

    gTdAmmuPagAnt = TextDrawCreate(160.0, 302.0, "< ANTERIOR");
    TextDrawAlignment(gTdAmmuPagAnt, 2);
    TextDrawFont(gTdAmmuPagAnt, 2);
    TextDrawLetterSize(gTdAmmuPagAnt, 0.19, 1.0);
    TextDrawColor(gTdAmmuPagAnt, -1);
    TextDrawSetShadow(gTdAmmuPagAnt, 0);
    TextDrawUseBox(gTdAmmuPagAnt, 1);
    TextDrawBoxColor(gTdAmmuPagAnt, 0x2B3038FF);
    TextDrawTextSize(gTdAmmuPagAnt, 13.0, 56.0);
    TextDrawSetSelectable(gTdAmmuPagAnt, 1);

    gTdAmmuPagProx = TextDrawCreate(224.0, 302.0, "PROXIMO >");
    TextDrawAlignment(gTdAmmuPagProx, 2);
    TextDrawFont(gTdAmmuPagProx, 2);
    TextDrawLetterSize(gTdAmmuPagProx, 0.19, 1.0);
    TextDrawColor(gTdAmmuPagProx, -1);
    TextDrawSetShadow(gTdAmmuPagProx, 0);
    TextDrawUseBox(gTdAmmuPagProx, 1);
    TextDrawBoxColor(gTdAmmuPagProx, 0x2B3038FF);
    TextDrawTextSize(gTdAmmuPagProx, 13.0, 56.0);
    TextDrawSetSelectable(gTdAmmuPagProx, 1);

    gTdAmmuComprar = TextDrawCreate(468.0, 302.0, "COMPRAR");
    TextDrawAlignment(gTdAmmuComprar, 2);
    TextDrawFont(gTdAmmuComprar, 2);
    TextDrawLetterSize(gTdAmmuComprar, 0.22, 1.0);
    TextDrawColor(gTdAmmuComprar, -1);
    TextDrawSetShadow(gTdAmmuComprar, 0);
    TextDrawUseBox(gTdAmmuComprar, 1);
    TextDrawBoxColor(gTdAmmuComprar, 0x28A745FF);
    TextDrawTextSize(gTdAmmuComprar, 13.0, 74.0);
    TextDrawSetSelectable(gTdAmmuComprar, 1);
    return 1;
}


stock AbrirLojaArmasTD(playerid)
{
    if(pLojaAmmuAberta[playerid]) return 1;
    if(gTdAmmuFundo == Text:INVALID_TEXT_DRAW) LojaArmas_Init();

    pLojaAmmuAberta[playerid] = true;
    pLojaAmmuPagina[playerid] = 0;
    pLojaAmmuSelecionado[playerid] = 0;

    TextDrawShowForPlayer(playerid, gTdAmmuFundo);
    TextDrawShowForPlayer(playerid, gTdAmmuTitulo);
    TextDrawShowForPlayer(playerid, gTdAmmuFechar);
    TextDrawShowForPlayer(playerid, gTdAmmuPagAnt);
    TextDrawShowForPlayer(playerid, gTdAmmuPagProx);
    TextDrawShowForPlayer(playerid, gTdAmmuComprar);

    CriarTextDrawsAmmu(playerid);
    AtualizarPaginaAmmu(playerid);

    TogglePlayerControllable(playerid, 0);
    SelectTextDraw(playerid, 0xDF5454FF);
    return 1;
}

stock FecharLojaArmasTD(playerid)
{
    if(!pLojaAmmuAberta[playerid]) return 1;

    pLojaAmmuAberta[playerid] = false;

    TextDrawHideForPlayer(playerid, gTdAmmuFundo);
    TextDrawHideForPlayer(playerid, gTdAmmuTitulo);
    TextDrawHideForPlayer(playerid, gTdAmmuFechar);
    TextDrawHideForPlayer(playerid, gTdAmmuPagAnt);
    TextDrawHideForPlayer(playerid, gTdAmmuPagProx);
    TextDrawHideForPlayer(playerid, gTdAmmuComprar);

    DestruirTextDrawsAmmu(playerid);

    TogglePlayerControllable(playerid, 1);
    CancelSelectTextDraw(playerid);
    return 1;
}

static stock CriarTextDrawsAmmu(playerid)
{
    for(new i = 0; i < ITENS_POR_PAGINA; i++)
    {
        new col = i % 4;
        new row = i / 4;
        new Float:x = 135.0 + (col * 94.0);
        new Float:y = 138.0 + (row * 78.0);

        tdAmmuSlotBox[playerid][i] = CreatePlayerTextDraw(playerid, x + 43.0, y, "_");
        PlayerTextDrawAlignment(playerid, tdAmmuSlotBox[playerid][i], 2);
        PlayerTextDrawFont(playerid, tdAmmuSlotBox[playerid][i], 1);
        PlayerTextDrawLetterSize(playerid, tdAmmuSlotBox[playerid][i], 0.5, 7.6);
        PlayerTextDrawUseBox(playerid, tdAmmuSlotBox[playerid][i], 1);
        PlayerTextDrawBoxColor(playerid, tdAmmuSlotBox[playerid][i], 0x22262CFF);
        PlayerTextDrawTextSize(playerid, tdAmmuSlotBox[playerid][i], 70.0, 86.0);
        PlayerTextDrawSetSelectable(playerid, tdAmmuSlotBox[playerid][i], 1);

        tdAmmuSlotModel[playerid][i] = CreatePlayerTextDraw(playerid, x + 8.0, y + 4.0, "_");
        PlayerTextDrawFont(playerid, tdAmmuSlotModel[playerid][i], TEXT_DRAW_FONT_MODEL_PREVIEW);
        PlayerTextDrawBackgroundColor(playerid, tdAmmuSlotModel[playerid][i], 0x00000000);
        PlayerTextDrawTextSize(playerid, tdAmmuSlotModel[playerid][i], 70.0, 42.0);
        PlayerTextDrawSetPreviewRot(playerid, tdAmmuSlotModel[playerid][i], -10.0, 0.0, -35.0, 1.0);

        tdAmmuSlotTexto[playerid][i] = CreatePlayerTextDraw(playerid, x + 43.0, y + 47.0, "Arma~n~~g~R$0");
        PlayerTextDrawAlignment(playerid, tdAmmuSlotTexto[playerid][i], 2);
        PlayerTextDrawBackgroundColor(playerid, tdAmmuSlotTexto[playerid][i], 255);
        PlayerTextDrawFont(playerid, tdAmmuSlotTexto[playerid][i], 1);
        PlayerTextDrawLetterSize(playerid, tdAmmuSlotTexto[playerid][i], 0.18, 0.85);
        PlayerTextDrawColor(playerid, tdAmmuSlotTexto[playerid][i], -1);
        PlayerTextDrawSetShadow(playerid, tdAmmuSlotTexto[playerid][i], 0);
    }

    tdAmmuInfo[playerid] = CreatePlayerTextDraw(playerid, 338.0, 302.0, "Selecione um item");
    PlayerTextDrawAlignment(playerid, tdAmmuInfo[playerid], 2);
    PlayerTextDrawBackgroundColor(playerid, tdAmmuInfo[playerid], 255);
    PlayerTextDrawFont(playerid, tdAmmuInfo[playerid], 1);
    PlayerTextDrawLetterSize(playerid, tdAmmuInfo[playerid], 0.21, 1.0);
    PlayerTextDrawColor(playerid, tdAmmuInfo[playerid], -1);
    PlayerTextDrawSetShadow(playerid, tdAmmuInfo[playerid], 0);
    PlayerTextDrawShow(playerid, tdAmmuInfo[playerid]);
}


static stock AtualizarPaginaAmmu(playerid)
{
    new inicio = pLojaAmmuPagina[playerid] * ITENS_POR_PAGINA;
    new total = sizeof(LojaArmas);
    new str[80];

    for(new i = 0; i < ITENS_POR_PAGINA; i++)
    {
        new idx = inicio + i;
        if(idx < total)
        {
            PlayerTextDrawBoxColor(playerid, tdAmmuSlotBox[playerid][i], (idx == pLojaAmmuSelecionado[playerid]) ? 0xDF545499 : 0x22262CFF);
            PlayerTextDrawSetPreviewModel(playerid, tdAmmuSlotModel[playerid][i], LojaArmas[idx][laModelo3D]);

            if(LojaArmas[idx][laVip] == 1)
                format(str, sizeof(str), "%s~n~~y~DESATIVADO", LojaArmas[idx][laNome]);
            else
                format(str, sizeof(str), "%s~n~~g~R$%d (%d mun)", LojaArmas[idx][laNome], LojaArmas[idx][laPreco], LojaArmas[idx][laMunicao]);

            PlayerTextDrawSetString(playerid, tdAmmuSlotTexto[playerid][i], str);

            PlayerTextDrawShow(playerid, tdAmmuSlotBox[playerid][i]);
            PlayerTextDrawShow(playerid, tdAmmuSlotModel[playerid][i]);
            PlayerTextDrawShow(playerid, tdAmmuSlotTexto[playerid][i]);
        }
        else
        {
            PlayerTextDrawHide(playerid, tdAmmuSlotBox[playerid][i]);
            PlayerTextDrawHide(playerid, tdAmmuSlotModel[playerid][i]);
            PlayerTextDrawHide(playerid, tdAmmuSlotTexto[playerid][i]);
        }
    }

    new sel = pLojaAmmuSelecionado[playerid];
    if(sel >= 0 && sel < total)
    {
        if(LojaArmas[sel][laVip] == 1)
            format(str, sizeof(str), "%s - DESATIVADO", LojaArmas[sel][laNome]);
        else
            format(str, sizeof(str), "%s - R$%d", LojaArmas[sel][laNome], LojaArmas[sel][laPreco]);

        PlayerTextDrawSetString(playerid, tdAmmuInfo[playerid], str);
    }
}

static stock DestruirTextDrawsAmmu(playerid)
{
    PlayerTextDrawDestroy(playerid, tdAmmuInfo[playerid]);
    for(new i = 0; i < ITENS_POR_PAGINA; i++)
    {
        PlayerTextDrawDestroy(playerid, tdAmmuSlotBox[playerid][i]);
        PlayerTextDrawDestroy(playerid, tdAmmuSlotModel[playerid][i]);
        PlayerTextDrawDestroy(playerid, tdAmmuSlotTexto[playerid][i]);
    }
}

stock LojaArmas_Disconnect(playerid)
{
    pLojaAmmuAberta[playerid] = false;
    return 1;
}

stock LojaArmas_ClickTextDraw(playerid, Text:clickedid)
{
    if(!pLojaAmmuAberta[playerid]) return 0;

    if(clickedid == Text:INVALID_TEXT_DRAW || clickedid == gTdAmmuFechar)
    {
        FecharLojaArmasTD(playerid);
        return 1;
    }

    if(clickedid == gTdAmmuPagAnt)
    {
        if(pLojaAmmuPagina[playerid] > 0)
        {
            pLojaAmmuPagina[playerid]--;
            pLojaAmmuSelecionado[playerid] = pLojaAmmuPagina[playerid] * ITENS_POR_PAGINA;
            AtualizarPaginaAmmu(playerid);
        }
        return 1;
    }

    if(clickedid == gTdAmmuPagProx)
    {
        new maxPag = (sizeof(LojaArmas) - 1) / ITENS_POR_PAGINA;
        if(pLojaAmmuPagina[playerid] < maxPag)
        {
            pLojaAmmuPagina[playerid]++;
            pLojaAmmuSelecionado[playerid] = pLojaAmmuPagina[playerid] * ITENS_POR_PAGINA;
            AtualizarPaginaAmmu(playerid);
        }
        return 1;
    }

    if(clickedid == gTdAmmuComprar)
    {
        new idx = pLojaAmmuSelecionado[playerid];
        if(idx >= 0 && idx < sizeof(LojaArmas))
        {
            OnPlayerComprarArmaTD(playerid, idx, LojaArmas[idx][laArmaID], LojaArmas[idx][laMunicao], LojaArmas[idx][laPreco], LojaArmas[idx][laVip], LojaArmas[idx][laNome]);
        }
        return 1;
    }
    return 0;
}

stock LojaArmas_ClickPlayerTD(playerid, PlayerText:playertextid)
{
    if(!pLojaAmmuAberta[playerid]) return 0;

    for(new i = 0; i < ITENS_POR_PAGINA; i++)
    {
        if(playertextid == tdAmmuSlotBox[playerid][i])
        {
            new idx = (pLojaAmmuPagina[playerid] * ITENS_POR_PAGINA) + i;
            if(idx < sizeof(LojaArmas))
            {
                pLojaAmmuSelecionado[playerid] = idx;
                AtualizarPaginaAmmu(playerid);
            }
            return 1;
        }
    }
    return 0;
}
