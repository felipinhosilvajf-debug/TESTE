#if defined _loja_247_included
    #endinput
#endif
#define _loja_247_included

enum e_Loja247Data
{
    l247Nome[32],
    l247ItemID,
    l247Modelo3D,
    l247Qtd,
    l247Preco
};

static const Loja247Itens[][e_Loja247Data] =
{
    { "Celular", 0, 330, 1, 500 },
    { "Raspadinha", 0, 1581, 1, 200 },
    { "Agenda", 0, 2894, 1, 500 },
    { "Dados", 0, 1851, 1, 400 },
    { "20 Creditos", 0, 1212, 20, 400 },
    { "50 Creditos", 0, 1212, 50, 1000 },
    { "Notebook", 0, 19893, 1, 3000 },
    { "Galao Gasolina", 1650, 1650, 1, 600 },
    { "Kit Reparo", 3096, 3096, 1, 5000 },
    { "Televisao", 0, 1791, 1, 1500 },
    { "Pizza", 2881, 2881, 1, 300 },
    { "Garrafa d'agua", 1668, 1668, 1, 25 }
};

#define L247_ITENS_POR_PAGINA 8

static
    Text:gTd247Fundo = Text:INVALID_TEXT_DRAW,
    Text:gTd247Titulo = Text:INVALID_TEXT_DRAW,
    Text:gTd247Fechar = Text:INVALID_TEXT_DRAW,
    Text:gTd247PagAnt = Text:INVALID_TEXT_DRAW,
    Text:gTd247PagProx = Text:INVALID_TEXT_DRAW,
    Text:gTd247Comprar = Text:INVALID_TEXT_DRAW,
    Text:gTd247BtnDin = Text:INVALID_TEXT_DRAW,
    Text:gTd247BtnDeb = Text:INVALID_TEXT_DRAW,
    PlayerText:td247Info[MAX_PLAYERS],
    PlayerText:td247Box[MAX_PLAYERS][L247_ITENS_POR_PAGINA],
    PlayerText:td247Mod[MAX_PLAYERS][L247_ITENS_POR_PAGINA],
    PlayerText:td247Txt[MAX_PLAYERS][L247_ITENS_POR_PAGINA],
    bool:pLoja247Aberta[MAX_PLAYERS],
    pLoja247Pag[MAX_PLAYERS],
    pLoja247Sel[MAX_PLAYERS],
    pLoja247Cartao[MAX_PLAYERS];

