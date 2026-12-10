#include <a_samp>
#pragma tabsize 0

#define PASTA_CONTAS "Players/%s.ini"
#define STR_ARQ 64
#define STR_CHAVE 32
#define STR_LINHA 128
#define STR_VALOR 64
#define STR_NOME 64
#define STR_FMT 128

#define MAX_GLOBAL_TD 28
#define MAX_PLAYER_TD 27

new Text:FichaGlobal[MAX_GLOBAL_TD];
new PlayerText:FichaPlayer[MAX_PLAYERS][MAX_PLAYER_TD];
new bool:FichaAberta[MAX_PLAYERS];
new AbaFicha[MAX_PLAYERS];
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
        AbaFicha[playerid] = 0;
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
    for(new i = 0; i < MAX_GLOBAL_TD; i++) TextDrawDestroy(G_TD(i));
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
    AbaFicha[playerid] = 0;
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
    // Painel principal e cabecalho
    G_TD(0) = TextDrawCreate(165.000, 75.000, "_");
    TextDrawLetterSize(G_TD(0), 0.4800, 38.0000);
    TextDrawTextSize(G_TD(0), 475.000, 0.000);
    TextDrawAlignment(G_TD(0), 1);
    TextDrawColor(G_TD(0), -1);
    TextDrawUseBox(G_TD(0), 1);
    TextDrawBoxColor(G_TD(0), 270083063);

    G_TD(1) = TextDrawCreate(180.000, 84.000, "VIRTUAL BOOST  /  IDENTIDADE DIGITAL");
    TextDrawLetterSize(G_TD(1), 0.1300, 0.5800);
    TextDrawAlignment(G_TD(1), 1);
    TextDrawColor(G_TD(1), 584314623);

    G_TD(2) = TextDrawCreate(180.000, 99.000, "REGISTRO GERAL");
    TextDrawLetterSize(G_TD(2), 0.2500, 0.9500);
    TextDrawAlignment(G_TD(2), 1);
    TextDrawColor(G_TD(2), -117768961);
    TextDrawFont(G_TD(2), 2);

    G_TD(3) = TextDrawCreate(180.000, 115.000, "DOCUMENTO DIGITAL  |  VIRTUAL BOOST RP");
    TextDrawLetterSize(G_TD(3), 0.0950, 0.4800);
    TextDrawAlignment(G_TD(3), 1);
    TextDrawColor(G_TD(3), -2104120833);

    G_TD(4) = TextDrawCreate(447.000, 86.000, "X");
    TextDrawLetterSize(G_TD(4), 0.1800, 0.8000);
    TextDrawTextSize(G_TD(4), 18.000, 22.000);
    TextDrawAlignment(G_TD(4), 2);
    TextDrawColor(G_TD(4), -56252929);
    TextDrawUseBox(G_TD(4), 1);
    TextDrawBoxColor(G_TD(4), 641156863);
    TextDrawFont(G_TD(4), 2);
    TextDrawSetSelectable(G_TD(4), 1);

    // Cartao de identificacao
    G_TD(5) = TextDrawCreate(178.000, 126.000, "_");
    TextDrawLetterSize(G_TD(5), 0.4800, 6.0000);
    TextDrawTextSize(G_TD(5), 462.000, 0.000);
    TextDrawAlignment(G_TD(5), 1);
    TextDrawColor(G_TD(5), -1);
    TextDrawUseBox(G_TD(5), 1);
    TextDrawBoxColor(G_TD(5), 455751935);

    G_TD(6) = TextDrawCreate(430.000, 130.000, "VB");
    TextDrawLetterSize(G_TD(6), 0.4800, 1.9000);
    TextDrawAlignment(G_TD(6), 1);
    TextDrawColor(G_TD(6), 584314421);
    TextDrawFont(G_TD(6), 2);

    G_TD(7) = TextDrawCreate(430.000, 158.000, "VIRTUAL BOOST");
    TextDrawLetterSize(G_TD(7), 0.0850, 0.4500);
    TextDrawAlignment(G_TD(7), 2);
    TextDrawColor(G_TD(7), 584314623);

    // Indicadores financeiros
    G_TD(8) = TextDrawCreate(178.000, 202.000, "_");
    G_TD(9) = TextDrawCreate(274.000, 202.000, "_");
    G_TD(10) = TextDrawCreate(370.000, 202.000, "_");
    for(new i = 8; i <= 10; i++)
    {
        TextDrawLetterSize(G_TD(i), 0.4800, 2.9000);
        TextDrawTextSize(G_TD(i), (i == 8) ? 266.000 : ((i == 9) ? 362.000 : 458.000), 0.000);
        TextDrawAlignment(G_TD(i), 1);
        TextDrawColor(G_TD(i), -1);
        TextDrawUseBox(G_TD(i), 1);
        TextDrawBoxColor(G_TD(i), 455751935);
    }

    G_TD(11) = TextDrawCreate(184.000, 207.000, "EM MAOS");
    G_TD(12) = TextDrawCreate(280.000, 207.000, "NO BANCO");
    G_TD(13) = TextDrawCreate(376.000, 207.000, "VIP / COINS");
    for(new i = 11; i <= 13; i++)
    {
        TextDrawLetterSize(G_TD(i), 0.0900, 0.4500);
        TextDrawAlignment(G_TD(i), 1);
        TextDrawColor(G_TD(i), -2104120833);
    }

    // Abas
    G_TD(14) = TextDrawCreate(213.000, 245.000, "GERAL");
    G_TD(15) = TextDrawCreate(288.000, 245.000, "CARREIRA");
    G_TD(16) = TextDrawCreate(363.000, 245.000, "CNH");
    G_TD(17) = TextDrawCreate(438.000, 245.000, "BENS");
    for(new i = 14; i <= 17; i++)
    {
        TextDrawLetterSize(G_TD(i), 0.1050, 0.7000);
        TextDrawTextSize(G_TD(i), 68.000, 22.000);
        TextDrawAlignment(G_TD(i), 2);
        TextDrawColor(G_TD(i), -1194797313);
        TextDrawUseBox(G_TD(i), 1);
        TextDrawBoxColor(G_TD(i), 641156863);
        TextDrawFont(G_TD(i), 2);
        TextDrawSetSelectable(G_TD(i), 1);
    }

    // Conteudo, titulo e linhas horizontais
    G_TD(18) = TextDrawCreate(178.000, 269.000, "_");
    TextDrawLetterSize(G_TD(18), 0.4800, 14.2000);
    TextDrawTextSize(G_TD(18), 462.000, 0.000);
    TextDrawAlignment(G_TD(18), 1);
    TextDrawColor(G_TD(18), -1);
    TextDrawUseBox(G_TD(18), 1);
    TextDrawBoxColor(G_TD(18), 388182271);

    G_TD(19) = TextDrawCreate(190.000, 276.000, "DADOS DO CIDADAO");
    TextDrawLetterSize(G_TD(19), 0.1300, 0.6500);
    TextDrawAlignment(G_TD(19), 1);
    TextDrawColor(G_TD(19), 584314623);
    TextDrawFont(G_TD(19), 2);

    G_TD(20) = TextDrawCreate(326.000, 432.000, "VIRTUAL BOOST  |  RG DIGITAL");
    TextDrawLetterSize(G_TD(20), 0.0900, 0.4500);
    TextDrawAlignment(G_TD(20), 2);
    TextDrawColor(G_TD(20), 1685687807);

    G_TD(21) = TextDrawCreate(190.000, 303.000, "_");
    G_TD(22) = TextDrawCreate(190.000, 326.000, "_");
    G_TD(23) = TextDrawCreate(190.000, 349.000, "_");
    G_TD(24) = TextDrawCreate(190.000, 372.000, "_");
    G_TD(25) = TextDrawCreate(190.000, 395.000, "_");
    for(new i = 21; i <= 25; i++)
    {
        TextDrawLetterSize(G_TD(i), 0.4800, 0.0200);
        TextDrawTextSize(G_TD(i), 450.000, 0.000);
        TextDrawAlignment(G_TD(i), 1);
        TextDrawColor(G_TD(i), -1);
        TextDrawUseBox(G_TD(i), 1);
        TextDrawBoxColor(G_TD(i), 725438463);
    }

    // Divisoria vertical e linha superior da area de dados
    G_TD(26) = TextDrawCreate(313.098, 270.748, "_");
    TextDrawLetterSize(G_TD(26), 0.4800, 13.7058);
    TextDrawTextSize(G_TD(26), 314.098, 0.000);
    TextDrawAlignment(G_TD(26), 1);
    TextDrawColor(G_TD(26), -1);
    TextDrawUseBox(G_TD(26), 1);
    TextDrawBoxColor(G_TD(26), 725438463);

    G_TD(27) = TextDrawCreate(189.667, 269.124, "_");
    TextDrawLetterSize(G_TD(27), 0.4800, 0.1111);
    TextDrawTextSize(G_TD(27), 450.000, 0.000);
    TextDrawAlignment(G_TD(27), 1);
    TextDrawColor(G_TD(27), -1);
    TextDrawUseBox(G_TD(27), 1);
    TextDrawBoxColor(G_TD(27), 725438463);

    for(new i = 0; i < MAX_GLOBAL_TD; i++)
    {
        TextDrawSetShadow(G_TD(i), 0);
        TextDrawSetOutline(G_TD(i), 0);
        TextDrawBackgroundColor(G_TD(i), 255);
        TextDrawFont(G_TD(i), (i == 2 || i == 4 || i == 6 || i == 14 || i == 15 || i == 16 || i == 17 || i == 19) ? 2 : 1);
        TextDrawSetProportional(G_TD(i), 1);
    }
}
// =========================================================================
	// PLAYER TEXTDRAWS (CRIA??O E DESTRUI??O SOB DEMANDA)
	// =========================================================================
	stock DestruirTextDrawsPlayer(playerid)
{
    for(new j=0;j<MAX_PLAYER_TD;j++)if(P_TD(j)!=PlayerText:INVALID_TEXT_DRAW){PlayerTextDrawDestroy(playerid,P_TD(j));P_TD(j)=PlayerText:INVALID_TEXT_DRAW;}
}
stock CriarTextDrawsPlayer(playerid)
{
    DestruirTextDrawsPlayer(playerid);

    // Retrato e identificacao do cidadao
    P_TD(0) = CreatePlayerTextDraw(playerid, 178.595, 125.818, "New TextDraw");
    PlayerTextDrawTextSize(playerid, P_TD(0), 44.144, 53.814);
    PlayerTextDrawAlignment(playerid, P_TD(0), 1);
    PlayerTextDrawColor(playerid, P_TD(0), -1);
    PlayerTextDrawSetShadow(playerid, P_TD(0), 1);
    PlayerTextDrawBackgroundColor(playerid, P_TD(0), 85);
    PlayerTextDrawFont(playerid, P_TD(0), 5);
    PlayerTextDrawSetProportional(playerid, P_TD(0), 0);
    PlayerTextDrawSetPreviewModel(playerid, P_TD(0), 73);
    PlayerTextDrawSetPreviewRot(playerid, P_TD(0), 0.000, 0.000, 0.000, 1.000);
    PlayerTextDrawSetPreviewVehCol(playerid, P_TD(0), -1, -1);

    P_TD(1) = CreatePlayerTextDraw(playerid, 235.000, 131.000, "Eternal ~b~(ID: 0)");
    PlayerTextDrawLetterSize(playerid, P_TD(1), 0.1600, 0.7800);
    PlayerTextDrawAlignment(playerid, P_TD(1), 1);
    PlayerTextDrawColor(playerid, P_TD(1), -1);
    PlayerTextDrawFont(playerid, P_TD(1), 2);

    P_TD(2) = CreatePlayerTextDraw(playerid, 235.000, 142.000, "Nivel: 57 | EXP: 120");
    P_TD(3) = CreatePlayerTextDraw(playerid, 345.000, 142.000, "Sexo: Masculino");
    P_TD(4) = CreatePlayerTextDraw(playerid, 235.000, 157.000, "Horas jogadas: 105");
    P_TD(5) = CreatePlayerTextDraw(playerid, 345.000, 157.000, "Estado civil: Solteiro(a)");
    P_TD(6) = CreatePlayerTextDraw(playerid, 235.000, 172.000, "Celular: 99999 | Creditos: 50");
    P_TD(7) = CreatePlayerTextDraw(playerid, 345.000, 172.000, "Acesso: Hoje");
    for(new i = 2; i <= 7; i++)
    {
        PlayerTextDrawLetterSize(playerid, P_TD(i), 0.1620, 0.6300);
        PlayerTextDrawAlignment(playerid, P_TD(i), 1);
        PlayerTextDrawColor(playerid, P_TD(i), -386795265);
        PlayerTextDrawFont(playerid, P_TD(i), 1);
    }

    P_TD(8) = CreatePlayerTextDraw(playerid, 183.000, 218.000, "R$ 1976035");
    P_TD(9) = CreatePlayerTextDraw(playerid, 279.000, 218.000, "R$ 5658138");
    P_TD(10) = CreatePlayerTextDraw(playerid, 375.000, 215.000, "VIP 0 (83d) | 15000 Coins~n~Caixas: 162");
    for(new i = 8; i <= 9; i++)
    {
        PlayerTextDrawLetterSize(playerid, P_TD(i), 0.1750, 0.8900);
        PlayerTextDrawAlignment(playerid, P_TD(i), 1);
        PlayerTextDrawFont(playerid, P_TD(i), 2);
    }
    PlayerTextDrawColor(playerid, P_TD(8), 886282751);
    PlayerTextDrawColor(playerid, P_TD(9), 951974143);
    PlayerTextDrawLetterSize(playerid, P_TD(10), 0.1350, 0.6900);
    PlayerTextDrawAlignment(playerid, P_TD(10), 1);
    PlayerTextDrawColor(playerid, P_TD(10), -71359233);
    PlayerTextDrawFont(playerid, P_TD(10), 1);

    // Carreira, linhas complementares e dados gerais
    P_TD(11) = CreatePlayerTextDraw(playerid, 190.000, 305.000, "Org: Policia Militar | Cargo: 5");
    P_TD(12) = CreatePlayerTextDraw(playerid, 330.000, 305.000, "Divisao: 1 | Advogado: Sim");
    P_TD(13) = CreatePlayerTextDraw(playerid, 190.000, 328.000, "Emprego: Caminhoneiro");
    P_TD(14) = CreatePlayerTextDraw(playerid, 330.000, 328.000, "Salario: R$ 0");
    P_TD(15) = CreatePlayerTextDraw(playerid, 190.000, 351.000, "Procurado: 0 | Crimes: 0");

    P_TD(16) = CreatePlayerTextDraw(playerid, 327.207, 294.962, "Abates: 45 | Mortes: 12");
    P_TD(17) = CreatePlayerTextDraw(playerid, 327.207, 317.962, "Saude: Saudavel");
    P_TD(18) = CreatePlayerTextDraw(playerid, 327.207, 340.962, "Avisos: 0 | Troca nick: 1");
    P_TD(19) = CreatePlayerTextDraw(playerid, 327.207, 363.962, "Titulo especial: Cidadao Comum");

    P_TD(20) = CreatePlayerTextDraw(playerid, 188.402, 295.188, "CNH: Moto Sim | Carro Sim | Caminhao Nao");
    P_TD(21) = CreatePlayerTextDraw(playerid, 188.510, 317.168, "Licencas: Aerea Nao | Barco Sim | Porte Sim");
    P_TD(22) = CreatePlayerTextDraw(playerid, 188.540, 340.133, "Validade: 30 dias | Pontos: 0 | Multas: 0");

    P_TD(23) = CreatePlayerTextDraw(playerid, 188.402, 294.980, "Veiculo atual: ID 142");
    P_TD(24) = CreatePlayerTextDraw(playerid, 188.510, 317.168, "Casa: 12 | Empresa: 0 | Fazenda: 0");
    P_TD(25) = CreatePlayerTextDraw(playerid, 188.540, 340.133, "Materiais: 500 | Loteria: 24");
    P_TD(26) = CreatePlayerTextDraw(playerid, 188.363, 362.572, "Cofres: Mac 0 | Coc 0 | Cra 0 | LSD 0 | Mats 0");

    for(new i = 11; i < MAX_PLAYER_TD; i++)
    {
        PlayerTextDrawLetterSize(playerid, P_TD(i), 0.1480, 0.7100);
        PlayerTextDrawTextSize(playerid, P_TD(i), 1277.207, 1280.000);
        PlayerTextDrawAlignment(playerid, P_TD(i), 1);
        PlayerTextDrawColor(playerid, P_TD(i), -488050433);
        PlayerTextDrawFont(playerid, P_TD(i), 1);
    }
    for(new i = 0; i < MAX_PLAYER_TD; i++)
    {
        PlayerTextDrawSetOutline(playerid, P_TD(i), 0);
        PlayerTextDrawSetShadow(playerid, P_TD(i), 0);
        PlayerTextDrawSetProportional(playerid, P_TD(i), 1);
    }
}

