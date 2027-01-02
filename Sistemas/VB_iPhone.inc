/*
    Sistema de Celular iPhone 16 Pro (Bordas Arredondadas + LockScreen + Icones iOS)
    Virtual Boost Roleplay
*/

#if defined _VB_IPHONE_INCLUDED
    #endinput
#endif
#define _VB_IPHONE_INCLUDED

// Telas do iPhone
#define IPHONE_TELA_FECHADO     0
#define IPHONE_TELA_BLOQUEIO    1
#define IPHONE_TELA_INICIO      2

new g_iPhoneTela[MAX_PLAYERS];

// Carcaca Arredondada + Barra de Status (Comum as telas)
new PlayerText:p_iPhoneBase[MAX_PLAYERS][18];

// Tela de Bloqueio (Lock Screen)
new PlayerText:p_iPhoneLock[MAX_PLAYERS][9];

// Tela Inicial (Home Screen - Icones + Dock)
new PlayerText:p_iPhoneHome[MAX_PLAYERS][32];

// =========================================================================
// RESET DE VARIAVEIS
// =========================================================================
stock VB_ResetarVarsiPhone(playerid)
{
    for(new i = 0; i < 18; i++) p_iPhoneBase[playerid][i] = PlayerText:INVALID_TEXT_DRAW;
    for(new i = 0; i < 9; i++)  p_iPhoneLock[playerid][i] = PlayerText:INVALID_TEXT_DRAW;
    for(new i = 0; i < 32; i++) p_iPhoneHome[playerid][i] = PlayerText:INVALID_TEXT_DRAW;
}

stock VB_DestruirTelasiPhone(playerid)
{
    for(new i = 0; i < 18; i++)
    {
        if(p_iPhoneBase[playerid][i] != PlayerText:INVALID_TEXT_DRAW)
        {
            PlayerTextDrawDestroy(playerid, p_iPhoneBase[playerid][i]);
            p_iPhoneBase[playerid][i] = PlayerText:INVALID_TEXT_DRAW;
        }
    }
    for(new i = 0; i < 9; i++)
    {
        if(p_iPhoneLock[playerid][i] != PlayerText:INVALID_TEXT_DRAW)
        {
            PlayerTextDrawDestroy(playerid, p_iPhoneLock[playerid][i]);
            p_iPhoneLock[playerid][i] = PlayerText:INVALID_TEXT_DRAW;
        }
    }
    for(new i = 0; i < 32; i++)
    {
        if(p_iPhoneHome[playerid][i] != PlayerText:INVALID_TEXT_DRAW)
        {
            PlayerTextDrawDestroy(playerid, p_iPhoneHome[playerid][i]);
            p_iPhoneHome[playerid][i] = PlayerText:INVALID_TEXT_DRAW;
        }
    }
}

