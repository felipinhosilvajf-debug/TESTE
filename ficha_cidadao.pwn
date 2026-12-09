#include <a_samp>
#pragma tabsize 0

#define PASTA_CONTAS "Players/%s.ini"
#define STR_ARQ 64
#define STR_CHAVE 32
#define STR_LINHA 128
#define STR_VALOR 64
#define STR_NOME 64
#define STR_FMT 128

#define MAX_GLOBAL_TD 60
#define MAX_PLAYER_TD 27

new Text:FichaGlobal[MAX_GLOBAL_TD];
new PlayerText:FichaPlayer[MAX_PLAYERS][MAX_PLAYER_TD];
new bool:FichaAberta[MAX_PLAYERS];
new TempoAbriuFicha[MAX_PLAYERS];

#define G_TD(%0) FichaGlobal[%0]
#define P_TD(%0) FichaPlayer[playerid][%0]

// =========================================================================
// FUN??ES AUXILIARES DE LEITURA DO ARQUIVO .INI
// =========================================================================
stock bool:LerStrINI(const arquivo[], const chave[], dest[], len)
{
    if(!fexist(arquivo)) return false;

    new File:f = fopen(arquivo, io_read);
    if(!f) return false;

    new linha[STR_LINHA], chaveFmt[STR_CHAVE];
    format(chaveFmt, sizeof(chaveFmt), "%s =", chave);
    new tamChave = strlen(chaveFmt);

    while(fread(f, linha))
    {
        if(!strcmp(linha, chaveFmt, false, tamChave))
        {
            new pos = tamChave;
            while(linha[pos] == ' ') pos++;
            strmid(dest, linha, pos, strlen(linha), len);

            for(new i = 0; dest[i] != '\0'; i++)
            {
                if(dest[i] == '\r' || dest[i] == '\n')
                {
                    dest[i] = '\0';
                    break;
                }
            }
            fclose(f);
            return true;
        }
    }
    fclose(f);
    return false;
}

stock LerIntINI(const arquivo[], const chave[])
{
    new valor[STR_VALOR];
    if(LerStrINI(arquivo, chave, valor, sizeof(valor)))
    {
        return strval(valor);
    }
    return 0;
}

stock ObterSalarioOrg(orgid, cargo, isLider)
{
    if(orgid <= 0) return 0;

    new arqOrg[STR_ARQ], sal = 0;
    format(arqOrg, sizeof(arqOrg), "Cofre Org/Org%d.cfg", orgid);

    if(!fexist(arqOrg)) return 0;

    if(isLider > 0 || cargo >= 6)
    {
        sal = LerIntINI(arqOrg, "SalarioLider");
        if(sal == 0) sal = LerIntINI(arqOrg, "SalarioL?der");
        if(sal == 0) sal = LerIntINI(arqOrg, "salariolider");
    }
    else if(cargo >= 1 && cargo <= 5)
    {
        new chave[STR_CHAVE];
        format(chave, sizeof(chave), "SalarioCargo%d", cargo);
        sal = LerIntINI(arqOrg, chave);

        if(sal == 0)
        {
            format(chave, sizeof(chave), "salarioc%d", cargo);
            sal = LerIntINI(arqOrg, chave);
        }
    }
    return sal;
}

stock ObterNomeOrg(orgid)
{
    new nome[STR_NOME];
    switch(orgid)
    {
        case 0: nome = "Civil";
        case 1: nome = "Policia Militar";
        case 2: nome = "BOPE / Tatica";
        case 3: nome = "Exercito";
        case 4: nome = "SAMU / Medicos";
        case 5: nome = "Aztecas";
        case 6: nome = "Taliban";
        case 7: nome = "Prefeitura";
        case 8: nome = "Hitmans";
        case 9: nome = "Reporteres";
        case 10: nome = "Taxistas";
        case 11: nome = "Policia Federal";
        case 12: nome = "Cosa Nostra";
        case 13: nome = "Yakuza";
        case 14: nome = "Groove Street";
        case 15: nome = "Ballas";
        case 16: nome = "Vagos";
        default: format(nome, sizeof(nome), "Org ID %d", orgid);
    }
    return nome;
}

stock ObterNomeEmprego(empid)
{
    new nome[STR_NOME];
    switch(empid)
    {
        case 0: nome = "Nenhum (Prefeitura)";
        case 1: nome = "Detetive";
        case 2: nome = "Advogado";
        case 3: nome = "Seguranca";
        case 4: nome = "Motorista de Onibus";
        case 5: nome = "Mendigo";
        case 6: nome = "Caminhoneiro";
        case 7: nome = "Agente Penitenciario";
        case 8: nome = "Lixeiro";
        case 9: nome = "Ladrao de Carros";
        case 10: nome = "Motorista de Onibus";
        case 11: nome = "Fazendeiro";
        case 12: nome = "Coveiro";
        case 14: nome = "Traficante";
        case 15: nome = "Vendedor Armas";
        case 16: nome = "Motoboy";
        default: format(nome, sizeof(nome), "Emprego ID %d", empid);
    }
    return nome;
}

