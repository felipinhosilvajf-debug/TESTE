#if defined _sistema_vip_included
    #endinput
#endif
#define _sistema_vip_included

// ==========================================
// VARIÁVEIS E FORWARDS
// ==========================================
static Text:MenuVIP_TD[22] = {Text:INVALID_TEXT_DRAW, ...};
static bool:MenuVIP_Aberto[MAX_PLAYERS];

static Text:BeneficiosVIP_TD[17] = {Text:INVALID_TEXT_DRAW, ...};
static bool:BeneficiosVIP_Aberto[MAX_PLAYERS];

forward AbrirMenuVIP(playerid);
forward FecharMenuVIP(playerid, bool:cancelSelect);
forward AbrirBeneficiosVIP(playerid);
forward FecharBeneficiosVIP(playerid, bool:cancelSelect);


// ==========================================
// CRIAÇÃO DAS TEXTDRAWS (HOOK OnGameModeInit)
// ==========================================
static stock VIP_CriarTextDraws()
{
    // Reserva o ID 0 caso alguma TextDraw da GM não esteja inicializada
    new Text:dummyTD = TextDrawCreate(0.0, 0.0, " ");
    TextDrawHideForAll(dummyTD);

    // --- MENU PRINCIPAL VIP ---
    MenuVIP_TD[0] = TextDrawCreate(210.000000, 105.000000, "_");
    TextDrawFont(MenuVIP_TD[0], 1);
    TextDrawLetterSize(MenuVIP_TD[0], 0.500000, 31.500000);
    TextDrawUseBox(MenuVIP_TD[0], 1);
    TextDrawBoxColor(MenuVIP_TD[0], 0x111111EE);
    TextDrawTextSize(MenuVIP_TD[0], 430.000000, 0.000000);

    MenuVIP_TD[1] = TextDrawCreate(210.000000, 105.000000, "_");
    TextDrawFont(MenuVIP_TD[1], 1);
    TextDrawLetterSize(MenuVIP_TD[1], 0.500000, 2.500000);
    TextDrawUseBox(MenuVIP_TD[1], 1);
    TextDrawBoxColor(MenuVIP_TD[1], 0xD4AF37FF);
    TextDrawTextSize(MenuVIP_TD[1], 430.000000, 0.000000);

    MenuVIP_TD[2] = TextDrawCreate(218.000000, 109.000000, "VIRTUAL BOOST ~w~- MENU VIP");
    TextDrawFont(MenuVIP_TD[2], 2);
    TextDrawLetterSize(MenuVIP_TD[2], 0.240000, 1.300000);
    TextDrawColor(MenuVIP_TD[2], 0x111111FF);
    TextDrawSetOutline(MenuVIP_TD[2], 0);
    TextDrawSetShadow(MenuVIP_TD[2], 0);

    MenuVIP_TD[3] = TextDrawCreate(415.000000, 109.000000, "X");
    TextDrawFont(MenuVIP_TD[3], 2);
    TextDrawLetterSize(MenuVIP_TD[3], 0.280000, 1.300000);
    TextDrawColor(MenuVIP_TD[3], 0x990000FF);
    TextDrawSetOutline(MenuVIP_TD[3], 0);
    TextDrawSetShadow(MenuVIP_TD[3], 0);
    TextDrawTextSize(MenuVIP_TD[3], 428.000000, 15.000000);
    TextDrawSetSelectable(MenuVIP_TD[3], 1);

    new const OpcoesMenuVIP[9][36] = {
        "Receber Moedas",
        "Beneficios ao Apoiar",
        "Beneficios das Familias",
        "Objetos Para Mapear Locais",
        "Sistema Socio",
        "Sistema VIP",
        "~r~Produtos VIP",
        "~r~Produtos Virtual Boost",
        "~g~Resgatar Cupom"
    };

    new Float:posY = 138.0;
    for(new i = 0; i < 9; i++)
    {
        MenuVIP_TD[4 + i] = TextDrawCreate(218.000000, posY, "_");
        TextDrawFont(MenuVIP_TD[4 + i], 1);
        TextDrawLetterSize(MenuVIP_TD[4 + i], 0.500000, 2.100000);
        TextDrawUseBox(MenuVIP_TD[4 + i], 1);
        TextDrawBoxColor(MenuVIP_TD[4 + i], 0x222222FF);
        TextDrawTextSize(MenuVIP_TD[4 + i], 422.000000, 0.000000);

        MenuVIP_TD[13 + i] = TextDrawCreate(224.000000, posY + 3.0, OpcoesMenuVIP[i]);
        TextDrawFont(MenuVIP_TD[13 + i], 1);
        TextDrawLetterSize(MenuVIP_TD[13 + i], 0.260000, 1.250000);
        TextDrawColor(MenuVIP_TD[13 + i], -1);
        TextDrawSetOutline(MenuVIP_TD[13 + i], 0);
        TextDrawSetShadow(MenuVIP_TD[13 + i], 0);
        TextDrawTextSize(MenuVIP_TD[13 + i], 420.000000, 15.000000);
        TextDrawSetSelectable(MenuVIP_TD[13 + i], 1);

        posY += 26.0;
    }

    // --- PAINEL BENEFÍCIOS VIP E SÓCIO ---
    BeneficiosVIP_TD[0] = TextDrawCreate(155.000000, 110.000000, "_");
    TextDrawFont(BeneficiosVIP_TD[0], 1);
    TextDrawLetterSize(BeneficiosVIP_TD[0], 0.500000, 29.500000);
    TextDrawUseBox(BeneficiosVIP_TD[0], 1);
    TextDrawBoxColor(BeneficiosVIP_TD[0], 0x111111EE);
    TextDrawTextSize(BeneficiosVIP_TD[0], 485.000000, 0.000000);

    BeneficiosVIP_TD[1] = TextDrawCreate(155.000000, 110.000000, "_");
    TextDrawFont(BeneficiosVIP_TD[1], 1);
    TextDrawLetterSize(BeneficiosVIP_TD[1], 0.500000, 2.500000);
    TextDrawUseBox(BeneficiosVIP_TD[1], 1);
    TextDrawBoxColor(BeneficiosVIP_TD[1], 0xD4AF37FF);
    TextDrawTextSize(BeneficiosVIP_TD[1], 485.000000, 0.000000);

    BeneficiosVIP_TD[2] = TextDrawCreate(163.000000, 114.000000, "VIRTUAL BOOST ~w~- APOIE O PROJETO");
    TextDrawFont(BeneficiosVIP_TD[2], 2);
    TextDrawLetterSize(BeneficiosVIP_TD[2], 0.240000, 1.300000);
    TextDrawColor(BeneficiosVIP_TD[2], 0x111111FF);
    TextDrawSetOutline(BeneficiosVIP_TD[2], 0);
    TextDrawSetShadow(BeneficiosVIP_TD[2], 0);

    BeneficiosVIP_TD[3] = TextDrawCreate(470.000000, 114.000000, "X");
    TextDrawFont(BeneficiosVIP_TD[3], 2);
    TextDrawLetterSize(BeneficiosVIP_TD[3], 0.280000, 1.300000);
    TextDrawColor(BeneficiosVIP_TD[3], 0x990000FF);
    TextDrawSetOutline(BeneficiosVIP_TD[3], 0);
    TextDrawSetShadow(BeneficiosVIP_TD[3], 0);
    TextDrawTextSize(BeneficiosVIP_TD[3], 483.000000, 15.000000);
    TextDrawSetSelectable(BeneficiosVIP_TD[3], 1);

    BeneficiosVIP_TD[4] = TextDrawCreate(165.000000, 142.000000,
        "Apoiar o projeto incentiva nossa equipe pelo trabalho constante e~n~\
        garante o desenvolvimento continuo para o crescimento da cidade.~n~~n~\
        Criamos este sistema para facilitar sua entrada em Organizacoes e~n~\
        Faccoes, alem de liberar vantagens exclusivas dentro do servidor.~n~~n~\
        Voce pode apoiar o projeto diretamente pelo nosso site oficial:~n~\
        ~y~www.VirtualBoost.Online~n~~n~\
        ~w~Selecione uma categoria abaixo para ver todos os beneficios:"
    );
    TextDrawFont(BeneficiosVIP_TD[4], 1);
    TextDrawLetterSize(BeneficiosVIP_TD[4], 0.230000, 1.150000);
    TextDrawColor(BeneficiosVIP_TD[4], 0xE0E0E0FF);
    TextDrawSetOutline(BeneficiosVIP_TD[4], 0);
    TextDrawSetShadow(BeneficiosVIP_TD[4], 0);

    // 5 Categorias Reais (indices 5..9 = fundos, 10..14 = textos)
    new const CategoriasVIP[5][20] = {
        "Socio Comum",
        "Socio Premium",
        "Socio Diamante",
        "VIP Comum",
        "VIP Premium"
    };

    for(new i = 0; i < 5; i++)
    {
        new Float:bx = (i < 3) ? (165.0 + (i * 105.0)) : (217.0 + ((i - 3) * 105.0));
        new Float:by = (i < 3) ? 282.0 : 308.0;

        BeneficiosVIP_TD[5 + i] = TextDrawCreate(bx, by, "_");
        TextDrawFont(BeneficiosVIP_TD[5 + i], 1);
        TextDrawLetterSize(BeneficiosVIP_TD[5 + i], 0.500000, 2.000000);
        TextDrawUseBox(BeneficiosVIP_TD[5 + i], 1);
        TextDrawBoxColor(BeneficiosVIP_TD[5 + i], 0x252525FF);
        TextDrawTextSize(BeneficiosVIP_TD[5 + i], bx + 98.0, 0.000000);

        BeneficiosVIP_TD[10 + i] = TextDrawCreate(bx + 8.0, by + 3.0, CategoriasVIP[i]);
        TextDrawFont(BeneficiosVIP_TD[10 + i], 1);
        TextDrawLetterSize(BeneficiosVIP_TD[10 + i], 0.220000, 1.150000);
        TextDrawColor(BeneficiosVIP_TD[10 + i], 0xD4AF37FF);
        TextDrawSetOutline(BeneficiosVIP_TD[10 + i], 0);
        TextDrawSetShadow(BeneficiosVIP_TD[10 + i], 0);
        TextDrawTextSize(BeneficiosVIP_TD[10 + i], bx + 98.0, 15.000000);
        TextDrawSetSelectable(BeneficiosVIP_TD[10 + i], 1);
    }

    // Botão Voltar (Fundo - indice 15, Texto - indice 16)
    BeneficiosVIP_TD[15] = TextDrawCreate(165.000000, 340.000000, "_");
    TextDrawFont(BeneficiosVIP_TD[15], 1);
    TextDrawLetterSize(BeneficiosVIP_TD[15], 0.500000, 2.000000);
    TextDrawUseBox(BeneficiosVIP_TD[15], 1);
    TextDrawBoxColor(BeneficiosVIP_TD[15], 0x331111FF);
    TextDrawTextSize(BeneficiosVIP_TD[15], 475.000000, 0.000000);

    BeneficiosVIP_TD[16] = TextDrawCreate(290.000000, 342.500000, "Voltar ao Menu VIP");
    TextDrawFont(BeneficiosVIP_TD[16], 1);
    TextDrawLetterSize(BeneficiosVIP_TD[16], 0.230000, 1.200000);
    TextDrawColor(BeneficiosVIP_TD[16], -1);
    TextDrawSetOutline(BeneficiosVIP_TD[16], 0);
    TextDrawSetShadow(BeneficiosVIP_TD[16], 0);
    TextDrawTextSize(BeneficiosVIP_TD[16], 475.000000, 15.000000);
    TextDrawSetSelectable(BeneficiosVIP_TD[16], 1);
}