// =========================================================================
// CARCACA ARREDONDADA DO IPHONE + DYNAMIC ISLAND (CANTO INFERIOR DIREITO)
// =========================================================================
stock VB_ConstruirCarcacaiPhone(playerid, corTela)
{
    // --- MOLDURA METALICA EXTERNA (ARREDONDADA COM CHIT + CAIXAS) ---
    // Cantos arredondados externos (X: 465..605, Y: 145..425)
    p_iPhoneBase[playerid][0] = CreatePlayerTextDraw(playerid, 463.0, 143.0, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, p_iPhoneBase[playerid][0], 28.0, 28.0);
    PlayerTextDrawColor(playerid, p_iPhoneBase[playerid][0], 0x3A3D45FF);
    PlayerTextDrawFont(playerid, p_iPhoneBase[playerid][0], 4);

    p_iPhoneBase[playerid][1] = CreatePlayerTextDraw(playerid, 581.0, 143.0, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, p_iPhoneBase[playerid][1], 28.0, 28.0);
    PlayerTextDrawColor(playerid, p_iPhoneBase[playerid][1], 0x3A3D45FF);
    PlayerTextDrawFont(playerid, p_iPhoneBase[playerid][1], 4);

    p_iPhoneBase[playerid][2] = CreatePlayerTextDraw(playerid, 463.0, 401.0, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, p_iPhoneBase[playerid][2], 28.0, 28.0);
    PlayerTextDrawColor(playerid, p_iPhoneBase[playerid][2], 0x3A3D45FF);
    PlayerTextDrawFont(playerid, p_iPhoneBase[playerid][2], 4);

    p_iPhoneBase[playerid][3] = CreatePlayerTextDraw(playerid, 581.0, 401.0, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, p_iPhoneBase[playerid][3], 28.0, 28.0);
    PlayerTextDrawColor(playerid, p_iPhoneBase[playerid][3], 0x3A3D45FF);
    PlayerTextDrawFont(playerid, p_iPhoneBase[playerid][3], 4);

    // Corpo retangular da moldura externa
    p_iPhoneBase[playerid][4] = CreatePlayerTextDraw(playerid, 477.0, 145.0, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, p_iPhoneBase[playerid][4], 118.0, 282.0);
    PlayerTextDrawColor(playerid, p_iPhoneBase[playerid][4], 0x3A3D45FF);
    PlayerTextDrawFont(playerid, p_iPhoneBase[playerid][4], 4);

    p_iPhoneBase[playerid][5] = CreatePlayerTextDraw(playerid, 465.0, 157.0, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, p_iPhoneBase[playerid][5], 142.0, 258.0);
    PlayerTextDrawColor(playerid, p_iPhoneBase[playerid][5], 0x3A3D45FF);
    PlayerTextDrawFont(playerid, p_iPhoneBase[playerid][5], 4);

    // --- TELA INTERNA ARREDONDADA ---
    p_iPhoneBase[playerid][6] = CreatePlayerTextDraw(playerid, 467.0, 147.0, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, p_iPhoneBase[playerid][6], 24.0, 24.0);
    PlayerTextDrawColor(playerid, p_iPhoneBase[playerid][6], corTela);
    PlayerTextDrawFont(playerid, p_iPhoneBase[playerid][6], 4);

    p_iPhoneBase[playerid][7] = CreatePlayerTextDraw(playerid, 581.0, 147.0, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, p_iPhoneBase[playerid][7], 24.0, 24.0);
    PlayerTextDrawColor(playerid, p_iPhoneBase[playerid][7], corTela);
    PlayerTextDrawFont(playerid, p_iPhoneBase[playerid][7], 4);

    p_iPhoneBase[playerid][8] = CreatePlayerTextDraw(playerid, 467.0, 401.0, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, p_iPhoneBase[playerid][8], 24.0, 24.0);
    PlayerTextDrawColor(playerid, p_iPhoneBase[playerid][8], corTela);
    PlayerTextDrawFont(playerid, p_iPhoneBase[playerid][8], 4);

    p_iPhoneBase[playerid][9] = CreatePlayerTextDraw(playerid, 581.0, 401.0, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, p_iPhoneBase[playerid][9], 24.0, 24.0);
    PlayerTextDrawColor(playerid, p_iPhoneBase[playerid][9], corTela);
    PlayerTextDrawFont(playerid, p_iPhoneBase[playerid][9], 4);

    p_iPhoneBase[playerid][10] = CreatePlayerTextDraw(playerid, 479.0, 149.0, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, p_iPhoneBase[playerid][10], 114.0, 274.0);
    PlayerTextDrawColor(playerid, p_iPhoneBase[playerid][10], corTela);
    PlayerTextDrawFont(playerid, p_iPhoneBase[playerid][10], 4);

    p_iPhoneBase[playerid][11] = CreatePlayerTextDraw(playerid, 469.0, 159.0, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, p_iPhoneBase[playerid][11], 134.0, 254.0);
    PlayerTextDrawColor(playerid, p_iPhoneBase[playerid][11], corTela);
    PlayerTextDrawFont(playerid, p_iPhoneBase[playerid][11], 4);

    // --- DYNAMIC ISLAND (ILHA DINAMICA NO TOPO) ---
    p_iPhoneBase[playerid][12] = CreatePlayerTextDraw(playerid, 516.0, 153.0, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, p_iPhoneBase[playerid][12], 10.0, 10.0);
    PlayerTextDrawColor(playerid, p_iPhoneBase[playerid][12], 0x050505FF);
    PlayerTextDrawFont(playerid, p_iPhoneBase[playerid][12], 4);

    p_iPhoneBase[playerid][13] = CreatePlayerTextDraw(playerid, 546.0, 153.0, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, p_iPhoneBase[playerid][13], 10.0, 10.0);
    PlayerTextDrawColor(playerid, p_iPhoneBase[playerid][13], 0x050505FF);
    PlayerTextDrawFont(playerid, p_iPhoneBase[playerid][13], 4);

    p_iPhoneBase[playerid][14] = CreatePlayerTextDraw(playerid, 521.0, 154.0, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, p_iPhoneBase[playerid][14], 30.0, 8.0);
    PlayerTextDrawColor(playerid, p_iPhoneBase[playerid][14], 0x050505FF);
    PlayerTextDrawFont(playerid, p_iPhoneBase[playerid][14], 4);

    // --- BARRA DE STATUS (5G + BATERIA VERDE) ---
    p_iPhoneBase[playerid][15] = CreatePlayerTextDraw(playerid, 478.0, 154.0, "VB 5G");
    PlayerTextDrawFont(playerid, p_iPhoneBase[playerid][15], 1);
    PlayerTextDrawLetterSize(playerid, p_iPhoneBase[playerid][15], 0.16, 0.75);
    PlayerTextDrawColor(playerid, p_iPhoneBase[playerid][15], 0xE0E0E0FF);
    PlayerTextDrawSetShadow(playerid, p_iPhoneBase[playerid][15], 0);

    p_iPhoneBase[playerid][16] = CreatePlayerTextDraw(playerid, 576.0, 155.0, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, p_iPhoneBase[playerid][16], 14.0, 6.0);
    PlayerTextDrawColor(playerid, p_iPhoneBase[playerid][16], 0x2ECC71FF);
    PlayerTextDrawFont(playerid, p_iPhoneBase[playerid][16], 4);

    // --- HOME BAR INFERIOR (CLICAVEL PARA GUARDAR O IPHONE) ---
    p_iPhoneBase[playerid][17] = CreatePlayerTextDraw(playerid, 536.0, 414.0, "___");
    PlayerTextDrawAlignment(playerid, p_iPhoneBase[playerid][17], 2);
    PlayerTextDrawFont(playerid, p_iPhoneBase[playerid][17], 1);
    PlayerTextDrawLetterSize(playerid, p_iPhoneBase[playerid][17], 0.50, 0.35);
    PlayerTextDrawTextSize(playerid, p_iPhoneBase[playerid][17], 14.0, 55.0);
    PlayerTextDrawColor(playerid, p_iPhoneBase[playerid][17], -1);
    PlayerTextDrawUseBox(playerid, p_iPhoneBase[playerid][17], 1);
    PlayerTextDrawBoxColor(playerid, p_iPhoneBase[playerid][17], 0xFFFFFFCC);
    PlayerTextDrawSetSelectable(playerid, p_iPhoneBase[playerid][17], 1);

    for(new i = 0; i < 18; i++)
    {
        PlayerTextDrawShow(playerid, p_iPhoneBase[playerid][i]);
    }
}