stock MostrarAbaFicha(playerid, aba)
{
    if(aba < 0 || aba > 3) aba = 0;
    AbaFicha[playerid] = aba;

    for(new j = 0; j <= 10; j++) PlayerTextDrawShow(playerid, P_TD(j));
    for(new j = 11; j < MAX_PLAYER_TD; j++) PlayerTextDrawHide(playerid, P_TD(j));

    if(aba == 0) // GERAL
    {
        for(new j = 16; j <= 19; j++)
        {
            PlayerTextDrawSetPos(playerid, P_TD(j), 327.207, 294.962 + ((j - 16) * 23.000));
            PlayerTextDrawShow(playerid, P_TD(j));
        }
    }
    else if(aba == 1) // CARREIRA
    {
        for(new j = 11; j <= 15; j++)
        {
            new Float:x = (j == 12 || j == 14) ? 330.000 : 190.000;
            new Float:y = 305.000 + (float(j - 11) * 23.000);
            PlayerTextDrawSetPos(playerid, P_TD(j), x, y);
            PlayerTextDrawShow(playerid, P_TD(j));
        }
    }
    else if(aba == 2) // CNH
    {
        for(new j = 20; j <= 22; j++)
        {
            PlayerTextDrawSetPos(playerid, P_TD(j), 188.402, 295.188 + (float(j - 20) * 23.000));
            PlayerTextDrawShow(playerid, P_TD(j));
        }
    }
    else // BENS
    {
        for(new j = 23; j <= 26; j++)
        {
            PlayerTextDrawSetPos(playerid, P_TD(j), 188.402, 294.980 + (float(j - 23) * 23.000));
            PlayerTextDrawShow(playerid, P_TD(j));
        }
    }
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
	
	    // Botao X FECHAR (G_TD 4) ou tecla ESC
	    if(clickedid == G_TD(4) || clickedid == Text:INVALID_TEXT_DRAW)
	    {
	        FecharFichaCidadao(playerid);
	        return 1;
	    }
	
	    // Clique nas 4 abas: VISAO GERAL (14), CARREIRA (15), HABILITACAO (16), PATRIMONIO (17)
	    for(new i = 0; i < 4; i++)
	    {
	        if(clickedid == G_TD(14 + i))
	        {
	            MostrarAbaFicha(playerid, i);
	            return 1;
	        }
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
	format(str, sizeof(str), "Nivel: %d | EXP: %d", level, exp);
	PlayerTextDrawSetString(playerid, P_TD(2), str);
	PlayerTextDrawSetString(playerid, P_TD(3), (sexo == 2) ? ("Sexo: Feminino") : ("Sexo: Masculino"));
	format(str, sizeof(str), "Horas jogadas: %d", horas);
	PlayerTextDrawSetString(playerid, P_TD(4), str);
	format(str, sizeof(str), "Estado civil: %s", (married > 0) ? (marriedto) : ("Solteiro(a)")); PlayerTextDrawSetString(playerid, P_TD(5), str);
	format(str, sizeof(str), "Celular: %d | Creditos: %d", celular, creditos);
	PlayerTextDrawSetString(playerid, P_TD(6), str);
	format(str, sizeof(str), "Acesso: %s", ultimoLogin); PlayerTextDrawSetString(playerid, P_TD(7), str);
	format(str, sizeof(str), "R$ %d", dinheiroMao);
	PlayerTextDrawSetString(playerid, P_TD(8), str);
	format(str, sizeof(str), "R$ %d", dinheiroBanco);
	PlayerTextDrawSetString(playerid, P_TD(9), str);
	format(str, sizeof(str), "VIP %d (%dd) | %d Coins~n~Caixas: %d", vip, diaVip, coins, caixaRs);
	PlayerTextDrawSetString(playerid, P_TD(10), str);
	format(str, sizeof(str), "Org: %s | Cargo: %d", ObterNomeOrg(orgId), cargo);
	PlayerTextDrawSetString(playerid, P_TD(11), str);
	format(str, sizeof(str), "Divisao: %d | Advogado: %s", team, (licAdv > 0) ? ("Sim") : ("Nao"));
	PlayerTextDrawSetString(playerid, P_TD(12), str);
	format(str, sizeof(str), "Emprego: %s", ObterNomeEmprego(emprego)); PlayerTextDrawSetString(playerid, P_TD(13), str);
	if(orgId > 0 && salarioOrg > 0)
	{
	format(str, sizeof(str), "Salario: R$ %d | Org: R$ %d", salario, salarioOrg);
	}
	else
	{
	format(str, sizeof(str), "Salario base: R$ %d (Civil)", salario);
	}
	PlayerTextDrawSetString(playerid, P_TD(14), str);
	format(str, sizeof(str), "Procurado: %d | Crimes: %d", procurado, crimes);
	PlayerTextDrawSetString(playerid, P_TD(15), str);
	format(str, sizeof(str), "Abates: %d | Mortes: %d", kills, deaths);
	PlayerTextDrawSetString(playerid, P_TD(16), str);
	PlayerTextDrawSetString(playerid, P_TD(17), (doenca > 0) ? ("Saude: Infectado") : ("Saude: Saudavel"));
	format(str, sizeof(str), "Avisos: %d | Troca nick: %d", avisos, mudarNick);
	PlayerTextDrawSetString(playerid, P_TD(18), str);
	format(str, sizeof(str), "Titulo especial: %s", ObterTituloEspecial(arquivo)); PlayerTextDrawSetString(playerid, P_TD(19), str);
	format(str, sizeof(str), "CNH: Moto %s | Carro %s | Caminhao %s",
	(motoLic > 0) ? ("Sim") : ("Nao"),
	(carLic > 0) ? ("Sim") : ("Nao"),
	(camLic > 0) ? ("Sim") : ("Nao")
	);
	PlayerTextDrawSetString(playerid, P_TD(20), str);
	format(str, sizeof(str), "Licencas: Aerea %s | Barco %s | Porte %s",
	(flyLic > 0) ? ("Sim") : ("Nao"),
	(boatLic > 0) ? ("Sim") : ("Nao"),
	(gunLic > 0) ? ("Sim") : ("Nao")
	);
	PlayerTextDrawSetString(playerid, P_TD(21), str);
	format(str, sizeof(str), "Validade: %d dias | Pontos: %d | Multas: %d", valCarro, pontos, multas);
	PlayerTextDrawSetString(playerid, P_TD(22), str);
	if(IsPlayerInAnyVehicle(targetid))
	{
	new vehid = GetPlayerVehicleID(targetid);
	format(str, sizeof(str), "Veiculo atual: ID %d", vehid);
	}
	else
	{
	format(str, sizeof(str), "Veiculo atual: nenhum");
	}
	PlayerTextDrawSetString(playerid, P_TD(23), str);
	format(str, sizeof(str), "Casa: %d | Empresa: %d | Fazenda: %d", casa, emp, faz);
	PlayerTextDrawSetString(playerid, P_TD(24), str);
	format(str, sizeof(str), "Materiais: %d | Loteria: %d", mats, lotto);
	PlayerTextDrawSetString(playerid, P_TD(25), str);
	format(str, sizeof(str), "Cofres: Mac %d | Coc %d | Cra %d | LSD %d | Mats %d", sMac, sCoc, sCra, sLsd, sMat);
	PlayerTextDrawSetString(playerid, P_TD(26), str);
	// Exibe toda a estrutura fixa (fundo, cards, linhas e abas)
    for(new i = 0; i < MAX_GLOBAL_TD; i++)
    {
        if(G_TD(i) != Text:INVALID_TEXT_DRAW)
        {
            TextDrawShowForPlayer(playerid, G_TD(i));
        }
    }

    // Abre diretamente na Aba 0 (VISAO GERAL) com tudo alinhado na tabela
    MostrarAbaFicha(playerid, 0);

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
	        if(G_TD(i) != Text:INVALID_TEXT_DRAW) TextDrawHideForPlayer(playerid, G_TD(i));
	    }
	    DestruirTextDrawsPlayer(playerid);
	    FichaAberta[playerid] = false;
	    CancelSelectTextDraw(playerid);
	    return 1;
	}