// ==========================================
// FUNÇÕES PÚBLICAS
// ==========================================
public AbrirMenuVIP(playerid)
{
    for(new i = 0; i < 22; i++)
    {
        TextDrawShowForPlayer(playerid, MenuVIP_TD[i]);
    }
    MenuVIP_Aberto[playerid] = true;
    SelectTextDraw(playerid, 0xD4AF37FF);
    return 1;
}

public FecharMenuVIP(playerid, bool:cancelSelect)
{
    for(new i = 0; i < 22; i++)
    {
        TextDrawHideForPlayer(playerid, MenuVIP_TD[i]);
    }
    MenuVIP_Aberto[playerid] = false;
    if(cancelSelect) CancelSelectTextDraw(playerid);
    return 1;
}

public AbrirBeneficiosVIP(playerid)
{
    for(new i = 0; i < 17; i++)
    {
        TextDrawShowForPlayer(playerid, BeneficiosVIP_TD[i]);
    }
    BeneficiosVIP_Aberto[playerid] = true;
    SelectTextDraw(playerid, 0xD4AF37FF);
    return 1;
}

public FecharBeneficiosVIP(playerid, bool:cancelSelect)
{
    for(new i = 0; i < 17; i++)
    {
        TextDrawHideForPlayer(playerid, BeneficiosVIP_TD[i]);
    }
    BeneficiosVIP_Aberto[playerid] = false;
    if(cancelSelect) CancelSelectTextDraw(playerid);
    return 1;
}