// =========================================================================
// TELA 1: TELA DE BLOQUEIO (LOCK SCREEN IOS)
// =========================================================================
stock VB_AbririPhoneBloqueio(playerid)
{
    VB_DestruirTelasiPhone(playerid);
    g_iPhoneTela[playerid] = IPHONE_TELA_BLOQUEIO;

    // Wallpaper escuro azul-profundo estilo iOS
    VB_ConstruirCarcacaiPhone(playerid, 0x0D1B2AFF);

    // Icone Cadeado Fechado
    p_iPhoneLock[playerid][0] = CreatePlayerTextDraw(playerid, 536.0, 173.0, "LD_BEAT:chit");
    PlayerTextDrawTextSize(playerid, p_iPhoneLock[playerid][0], 10.0, 10.0);
    PlayerTextDrawColor(playerid, p_iPhoneLock[playerid][0], 0x90E0EFFF);
    PlayerTextDrawFont(playerid, p_iPhoneLock[playerid][0], 4);

    // Data Estilo iOS
    p_iPhoneLock[playerid][1] = CreatePlayerTextDraw(playerid, 536.0, 187.0, "Sabado, 28 de Novembro");
    PlayerTextDrawAlignment(playerid, p_iPhoneLock[playerid][1], 2);
    PlayerTextDrawFont(playerid, p_iPhoneLock[playerid][1], 1);
    PlayerTextDrawLetterSize(playerid, p_iPhoneLock[playerid][1], 0.18, 0.85);
	PlayerTextDrawColor(playerid, p_iPhoneLock[playerid][1], 0xCAF0F8FF);
	PlayerTextDrawSetShadow(playerid, p_iPhoneLock[playerid][1], 0);
	// Relogio Grande Centralizado (Hora real do servidor)
	new hora, minuto, segundo, strHora[16];
	gettime(hora, minuto, segundo);
	format(strHora, sizeof(strHora), "%02d:%02d", hora, minuto);
	p_iPhoneLock[playerid][2] = CreatePlayerTextDraw(playerid, 536.0, 198.0, strHora);
	PlayerTextDrawAlignment(playerid, p_iPhoneLock[playerid][2], 2);
	PlayerTextDrawFont(playerid, p_iPhoneLock[playerid][2], 2);
	PlayerTextDrawLetterSize(playerid, p_iPhoneLock[playerid][2], 0.58, 2.30);
	PlayerTextDrawColor(playerid, p_iPhoneLock[playerid][2], -1);
	PlayerTextDrawSetShadow(playerid, p_iPhoneLock[playerid][2], 0);
	// Card de Notificacao Virtual Boost
	p_iPhoneLock[playerid][3] = CreatePlayerTextDraw(playerid, 476.0, 245.0, "LD_SPAC:white");
	PlayerTextDrawTextSize(playerid, p_iPhoneLock[playerid][3], 120.0, 38.0);
	PlayerTextDrawColor(playerid, p_iPhoneLock[playerid][3], 0x1B263BDD);
	PlayerTextDrawFont(playerid, p_iPhoneLock[playerid][3], 4);
	p_iPhoneLock[playerid][4] = CreatePlayerTextDraw(playerid, 481.0, 249.0, "~b~VIRTUAL BOOST RP");
	PlayerTextDrawFont(playerid, p_iPhoneLock[playerid][4], 2);
	PlayerTextDrawLetterSize(playerid, p_iPhoneLock[playerid][4], 0.17, 0.80);
	PlayerTextDrawColor(playerid, p_iPhoneLock[playerid][4], -1);
	PlayerTextDrawSetShadow(playerid, p_iPhoneLock[playerid][4], 0);
	new strNotif[64];
	format(strNotif, sizeof(strNotif), "Bem-vindo, %s!~n~Toque abaixo para iniciar.", PlayerName(playerid));
	p_iPhoneLock[playerid][5] = CreatePlayerTextDraw(playerid, 481.0, 260.0, strNotif);
	PlayerTextDrawFont(playerid, p_iPhoneLock[playerid][5], 1);
	PlayerTextDrawLetterSize(playerid, p_iPhoneLock[playerid][5], 0.16, 0.78);
	PlayerTextDrawColor(playerid, p_iPhoneLock[playerid][5], 0xE0E1DDFF);
	PlayerTextDrawSetShadow(playerid, p_iPhoneLock[playerid][5], 0);
	// Botao Desbloquear iPhone (Clicavel)
	p_iPhoneLock[playerid][6] = CreatePlayerTextDraw(playerid, 536.0, 372.0, "DESBLOQUEAR");
	PlayerTextDrawAlignment(playerid, p_iPhoneLock[playerid][6], 2);
	PlayerTextDrawFont(playerid, p_iPhoneLock[playerid][6], 2);
	PlayerTextDrawLetterSize(playerid, p_iPhoneLock[playerid][6], 0.20, 1.00);
	PlayerTextDrawTextSize(playerid, p_iPhoneLock[playerid][6], 16.0, 95.0);
	PlayerTextDrawColor(playerid, p_iPhoneLock[playerid][6], -1);
	PlayerTextDrawSetShadow(playerid, p_iPhoneLock[playerid][6], 0);
	PlayerTextDrawUseBox(playerid, p_iPhoneLock[playerid][6], 1);
	PlayerTextDrawBoxColor(playerid, p_iPhoneLock[playerid][6], 0x00B4D8AA);
	PlayerTextDrawSetSelectable(playerid, p_iPhoneLock[playerid][6], 1);
	// Dica Fechar
	p_iPhoneLock[playerid][7] = CreatePlayerTextDraw(playerid, 536.0, 395.0, "Clique na barra branca para guardar");
	PlayerTextDrawAlignment(playerid, p_iPhoneLock[playerid][7], 2);
	PlayerTextDrawFont(playerid, p_iPhoneLock[playerid][7], 1);
	PlayerTextDrawLetterSize(playerid, p_iPhoneLock[playerid][7], 0.14, 0.70);
	PlayerTextDrawColor(playerid, p_iPhoneLock[playerid][7], 0x778DA9FF);
	PlayerTextDrawSetShadow(playerid, p_iPhoneLock[playerid][7], 0);
	for(new i = 0; i < 8; i++)
	{
	PlayerTextDrawShow(playerid, p_iPhoneLock[playerid][i]);
	}
	SelectTextDraw(playerid, 0x00B4D8FF);
	}
	// =========================================================================
	// HELPER PARA CRIAR ICONES ESTILO IOS NA GRADE
	// =========================================================================
	stock VB_CriarIconeiOS(playerid, idxBase, Float:x, Float:y, corFundo, const spriteIcone[], const nomeApp[])
	{
	// Fundo colorido do App (Clicavel)
	p_iPhoneHome[playerid][idxBase] = CreatePlayerTextDraw(playerid, x, y, "LD_SPAC:white");
	PlayerTextDrawTextSize(playerid, p_iPhoneHome[playerid][idxBase], 28.0, 28.0);
	PlayerTextDrawColor(playerid, p_iPhoneHome[playerid][idxBase], corFundo);
	PlayerTextDrawFont(playerid, p_iPhoneHome[playerid][idxBase], 4);
	PlayerTextDrawSetSelectable(playerid, p_iPhoneHome[playerid][idxBase], 1);
	// Simbolo / Sprite central dentro do icone
	p_iPhoneHome[playerid][idxBase + 1] = CreatePlayerTextDraw(playerid, x + 5.0, y + 5.0, spriteIcone);
	PlayerTextDrawTextSize(playerid, p_iPhoneHome[playerid][idxBase + 1], 18.0, 18.0);
	PlayerTextDrawColor(playerid, p_iPhoneHome[playerid][idxBase + 1], -1);
	PlayerTextDrawFont(playerid, p_iPhoneHome[playerid][idxBase + 1], 4);
	// Nome pequeno do App abaixo do icone
	p_iPhoneHome[playerid][idxBase + 2] = CreatePlayerTextDraw(playerid, x + 14.0, y + 30.0, nomeApp);
	PlayerTextDrawAlignment(playerid, p_iPhoneHome[playerid][idxBase + 2], 2);
	PlayerTextDrawFont(playerid, p_iPhoneHome[playerid][idxBase + 2], 1);
	PlayerTextDrawLetterSize(playerid, p_iPhoneHome[playerid][idxBase + 2], 0.15, 0.72);
	PlayerTextDrawColor(playerid, p_iPhoneHome[playerid][idxBase + 2], -1);
	PlayerTextDrawSetShadow(playerid, p_iPhoneHome[playerid][idxBase + 2], 0);
	}
	// =========================================================================
	// TELA 2: TELA INICIAL DO IPHONE (ICONES DE APLICATIVOS + DOCK)
	// =========================================================================
	stock VB_AbririPhoneInicio(playerid)
	{
	VB_DestruirTelasiPhone(playerid);
	g_iPhoneTela[playerid] = IPHONE_TELA_INICIO;
	VB_ConstruirCarcacaiPhone(playerid, 0x101828FF);
	// --- GRADE DE APPS (3 COLUNAS x 3 LINHAS) ---
	// Linha 1 (Y: 175)
	VB_CriarIconeiOS(playerid, 0,  478.0, 175.0, 0x820AD1FF, "HUD:radar_cash",     "Nubank");
	VB_CriarIconeiOS(playerid, 3,  522.0, 175.0, 0x2E7D32FF, "HUD:radar_datedisco","Bolsa");
	VB_CriarIconeiOS(playerid, 6,  566.0, 175.0, 0xE53935FF, "HUD:radar_hospital", "SAMU / SOS");
	// Linha 2 (Y: 223)
	VB_CriarIconeiOS(playerid, 9,  478.0, 223.0, 0x1E88E5FF, "HUD:radar_waypoint", "GPS");
	VB_CriarIconeiOS(playerid, 12, 522.0, 223.0, 0xF9A825FF, "HUD:radar_impound",  "Servicos");
	VB_CriarIconeiOS(playerid, 15, 566.0, 223.0, 0x546E7AFF, "HUD:radar_girlfriend","Meu Perfil");
	// Linha 3 (Y: 271)
	VB_CriarIconeiOS(playerid, 18, 478.0, 271.0, 0x00897BFF, "HUD:radar_propertyG","Imoveis");
	VB_CriarIconeiOS(playerid, 21, 522.0, 271.0, 0xFB8C00FF, "HUD:radar_spray",    "Veiculos");
	VB_CriarIconeiOS(playerid, 24, 566.0, 271.0, 0x3949ABFF, "HUD:radar_light",    "Bloquear");
	// --- DOCK INFERIOR TRANSLUCIDO (Y: 363) ---
	p_iPhoneHome[playerid][27] = CreatePlayerTextDraw(playerid, 474.0, 362.0, "LD_SPAC:white");
	PlayerTextDrawTextSize(playerid, p_iPhoneHome[playerid][27], 124.0, 38.0);
	PlayerTextDrawColor(playerid, p_iPhoneHome[playerid][27], 0xFFFFFF28);
	PlayerTextDrawFont(playerid, p_iPhoneHome[playerid][27], 4);
	// Icone Dock 1: Telefone / Ligar (Verde iOS)
	p_iPhoneHome[playerid][28] = CreatePlayerTextDraw(playerid, 488.0, 367.0, "LD_SPAC:white");
	PlayerTextDrawTextSize(playerid, p_iPhoneHome[playerid][28], 28.0, 28.0);
	PlayerTextDrawColor(playerid, p_iPhoneHome[playerid][28], 0x25D366FF);
	PlayerTextDrawFont(playerid, p_iPhoneHome[playerid][28], 4);
	PlayerTextDrawSetSelectable(playerid, p_iPhoneHome[playerid][28], 1);
	p_iPhoneHome[playerid][29] = CreatePlayerTextDraw(playerid, 493.0, 372.0, "HUD:radar_phone");
	PlayerTextDrawTextSize(playerid, p_iPhoneHome[playerid][29], 18.0, 18.0);
	PlayerTextDrawColor(playerid, p_iPhoneHome[playerid][29], -1);
	PlayerTextDrawFont(playerid, p_iPhoneHome[playerid][29], 4);
	// Icone Dock 2: Mensagens / SMS (Azul iOS)
	p_iPhoneHome[playerid][30] = CreatePlayerTextDraw(playerid, 556.0, 367.0, "LD_SPAC:white");
	PlayerTextDrawTextSize(playerid, p_iPhoneHome[playerid][30], 28.0, 28.0);
	PlayerTextDrawColor(playerid, p_iPhoneHome[playerid][30], 0x007AFFFF);
	PlayerTextDrawFont(playerid, p_iPhoneHome[playerid][30], 4);
	PlayerTextDrawSetSelectable(playerid, p_iPhoneHome[playerid][30], 1);
	p_iPhoneHome[playerid][31] = CreatePlayerTextDraw(playerid, 561.0, 372.0, "HUD:radar_datefood");
	PlayerTextDrawTextSize(playerid, p_iPhoneHome[playerid][31], 18.0, 18.0);
	PlayerTextDrawColor(playerid, p_iPhoneHome[playerid][31], -1);
	PlayerTextDrawFont(playerid, p_iPhoneHome[playerid][31], 4);
	for(new i = 0; i < 32; i++)
	{
	if(p_iPhoneHome[playerid][i] != PlayerText:INVALID_TEXT_DRAW)
	{
	PlayerTextDrawShow(playerid, p_iPhoneHome[playerid][i]);
	}
	}
	SelectTextDraw(playerid, 0x00B4D8FF);
	}
	stock VB_FechariPhone(playerid)
	{
	g_iPhoneTela[playerid] = IPHONE_TELA_FECHADO;
	VB_DestruirTelasiPhone(playerid);
	CancelSelectTextDraw(playerid);
	}
	// =========================================================================
	// COMANDO PARA ABRIR O IPHONE (/celular)
	// =========================================================================
	CMD:celular(playerid, params[])
	{
	if(g_iPhoneTela[playerid] != IPHONE_TELA_FECHADO)
	{
	VB_FechariPhone(playerid);
	return 1;
	}
	VB_AbririPhoneBloqueio(playerid);
	return 1;
	}
	// =========================================================================
	// HOOKS DE CLIQUE E CONEXAO
	// =========================================================================
	public OnPlayerConnect(playerid)
	{
	g_iPhoneTela[playerid] = IPHONE_TELA_FECHADO;
	VB_ResetarVarsiPhone(playerid);
	#if defined VBiPhone_OnPlayerConnect
	return VBiPhone_OnPlayerConnect(playerid);
	#else
	return 1;
	#endif
	}
	#if defined _ALS_OnPlayerConnect
	#undef OnPlayerConnect
	#else
	#define _ALS_OnPlayerConnect
	#endif
	#define OnPlayerConnect VBiPhone_OnPlayerConnect
	#if defined VBiPhone_OnPlayerConnect
	forward VBiPhone_OnPlayerConnect(playerid);
	#endif
	public OnPlayerClickTextDraw(playerid, Text:clickedid)
	{
	// Apertou ESC com o iPhone aberto -> Guarda o celular
	if(g_iPhoneTela[playerid] != IPHONE_TELA_FECHADO && clickedid == Text:INVALID_TEXT_DRAW)
	{
	VB_FechariPhone(playerid);
	return 1;
	}
	#if defined VBiPhone_OnPlayerClickTextDraw
	return VBiPhone_OnPlayerClickTextDraw(playerid, clickedid);
	#else
	return 0;
	#endif
	}
	#if defined _ALS_OnPlayerClickTextDraw
	#undef OnPlayerClickTextDraw
	#else
	#define _ALS_OnPlayerClickTextDraw
	#endif
	#define OnPlayerClickTextDraw VBiPhone_OnPlayerClickTextDraw
	#if defined VBiPhone_OnPlayerClickTextDraw
	forward VBiPhone_OnPlayerClickTextDraw(playerid, Text:clickedid);
	#endif
	public OnPlayerClickPlayerTextDraw(playerid, PlayerText:playertextid)
	{
	if(g_iPhoneTela[playerid] != IPHONE_TELA_FECHADO)
	{
	// Clicou na Home Bar branca embaixo -> Guarda o iPhone
	if(playertextid == p_iPhoneBase[playerid][17])
	{
	VB_FechariPhone(playerid);
	return 1;
	}
	// --- CLIQUES NA TELA DE BLOQUEIO ---
	if(g_iPhoneTela[playerid] == IPHONE_TELA_BLOQUEIO)
	{
	if(playertextid == p_iPhoneLock[playerid][6]) // Botao DESBLOQUEAR
	{
	VB_AbririPhoneInicio(playerid);
	return 1;
	}
	}
	// --- CLIQUES NOS ICONES DA TELA INICIAL ---
	else if(g_iPhoneTela[playerid] == IPHONE_TELA_INICIO)
	{
	// App 1: Nubank (Modo Celular sem saque)
	if(playertextid == p_iPhoneHome[playerid][0])
	{
	VB_FechariPhone(playerid);
	NB_ModoCelular[playerid] = true;
	ShowPlayerDialog(playerid, 67, DIALOG_STYLE_INPUT, "Nubank - Transferencia", "Digite o ID do jogador que deseja transferir:", "Proximo", "Voltar");
	return 1;
	}
	// App 2: Bolsa de Valores
	if(playertextid == p_iPhoneHome[playerid][3])
	{
	VB_FechariPhone(playerid);
	SendClientMessage(playerid, -1, "{2E7D32}[Bolsa] {FFFFFF}Sistema em manutencao.");
	return 1;
	}
	// App 3: SAMU / Emergencia
	if(playertextid == p_iPhoneHome[playerid][6])
	{
	VB_FechariPhone(playerid);
	ForT:socorro(playerid, #);
	return 1;
	}
	// App 4: GPS
	if(playertextid == p_iPhoneHome[playerid][9])
	{
	VB_FechariPhone(playerid);
	ForT:gps(playerid, #);
	return 1;
	}
	// App 5: Servicos (Taxi/Mecanico/Policia)
	if(playertextid == p_iPhoneHome[playerid][12])
	{
	VB_FechariPhone(playerid);
	ForT:servico(playerid, #);
	return 1;
	}
	// App 6: Meu Perfil / RG
	if(playertextid == p_iPhoneHome[playerid][15])
	{
	VB_FechariPhone(playerid);
	ForT:rg(playerid, #);
	return 1;
	}
	// App 7: Imoveis
	if(playertextid == p_iPhoneHome[playerid][18])
	{
	VB_FechariPhone(playerid);
	ForT:ajudacasa(playerid, #);
	return 1;
	}
	// App 8: Veiculos
	if(playertextid == p_iPhoneHome[playerid][21])
	{
	VB_FechariPhone(playerid);
	SendClientMessage(playerid, -1, "{2E7D32}[Bolsa] {FFFFFF}Sistema em manutencao.");
	return 1;
	}
	// App 9: Bloquear Tela
	if(playertextid == p_iPhoneHome[playerid][24])
	{
	VB_AbririPhoneBloqueio(playerid);
	return 1;
	}
	// Dock 1: Telefone / Ligar
	if(playertextid == p_iPhoneHome[playerid][28])
	{
	VB_FechariPhone(playerid);
	ShowPlayerDialog(playerid, 9880, DIALOG_STYLE_INPUT, "iPhone - Ligar", "Digite o numero de telefone para ligar:", "Ligar", "Cancelar");
	return 1;
	}
	// Dock 2: Mensagens / SMS
	if(playertextid == p_iPhoneHome[playerid][30])
	{
	VB_FechariPhone(playerid);
	ShowPlayerDialog(playerid, 9881, DIALOG_STYLE_INPUT, "iPhone - SMS", "Digite o numero de telefone do destinatario:", "Proximo", "Cancelar");
	return 1;
	}
	}
	}
	#if defined VBiPhone_OnPlayerClickPlayerTD
	return VBiPhone_OnPlayerClickPlayerTD(playerid, playertextid);
	#else
	return 0;
	#endif
	}
	#if defined _ALS_OnPlayerClickPlayerTextDraw
	#undef OnPlayerClickPlayerTextDraw
	#else
	#define _ALS_OnPlayerClickPlayerTextDraw
	#endif
	#define OnPlayerClickPlayerTextDraw VBiPhone_OnPlayerClickPlayerTD
	#if defined VBiPhone_OnPlayerClickPlayerTD
	forward VBiPhone_OnPlayerClickPlayerTD(playerid, PlayerText:playertextid);
	#endif