stock Loja247_Init()
{
    if(gTd247Fundo != Text:INVALID_TEXT_DRAW) return 1;

    gTd247Fundo = TextDrawCreate(320.0, 115.0, "_");
    TextDrawAlignment(gTd247Fundo, 2);
    TextDrawFont(gTd247Fundo, 1);
    TextDrawLetterSize(gTd247Fundo, 0.5, 23.5);
    TextDrawUseBox(gTd247Fundo, 1);
    TextDrawBoxColor(gTd247Fundo, 0x101820F0);
    TextDrawTextSize(gTd247Fundo, 0.0, 390.0);

    gTd247Titulo = TextDrawCreate(132.0, 118.0, "~b~MERCADO 24/7 ~w~- CONVENIENCIA");
    TextDrawFont(gTd247Titulo, 2);
    TextDrawLetterSize(gTd247Titulo, 0.24, 1.1);
    TextDrawColor(gTd247Titulo, -1);
    TextDrawSetShadow(gTd247Titulo, 0);

    gTd247Fechar = TextDrawCreate(505.0, 118.0, "X");
    TextDrawAlignment(gTd247Fechar, 2);
    TextDrawFont(gTd247Fechar, 2);
    TextDrawLetterSize(gTd247Fechar, 0.26, 1.1);
    TextDrawColor(gTd247Fechar, 0xDF5454FF);
    TextDrawSetShadow(gTd247Fechar, 0);
    TextDrawTextSize(gTd247Fechar, 15.0, 15.0);
    TextDrawSetSelectable(gTd247Fechar, 1);

    gTd247PagAnt = TextDrawCreate(160.0, 302.0, "< ANTERIOR");
    TextDrawAlignment(gTd247PagAnt, 2);
    TextDrawFont(gTd247PagAnt, 2);
    TextDrawLetterSize(gTd247PagAnt, 0.19, 1.0);
    TextDrawColor(gTd247PagAnt, -1);
    TextDrawSetShadow(gTd247PagAnt, 0);
    TextDrawUseBox(gTd247PagAnt, 1);
    TextDrawBoxColor(gTd247PagAnt, 0x2B3038FF);
    TextDrawTextSize(gTd247PagAnt, 13.0, 56.0);
    TextDrawSetSelectable(gTd247PagAnt, 1);

    gTd247PagProx = TextDrawCreate(224.0, 302.0, "PROXIMO >");
    TextDrawAlignment(gTd247PagProx, 2);
    TextDrawFont(gTd247PagProx, 2);
    TextDrawLetterSize(gTd247PagProx, 0.19, 1.0);
    TextDrawColor(gTd247PagProx, -1);
    TextDrawSetShadow(gTd247PagProx, 0);
    TextDrawUseBox(gTd247PagProx, 1);
    TextDrawBoxColor(gTd247PagProx, 0x2B3038FF);
    TextDrawTextSize(gTd247PagProx, 13.0, 56.0);
    TextDrawSetSelectable(gTd247PagProx, 1);

    gTd247Comprar = TextDrawCreate(468.0, 302.0, "COMPRAR");
    TextDrawAlignment(gTd247Comprar, 2);
    TextDrawFont(gTd247Comprar, 2);
    TextDrawLetterSize(gTd247Comprar, 0.22, 1.0);
    TextDrawColor(gTd247Comprar, -1);
    TextDrawSetShadow(gTd247Comprar, 0);
    TextDrawUseBox(gTd247Comprar, 1);
    TextDrawBoxColor(gTd247Comprar, 0x28A745FF);
    TextDrawTextSize(gTd247Comprar, 13.0, 74.0);
    TextDrawSetSelectable(gTd247Comprar, 1);

    gTd247BtnDin = TextDrawCreate(382.0, 302.0, "DINHEIRO");
    TextDrawAlignment(gTd247BtnDin, 2);
    TextDrawFont(gTd247BtnDin, 2);
    TextDrawLetterSize(gTd247BtnDin, 0.20, 1.0);
    TextDrawColor(gTd247BtnDin, -1);
    TextDrawSetShadow(gTd247BtnDin, 0);
    TextDrawUseBox(gTd247BtnDin, 1);
    TextDrawBoxColor(gTd247BtnDin, 0x6F42C1FF);
    TextDrawTextSize(gTd247BtnDin, 13.0, 76.0);
    TextDrawSetSelectable(gTd247BtnDin, 1);

    gTd247BtnDeb = TextDrawCreate(382.0, 302.0, "DEBITO");
    TextDrawAlignment(gTd247BtnDeb, 2);
    TextDrawFont(gTd247BtnDeb, 2);
    TextDrawLetterSize(gTd247BtnDeb, 0.20, 1.0);
    TextDrawColor(gTd247BtnDeb, -1);
    TextDrawSetShadow(gTd247BtnDeb, 0);
    TextDrawUseBox(gTd247BtnDeb, 1);
    TextDrawBoxColor(gTd247BtnDeb, 0x6F42C1FF);
    TextDrawTextSize(gTd247BtnDeb, 13.0, 76.0);
    TextDrawSetSelectable(gTd247BtnDeb, 1);

    return 1;
}

stock AbrirLoja247TD(playerid)
{
    if(pLoja247Aberta[playerid]) return 1;
    if(gTd247Fundo == Text:INVALID_TEXT_DRAW) Loja247_Init();

    pLoja247Aberta[playerid] = true;
    pLoja247Pag[playerid] = 0;
    pLoja247Sel[playerid] = 0;
    pLoja247Cartao[playerid] = 0; // Começa em Dinheiro (0 = Dinheiro, 1 = Cartão)

    TextDrawShowForPlayer(playerid, gTd247Fundo);
    TextDrawShowForPlayer(playerid, gTd247Titulo);
    TextDrawShowForPlayer(playerid, gTd247Fechar);
    TextDrawShowForPlayer(playerid, gTd247PagAnt);
    TextDrawShowForPlayer(playerid, gTd247PagProx);
    TextDrawShowForPlayer(playerid, gTd247Comprar);
    TextDrawShowForPlayer(playerid, gTd247BtnDin);

    CriarTextDraws247(playerid);
    AtualizarPagina247(playerid);
    TogglePlayerControllable(playerid, 0);
    SelectTextDraw(playerid, 0x3399FFFF);
    return 1;
}