// ==========================================
// HOOKS DE CALLBACKS
// ==========================================
public OnGameModeInit()
{
    VIP_CriarTextDraws();
    #if defined VBVIP_OnGameModeInit
        return VBVIP_OnGameModeInit();
    #else
        return 1;
    #endif
}
#if defined _ALS_OnGameModeInit
    #undef OnGameModeInit
#else
    #define _ALS_OnGameModeInit
#endif
#define OnGameModeInit VBVIP_OnGameModeInit
#if defined VBVIP_OnGameModeInit
    forward VBVIP_OnGameModeInit();
#endif

public OnPlayerClickTextDraw(playerid, Text:clickedid)
{
    if(MenuVIP_Aberto[playerid])
    {
        if(clickedid == Text:INVALID_TEXT_DRAW || clickedid == MenuVIP_TD[3])
        {
            FecharMenuVIP(playerid, true);
            return 1;
        }

        for(new i = 0; i < 9; i++)
        {
            if(clickedid == MenuVIP_TD[13 + i])
            {
                if(i == 1) // Beneficios de VIP e Socio
                {
                    FecharMenuVIP(playerid, false);
                    AbrirBeneficiosVIP(playerid);
                }
                else
                {
                    FecharMenuVIP(playerid, true);
                    OnDialogResponse(playerid, 169, 1, i + 1, "");
                }
                return 1;
            }
        }
    }

    if(BeneficiosVIP_Aberto[playerid])
    {
        if(clickedid == Text:INVALID_TEXT_DRAW || clickedid == BeneficiosVIP_TD[3])
        {
            FecharBeneficiosVIP(playerid, true);
            return 1;
        }

        if(clickedid == BeneficiosVIP_TD[16]) // Voltar ao Menu VIP
        {
            FecharBeneficiosVIP(playerid, false);
            AbrirMenuVIP(playerid);
            return 1;
        }

        static const mapaBeneficios[5] = {0, 1, 2, 4, 5};
        for(new i = 0; i < 5; i++)
        {
            if(clickedid == BeneficiosVIP_TD[10 + i])
            {
                FecharBeneficiosVIP(playerid, true);
                OnDialogResponse(playerid, 1415, 1, mapaBeneficios[i], "");
                return 1;
            }
        }
    }

    #if defined VBVIP_OnPlayerClickTextDraw
        return VBVIP_OnPlayerClickTextDraw(playerid, clickedid);
    #else
        return 0;
    #endif
}

#if defined _ALS_OnPlayerClickTextDraw
    #undef OnPlayerClickTextDraw
#else
    #define _ALS_OnPlayerClickTextDraw
#endif
#define OnPlayerClickTextDraw VBVIP_OnPlayerClickTextDraw
#if defined VBVIP_OnPlayerClickTextDraw
    forward VBVIP_OnPlayerClickTextDraw(playerid, Text:clickedid);
#endif