stock ObterTituloEspecial(const arquivo[])
{
    new titulo[STR_NOME];
    titulo = "Cidadao Comum";
    if(LerIntINI(arquivo, "Carcereiro") > 0) titulo = "Carcereiro";
    if(LerIntINI(arquivo, "Ladrao") > 0) titulo = "Ladrao";
    if(LerIntINI(arquivo, "Assaltante") > 0) titulo = "Assaltante";
    if(LerIntINI(arquivo, "Traficante") > 0) titulo = "Traficante";
    if(LerIntINI(arquivo, "AtiradorElite") > 0) titulo = "Atirador de Elite";
    if(LerIntINI(arquivo, "Psicopata") > 0) titulo = "Psicopata";
    return titulo;
}

// =========================================================================
// CALLBACKS DO FILTERSCRIPT
// =========================================================================
public OnFilterScriptInit()
{
    print("====================================================");
    print(" [FS] Identidade do Cidadao v5.1 - Carregado");
    print("====================================================");

    CriarTextDrawsGlobais();

    for(new playerid = 0; playerid < MAX_PLAYERS; playerid++)
    {
        FichaAberta[playerid] = false;
        TempoAbriuFicha[playerid] = 0;
        for(new j = 0; j < MAX_PLAYER_TD; j++)
        {
            P_TD(j) = PlayerText:INVALID_TEXT_DRAW;
        }
    }
    return 1;
}

public OnFilterScriptExit()
{
    for(new i = 0; i < MAX_GLOBAL_TD; i++)
    {
        TextDrawDestroy(G_TD(i));
    }
    for(new playerid = 0; playerid < MAX_PLAYERS; playerid++)
    {
        if(IsPlayerConnected(playerid))
        {
            DestruirTextDrawsPlayer(playerid);
        }
    }
    return 1;
}

public OnPlayerConnect(playerid)
{
    FichaAberta[playerid] = false;
    TempoAbriuFicha[playerid] = 0;
    for(new j = 0; j < MAX_PLAYER_TD; j++)
    {
        P_TD(j) = PlayerText:INVALID_TEXT_DRAW;
    }
    return 1;
}

public OnPlayerDisconnect(playerid, reason)
{
    FichaAberta[playerid] = false;
    DestruirTextDrawsPlayer(playerid);
    return 1;
}