stock FecharLoja247TD(playerid)
{
    if(!pLoja247Aberta[playerid]) return 1;
    pLoja247Aberta[playerid] = false;

    TextDrawHideForPlayer(playerid, gTd247Fundo);
    TextDrawHideForPlayer(playerid, gTd247Titulo);
    TextDrawHideForPlayer(playerid, gTd247Fechar);
    TextDrawHideForPlayer(playerid, gTd247PagAnt);
    TextDrawHideForPlayer(playerid, gTd247PagProx);
    TextDrawHideForPlayer(playerid, gTd247Comprar);
    TextDrawHideForPlayer(playerid, gTd247BtnDin);
    TextDrawHideForPlayer(playerid, gTd247BtnDeb);

    DestruirTextDraws247(playerid);
    TogglePlayerControllable(playerid, 1);
    CancelSelectTextDraw(playerid);
    return 1;
}

static stock CriarTextDraws247(playerid)
{
    for(new i = 0; i < L247_ITENS_POR_PAGINA; i++)
    {
        new Float:posX = 135.0 + ((i % 4) * 94.0), Float:posY = 138.0 + ((i / 4) * 78.0);
        td247Box[playerid][i] = CreatePlayerTextDraw(playerid, posX + 43.0, posY, "_");
        PlayerTextDrawAlignment(playerid, td247Box[playerid][i], 2);
        PlayerTextDrawUseBox(playerid, td247Box[playerid][i], 1);
        PlayerTextDrawLetterSize(playerid, td247Box[playerid][i], 0.5, 7.6);
        PlayerTextDrawTextSize(playerid, td247Box[playerid][i], 70.0, 86.0);
        PlayerTextDrawSetSelectable(playerid, td247Box[playerid][i], 1);

        td247Mod[playerid][i] = CreatePlayerTextDraw(playerid, posX + 8.0, posY + 4.0, "_");
        PlayerTextDrawFont(playerid, td247Mod[playerid][i], 5);
        PlayerTextDrawBackgroundColor(playerid, td247Mod[playerid][i], 0);
        PlayerTextDrawTextSize(playerid, td247Mod[playerid][i], 70.0, 42.0);
        PlayerTextDrawSetPreviewRot(playerid, td247Mod[playerid][i], -10.0, 0.0, -35.0, 1.0);

        td247Txt[playerid][i] = CreatePlayerTextDraw(playerid, posX + 43.0, posY + 47.0, "_");
        PlayerTextDrawSetShadow(playerid, td247Txt[playerid][i], 0);
        PlayerTextDrawAlignment(playerid, td247Txt[playerid][i], 2);
        PlayerTextDrawLetterSize(playerid, td247Txt[playerid][i], 0.18, 0.85);
    }

    td247Info[playerid] = CreatePlayerTextDraw(playerid, 425.0, 291.0, "Selecione");
    PlayerTextDrawFont(playerid, td247Info[playerid], 2);
    PlayerTextDrawSetShadow(playerid, td247Info[playerid], 0);
    PlayerTextDrawAlignment(playerid, td247Info[playerid], 2);
    PlayerTextDrawLetterSize(playerid, td247Info[playerid], 0.17, 0.85);
    PlayerTextDrawColor(playerid, td247Info[playerid], -1);
    PlayerTextDrawShow(playerid, td247Info[playerid]);
}

