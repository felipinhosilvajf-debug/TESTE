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
        case 2: nome = "BOPE";
        case 3: nome = "Exercito";
        case 4: nome = "Medicos";
        case 5: nome = "Los Aztecas";
        case 6: nome = "Taliban";
        case 7: nome = "Governo";
        case 8: nome = "Hitmans";
        case 9: nome = "Rede Globo";
        case 10: nome = "Taxistas";
        case 11: nome = "PCC";
        case 12: nome = "Rota";
        case 13: nome = "GATE";
        case 14: nome = "DETRAN";
        case 15: nome = "Groove Street";
        case 16: nome = "Al'qaeda";
        case 17: nome = "Policia Civil";
        case 18: nome = "Ballas";
        case 19: nome = "Los Vagos";
        case 20: nome = "Mafia Yakuza";
        case 21: nome = "Sons Of Anarchy";
        case 22: nome = "Mafia CN";
        case 23: nome = "Comando Vermelho";
        case 24: nome = "Mayans";
        case 25: nome = "Policia Federal";
        case 26: nome = "Triads";
        default: format(nome, sizeof(nome), "Org ID %d", orgid);
    }
    return nome;
}

stock ObterNomeEmprego(empid)
{
    new nome[STR_NOME];
    switch(empid)
    {
        case 0: nome = "Desempregado";
        case 1: nome = "Detetive";
        case 2: nome = "Advogado";
        case 3: nome = "Seguranca";
        case 4: nome = "Motorista de Onibus";
        case 5: nome = "Mendigo";
        case 6: nome = "Caminhoneiro";
        case 7: nome = "Agente Penitenciario";
        case 8: nome = "Lixeiro";
        case 9: nome = "Ladrao de Carros";
        case 10: nome = "Fazendeiro";
        case 11: nome = "Coveiro";
        case 12: nome = "Carteiro";
        case 13: nome = "Vendedor De Drogas";
        case 14: nome = "Vendedor De Armas";
        case 15: nome = "PizzaBoy";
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
	// Fundo escuro geral cobrindo 100% dos cards internos com margem inferior limpa
    G_TD(0) = TextDrawCreate(88.000000, 67.000000, "_");
	TextDrawFont(G_TD(0), 1);
	TextDrawLetterSize(G_TD(0), 0.600000, 40.200000);
    TextDrawTextSize(G_TD(0), 552.000000, 0.000000);
    TextDrawUseBox(G_TD(0), 1);
    TextDrawBoxColor(G_TD(0), 0x252D35F5);


    G_TD(1) = TextDrawCreate(100.000000, 69.000000, "REGISTRO MUNICIPAL  -  DOCUMENTO OFICIAL");
    TextDrawFont(G_TD(1), 1);
    TextDrawLetterSize(G_TD(1), 0.165000, 0.750000);
    TextDrawColor(G_TD(1), 0x22D3EEFF);

    G_TD(2) = TextDrawCreate(99.000000, 77.000000, "IDENTIDADE DO CIDADAO");
    TextDrawFont(G_TD(2), 2);
    TextDrawLetterSize(G_TD(2), 0.350000, 1.400000);
    TextDrawColor(G_TD(2), 0xFFFFFFFF);

    G_TD(3) = TextDrawCreate(100.000000, 92.000000, "Registro civil, organizacao, emprego, habilitacao (CNH) e patrimonio.");
    TextDrawFont(G_TD(3), 1);
    TextDrawLetterSize(G_TD(3), 0.170000, 0.780000);
    TextDrawColor(G_TD(3), 0x94A3B8FF);

    G_TD(4) = TextDrawCreate(518.000000, 73.000000, "FECHAR (X)");
    TextDrawFont(G_TD(4), 2);
    TextDrawLetterSize(G_TD(4), 0.180000, 0.950000);
    TextDrawTextSize(G_TD(4), 22.000000, 56.000000);
    TextDrawAlignment(G_TD(4), 2);
    TextDrawColor(G_TD(4), 0xF87171FF);
    TextDrawUseBox(G_TD(4), 1);
    TextDrawBoxColor(G_TD(4), 0x3A444DFF);
    TextDrawSetSelectable(G_TD(4), 1);

    G_TD(5) = TextDrawCreate(99.000000, 105.000000, "_");
    TextDrawFont(G_TD(5), 1);
    TextDrawLetterSize(G_TD(5), 0.600000, 8.200000);
    TextDrawTextSize(G_TD(5), 541.000000, 0.000000);
    TextDrawUseBox(G_TD(5), 1);
    TextDrawBoxColor(G_TD(5), 0x303A43FF);

    G_TD(6) = TextDrawCreate(425.000000, 106.000000, "BR");
    TextDrawFont(G_TD(6), 2);
    TextDrawLetterSize(G_TD(6), 1.350000, 5.800000);
    TextDrawColor(G_TD(6), 0x1A2C3B77);

    G_TD(7) = TextDrawCreate(506.000000, 121.000000, "VIRTUAL BOOST RPG~n~~w~REGISTRO GERAL~n~SA-MP");
    TextDrawFont(G_TD(7), 1);
    TextDrawLetterSize(G_TD(7), 0.155000, 0.780000);
    TextDrawAlignment(G_TD(7), 2);
    TextDrawColor(G_TD(7), 0x22D3EEFF);
    TextDrawUseBox(G_TD(7), 1);
    TextDrawBoxColor(G_TD(7), 0x303A43FF);
    TextDrawTextSize(G_TD(7), 0.000000, 58.000000);

    G_TD(8) = TextDrawCreate(162.000000, 109.000000, "NOME COMPLETO / IDENTIFICACAO");
    G_TD(9) = TextDrawCreate(162.000000, 135.000000, "NIVEL / EXP");
    G_TD(10) = TextDrawCreate(255.000000, 135.000000, "SEXO");
    G_TD(11) = TextDrawCreate(335.000000, 135.000000, "HORAS JOGADAS");
    G_TD(12) = TextDrawCreate(162.000000, 157.000000, "CONJUGE");
    G_TD(13) = TextDrawCreate(255.000000, 157.000000, "CELULAR / CREDITOS");
    G_TD(14) = TextDrawCreate(335.000000, 157.000000, "ULTIMO ACESSO");

    for(new i = 8; i <= 14; i++)
    {
        TextDrawFont(G_TD(i), 1);
        TextDrawLetterSize(G_TD(i), 0.145000, 0.680000);
        TextDrawColor(G_TD(i), 0x64748BFF);
    }

    G_TD(15) = TextDrawCreate(99.000000, 185.000000, "_");
    TextDrawFont(G_TD(15), 1);
    TextDrawLetterSize(G_TD(15), 0.600000, 3.400000);
    TextDrawTextSize(G_TD(15), 242.000000, 0.000000);
    TextDrawUseBox(G_TD(15), 1);
    TextDrawBoxColor(G_TD(15), 0x303A43FF);

    G_TD(16) = TextDrawCreate(106.000000, 188.000000, "DINHEIRO EM MAOS (CARTEIRA)");
    TextDrawFont(G_TD(16), 1);
    TextDrawLetterSize(G_TD(16), 0.145000, 0.680000);
    TextDrawColor(G_TD(16), 0x64748BFF);

    G_TD(17) = TextDrawCreate(248.000000, 185.000000, "_");
    TextDrawFont(G_TD(17), 1);
    TextDrawLetterSize(G_TD(17), 0.600000, 3.400000);
    TextDrawTextSize(G_TD(17), 392.000000, 0.000000);
    TextDrawUseBox(G_TD(17), 1);
    TextDrawBoxColor(G_TD(17), 0x303A43FF);

    G_TD(18) = TextDrawCreate(255.000000, 188.000000, "SALDO BANCARIO");
    TextDrawFont(G_TD(18), 1);
    TextDrawLetterSize(G_TD(18), 0.145000, 0.680000);
	TextDrawColor(G_TD(18), 0x64748BFF);
	G_TD(19) = TextDrawCreate(398.000000, 185.000000, "_");
	TextDrawFont(G_TD(19), 1);
	TextDrawLetterSize(G_TD(19), 0.600000, 3.400000);
	TextDrawTextSize(G_TD(19), 541.000000, 0.000000);
	TextDrawUseBox(G_TD(19), 1);
	TextDrawBoxColor(G_TD(19), 0x303A43FF);
	G_TD(20) = TextDrawCreate(405.000000, 188.000000, "VIP - MOEDAS - CAIXAS RS");
	TextDrawFont(G_TD(20), 1);
	TextDrawLetterSize(G_TD(20), 0.145000, 0.680000);
	TextDrawColor(G_TD(20), 0x64748BFF);
	G_TD(21) = TextDrawCreate(99.000000, 222.000000, "_");
	TextDrawFont(G_TD(21), 1);
	TextDrawLetterSize(G_TD(21), 0.600000, 22.500000);
	TextDrawTextSize(G_TD(21), 317.000000, 0.000000);
	TextDrawUseBox(G_TD(21), 1);
	TextDrawBoxColor(G_TD(21), 0x303A43FF);
	G_TD(22) = TextDrawCreate(106.000000, 226.000000, "CARREIRA & FICHA CIVIL");
	TextDrawFont(G_TD(22), 2);
	TextDrawLetterSize(G_TD(22), 0.200000, 0.900000);
	TextDrawColor(G_TD(22), 0xFFFFFFFF);
	G_TD(23) = TextDrawCreate(310.000000, 228.000000, "MINISTERIO DO TRABALHO");
	TextDrawFont(G_TD(23), 1);
	TextDrawLetterSize(G_TD(23), 0.135000, 0.650000);
	TextDrawAlignment(G_TD(23), 3);
	TextDrawColor(G_TD(23), 0x22D3EEFF);
	G_TD(24) = TextDrawCreate(106.000000, 244.000000, "Organizacao / Cargo:");
	G_TD(25) = TextDrawCreate(106.000000, 262.000000, "Corporacao / Licenca:");
	G_TD(26) = TextDrawCreate(106.000000, 280.000000, "Emprego Secundario:");
	G_TD(27) = TextDrawCreate(106.000000, 298.000000, "Salario Base:");
	G_TD(28) = TextDrawCreate(106.000000, 316.000000, "Procurado / Crimes:");
	G_TD(29) = TextDrawCreate(106.000000, 334.000000, "Matou / Morreu:");
	G_TD(30) = TextDrawCreate(106.000000, 352.000000, "Saude / Doenca:");
	G_TD(31) = TextDrawCreate(106.000000, 370.000000, "Avisos / Troca Nick:");
	G_TD(32) = TextDrawCreate(106.000000, 388.000000, "Titulo / Conquistas:");
	for(new i = 24; i <= 32; i++)
	{
	TextDrawFont(G_TD(i), 1);
	TextDrawLetterSize(G_TD(i), 0.165000, 0.850000);
	TextDrawColor(G_TD(i), 0x94A3B8FF);
	}
	G_TD(33) = TextDrawCreate(323.000000, 222.000000, "_");
	TextDrawFont(G_TD(33), 1);
	TextDrawLetterSize(G_TD(33), 0.600000, 22.500000);
	TextDrawTextSize(G_TD(33), 541.000000, 0.000000);
	TextDrawUseBox(G_TD(33), 1);
	TextDrawBoxColor(G_TD(33), 0x303A43FF);
	G_TD(34) = TextDrawCreate(330.000000, 226.000000, "HABILITACAO (CNH - DETRAN)");
	TextDrawFont(G_TD(34), 2);
	TextDrawLetterSize(G_TD(34), 0.200000, 0.900000);
	TextDrawColor(G_TD(34), 0x22D3EEFF);
	G_TD(35) = TextDrawCreate(330.000000, 244.000000, "Categorias:");
	G_TD(36) = TextDrawCreate(330.000000, 262.000000, "Especial / Porte:");
	G_TD(37) = TextDrawCreate(330.000000, 280.000000, "Validade / Pontos:");
	for(new i = 35; i <= 37; i++)
	{
	TextDrawFont(G_TD(i), 1);
	TextDrawLetterSize(G_TD(i), 0.165000, 0.850000);
	TextDrawColor(G_TD(i), 0x94A3B8FF);
	}
	G_TD(38) = TextDrawCreate(330.000000, 304.000000, "VEICULOS, BENS & COFRE");
	TextDrawFont(G_TD(38), 2);
	TextDrawLetterSize(G_TD(38), 0.200000, 0.900000);
	TextDrawColor(G_TD(38), 0x22D3EEFF);
	G_TD(39) = TextDrawCreate(330.000000, 322.000000, "Veiculo / Placa:");
	G_TD(40) = TextDrawCreate(330.000000, 340.000000, "Casa / Empresa / Faz:");
	G_TD(41) = TextDrawCreate(330.000000, 358.000000, "Materiais / Loterica:");
	G_TD(42) = TextDrawCreate(330.000000, 376.000000, "Cofre:");
	for(new i = 39; i <= 42; i++)
	{
	TextDrawFont(G_TD(i), 1);
	TextDrawLetterSize(G_TD(i), 0.165000, 0.850000);
	TextDrawColor(G_TD(i), 0x94A3B8FF);
	}
 	G_TD(43) = TextDrawCreate(320.000000, 421.000000, "VIRTUAL BOOST RPG  -  SISTEMA INTEGRADO DE IDENTIFICACAO");
	TextDrawFont(G_TD(43), 1);
	TextDrawLetterSize(G_TD(43), 0.145000, 0.680000);
	TextDrawAlignment(G_TD(43), 2);
	TextDrawColor(G_TD(43), 0x9AA8B5FF);
	// Divisorias discretas entre as informacoes de cada painel.
	new Float:linhaY[] = {258.0, 276.0, 294.0, 312.0, 330.0, 348.0, 366.0, 384.0};
	for(new k = 0; k < sizeof(linhaY); k++)
	{
		G_TD(44 + k) = TextDrawCreate(106.000000, linhaY[k], "_");
		TextDrawFont(G_TD(44 + k), 1);
		TextDrawLetterSize(G_TD(44 + k), 0.000000, 0.025000);
		TextDrawTextSize(G_TD(44 + k), 310.000000, 0.000000);
		TextDrawUseBox(G_TD(44 + k), 1);
		TextDrawBoxColor(G_TD(44 + k), 0x53616D99);
		G_TD(52 + k) = TextDrawCreate(330.000000, linhaY[k], "_");
		TextDrawFont(G_TD(52 + k), 1);
		TextDrawLetterSize(G_TD(52 + k), 0.000000, 0.025000);
		TextDrawTextSize(G_TD(52 + k), 534.000000, 0.000000);
		TextDrawUseBox(G_TD(52 + k), 1);
		TextDrawBoxColor(G_TD(52 + k), 0x53616D99);
	}
	for(new i = 0; i < MAX_GLOBAL_TD; i++)
	{
	TextDrawSetOutline(G_TD(i), 0);
	TextDrawSetShadow(G_TD(i), 0);
	TextDrawSetProportional(G_TD(i), 1);
	}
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
	P_TD(0) = CreatePlayerTextDraw(playerid, 106.000000, 110.000000, "_");
	PlayerTextDrawFont(playerid, P_TD(0), 5);
	PlayerTextDrawLetterSize(playerid, P_TD(0), 0.600000, 2.000000);
	PlayerTextDrawTextSize(playerid, P_TD(0), 48.000000, 64.000000);
	PlayerTextDrawUseBox(playerid, P_TD(0), 1);
	PlayerTextDrawBoxColor(playerid, P_TD(0), 0x303A43FF);
	PlayerTextDrawBackgroundColor(playerid, P_TD(0), 0x303A43FF);
	PlayerTextDrawColor(playerid, P_TD(0), 0xFFFFFFFF);
	PlayerTextDrawSetPreviewModel(playerid, P_TD(0), 73);
	PlayerTextDrawSetPreviewRot(playerid, P_TD(0), -16.000000, 0.000000, 0.000000, 0.950000);
	P_TD(1) = CreatePlayerTextDraw(playerid, 162.000000, 116.000000, "CARREGANDO...");
	PlayerTextDrawFont(playerid, P_TD(1), 2);
	PlayerTextDrawLetterSize(playerid, P_TD(1), 0.290000, 1.250000);
	PlayerTextDrawColor(playerid, P_TD(1), 0xFFFFFFFF);
	P_TD(2) = CreatePlayerTextDraw(playerid, 162.000000, 142.000000, "0 (EXP: 0)");
	P_TD(3) = CreatePlayerTextDraw(playerid, 255.000000, 142.000000, "Masculino");
	P_TD(4) = CreatePlayerTextDraw(playerid, 335.000000, 142.000000, "0 horas");
	P_TD(5) = CreatePlayerTextDraw(playerid, 162.000000, 164.000000, "Ninguem");
	P_TD(6) = CreatePlayerTextDraw(playerid, 255.000000, 164.000000, "0 (Cred: 0)");
	P_TD(7) = CreatePlayerTextDraw(playerid, 335.000000, 164.000000, "-");
	for(new j = 2; j <= 7; j++)
	{
	PlayerTextDrawFont(playerid, P_TD(j), 1);
	PlayerTextDrawLetterSize(playerid, P_TD(j), 0.175000, 0.850000);
	PlayerTextDrawColor(playerid, P_TD(j), 0xE2E8F0FF);
	}
	P_TD(8) = CreatePlayerTextDraw(playerid, 106.000000, 197.000000, "R$ 0");
	PlayerTextDrawFont(playerid, P_TD(8), 2);
	PlayerTextDrawLetterSize(playerid, P_TD(8), 0.235000, 1.100000);
	PlayerTextDrawColor(playerid, P_TD(8), 0x10B981FF);
	P_TD(9) = CreatePlayerTextDraw(playerid, 255.000000, 197.000000, "R$ 0");
	PlayerTextDrawFont(playerid, P_TD(9), 2);
	PlayerTextDrawLetterSize(playerid, P_TD(9), 0.235000, 1.100000);
	PlayerTextDrawColor(playerid, P_TD(9), 0x38BDF8FF);
	P_TD(10) = CreatePlayerTextDraw(playerid, 405.000000, 196.000000, "Gratis (0d) - 0 Coins~n~Caixas RS: 0");
	PlayerTextDrawFont(playerid, P_TD(10), 1);
	PlayerTextDrawLetterSize(playerid, P_TD(10), 0.170000, 0.800000);
	PlayerTextDrawColor(playerid, P_TD(10), 0xFBBF24FF);
	P_TD(11) = CreatePlayerTextDraw(playerid, 310.000000, 244.000000, "Civil (Cargo: 0)");
	P_TD(12) = CreatePlayerTextDraw(playerid, 310.000000, 262.000000, "Nenhuma");
	P_TD(13) = CreatePlayerTextDraw(playerid, 310.000000, 280.000000, "Nenhum");
	P_TD(14) = CreatePlayerTextDraw(playerid, 310.000000, 298.000000, "R$ 0");
	P_TD(15) = CreatePlayerTextDraw(playerid, 310.000000, 316.000000, "0 / 0");
	P_TD(16) = CreatePlayerTextDraw(playerid, 310.000000, 334.000000, "0 / 0");
	P_TD(17) = CreatePlayerTextDraw(playerid, 310.000000, 352.000000, "Saudavel");
	P_TD(18) = CreatePlayerTextDraw(playerid, 310.000000, 370.000000, "0 / 0");
	P_TD(19) = CreatePlayerTextDraw(playerid, 310.000000, 388.000000, "Cidadao");
	for(new j = 11; j <= 19; j++)
	{
	PlayerTextDrawFont(playerid, P_TD(j), 1);
	PlayerTextDrawLetterSize(playerid, P_TD(j), 0.165000, 0.850000);
	PlayerTextDrawAlignment(playerid, P_TD(j), 3);
	PlayerTextDrawColor(playerid, P_TD(j), 0x22D3EEFF);
	}
	P_TD(20) = CreatePlayerTextDraw(playerid, 534.000000, 244.000000, "A(Nao) B(Nao) C/D(Nao)");
	P_TD(21) = CreatePlayerTextDraw(playerid, 534.000000, 262.000000, "Aerea(Nao) Barco(Nao) Porte(Nao)");
	P_TD(22) = CreatePlayerTextDraw(playerid, 534.000000, 280.000000, "0 dias - 0 Pts (Multas: 0)");
	for(new j = 20; j <= 22; j++)
	{
	PlayerTextDrawFont(playerid, P_TD(j), 1);
	PlayerTextDrawLetterSize(playerid, P_TD(j), 0.155000, 0.850000);
	PlayerTextDrawAlignment(playerid, P_TD(j), 3);
	PlayerTextDrawColor(playerid, P_TD(j), 0x10B981FF);
	}
	P_TD(23) = CreatePlayerTextDraw(playerid, 534.000000, 322.000000, "Nenhum / Sem Placa");
	P_TD(24) = CreatePlayerTextDraw(playerid, 534.000000, 340.000000, "Casa: 255 - Emp: 255 - Faz: 255");
	P_TD(25) = CreatePlayerTextDraw(playerid, 534.000000, 358.000000, "0 Mats - Bilhete: 0");
	P_TD(26) = CreatePlayerTextDraw(playerid, 534.000000, 376.000000, "Mac:0 Coc:0 Cra:0 LSD:0 Mat:0");
	for(new j = 23; j <= 26; j++)
	{
	PlayerTextDrawFont(playerid, P_TD(j), 1);
	PlayerTextDrawLetterSize(playerid, P_TD(j), 0.155000, 0.850000);
	PlayerTextDrawAlignment(playerid, P_TD(j), 3);
	PlayerTextDrawColor(playerid, P_TD(j), 0xE2E8F0FF);
	}
	for(new j = 0; j < MAX_PLAYER_TD; j++)
	{
	PlayerTextDrawSetOutline(playerid, P_TD(j), 0);
	PlayerTextDrawSetShadow(playerid, P_TD(j), 0);
	PlayerTextDrawSetProportional(playerid, P_TD(j), 1);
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