// =========================================================================
// GLOBAL TEXTDRAWS (ESTRUTURA FIXA CENTRALIZADA)
// =========================================================================
stock CriarTextDrawsGlobais()
{
    // Base do documento
    G_TD(0) = TextDrawCreate(55.0, 34.0, "_");
    TextDrawFont(G_TD(0), 1); TextDrawLetterSize(G_TD(0), 0.0, 44.5);
    TextDrawTextSize(G_TD(0), 585.0, 0.0); TextDrawUseBox(G_TD(0), 1);
    TextDrawBoxColor(G_TD(0), 0x111B27F5);
    G_TD(1) = TextDrawCreate(76.0, 47.0, "VIRTUAL BOOST  /  DEPARTAMENTO DE IDENTIFICACAO");
    TextDrawFont(G_TD(1), 1); TextDrawLetterSize(G_TD(1), 0.16, 0.75); TextDrawColor(G_TD(1), 0x22D3EEFF);
    G_TD(2) = TextDrawCreate(76.0, 61.0, "REGISTRO GERAL DO CIDADAO");
    TextDrawFont(G_TD(2), 2); TextDrawLetterSize(G_TD(2), 0.34, 1.35); TextDrawColor(G_TD(2), 0xF8FAFCFF);
    G_TD(3) = TextDrawCreate(76.0, 79.0, "DOCUMENTO DIGITAL  |  IDENTIFICACAO, LICENCAS E REGISTROS");
    TextDrawFont(G_TD(3), 1); TextDrawLetterSize(G_TD(3), 0.145, 0.68); TextDrawColor(G_TD(3), 0x94A3B8FF);
    G_TD(4) = TextDrawCreate(548.0, 47.0, "X  FECHAR");
    TextDrawFont(G_TD(4), 2); TextDrawLetterSize(G_TD(4), 0.16, 0.85); TextDrawTextSize(G_TD(4), 44.0, 18.0);
    TextDrawAlignment(G_TD(4), 2); TextDrawColor(G_TD(4), 0xFCA5A5FF); TextDrawUseBox(G_TD(4), 1);
    TextDrawBoxColor(G_TD(4), 0x263746FF); TextDrawSetSelectable(G_TD(4), 1);
    // Bloco principal de identificacao
    G_TD(5) = TextDrawCreate(75.0, 94.0, "_");
    TextDrawFont(G_TD(5), 1); TextDrawLetterSize(G_TD(5), 0.0, 10.0); TextDrawTextSize(G_TD(5), 565.0, 0.0);
    TextDrawUseBox(G_TD(5), 1); TextDrawBoxColor(G_TD(5), 0x1C2A38FF);
    G_TD(6) = TextDrawCreate(477.0, 101.0, "VB");
    TextDrawFont(G_TD(6), 2); TextDrawLetterSize(G_TD(6), 1.2, 4.8); TextDrawColor(G_TD(6), 0x22D3EE35);
    G_TD(7) = TextDrawCreate(506.0, 119.0, "VIRTUAL BOOST~n~REGISTRO OFICIAL");
    TextDrawFont(G_TD(7), 1); TextDrawLetterSize(G_TD(7), 0.14, 0.72); TextDrawAlignment(G_TD(7), 2);
    TextDrawColor(G_TD(7), 0x22D3EEFF);
    G_TD(8) = TextDrawCreate(150.0, 101.0, "NOME / IDENTIFICACAO");
    G_TD(9) = TextDrawCreate(150.0, 133.0, "NIVEL / EXPERIENCIA");
    G_TD(10) = TextDrawCreate(247.0, 133.0, "SEXO");
    G_TD(11) = TextDrawCreate(337.0, 133.0, "TEMPO DE JOGO");
    G_TD(12) = TextDrawCreate(150.0, 157.0, "ESTADO CIVIL");
    G_TD(13) = TextDrawCreate(247.0, 157.0, "CELULAR / CREDITOS");
    G_TD(14) = TextDrawCreate(337.0, 157.0, "ULTIMO ACESSO");
    for(new i = 8; i <= 14; i++) { TextDrawFont(G_TD(i), 1); TextDrawLetterSize(G_TD(i), 0.135, 0.62); TextDrawColor(G_TD(i), 0x8295A9FF); }
    // Tres indicadores financeiros
    G_TD(15) = TextDrawCreate(75.0, 184.0, "_");
    G_TD(17) = TextDrawCreate(240.0, 184.0, "_");
    G_TD(19) = TextDrawCreate(405.0, 184.0, "_");
    for(new i = 15; i <= 19; i += 2) { TextDrawFont(G_TD(i), 1); TextDrawLetterSize(G_TD(i), 0.0, 4.4); TextDrawTextSize(G_TD(i), (i == 15) ? 230.0 : ((i == 17) ? 395.0 : 565.0), 0.0); TextDrawUseBox(G_TD(i), 1); TextDrawBoxColor(G_TD(i), 0x1C2A38FF); }
    G_TD(16) = TextDrawCreate(87.0, 190.0, "DINHEIRO EM MAOS");
    G_TD(18) = TextDrawCreate(252.0, 190.0, "SALDO BANCARIO");
    G_TD(20) = TextDrawCreate(417.0, 190.0, "VIP / MOEDAS / CAIXAS");
    for(new i = 16; i <= 20; i += 2) { TextDrawFont(G_TD(i), 1); TextDrawLetterSize(G_TD(i), 0.13, 0.62); TextDrawColor(G_TD(i), 0x8295A9FF); }
    // Painel esquerdo: carreira e ficha civil
    G_TD(21) = TextDrawCreate(75.0, 224.0, "_");
    TextDrawFont(G_TD(21), 1); TextDrawLetterSize(G_TD(21), 0.0, 26.0); TextDrawTextSize(G_TD(21), 315.0, 0.0);
    TextDrawUseBox(G_TD(21), 1); TextDrawBoxColor(G_TD(21), 0x1A2734FF);
    G_TD(22) = TextDrawCreate(88.0, 235.0, "CARREIRA & FICHA CIVIL");
    TextDrawFont(G_TD(22), 2); TextDrawLetterSize(G_TD(22), 0.18, 0.82); TextDrawColor(G_TD(22), 0xF8FAFCFF);
    G_TD(23) = TextDrawCreate(302.0, 237.0, "DADOS DO CIDADAO");
    TextDrawFont(G_TD(23), 1); TextDrawLetterSize(G_TD(23), 0.11, 0.58); TextDrawAlignment(G_TD(23), 3); TextDrawColor(G_TD(23), 0x22D3EEFF);
    G_TD(24) = TextDrawCreate(88.0, 260.0, "Organizacao / Cargo:");
    G_TD(25) = TextDrawCreate(88.0, 278.0, "Divisao / Licenca:");
    G_TD(26) = TextDrawCreate(88.0, 296.0, "Emprego:");
    G_TD(27) = TextDrawCreate(88.0, 314.0, "Salario base:");
    G_TD(28) = TextDrawCreate(88.0, 332.0, "Procurado / Crimes:");
    G_TD(29) = TextDrawCreate(88.0, 350.0, "Abates / Mortes:");
    G_TD(30) = TextDrawCreate(88.0, 368.0, "Saude:");
    G_TD(31) = TextDrawCreate(88.0, 386.0, "Avisos / Troca de nick:");
    G_TD(32) = TextDrawCreate(88.0, 404.0, "Titulo especial:");
    for(new i = 24; i <= 32; i++) { TextDrawFont(G_TD(i), 1); TextDrawLetterSize(G_TD(i), 0.145, 0.72); TextDrawColor(G_TD(i), 0x9AABBCFF); }
    // Painel direito: habilitacao e patrimonio
    G_TD(33) = TextDrawCreate(325.0, 224.0, "_");
    TextDrawFont(G_TD(33), 1); TextDrawLetterSize(G_TD(33), 0.0, 26.0); TextDrawTextSize(G_TD(33), 565.0, 0.0);
    TextDrawUseBox(G_TD(33), 1); TextDrawBoxColor(G_TD(33), 0x1A2734FF);
    G_TD(34) = TextDrawCreate(338.0, 235.0, "HABILITACAO  /  DETRAN");
    TextDrawFont(G_TD(34), 2); TextDrawLetterSize(G_TD(34), 0.18, 0.82); TextDrawColor(G_TD(34), 0x22D3EEFF);
    G_TD(35) = TextDrawCreate(338.0, 260.0, "Categorias:");
    G_TD(36) = TextDrawCreate(338.0, 278.0, "Permissoes:");
    G_TD(37) = TextDrawCreate(338.0, 296.0, "Validade / Pontos:");
    for(new i = 35; i <= 37; i++) { TextDrawFont(G_TD(i), 1); TextDrawLetterSize(G_TD(i), 0.145, 0.72); TextDrawColor(G_TD(i), 0x9AABBCFF); }
    G_TD(38) = TextDrawCreate(338.0, 326.0, "PATRIMONIO & BENS");
    TextDrawFont(G_TD(38), 2); TextDrawLetterSize(G_TD(38), 0.18, 0.82); TextDrawColor(G_TD(38), 0x22D3EEFF);
    G_TD(39) = TextDrawCreate(338.0, 350.0, "Veiculo em uso:");
    G_TD(40) = TextDrawCreate(338.0, 368.0, "Casa / Empresa / Fazenda:");
    G_TD(41) = TextDrawCreate(338.0, 386.0, "Materiais / Loteria:");
    G_TD(42) = TextDrawCreate(338.0, 404.0, "Cofres / Estoques:");
    for(new i = 39; i <= 42; i++) { TextDrawFont(G_TD(i), 1); TextDrawLetterSize(G_TD(i), 0.14, 0.72); TextDrawColor(G_TD(i), 0x9AABBCFF); }
    G_TD(43) = TextDrawCreate(320.0, 440.0, "VIRTUAL BOOST RPG  |  DOCUMENTO DE USO INTERNO");
    TextDrawFont(G_TD(43), 1); TextDrawLetterSize(G_TD(43), 0.13, 0.62); TextDrawAlignment(G_TD(43), 2); TextDrawColor(G_TD(43), 0x64798DFF);
    // Separadores discretos
    new Float:linhaY[] = {273.0, 291.0, 309.0, 327.0, 345.0, 363.0, 381.0, 399.0};
    for(new k = 0; k < sizeof(linhaY); k++)
    {
        G_TD(44 + k) = TextDrawCreate(88.0, linhaY[k], "_");
        TextDrawFont(G_TD(44 + k), 1); TextDrawLetterSize(G_TD(44 + k), 0.0, 0.02);
        TextDrawTextSize(G_TD(44 + k), 302.0, 0.0); TextDrawUseBox(G_TD(44 + k), 1); TextDrawBoxColor(G_TD(44 + k), 0x40536599);
        G_TD(52 + k) = TextDrawCreate(338.0, linhaY[k], "_");
        TextDrawFont(G_TD(52 + k), 1); TextDrawLetterSize(G_TD(52 + k), 0.0, 0.02);
        TextDrawTextSize(G_TD(52 + k), 552.0, 0.0); TextDrawUseBox(G_TD(52 + k), 1); TextDrawBoxColor(G_TD(52 + k), 0x40536599);
    }
    for(new i = 0; i < MAX_GLOBAL_TD; i++) { TextDrawSetOutline(G_TD(i), 0); TextDrawSetShadow(G_TD(i), 0); TextDrawSetProportional(G_TD(i), 1); }
}
	// =========================================================================
	// PLAYER TEXTDRAWS (CRIA??O E DESTRUI??O SOB DEMANDA)
	// =========================================================================
	stock DestruirTextDrawsPlayer(playerid)
	{
	for(new j = 0; j < MAX_PLAYER_TD; j++)
	{
	if(P_TD(j) != PlayerText:INVALID_TEXT_DRAW)
	{
	PlayerTextDrawDestroy(playerid, P_TD(j));
	P_TD(j) = PlayerText:INVALID_TEXT_DRAW;
	}
	}
	}
	stock CriarTextDrawsPlayer(playerid)
{
    DestruirTextDrawsPlayer(playerid);
    P_TD(0) = CreatePlayerTextDraw(playerid, 84.0, 105.0, "_");
    PlayerTextDrawFont(playerid, P_TD(0), 5); PlayerTextDrawLetterSize(playerid, P_TD(0), 0.6, 2.0);
    PlayerTextDrawTextSize(playerid, P_TD(0), 52.0, 70.0); PlayerTextDrawUseBox(playerid, P_TD(0), 1);
    PlayerTextDrawBoxColor(playerid, P_TD(0), 0x263746FF); PlayerTextDrawBackgroundColor(playerid, P_TD(0), 0x263746FF);
    PlayerTextDrawColor(playerid, P_TD(0), 0xFFFFFFFF); PlayerTextDrawSetPreviewModel(playerid, P_TD(0), 73);
    PlayerTextDrawSetPreviewRot(playerid, P_TD(0), -12.0, 0.0, 0.0, 1.0);
    P_TD(1) = CreatePlayerTextDraw(playerid, 150.0, 114.0, "CARREGANDO...");
    PlayerTextDrawFont(playerid, P_TD(1), 2); PlayerTextDrawLetterSize(playerid, P_TD(1), 0.25, 1.15); PlayerTextDrawColor(playerid, P_TD(1), 0xFFFFFFFF);
    P_TD(2) = CreatePlayerTextDraw(playerid, 150.0, 146.0, "0 (EXP: 0)");
    P_TD(3) = CreatePlayerTextDraw(playerid, 247.0, 146.0, "Masculino");
    P_TD(4) = CreatePlayerTextDraw(playerid, 337.0, 146.0, "0 horas");
    P_TD(5) = CreatePlayerTextDraw(playerid, 150.0, 170.0, "Solteiro(a)");
    P_TD(6) = CreatePlayerTextDraw(playerid, 247.0, 170.0, "0 (Cred: 0)");
    P_TD(7) = CreatePlayerTextDraw(playerid, 337.0, 170.0, "-");
    for(new j = 2; j <= 7; j++) { PlayerTextDrawFont(playerid, P_TD(j), 1); PlayerTextDrawLetterSize(playerid, P_TD(j), 0.16, 0.78); PlayerTextDrawColor(playerid, P_TD(j), 0xE8F1F8FF); }
    P_TD(8) = CreatePlayerTextDraw(playerid, 88.0, 207.0, "R$ 0");
    P_TD(9) = CreatePlayerTextDraw(playerid, 253.0, 207.0, "R$ 0");
    P_TD(10) = CreatePlayerTextDraw(playerid, 417.0, 203.0, "Gratis (0d) - 0 Coins~n~Caixas RS: 0");
    for(new j = 8; j <= 9; j++) { PlayerTextDrawFont(playerid, P_TD(j), 2); PlayerTextDrawLetterSize(playerid, P_TD(j), 0.22, 1.05); PlayerTextDrawColor(playerid, P_TD(j), 0x34D399FF); }
    PlayerTextDrawColor(playerid, P_TD(9), 0x38BDF8FF);
    PlayerTextDrawFont(playerid, P_TD(10), 1); PlayerTextDrawLetterSize(playerid, P_TD(10), 0.145, 0.72); PlayerTextDrawColor(playerid, P_TD(10), 0xFBBF24FF);
    P_TD(11) = CreatePlayerTextDraw(playerid, 302.0, 260.0, "Civil (Cargo: 0)");
    P_TD(12) = CreatePlayerTextDraw(playerid, 302.0, 278.0, "Nenhuma");
    P_TD(13) = CreatePlayerTextDraw(playerid, 302.0, 296.0, "Nenhum");
    P_TD(14) = CreatePlayerTextDraw(playerid, 302.0, 314.0, "R$ 0");
    P_TD(15) = CreatePlayerTextDraw(playerid, 302.0, 332.0, "0 / 0");
    P_TD(16) = CreatePlayerTextDraw(playerid, 302.0, 350.0, "0 / 0");
    P_TD(17) = CreatePlayerTextDraw(playerid, 302.0, 368.0, "Saudavel");
    P_TD(18) = CreatePlayerTextDraw(playerid, 302.0, 386.0, "0 / 0");
    P_TD(19) = CreatePlayerTextDraw(playerid, 302.0, 404.0, "Cidadao");
    for(new j = 11; j <= 19; j++) { PlayerTextDrawFont(playerid, P_TD(j), 1); PlayerTextDrawLetterSize(playerid, P_TD(j), 0.135, 0.72); PlayerTextDrawAlignment(playerid, P_TD(j), 3); PlayerTextDrawColor(playerid, P_TD(j), 0x67D9EFFF); }
    P_TD(20) = CreatePlayerTextDraw(playerid, 552.0, 260.0, "A(Nao) B(Nao) C/D(Nao)");
    P_TD(21) = CreatePlayerTextDraw(playerid, 552.0, 278.0, "Aerea(Nao) Barco(Nao) Porte(Nao)");
    P_TD(22) = CreatePlayerTextDraw(playerid, 552.0, 296.0, "0 dias - 0 Pts (Multas: 0)");
    for(new j = 20; j <= 22; j++) { PlayerTextDrawFont(playerid, P_TD(j), 1); PlayerTextDrawLetterSize(playerid, P_TD(j), 0.12, 0.72); PlayerTextDrawAlignment(playerid, P_TD(j), 3); PlayerTextDrawColor(playerid, P_TD(j), 0x34D399FF); }
    P_TD(23) = CreatePlayerTextDraw(playerid, 552.0, 350.0, "Nenhum / Sem Placa");
    P_TD(24) = CreatePlayerTextDraw(playerid, 552.0, 368.0, "Casa: 255 - Emp: 255 - Faz: 255");
    P_TD(25) = CreatePlayerTextDraw(playerid, 552.0, 386.0, "0 Mats - Loteria: 0");
    P_TD(26) = CreatePlayerTextDraw(playerid, 552.0, 404.0, "Mac:0 Coc:0 Cra:0 LSD:0 Mat:0");
    for(new j = 23; j <= 26; j++) { PlayerTextDrawFont(playerid, P_TD(j), 1); PlayerTextDrawLetterSize(playerid, P_TD(j), 0.12, 0.72); PlayerTextDrawAlignment(playerid, P_TD(j), 3); PlayerTextDrawColor(playerid, P_TD(j), 0xE2E8F0FF); }
    for(new j = 0; j < MAX_PLAYER_TD; j++) { PlayerTextDrawSetOutline(playerid, P_TD(j), 0); PlayerTextDrawSetShadow(playerid, P_TD(j), 0); PlayerTextDrawSetProportional(playerid, P_TD(j), 1); }
}
	// =========================================================================
	// CLIQUE NO BOT?O FECHAR (COM PROTE??O PARA CELULAR_VB)
	// =========================================================================
	public OnPlayerClickTextDraw(playerid, Text:clickedid)
	{
	if(!FichaAberta[playerid]) return 0;
	if((GetTickCount() - TempoAbriuFicha[playerid]) < 1000)
	{
	if(clickedid == Text:INVALID_TEXT_DRAW)
	{
	SelectTextDraw(playerid, 0x22D3EEFF);
	}
	return 1;
	}
	if(clickedid == G_TD(4) || clickedid == Text:INVALID_TEXT_DRAW)
	{
	FecharFichaCidadao(playerid);
	return 1;
	}
	return 0;
	}
	// =========================================================================
	// FUN??ES REMOTAS CHAMADAS PELO GAMEMODE
	// =========================================================================
	forward AbrirFichaCidadao(playerid, targetid);
	public AbrirFichaCidadao(playerid, targetid)
	{
	if(FichaAberta[playerid])
	{
	FecharFichaCidadao(playerid);
	}
	CriarTextDrawsPlayer(playerid);
	new nome[MAX_PLAYER_NAME], arquivo[STR_ARQ], str[STR_FMT];
	GetPlayerName(targetid, nome, sizeof(nome));
	format(arquivo, sizeof(arquivo), PASTA_CONTAS, nome);
	new level = GetPlayerScore(targetid);
	new exp = LerIntINI(arquivo, "EXP");
	new horas = LerIntINI(arquivo, "HorasJogadas");
	new sexo = LerIntINI(arquivo, "Sexo");
	new married = LerIntINI(arquivo, "Married");
	new marriedto[STR_NOME];
	marriedto = "Ninguem";
	LerStrINI(arquivo, "MarriedTo", marriedto, sizeof(marriedto));
	new celular = LerIntINI(arquivo, "Celular");
	new creditos = LerIntINI(arquivo, "Creditos");
	new ultimoLogin[STR_NOME];
	ultimoLogin = "Hoje";
	LerStrINI(arquivo, "LU", ultimoLogin, sizeof(ultimoLogin));
	new dinheiroMao = GetPlayerMoney(targetid);
	new dinheiroBanco = LerIntINI(arquivo, "Dinheiro Banco");
	if(dinheiroBanco == 0) dinheiroBanco = LerIntINI(arquivo, "GranaBanco");
	new vip = LerIntINI(arquivo, "VipLevel");
	new diaVip = LerIntINI(arquivo, "DiaVIP");
	new coins = LerIntINI(arquivo, "Coins");
	new caixaRs = LerIntINI(arquivo, "Caixa RS");
	new lider = LerIntINI(arquivo, "Lider");
	new membro = LerIntINI(arquivo, "Membro");
	if(membro == 0) membro = LerIntINI(arquivo, "Org");
	new cargo = LerIntINI(arquivo, "Cargo");
	new orgId = (lider > 0) ? lider : membro;
	new team = LerIntINI(arquivo, "Team");
	new licAdv = LerIntINI(arquivo, "LicencaAdvogado");
	new emprego = LerIntINI(arquivo, "Emprego");
	new salario = LerIntINI(arquivo, "Salario");
	new salarioOrg = ObterSalarioOrg(orgId, cargo, lider);
	new procurado = GetPlayerWantedLevel(targetid);
	if(procurado == 0) procurado = LerIntINI(arquivo, "WantedLevel");
	new crimes = LerIntINI(arquivo, "Crimes");
	new kills = LerIntINI(arquivo, "Kills");
	new deaths = LerIntINI(arquivo, "Deaths");
	new doenca = LerIntINI(arquivo, "Doenca");
	new avisos = LerIntINI(arquivo, "Avisos");
	new mudarNick = LerIntINI(arquivo, "MudarNick");
	new carLic = LerIntINI(arquivo, "CarLic");
	new motoLic = LerIntINI(arquivo, "MotoLic");
	new camLic = LerIntINI(arquivo, "CamOniLic");
	new flyLic = LerIntINI(arquivo, "FlyLic");
	new boatLic = LerIntINI(arquivo, "BoatLic");
	new gunLic = LerIntINI(arquivo, "GunLic");
	new valCarro = LerIntINI(arquivo, "ValidadeCarro");
	new pontos = LerIntINI(arquivo, "Pontos");
	new multas = LerIntINI(arquivo, "Multas");
	new casa = LerIntINI(arquivo, "ChaveCasa");
	new emp = LerIntINI(arquivo, "ChaveEmpresa");
	new faz = LerIntINI(arquivo, "ChaveFazenda");
	new mats = LerIntINI(arquivo, "Materiais");
	new lotto = LerIntINI(arquivo, "LottoNr");
	new sMac = LerIntINI(arquivo, "SafeMaconha");
	new sCoc = LerIntINI(arquivo, "SafeCocaina");
	new sCra = LerIntINI(arquivo, "SafeCrack");
	new sLsd = LerIntINI(arquivo, "SafeLsd");
	new sMat = LerIntINI(arquivo, "SafeMateriais");
	new skinId = GetPlayerSkin(targetid);
	switch(skinId)
	{
		case 20001: skinId = 287;
		case 20002: skinId = 73;
		default:
		{
			if(skinId < 0 || skinId >= 312) skinId = 287;
		}
	}
	if(skinId == 0) skinId = LerIntINI(arquivo, "Skin");
	PlayerTextDrawSetPreviewModel(playerid, P_TD(0), skinId);
	format(str, sizeof(str), "%s ~b~(ID: %d)", nome, targetid);
	PlayerTextDrawSetString(playerid, P_TD(1), str);
	format(str, sizeof(str), "%d (EXP: %d)", level, exp);
	PlayerTextDrawSetString(playerid, P_TD(2), str);
	PlayerTextDrawSetString(playerid, P_TD(3), (sexo == 2) ? ("Feminino") : ("Masculino"));
	format(str, sizeof(str), "%d horas", horas);
	PlayerTextDrawSetString(playerid, P_TD(4), str);
	PlayerTextDrawSetString(playerid, P_TD(5), (married > 0) ? (marriedto) : ("Solteiro(a)"));
	format(str, sizeof(str), "%d (Cred: %d)", celular, creditos);
	PlayerTextDrawSetString(playerid, P_TD(6), str);
	PlayerTextDrawSetString(playerid, P_TD(7), ultimoLogin);
	format(str, sizeof(str), "R$ %d", dinheiroMao);
	PlayerTextDrawSetString(playerid, P_TD(8), str);
	format(str, sizeof(str), "R$ %d", dinheiroBanco);
	PlayerTextDrawSetString(playerid, P_TD(9), str);
	format(str, sizeof(str), "VIP %d (%dd) - %d Coins~n~Caixas RS: %d", vip, diaVip, coins, caixaRs);
	PlayerTextDrawSetString(playerid, P_TD(10), str);
	format(str, sizeof(str), "%s (Cargo: %d)", ObterNomeOrg(orgId), cargo);
	PlayerTextDrawSetString(playerid, P_TD(11), str);
	format(str, sizeof(str), "Divisao %d (Adv: %s)", team, (licAdv > 0) ? ("Sim") : ("Nao"));
	PlayerTextDrawSetString(playerid, P_TD(12), str);
	PlayerTextDrawSetString(playerid, P_TD(13), ObterNomeEmprego(emprego));
	if(orgId > 0 && salarioOrg > 0)
	{
	format(str, sizeof(str), "R$ %d (Org: R$ %d)", salario, salarioOrg);
	}
	else
	{
	format(str, sizeof(str), "R$ %d (Civil)", salario);
	}
	PlayerTextDrawSetString(playerid, P_TD(14), str);
	format(str, sizeof(str), "%d / %d", procurado, crimes);
	PlayerTextDrawSetString(playerid, P_TD(15), str);
	format(str, sizeof(str), "%d / %d", kills, deaths);
	PlayerTextDrawSetString(playerid, P_TD(16), str);
	PlayerTextDrawSetString(playerid, P_TD(17), (doenca > 0) ? ("Infectado") : ("Saudavel"));
	format(str, sizeof(str), "%d / %d", avisos, mudarNick);
	PlayerTextDrawSetString(playerid, P_TD(18), str);
	PlayerTextDrawSetString(playerid, P_TD(19), ObterTituloEspecial(arquivo));
	format(str, sizeof(str), "A(%s) B(%s) C/D(%s)",
	(motoLic > 0) ? ("Sim") : ("Nao"),
	(carLic > 0) ? ("Sim") : ("Nao"),
	(camLic > 0) ? ("Sim") : ("Nao")
	);
	PlayerTextDrawSetString(playerid, P_TD(20), str);
	format(str, sizeof(str), "Aerea(%s) Barco(%s) Porte(%s)",
	(flyLic > 0) ? ("Sim") : ("Nao"),
	(boatLic > 0) ? ("Sim") : ("Nao"),
	(gunLic > 0) ? ("Sim") : ("Nao")
	);
	PlayerTextDrawSetString(playerid, P_TD(21), str);
	format(str, sizeof(str), "%d dias - %d Pts (Multas: %d)", valCarro, pontos, multas);
	PlayerTextDrawSetString(playerid, P_TD(22), str);
	if(IsPlayerInAnyVehicle(targetid))
	{
	new vehid = GetPlayerVehicleID(targetid);
	format(str, sizeof(str), "Em uso (ID: %d)", vehid);
	}
	else
	{
	format(str, sizeof(str), "(/veiculo ajuda)");
	}
	PlayerTextDrawSetString(playerid, P_TD(23), str);
	format(str, sizeof(str), "Casa: %d - Emp: %d - Faz: %d", casa, emp, faz);
	PlayerTextDrawSetString(playerid, P_TD(24), str);
	format(str, sizeof(str), "%d Mats - Loteria: %d", mats, lotto);
	PlayerTextDrawSetString(playerid, P_TD(25), str);
	format(str, sizeof(str), "Mac:%d Coc:%d Cra:%d LSD:%d Mat:%d", sMac, sCoc, sCra, sLsd, sMat);
	PlayerTextDrawSetString(playerid, P_TD(26), str);
	for(new i = 0; i < MAX_GLOBAL_TD; i++)
	{
	TextDrawShowForPlayer(playerid, G_TD(i));
	}
	for(new j = 0; j < MAX_PLAYER_TD; j++)
	{
	PlayerTextDrawShow(playerid, P_TD(j));
	}
	FichaAberta[playerid] = true;
	TempoAbriuFicha[playerid] = GetTickCount();
	SelectTextDraw(playerid, 0x22D3EEFF);
	return 1;
	}
	forward FecharFichaCidadao(playerid);
	public FecharFichaCidadao(playerid)
	{
	for(new i = 0; i < MAX_GLOBAL_TD; i++)
	{
	TextDrawHideForPlayer(playerid, G_TD(i));
	}
	DestruirTextDrawsPlayer(playerid);
	FichaAberta[playerid] = false;
	CancelSelectTextDraw(playerid);
	return 1;
	}