static stock AtualizarPagina247(playerid)
{
    new ini = pLoja247Pag[playerid] * L247_ITENS_POR_PAGINA, msg[64];
    for(new i = 0; i < L247_ITENS_POR_PAGINA; i++)
    {
        new k = ini + i;
        if(k < sizeof(Loja247Itens))
        {
            PlayerTextDrawBoxColor(playerid, td247Box[playerid][i], (k == pLoja247Sel[playerid]) ? 0x3399FF99 : 0x1E2832FF);
            PlayerTextDrawSetPreviewModel(playerid, td247Mod[playerid][i], Loja247Itens[k][l247Modelo3D]);
            format(msg, sizeof(msg), "%s~n~~g~R$%d", Loja247Itens[k][l247Nome], Loja247Itens[k][l247Preco]);
            PlayerTextDrawSetString(playerid, td247Txt[playerid][i], msg);
            PlayerTextDrawShow(playerid, td247Box[playerid][i]);
            PlayerTextDrawShow(playerid, td247Mod[playerid][i]);
            PlayerTextDrawShow(playerid, td247Txt[playerid][i]);
        }
        else { PlayerTextDrawHide(playerid, td247Box[playerid][i]); PlayerTextDrawHide(playerid, td247Mod[playerid][i]); PlayerTextDrawHide(playerid, td247Txt[playerid][i]); }
    }
    new s = pLoja247Sel[playerid];
    format(msg, sizeof(msg), "%s - R$%d", Loja247Itens[s][l247Nome], Loja247Itens[s][l247Preco]);
    PlayerTextDrawSetString(playerid, td247Info[playerid], msg);
    return 1;
}

static stock DestruirTextDraws247(playerid)
{
    PlayerTextDrawDestroy(playerid, td247Info[playerid]);
    for(new i = 0; i < L247_ITENS_POR_PAGINA; i++)
    {
        PlayerTextDrawDestroy(playerid, td247Box[playerid][i]);
        PlayerTextDrawDestroy(playerid, td247Mod[playerid][i]);
        PlayerTextDrawDestroy(playerid, td247Txt[playerid][i]);
    }
}

stock Loja247_Disconnect(playerid)
{
    pLoja247Aberta[playerid] = false;
    return 1;
}

stock Loja247_ClickTextDraw(playerid, Text:clickedid)
{
    if(!pLoja247Aberta[playerid]) return 0;
    if(clickedid == Text:INVALID_TEXT_DRAW || clickedid == gTd247Fechar) return FecharLoja247TD(playerid), 1;
    if(clickedid == gTd247PagAnt && pLoja247Pag[playerid] > 0)
    {
        pLoja247Pag[playerid]--;
        pLoja247Sel[playerid] = pLoja247Pag[playerid] * L247_ITENS_POR_PAGINA;
        return AtualizarPagina247(playerid), 1;
    }
    if(clickedid == gTd247PagProx && pLoja247Pag[playerid] < ((sizeof(Loja247Itens) - 1) / L247_ITENS_POR_PAGINA))
    {
        pLoja247Pag[playerid]++;
        pLoja247Sel[playerid] = pLoja247Pag[playerid] * L247_ITENS_POR_PAGINA;
        return AtualizarPagina247(playerid), 1;
    }
    if(clickedid == gTd247Comprar)
    {
        new k = pLoja247Sel[playerid];
        OnPlayerComprar247TD(playerid, k, Loja247Itens[k][l247ItemID], Loja247Itens[k][l247Qtd], Loja247Itens[k][l247Preco], pLoja247Cartao[playerid], Loja247Itens[k][l247Nome]);
        return 1;
    }
    if(clickedid == gTd247BtnDin)
    {
        pLoja247Cartao[playerid] = 1;
        TextDrawHideForPlayer(playerid, gTd247BtnDin);
        TextDrawShowForPlayer(playerid, gTd247BtnDeb);
        return 1;
    }
    if(clickedid == gTd247BtnDeb)
    {
        pLoja247Cartao[playerid] = 0;
        TextDrawHideForPlayer(playerid, gTd247BtnDeb);
        TextDrawShowForPlayer(playerid, gTd247BtnDin);
        return 1;
    }
    return 0;
}

stock Loja247_ClickPlayerTD(playerid, PlayerText:playertextid)
{
    if(!pLoja247Aberta[playerid]) return 0;
    for(new i = 0; i < L247_ITENS_POR_PAGINA; i++)
    {
        if(playertextid == td247Box[playerid][i])
        {
            new k = (pLoja247Pag[playerid] * L247_ITENS_POR_PAGINA) + i;
            if(k < sizeof(Loja247Itens)) { pLoja247Sel[playerid] = k; AtualizarPagina247(playerid); }
            return 1;
        }
    }
    return 0;
}
