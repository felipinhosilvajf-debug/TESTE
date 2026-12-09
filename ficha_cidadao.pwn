#include <a_samp>
#pragma tabsize 0

#define PASTA_CONTAS "Players/%s.ini"
#define STR_ARQ 64
#define STR_CHAVE 32
#define STR_LINHA 128
#define STR_VALOR 64
#define STR_NOME 64
#define STR_FMT 128

#define MAX_GLOBAL_TD 64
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
    G_TD(0)=TextDrawCreate(55.0,35.0,"_"); TextDrawFont(G_TD(0),1); TextDrawLetterSize(G_TD(0),0.0,43.0); TextDrawTextSize(G_TD(0),585.0,0.0); TextDrawUseBox(G_TD(0),1); TextDrawBoxColor(G_TD(0),0x101923F5);
    G_TD(1)=TextDrawCreate(78.0,48.0,"VIRTUAL BOOST  /  IDENTIDADE DIGITAL"); TextDrawFont(G_TD(1),1); TextDrawLetterSize(G_TD(1),0.16,0.75); TextDrawColor(G_TD(1),0x22D3EEFF);
    G_TD(2)=TextDrawCreate(78.0,65.0,"REGISTRO GERAL"); TextDrawFont(G_TD(2),2); TextDrawLetterSize(G_TD(2),0.34,1.25); TextDrawColor(G_TD(2),0xF8FAFCFF);
    G_TD(3)=TextDrawCreate(78.0,84.0,"DOCUMENTO DO CIDADAO  |  VIRTUAL BOOST ROLEPLAY"); TextDrawFont(G_TD(3),1); TextDrawLetterSize(G_TD(3),0.13,0.62); TextDrawColor(G_TD(3),0x8295A9FF);
    G_TD(4)=TextDrawCreate(548.0,48.0,"X  FECHAR"); TextDrawFont(G_TD(4),2); TextDrawLetterSize(G_TD(4),0.15,0.8); TextDrawTextSize(G_TD(4),55.0,18.0); TextDrawAlignment(G_TD(4),2); TextDrawColor(G_TD(4),0xFCA5A5FF); TextDrawUseBox(G_TD(4),1); TextDrawBoxColor(G_TD(4),0x263746FF); TextDrawSetSelectable(G_TD(4),1);
    G_TD(5)=TextDrawCreate(75.0,100.0,"_"); TextDrawFont(G_TD(5),1); TextDrawLetterSize(G_TD(5),0.0,9.0); TextDrawTextSize(G_TD(5),565.0,0.0); TextDrawUseBox(G_TD(5),1); TextDrawBoxColor(G_TD(5),0x1B2A38FF);
    G_TD(6)=TextDrawCreate(500.0,111.0,"VB"); TextDrawFont(G_TD(6),2); TextDrawLetterSize(G_TD(6),0.9,3.7); TextDrawColor(G_TD(6),0x22D3EE35);
    G_TD(7)=TextDrawCreate(520.0,130.0,"VIRTUAL BOOST"); TextDrawFont(G_TD(7),1); TextDrawLetterSize(G_TD(7),0.13,0.65); TextDrawAlignment(G_TD(7),2); TextDrawColor(G_TD(7),0x22D3EEFF);
    for(new i=8;i<=10;i++){G_TD(i)=TextDrawCreate(75.0+((i-8)*165.0),204.0,"_");TextDrawFont(G_TD(i),1);TextDrawLetterSize(G_TD(i),0.0,3.4);TextDrawTextSize(G_TD(i),155.0,0.0);TextDrawUseBox(G_TD(i),1);TextDrawBoxColor(G_TD(i),0x1B2A38FF);}
    G_TD(11)=TextDrawCreate(87.0,210.0,"DINHEIRO EM MAOS"); G_TD(12)=TextDrawCreate(252.0,210.0,"SALDO BANCARIO"); G_TD(13)=TextDrawCreate(417.0,210.0,"VIP / MOEDAS / CAIXAS");
    for(new i=11;i<=13;i++){TextDrawFont(G_TD(i),1);TextDrawLetterSize(G_TD(i),0.12,0.6);TextDrawColor(G_TD(i),0x8295A9FF);}
    G_TD(14)=TextDrawCreate(75.0,250.0,"VISAO GERAL"); G_TD(15)=TextDrawCreate(198.0,250.0,"CARREIRA"); G_TD(16)=TextDrawCreate(321.0,250.0,"HABILITACAO"); G_TD(17)=TextDrawCreate(444.0,250.0,"PATRIMONIO");
    for(new i=14;i<=17;i++){TextDrawFont(G_TD(i),2);TextDrawLetterSize(G_TD(i),0.15,0.85);TextDrawTextSize(G_TD(i),112.0,20.0);TextDrawAlignment(G_TD(i),2);TextDrawUseBox(G_TD(i),1);TextDrawBoxColor(G_TD(i),0x263746FF);TextDrawColor(G_TD(i),0xB8C8D6FF);TextDrawSetSelectable(G_TD(i),1);}
    G_TD(18)=TextDrawCreate(75.0,278.0,"_");TextDrawFont(G_TD(18),1);TextDrawLetterSize(G_TD(18),0.0,18.0);TextDrawTextSize(G_TD(18),565.0,0.0);TextDrawUseBox(G_TD(18),1);TextDrawBoxColor(G_TD(18),0x172330FF);
    G_TD(19)=TextDrawCreate(92.0,290.0,"IDENTIFICACAO E RESUMO FINANCEIRO");TextDrawFont(G_TD(19),2);TextDrawLetterSize(G_TD(19),0.19,0.9);TextDrawColor(G_TD(19),0x22D3EEFF);
    G_TD(20)=TextDrawCreate(320.0,438.0,"VIRTUAL BOOST RPG  |  DOCUMENTO DIGITAL");TextDrawFont(G_TD(20),1);TextDrawLetterSize(G_TD(20),0.12,0.58);TextDrawAlignment(G_TD(20),2);TextDrawColor(G_TD(20),0x64798DFF);
    for(new i=21;i<MAX_GLOBAL_TD;i++)G_TD(i)=Text:INVALID_TEXT_DRAW;
    for(new i=0;i<=20;i++){TextDrawSetOutline(G_TD(i),0);TextDrawSetShadow(G_TD(i),0);TextDrawSetProportional(G_TD(i),1);}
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
    P_TD(0)=CreatePlayerTextDraw(playerid,84.0,112.0,"_");PlayerTextDrawFont(playerid,P_TD(0),5);PlayerTextDrawLetterSize(playerid,P_TD(0),0.6,2.0);PlayerTextDrawTextSize(playerid,P_TD(0),54.0,74.0);PlayerTextDrawUseBox(playerid,P_TD(0),1);PlayerTextDrawBoxColor(playerid,P_TD(0),0x263746FF);PlayerTextDrawBackgroundColor(playerid,P_TD(0),0x263746FF);PlayerTextDrawColor(playerid,P_TD(0),0xFFFFFFFF);PlayerTextDrawSetPreviewModel(playerid,P_TD(0),73);PlayerTextDrawSetPreviewRot(playerid,P_TD(0),-12.0,0.0,0.0,1.0);
    P_TD(1)=CreatePlayerTextDraw(playerid,155.0,112.0,"CARREGANDO...");PlayerTextDrawFont(playerid,P_TD(1),2);PlayerTextDrawLetterSize(playerid,P_TD(1),0.27,1.1);PlayerTextDrawColor(playerid,P_TD(1),0xFFFFFFFF);
    new Float:posX[]={155.0,155.0,300.0,155.0,300.0,155.0};
    new Float:posY[]={143.0,160.0,143.0,160.0,178.0,178.0};
    for(new j=2;j<=7;j++){P_TD(j)=CreatePlayerTextDraw(playerid,posX[j-2],posY[j-2],"-");PlayerTextDrawFont(playerid,P_TD(j),1);PlayerTextDrawLetterSize(playerid,P_TD(j),0.145,0.7);PlayerTextDrawColor(playerid,P_TD(j),0xE8F1F8FF);}
    P_TD(8)=CreatePlayerTextDraw(playerid,87.0,226.0,"R$ 0");P_TD(9)=CreatePlayerTextDraw(playerid,252.0,226.0,"R$ 0");P_TD(10)=CreatePlayerTextDraw(playerid,417.0,222.0,"VIP 0 - 0 Coins~n~Caixas RS: 0");
    for(new j=8;j<=9;j++){PlayerTextDrawFont(playerid,P_TD(j),2);PlayerTextDrawLetterSize(playerid,P_TD(j),0.20,0.95);PlayerTextDrawColor(playerid,P_TD(j),0x34D399FF);}PlayerTextDrawColor(playerid,P_TD(9),0x38BDF8FF);PlayerTextDrawFont(playerid,P_TD(10),1);PlayerTextDrawLetterSize(playerid,P_TD(10),0.12,0.62);PlayerTextDrawColor(playerid,P_TD(10),0xFBBF24FF);
    for(new j=11;j<MAX_PLAYER_TD;j++){P_TD(j)=CreatePlayerTextDraw(playerid,105.0,320.0+((j-11)*12.0),"-");PlayerTextDrawFont(playerid,P_TD(j),1);PlayerTextDrawLetterSize(playerid,P_TD(j),0.16,0.78);PlayerTextDrawColor(playerid,P_TD(j),0xE2E8F0FF);}
    for(new j=0;j<MAX_PLAYER_TD;j++){PlayerTextDrawSetOutline(playerid,P_TD(j),0);PlayerTextDrawSetShadow(playerid,P_TD(j),0);PlayerTextDrawSetProportional(playerid,P_TD(j),1);}
}
stock MostrarAbaFicha(playerid,aba)
{
    if(aba<0||aba>3)aba=0;AbaFicha[playerid]=aba;
    for(new i=0;i<4;i++){TextDrawBoxColor(G_TD(14+i),(i==aba)?0x087E91FF:0x263746FF);TextDrawColor(G_TD(14+i),(i==aba)?0xFFFFFFFF:0xB8C8D6FF);}
    for(new j=0;j<MAX_PLAYER_TD;j++)PlayerTextDrawHide(playerid,P_TD(j));
    if(aba==0){for(new j=0;j<=10;j++)PlayerTextDrawShow(playerid,P_TD(j));TextDrawSetString(G_TD(19),"IDENTIFICACAO E RESUMO FINANCEIRO");}
    else
    {
        TextDrawSetString(G_TD(19),(aba==1)?"CARREIRA E FICHA CIVIL":(aba==2)?"HABILITACAO E DETRAN":"PATRIMONIO E BENS");
        new primeiro=(aba==1)?11:(aba==2)?20:23;new ultimo=(aba==1)?19:(aba==2)?22:26;
        for(new j=primeiro;j<=ultimo;j++){PlayerTextDrawSetPos(playerid,P_TD(j),105.0,320.0+((j-primeiro)*15.0));PlayerTextDrawShow(playerid,P_TD(j));}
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
    for(new aba=0;aba<4;aba++) if(clickedid==G_TD(14+aba)){MostrarAbaFicha(playerid,aba);return 1;}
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
	format(str, sizeof(str), "Nivel / EXP: %d / %d", level, exp);
	PlayerTextDrawSetString(playerid, P_TD(2), str);
	PlayerTextDrawSetString(playerid, P_TD(3), (sexo == 2) ? ("Sexo: Feminino") : ("Sexo: Masculino"));
	format(str, sizeof(str), "Tempo de jogo: %d horas", horas);
	PlayerTextDrawSetString(playerid, P_TD(4), str);
	format(str, sizeof(str), "Estado civil: %s", (married > 0) ? (marriedto) : ("Solteiro(a)")); PlayerTextDrawSetString(playerid, P_TD(5), str);
	format(str, sizeof(str), "Celular / creditos: %d / %d", celular, creditos);
	PlayerTextDrawSetString(playerid, P_TD(6), str);
	format(str, sizeof(str), "Ultimo acesso: %s", ultimoLogin); PlayerTextDrawSetString(playerid, P_TD(7), str);
	format(str, sizeof(str), "R$ %d", dinheiroMao);
	PlayerTextDrawSetString(playerid, P_TD(8), str);
	format(str, sizeof(str), "R$ %d", dinheiroBanco);
	PlayerTextDrawSetString(playerid, P_TD(9), str);
	format(str, sizeof(str), "VIP %d (%dd) - %d Coins~n~Caixas RS: %d", vip, diaVip, coins, caixaRs);
	PlayerTextDrawSetString(playerid, P_TD(10), str);
	format(str, sizeof(str), "Organizacao / cargo: %s (Cargo: %d)", ObterNomeOrg(orgId), cargo);
	PlayerTextDrawSetString(playerid, P_TD(11), str);
	format(str, sizeof(str), "Divisao / licenca: %d (Advogado: %s)", team, (licAdv > 0) ? ("Sim") : ("Nao"));
	PlayerTextDrawSetString(playerid, P_TD(12), str);
	format(str, sizeof(str), "Emprego: %s", ObterNomeEmprego(emprego)); PlayerTextDrawSetString(playerid, P_TD(13), str);
	if(orgId > 0 && salarioOrg > 0)
	{
	format(str, sizeof(str), "Salario: R$ %d (Org: R$ %d)", salario, salarioOrg);
	}
	else
	{
	format(str, sizeof(str), "Salario base: R$ %d (Civil)", salario);
	}
	PlayerTextDrawSetString(playerid, P_TD(14), str);
	format(str, sizeof(str), "Procurado / crimes: %d / %d", procurado, crimes);
	PlayerTextDrawSetString(playerid, P_TD(15), str);
	format(str, sizeof(str), "Abates / mortes: %d / %d", kills, deaths);
	PlayerTextDrawSetString(playerid, P_TD(16), str);
	PlayerTextDrawSetString(playerid, P_TD(17), (doenca > 0) ? ("Saude: Infectado") : ("Saude: Saudavel"));
	format(str, sizeof(str), "Avisos / troca de nick: %d / %d", avisos, mudarNick);
	PlayerTextDrawSetString(playerid, P_TD(18), str);
	format(str, sizeof(str), "Titulo especial: %s", ObterTituloEspecial(arquivo)); PlayerTextDrawSetString(playerid, P_TD(19), str);
	format(str, sizeof(str), "Categorias - A(%s) B(%s) C/D(%s)",
	(motoLic > 0) ? ("Sim") : ("Nao"),
	(carLic > 0) ? ("Sim") : ("Nao"),
	(camLic > 0) ? ("Sim") : ("Nao")
	);
	PlayerTextDrawSetString(playerid, P_TD(20), str);
	format(str, sizeof(str), "Permissoes - Aerea(%s) Barco(%s) Porte(%s)",
	(flyLic > 0) ? ("Sim") : ("Nao"),
	(boatLic > 0) ? ("Sim") : ("Nao"),
	(gunLic > 0) ? ("Sim") : ("Nao")
	);
	PlayerTextDrawSetString(playerid, P_TD(21), str);
	format(str, sizeof(str), "Validade: %d dias - Pontos: %d (Multas: %d)", valCarro, pontos, multas);
	PlayerTextDrawSetString(playerid, P_TD(22), str);
	if(IsPlayerInAnyVehicle(targetid))
	{
	new vehid = GetPlayerVehicleID(targetid);
	format(str, sizeof(str), "Veiculo em uso: ID %d", vehid);
	}
	else
	{
	format(str, sizeof(str), "Veiculo em uso: nenhum");
	}
	PlayerTextDrawSetString(playerid, P_TD(23), str);
	format(str, sizeof(str), "Casa: %d | Empresa: %d | Fazenda: %d", casa, emp, faz);
	PlayerTextDrawSetString(playerid, P_TD(24), str);
	format(str, sizeof(str), "Materiais: %d | Loteria: %d", mats, lotto);
	PlayerTextDrawSetString(playerid, P_TD(25), str);
	format(str, sizeof(str), "Cofres - Mac:%d Coc:%d Cra:%d LSD:%d Mats:%d", sMac, sCoc, sCra, sLsd, sMat);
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
