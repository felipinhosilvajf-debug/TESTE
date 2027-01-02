#if defined _investimentos_included
    #endinput
#endif
#define _investimentos_included

#include <open.mp>

#pragma warning disable 217

// =========================================================================
// CONFIGURAÇÕES DO SISTEMA
// =========================================================================

#define INV_TEMPO_CICLO         1800     // 30 minutos online em segundos (30 * 60)
#define INV_MIN_VALOR           1000     // Valor mínimo para investir
#define INV_MAX_VALOR           50000000 // Valor máximo para investir

// Localização do Personagem NuInvest
#define INV_NPC_SKIN            23
#define INV_NPC_X               1129.6678
#define INV_NPC_Y               -1725.5992
#define INV_NPC_Z               13.9233
#define INV_NPC_ANG             178.6064

// Dialog exclusivo
#define DIALOG_INV_DEPOSITAR    8840

// =========================================================================
// ESTRUTURA DE DADOS DO JOGADOR
// =========================================================================

enum eInvestimento {
    invTipo,            // 0 = Nenhum | 1 = Curto Prazo (1%) | 2 = Profissional (2%)
    invCapital,         // Valor original aplicado
    invSaldoAtual,      // Capital + rendimentos acumulados
    invSegundosOnline,  // Segundos online acumulados (para a carência)
    invSegundosCiclo,   // Segundos online no ciclo atual de 30m
    invTipoEscolhido    // Auxiliar para o dialog
};
static InvInfo[MAX_PLAYERS][eInvestimento];

static Text:TD_Inv_Global[12];
static PlayerText:PTD_Inv_Player[MAX_PLAYERS][5];
static bool:InvMenuAberto[MAX_PLAYERS];
static TimerInvGlobal = -1;

static ActorNuInvest = INVALID_ACTOR_ID;
static Text3D:LabelNuInvest = Text3D:INVALID_3DTEXT_ID;

// =========================================================================
// SALVAMENTO E CARREGAMENTO POR JOGADOR (Direto em scriptfiles/)
// =========================================================================

static stock Inv_GetCaminho(playerid, dest[], len = sizeof(dest)) {
    new nome[MAX_PLAYER_NAME];
    GetPlayerName(playerid, nome, sizeof(nome));
    format(dest, len, "inv_%s.txt", nome);
}

// Escapa aspas simples para uso seguro em consultas SQLite.
static stock Inv_SQL_Escape(const source[], dest[], size)
{
    new i, j;

    while(source[i] != '\0' && j < size - 1)
    {
        if(source[i] == 39)
        {
            if(j + 2 >= size) break;

            dest[j++] = 39;
            dest[j++] = 39;
        }
        else
        {
            dest[j++] = source[i];
        }

        i++;
    }

    dest[j] = '\0';
    return 1;
}

// =========================================================================
// PERSISTENCIA SQL - BHC.db
// A tabela investimentos_pessoais e criada no OnGameModeInit principal.
// =========================================================================

stock Inv_SalvarJogador(playerid)
{
    new nome[MAX_PLAYER_NAME], nomeEsc[MAX_PLAYER_NAME * 2], query[512];
    GetPlayerName(playerid, nome, sizeof(nome));
    Inv_SQL_Escape(nome, nomeEsc, sizeof(nomeEsc));

    // Remove registros antigos/duplicados antes de salvar o estado atual
    format(query, sizeof(query), "DELETE FROM investimentos_pessoais WHERE DonoNome = '%s' COLLATE NOCASE;", nomeEsc);
    db_free_result(db_query(Conexao, query));

    format(query, sizeof(query),
        "INSERT INTO investimentos_pessoais \
        (DonoNome, Tipo, Capital, SaldoAtual, SegundosOnline, SegundosCiclo) \
        VALUES ('%s', %d, %d, %d, %d, %d);",
        nomeEsc,
        InvInfo[playerid][invTipo],
        InvInfo[playerid][invCapital],
        InvInfo[playerid][invSaldoAtual],
        InvInfo[playerid][invSegundosOnline],
        InvInfo[playerid][invSegundosCiclo]
    );
    db_free_result(db_query(Conexao, query));
    return 1;
}


stock Inv_SalvarTodos() {
    for(new playerid = 0; playerid < MAX_PLAYERS; playerid++) {
        if(IsPlayerConnected(playerid) && InvInfo[playerid][invTipo] != 0) {
            Inv_SalvarJogador(playerid);
        }
    }
    return 1;
}

static stock Inv_CarregarJogador(playerid) {
    InvInfo[playerid][invTipo] = 0;
    InvInfo[playerid][invCapital] = 0;
    InvInfo[playerid][invSaldoAtual] = 0;
    InvInfo[playerid][invSegundosOnline] = 0;
    InvInfo[playerid][invSegundosCiclo] = 0;

    new nome[MAX_PLAYER_NAME], nomeEsc[MAX_PLAYER_NAME * 2], query[256];
    GetPlayerName(playerid, nome, sizeof(nome));
    Inv_SQL_Escape(nome, nomeEsc, sizeof(nomeEsc));

    // Busca ignorando maiusculas/minusculas e priorizando o registro mais recente
    format(query, sizeof(query),
        "SELECT Tipo, Capital, SaldoAtual, SegundosOnline, SegundosCiclo \
        FROM investimentos_pessoais WHERE DonoNome = '%s' COLLATE NOCASE ORDER BY rowid DESC LIMIT 1;",
        nomeEsc
    );

    new DBResult:res = db_query(Conexao, query);
    if(res) {
        if(db_num_rows(res) > 0) {
            InvInfo[playerid][invTipo] = db_get_field_assoc_int(res, "Tipo");
            InvInfo[playerid][invCapital] = db_get_field_assoc_int(res, "Capital");
            InvInfo[playerid][invSaldoAtual] = db_get_field_assoc_int(res, "SaldoAtual");
            InvInfo[playerid][invSegundosOnline] = db_get_field_assoc_int(res, "SegundosOnline");
            InvInfo[playerid][invSegundosCiclo] = db_get_field_assoc_int(res, "SegundosCiclo");
            db_free_result(res);
            return 1;
        }
        db_free_result(res);
    }
    return 1;
}

// =========================================================================
// ATUALIZAÇÃO DOS DADOS NA TELA E RENDIMENTOS (APENAS ONLINE)
// =========================================================================

static stock AtualizarTextDrawInvestimentos(playerid) {
    new str[128];

    format(str, sizeof(str), "Conta Bancaria: ~g~R$%d", PlayerInfo[playerid][pConta]);
    PlayerTextDrawSetString(playerid, PTD_Inv_Player[playerid][0], str);

    if(InvInfo[playerid][invTipo] == 0) {
        PlayerTextDrawSetString(playerid, PTD_Inv_Player[playerid][1], "Plano Ativo: ~w~Nenhum investimento");
        PlayerTextDrawSetString(playerid, PTD_Inv_Player[playerid][2], "Investido: ~w~R$0  ~w~|  Rendimento: ~g~R$0");
        PlayerTextDrawSetString(playerid, PTD_Inv_Player[playerid][3], "Status: ~y~Escolha um plano ao lado para aplicar");
        PlayerTextDrawSetString(playerid, PTD_Inv_Player[playerid][4], "~r~BLOQUEADO");
    } else {
        new lucro = InvInfo[playerid][invSaldoAtual] - InvInfo[playerid][invCapital];
        new proxCiclo = INV_TEMPO_CICLO - InvInfo[playerid][invSegundosCiclo];
        if(proxCiclo < 0) proxCiclo = 0;

        if(InvInfo[playerid][invTipo] == 1) {
            PlayerTextDrawSetString(playerid, PTD_Inv_Player[playerid][1], "Plano Ativo: ~b~Curto Prazo (1% a cada 30m online)");
            format(str, sizeof(str), "Capital: ~w~R$%d  ~w~|  Total: ~g~R$%d (+R$%d)", InvInfo[playerid][invCapital], InvInfo[playerid][invSaldoAtual], lucro);
            PlayerTextDrawSetString(playerid, PTD_Inv_Player[playerid][2], str);

            format(str, sizeof(str), "Proximo 1%% em: ~y~%02d:%02d ~w~(Apenas online)", proxCiclo / 60, proxCiclo % 60);
            PlayerTextDrawSetString(playerid, PTD_Inv_Player[playerid][3], str);
            PlayerTextDrawSetString(playerid, PTD_Inv_Player[playerid][4], "~g~SACAR TUDO");
        } else {
            PlayerTextDrawSetString(playerid, PTD_Inv_Player[playerid][1], "Plano Ativo: ~b~Profissional NuInvest (2% / 30m online)");
            format(str, sizeof(str), "Capital: ~w~R$%d  ~w~|  Total: ~g~R$%d (+R$%d)", InvInfo[playerid][invCapital], InvInfo[playerid][invSaldoAtual], lucro);
            PlayerTextDrawSetString(playerid, PTD_Inv_Player[playerid][2], str);

            if(InvInfo[playerid][invSegundosOnline] < INV_TEMPO_CICLO) {
                new falta = INV_TEMPO_CICLO - InvInfo[playerid][invSegundosOnline];
                format(str, sizeof(str), "Carencia Profissional: ~r~Bloqueado por %02d:%02d online", falta / 60, falta % 60);
                PlayerTextDrawSetString(playerid, PTD_Inv_Player[playerid][3], str);
                PlayerTextDrawSetString(playerid, PTD_Inv_Player[playerid][4], "~r~BLOQUEADO");
            } else {
                format(str, sizeof(str), "Carencia Concluida! Proximo 2%% em: ~y~%02d:%02d", proxCiclo / 60, proxCiclo % 60);
                PlayerTextDrawSetString(playerid, PTD_Inv_Player[playerid][3], str);
                PlayerTextDrawSetString(playerid, PTD_Inv_Player[playerid][4], "~g~SACAR TUDO");
            }
        }
    }
}

// =========================================================================
// NPC DECORATIVO N U I N V E S T - INDEPENDENTE DO MENU
// =========================================================================

static stock Inv_CriarNPC() {
    ActorNuInvest = CreateActor(INV_NPC_SKIN, INV_NPC_X, INV_NPC_Y, INV_NPC_Z, INV_NPC_ANG);
    if(ActorNuInvest == INVALID_ACTOR_ID) return 0;

    SetActorVirtualWorld(ActorNuInvest, 0);
    SetActorInvulnerable(ActorNuInvest, true);
    ApplyActorAnimation(ActorNuInvest, "DEALER", "DEALER_IDLE", 4.1, true, false, false, false, 0);
    return 1;
}

static stock Inv_GarantirNPC() {
    // Se o ator foi removido, cria outro com as mesmas configuracoes.
    if(ActorNuInvest == INVALID_ACTOR_ID || !IsValidActor(ActorNuInvest)) {
        ActorNuInvest = INVALID_ACTOR_ID;
        return Inv_CriarNPC();
    }

    // Reforca mundo virtual, invulnerabilidade e posicao.
    SetActorVirtualWorld(ActorNuInvest, 0);
    SetActorInvulnerable(ActorNuInvest, true);

    new Float:ax, Float:ay, Float:az;
    GetActorPos(ActorNuInvest, ax, ay, az);

    if(floatabs(ax - INV_NPC_X) > 0.05 ||
       floatabs(ay - INV_NPC_Y) > 0.05 ||
       floatabs(az - INV_NPC_Z) > 0.05) {
        SetActorPos(ActorNuInvest, INV_NPC_X, INV_NPC_Y, INV_NPC_Z);
        SetActorFacingAngle(ActorNuInvest, INV_NPC_ANG);
        ApplyActorAnimation(ActorNuInvest, "DEALER", "DEALER_IDLE", 4.1, true, false, false, false, 0);
    }
    return 1;
}

forward Inv_TimerRendimento();
public Inv_TimerRendimento() {
    // O NPC e mantido independentemente do menu e dos investimentos.
    Inv_GarantirNPC();

    new str[144];
    for(new playerid = 0; playerid < MAX_PLAYERS; playerid++) {
        if(!IsPlayerConnected(playerid) || InvInfo[playerid][invTipo] == 0) continue;

        InvInfo[playerid][invSegundosOnline]++;
        InvInfo[playerid][invSegundosCiclo]++;

        if(InvInfo[playerid][invSegundosCiclo] >= INV_TEMPO_CICLO) {
            new Float:taxa = (InvInfo[playerid][invTipo] == 1) ? 0.01 : 0.02;
            new ganho = floatround(float(InvInfo[playerid][invSaldoAtual]) * taxa);
            if(ganho < 1) ganho = 1;

            InvInfo[playerid][invSaldoAtual] += ganho;
            InvInfo[playerid][invSegundosCiclo] = 0;
            Inv_SalvarJogador(playerid);

            format(str, sizeof(str), "{00E5FF}[Virtual Boost] {FFFFFF}Seu investimento rendeu! Novo saldo aplicado: {00FF00}R$%d", InvInfo[playerid][invSaldoAtual]);
            SendClientMessage(playerid, -1, str);
        }

        if(InvMenuAberto[playerid]) {
            AtualizarTextDrawInvestimentos(playerid);
        }
    }
    return 1;
}

// =========================================================================
// CRIAÇÃO DAS TEXTDRAWS (Fundo Cinza + Bordas Azul Ciano + Sem Sombras)
// =========================================================================

static stock Inv_CriarTextDrawsGlobais() {
    // Ocupa o ID 0 para evitar vazamento no login
    new Text:tdDummy = TextDrawCreate(0.0, 0.0, "_");
    TextDrawColor(tdDummy, 0x00000000);
    TextDrawBackgroundColor(tdDummy, 0x00000000);

    // 0: Fundo Cinza Principal
    TD_Inv_Global[0] = TextDrawCreate(150.0, 110.0, "_");
    TextDrawUseBox(TD_Inv_Global[0], 1);
    TextDrawBoxColor(TD_Inv_Global[0], 0x222222EE);
    TextDrawTextSize(TD_Inv_Global[0], 490.0, 0.0);
    TextDrawLetterSize(TD_Inv_Global[0], 0.0, 25.5);

    // 1: Borda Superior Azul Ciano
    TD_Inv_Global[1] = TextDrawCreate(150.0, 108.0, "_");
    TextDrawUseBox(TD_Inv_Global[1], 1);
    TextDrawBoxColor(TD_Inv_Global[1], 0x00E5FFFF);
    TextDrawTextSize(TD_Inv_Global[1], 490.0, 0.0);
    TextDrawLetterSize(TD_Inv_Global[1], 0.0, 0.25);

    // 2: Borda Inferior Azul Ciano
    TD_Inv_Global[2] = TextDrawCreate(150.0, 341.0, "_");
    TextDrawUseBox(TD_Inv_Global[2], 1);
    TextDrawBoxColor(TD_Inv_Global[2], 0x00E5FFFF);
    TextDrawTextSize(TD_Inv_Global[2], 490.0, 0.0);
    TextDrawLetterSize(TD_Inv_Global[2], 0.0, 0.25);

    // 3: Borda Esquerda Azul Ciano
    TD_Inv_Global[3] = TextDrawCreate(148.0, 108.0, "_");
    TextDrawUseBox(TD_Inv_Global[3], 1);
    TextDrawBoxColor(TD_Inv_Global[3], 0x00E5FFFF);
    TextDrawTextSize(TD_Inv_Global[3], 150.0, 0.0);
    TextDrawLetterSize(TD_Inv_Global[3], 0.0, 26.0);

    // 4: Borda Direita Azul Ciano
    TD_Inv_Global[4] = TextDrawCreate(490.0, 108.0, "_");
    TextDrawUseBox(TD_Inv_Global[4], 1);
    TextDrawBoxColor(TD_Inv_Global[4], 0x00E5FFFF);
    TextDrawTextSize(TD_Inv_Global[4], 492.0, 0.0);
    TextDrawLetterSize(TD_Inv_Global[4], 0.0, 26.0);

    // 5: Título Principal
    TD_Inv_Global[5] = TextDrawCreate(320.0, 116.0, "INVESTIMENTOS VIRTUAL BOOST");
    TextDrawAlignment(TD_Inv_Global[5], 2);
    TextDrawFont(TD_Inv_Global[5], 2);
    TextDrawLetterSize(TD_Inv_Global[5], 0.34, 1.35);
    TextDrawColor(TD_Inv_Global[5], 0x00E5FFFF);
    TextDrawSetShadow(TD_Inv_Global[5], 0);
    TextDrawSetOutline(TD_Inv_Global[5], 0);

    // 6: Observação NuInvest
    TD_Inv_Global[6] = TextDrawCreate(320.0, 136.0, "Nao deixe seu dinheiro parado, o ~b~NuInvest ~w~faz seu dinheiro render~n~ate ~g~2% ~w~(Profissional) e ~g~1% ~w~no investimento normal a cada 30m.");
    TextDrawAlignment(TD_Inv_Global[6], 2);
    TextDrawFont(TD_Inv_Global[6], 1);
    TextDrawLetterSize(TD_Inv_Global[6], 0.22, 0.95);
    TextDrawColor(TD_Inv_Global[6], 0xDDDDDDFF);
    TextDrawSetShadow(TD_Inv_Global[6], 0);
    TextDrawSetOutline(TD_Inv_Global[6], 0);

    // 7: Linha Divisória Ciano
    TD_Inv_Global[7] = TextDrawCreate(158.0, 162.0, "_");
    TextDrawUseBox(TD_Inv_Global[7], 1);
    TextDrawBoxColor(TD_Inv_Global[7], 0x00E5FF66);
    TextDrawTextSize(TD_Inv_Global[7], 482.0, 0.0);
    TextDrawLetterSize(TD_Inv_Global[7], 0.0, 0.1);

    // 8: Botão 1 - Investimento Curto Prazo
    TD_Inv_Global[8] = TextDrawCreate(235.0, 174.0, "~b~CURTO PRAZO - 1%~n~~w~Saque livre a qualquer hora");
    TextDrawAlignment(TD_Inv_Global[8], 2);
    TextDrawFont(TD_Inv_Global[8], 1);
    TextDrawLetterSize(TD_Inv_Global[8], 0.22, 1.0);
    TextDrawUseBox(TD_Inv_Global[8], 1);
    TextDrawBoxColor(TD_Inv_Global[8], 0x333333FF);
    TextDrawTextSize(TD_Inv_Global[8], 22.0, 145.0);
    TextDrawSetShadow(TD_Inv_Global[8], 0);
    TextDrawSetOutline(TD_Inv_Global[8], 0);
    TextDrawSetSelectable(TD_Inv_Global[8], 1);

    // 9: Botão 2 - Investimento Profissional
    TD_Inv_Global[9] = TextDrawCreate(405.0, 174.0, "~b~PROFISSIONAL - 2%~n~~w~Trava de 30m | Rende 2%");
    TextDrawAlignment(TD_Inv_Global[9], 2);
    TextDrawFont(TD_Inv_Global[9], 1);
    TextDrawLetterSize(TD_Inv_Global[9], 0.22, 1.0);
    TextDrawUseBox(TD_Inv_Global[9], 1);
    TextDrawBoxColor(TD_Inv_Global[9], 0x333333FF);
    TextDrawTextSize(TD_Inv_Global[9], 22.0, 145.0);
    TextDrawSetShadow(TD_Inv_Global[9], 0);
    TextDrawSetOutline(TD_Inv_Global[9], 0);
    TextDrawSetSelectable(TD_Inv_Global[9], 1);

    // 10: Caixa de Status do Investimento Atual
    TD_Inv_Global[10] = TextDrawCreate(160.0, 212.0, "_");
    TextDrawUseBox(TD_Inv_Global[10], 1);
    TextDrawBoxColor(TD_Inv_Global[10], 0x181818EE);
    TextDrawTextSize(TD_Inv_Global[10], 480.0, 0.0);
    TextDrawLetterSize(TD_Inv_Global[10], 0.0, 9.2);

    // 11: Botão Fechar
    TD_Inv_Global[11] = TextDrawCreate(455.0, 315.0, "~r~FECHAR");
    TextDrawAlignment(TD_Inv_Global[11], 2);
    TextDrawFont(TD_Inv_Global[11], 2);
    TextDrawLetterSize(TD_Inv_Global[11], 0.24, 1.1);
    TextDrawUseBox(TD_Inv_Global[11], 1);
    TextDrawBoxColor(TD_Inv_Global[11], 0x331111FF);
    TextDrawTextSize(TD_Inv_Global[11], 14.0, 55.0);
    TextDrawSetShadow(TD_Inv_Global[11], 0);
    TextDrawSetOutline(TD_Inv_Global[11], 0);
    TextDrawSetSelectable(TD_Inv_Global[11], 1);
}

static stock Inv_CriarPlayerTextDraws(playerid) {
    PTD_Inv_Player[playerid][0] = CreatePlayerTextDraw(playerid, 168.0, 218.0, "Conta Bancaria: ~g~R$0");
		PlayerTextDrawFont(playerid, PTD_Inv_Player[playerid][0], 1);
		PlayerTextDrawLetterSize(playerid, PTD_Inv_Player[playerid][0], 0.24, 1.1);
		PlayerTextDrawColor(playerid, PTD_Inv_Player[playerid][0], 0xFFFFFFFF);
		PlayerTextDrawSetShadow(playerid, PTD_Inv_Player[playerid][0], 0);
		PlayerTextDrawSetOutline(playerid, PTD_Inv_Player[playerid][0], 0);
		PTD_Inv_Player[playerid][1] = CreatePlayerTextDraw(playerid, 168.0, 236.0, "Plano Ativo: ~w~Nenhum");
		PlayerTextDrawFont(playerid, PTD_Inv_Player[playerid][1], 1);
		PlayerTextDrawLetterSize(playerid, PTD_Inv_Player[playerid][1], 0.24, 1.1);
		PlayerTextDrawColor(playerid, PTD_Inv_Player[playerid][1], 0xFFFFFFFF);
		PlayerTextDrawSetShadow(playerid, PTD_Inv_Player[playerid][1], 0);
		PlayerTextDrawSetOutline(playerid, PTD_Inv_Player[playerid][1], 0);
		PTD_Inv_Player[playerid][2] = CreatePlayerTextDraw(playerid, 168.0, 254.0, "Investido: ~w~R$0");
		PlayerTextDrawFont(playerid, PTD_Inv_Player[playerid][2], 1);
		PlayerTextDrawLetterSize(playerid, PTD_Inv_Player[playerid][2], 0.24, 1.1);
		PlayerTextDrawColor(playerid, PTD_Inv_Player[playerid][2], 0xFFFFFFFF);
		PlayerTextDrawSetShadow(playerid, PTD_Inv_Player[playerid][2], 0);
		PlayerTextDrawSetOutline(playerid, PTD_Inv_Player[playerid][2], 0);
		PTD_Inv_Player[playerid][3] = CreatePlayerTextDraw(playerid, 168.0, 272.0, "Status: ~y~Aguardando aplicacao");
		PlayerTextDrawFont(playerid, PTD_Inv_Player[playerid][3], 1);
		PlayerTextDrawLetterSize(playerid, PTD_Inv_Player[playerid][3], 0.23, 1.05);
		PlayerTextDrawColor(playerid, PTD_Inv_Player[playerid][3], 0xFFFFFFFF);
		PlayerTextDrawSetShadow(playerid, PTD_Inv_Player[playerid][3], 0);
		PlayerTextDrawSetOutline(playerid, PTD_Inv_Player[playerid][3], 0);
		PTD_Inv_Player[playerid][4] = CreatePlayerTextDraw(playerid, 235.0, 315.0, "~r~BLOQUEADO");
		PlayerTextDrawAlignment(playerid, PTD_Inv_Player[playerid][4], 2);
		PlayerTextDrawFont(playerid, PTD_Inv_Player[playerid][4], 2);
		PlayerTextDrawLetterSize(playerid, PTD_Inv_Player[playerid][4], 0.24, 1.1);
		PlayerTextDrawUseBox(playerid, PTD_Inv_Player[playerid][4], 1);
		PlayerTextDrawBoxColor(playerid, PTD_Inv_Player[playerid][4], 0x2B2B2BFF);
		PlayerTextDrawTextSize(playerid, PTD_Inv_Player[playerid][4], 14.0, 120.0);
		PlayerTextDrawSetShadow(playerid, PTD_Inv_Player[playerid][4], 0);
		PlayerTextDrawSetOutline(playerid, PTD_Inv_Player[playerid][4], 0);
		PlayerTextDrawSetSelectable(playerid, PTD_Inv_Player[playerid][4], 1);
		for(new i = 0; i < 5; i++) 
		{
		PlayerTextDrawHide(playerid, PTD_Inv_Player[playerid][i]);
		}
}
stock AbrirMenuInvestimentos(playerid) {
    if(InvMenuAberto[playerid]) return 1;

    InvMenuAberto[playerid] = true;

    for(new i = 0; i < sizeof(TD_Inv_Global); i++) {
        TextDrawShowForPlayer(playerid, TD_Inv_Global[i]);
    }

    AtualizarTextDrawInvestimentos(playerid);

    for(new i = 0; i < 5; i++) {
        PlayerTextDrawShow(playerid, PTD_Inv_Player[playerid][i]);
    }

    SelectTextDraw(playerid, 0x00E5FFFF);
    return 1;
}

stock FecharMenuInvestimentos(playerid) {
    if(!InvMenuAberto[playerid]) return 1;
    InvMenuAberto[playerid] = false;

    for(new i = 0; i < sizeof(TD_Inv_Global); i++) {
        TextDrawHideForPlayer(playerid, TD_Inv_Global[i]);
    }
    for(new i = 0; i < 5; i++) {
        PlayerTextDrawHide(playerid, PTD_Inv_Player[playerid][i]);
    }

    CancelSelectTextDraw(playerid);
    return 1;
}

// =========================================================================
// CLIQUES, DIALOGS E CALLBACKS (open.mp)
// =========================================================================

public OnPlayerClickTextDraw(playerid, Text:clickedid) {
    if(InvMenuAberto[playerid]) {
        if(clickedid == Text:INVALID_TEXT_DRAW || clickedid == TD_Inv_Global[11]) {
            FecharMenuInvestimentos(playerid);
            return 1;
        }

        if(clickedid == TD_Inv_Global[8] || clickedid == TD_Inv_Global[9]) {
            new tipoClicado = (clickedid == TD_Inv_Global[8]) ? 1 : 2;

            if(InvInfo[playerid][invTipo] != 0) {
                SendClientMessage(playerid, 0xFF4444FF, "[Virtual Boost] Voce ja possui um investimento ativo! Resgate-o antes de iniciar outro.");
                return 1;
            }

            InvInfo[playerid][invTipoEscolhido] = tipoClicado;
            new titulo[64], info[320];

            if(tipoClicado == 1) {
                format(titulo, sizeof(titulo), "{00E5FF}Virtual Boost - Curto Prazo (1%%)");
                format(info, sizeof(info), "{FFFFFF}Saldo disponivel no Banco: {00FF00}R$%d\n\n{FFFFFF}Rendimento: {00FF00}1%% a cada 30 minutos online{FFFFFF}.\nSaque livre a qualquer momento (se sacar antes de 30m, recebe apenas o valor investido).\n\nDigite o valor que deseja investir abaixo:", PlayerInfo[playerid][pConta]);
            } else {
                format(titulo, sizeof(titulo), "{00E5FF}NuInvest - Profissional (2%%)");
                format(info, sizeof(info), "{FFFFFF}Saldo disponivel no Banco: {00FF00}R$%d\n\n{FFFFFF}Rendimento: {00FF00}2%% a cada 30 minutos online{FFFFFF}.\n{FF4444}Atencao: {FFFFFF}O dinheiro fica bloqueado nos primeiros 30 minutos online.\nDigite o valor que deseja investir abaixo:", PlayerInfo[playerid][pConta]);
            }

            ShowPlayerDialog(playerid, DIALOG_INV_DEPOSITAR, DIALOG_STYLE_INPUT, titulo, info, "Investir", "Voltar");
            return 1;
        }
    }

    #if defined Inv_OnPlayerClickTextDraw
        return Inv_OnPlayerClickTextDraw(playerid, clickedid);
    #else
        return 0;
    #endif
}
#if defined _ALS_OnPlayerClickTextDraw
    #undef OnPlayerClickTextDraw
#else
    #define _ALS_OnPlayerClickTextDraw
#endif
#define OnPlayerClickTextDraw Inv_OnPlayerClickTextDraw
#if defined Inv_OnPlayerClickTextDraw
    forward Inv_OnPlayerClickTextDraw(playerid, Text:clickedid);
#endif

public OnPlayerClickPlayerTextDraw(playerid, PlayerText:playertextid) {
    if(InvMenuAberto[playerid] && playertextid == PTD_Inv_Player[playerid][4]) {
        if(InvInfo[playerid][invTipo] == 0) {
            SendClientMessage(playerid, 0xFF4444FF, "[Virtual Boost] Voce nao possui nenhum investimento ativo.");
            return 1;
        }

        // Verifica carência de 30 minutos online do Investimento Profissional (Tipo 2)
        if(InvInfo[playerid][invTipo] == 2 && InvInfo[playerid][invSegundosOnline] < INV_TEMPO_CICLO) {
            new falta = INV_TEMPO_CICLO - InvInfo[playerid][invSegundosOnline];
            new msg[128];
            format(msg, sizeof(msg), "{FF4444}[NuInvest] {FFFFFF}Saque bloqueado! Aguarde {FFFF00}%02d:%02d online {FFFFFF}para concluir os 30 minutos obrigatorios.", falta / 60, falta % 60);
            SendClientMessage(playerid, -1, msg);
            return 1;
        }

        new totalResgate = InvInfo[playerid][invSaldoAtual];
        new lucro = totalResgate - InvInfo[playerid][invCapital];

        PlayerInfo[playerid][pConta] += totalResgate;

        new msg[144];
        if(lucro > 0) {
            format(msg, sizeof(msg), "{00E5FF}[Virtual Boost] {FFFFFF}Resgate concluido! Voce recebeu {00FF00}R$%d {FFFFFF}(Lucro: +R$%d) na sua conta bancaria.", totalResgate, lucro);
        } else {
            format(msg, sizeof(msg), "{00E5FF}[Virtual Boost] {FFFFFF}Voce sacou {FFFF00}R$%d {FFFFFF}antes de completar 30 minutos (sem rendimentos).", totalResgate);
        }
        SendClientMessage(playerid, -1, msg);

        InvInfo[playerid][invTipo] = 0;
        InvInfo[playerid][invCapital] = 0;
        InvInfo[playerid][invSaldoAtual] = 0;
        InvInfo[playerid][invSegundosOnline] = 0;
        InvInfo[playerid][invSegundosCiclo] = 0;
        Inv_SalvarJogador(playerid);

        AtualizarTextDrawInvestimentos(playerid);
        return 1;
    }

    #if defined Inv_OnPlayerClickPlayerTextDraw
        return Inv_OnPlayerClickPlayerTextDraw(playerid, playertextid);
    #else
        return 0;
    #endif
}
#if defined _ALS_OnPlayerClickPlayerTextDraw
    #undef OnPlayerClickPlayerTextDraw
#else
    #define _ALS_OnPlayerClickPlayerTextDraw
#endif
#define OnPlayerClickPlayerTextDraw Inv_OnPlayerClickPlayerTextDraw
#if defined Inv_OnPlayerClickPlayerTextDraw
    forward Inv_OnPlayerClickPlayerTextDraw(playerid, PlayerText:playertextid);
#endif

public OnDialogResponse(playerid, dialogid, response, listitem, inputtext[]) {
    if(dialogid == DIALOG_INV_DEPOSITAR) {
        if(!response) return 1;

        new valor = strval(inputtext);
        if(valor < INV_MIN_VALOR || valor > INV_MAX_VALOR) {
            new msg[128];
            format(msg, sizeof(msg), "{FF4444}[Virtual Boost] {FFFFFF}Digite um valor valido entre R$%d e R$%d.", INV_MIN_VALOR, INV_MAX_VALOR);
            SendClientMessage(playerid, -1, msg);
            return 1;
        }

        if(valor > PlayerInfo[playerid][pConta]) {
            SendClientMessage(playerid, 0xFF4444FF, "[Virtual Boost] Voce nao possui esse saldo na sua conta bancaria!");
            return 1;
        }

        new tipo = InvInfo[playerid][invTipoEscolhido];

        PlayerInfo[playerid][pConta] -= valor;
        InvInfo[playerid][invTipo] = tipo;
        InvInfo[playerid][invCapital] = valor;
        InvInfo[playerid][invSaldoAtual] = valor;
        InvInfo[playerid][invSegundosOnline] = 0;
        InvInfo[playerid][invSegundosCiclo] = 0;

        Inv_SalvarJogador(playerid);
        AtualizarTextDrawInvestimentos(playerid);

        new msg[144];
        format(msg, sizeof(msg), "{00E5FF}[Virtual Boost] {FFFFFF}Aplicacao de {00FF00}R$%d {FFFFFF}realizada com sucesso no plano %s!", valor, (tipo == 1) ? ("Curto Prazo (1%)") : ("Profissional NuInvest (2%)"));
        SendClientMessage(playerid, -1, msg);
        return 1;
    }

    #if defined Inv_OnDialogResponse
        return Inv_OnDialogResponse(playerid, dialogid, response, listitem, inputtext);
    #else
        return 0;
    #endif
}
#if defined _ALS_OnDialogResponse
    #undef OnDialogResponse
#else
    #define _ALS_OnDialogResponse
#endif
#define OnDialogResponse Inv_OnDialogResponse
#if defined Inv_OnDialogResponse
    forward Inv_OnDialogResponse(playerid, dialogid, response, listitem, inputtext[]);
#endif

public OnPlayerKeyStateChange(playerid, KEY:newkeys, KEY:oldkeys) {
    if((newkeys & KEY_SECONDARY_ATTACK) && !(oldkeys & KEY_SECONDARY_ATTACK) && GetPlayerState(playerid) == PLAYER_STATE_ONFOOT) {
        if(IsPlayerInRangeOfPoint(playerid, 2.5, INV_NPC_X, INV_NPC_Y, INV_NPC_Z)) {
            if(!InvMenuAberto[playerid]) {
                AbrirMenuInvestimentos(playerid);
                return 1;
            }
        }
    }

    #if defined Inv_OnPlayerKeyStateChange
        return Inv_OnPlayerKeyStateChange(playerid, newkeys, oldkeys);
    #else
        return 1;
    #endif
}
#if defined _ALS_OnPlayerKeyStateChange
    #undef OnPlayerKeyStateChange
#else
    #define _ALS_OnPlayerKeyStateChange
#endif
#define OnPlayerKeyStateChange Inv_OnPlayerKeyStateChange
#if defined Inv_OnPlayerKeyStateChange
    forward Inv_OnPlayerKeyStateChange(playerid, KEY:newkeys, KEY:oldkeys);
#endif

public OnPlayerConnect(playerid) {
    InvMenuAberto[playerid] = false;
    Inv_CarregarJogador(playerid);
    Inv_CriarPlayerTextDraws(playerid);

    for(new i = 0; i < sizeof(TD_Inv_Global); i++) {
        TextDrawHideForPlayer(playerid, TD_Inv_Global[i]);
    }

    #if defined Inv_OnPlayerConnect
        return Inv_OnPlayerConnect(playerid);
    #else
        return 1;
    #endif
}
#if defined _ALS_OnPlayerConnect
    #undef OnPlayerConnect
#else
    #define _ALS_OnPlayerConnect
#endif
#define OnPlayerConnect Inv_OnPlayerConnect
#if defined Inv_OnPlayerConnect
    forward Inv_OnPlayerConnect(playerid);
#endif

public OnPlayerDisconnect(playerid, reason) {
    if(InvInfo[playerid][invTipo] != 0) {
        Inv_SalvarJogador(playerid);
    }
    InvMenuAberto[playerid] = false;

    #if defined Inv_OnPlayerDisconnect
        return Inv_OnPlayerDisconnect(playerid, reason);
    #else
        return 1;
    #endif
}
#if defined _ALS_OnPlayerDisconnect
#undef OnPlayerDisconnect
#else
#define _ALS_OnPlayerDisconnect
#endif
#define OnPlayerDisconnect Inv_OnPlayerDisconnect
#if defined Inv_OnPlayerDisconnect
forward Inv_OnPlayerDisconnect(playerid, reason);
#endif
public OnGameModeInit() {
Inv_CriarTextDrawsGlobais();
TimerInvGlobal = SetTimer("Inv_TimerRendimento", 1000, true);
Inv_CriarNPC();
LabelNuInvest = Create3DTextLabel("{00E5FF}[ Nu Investe ]\n{FFFFFF}Pressione {FFFF00}F", 0xFFFFFFFF, INV_NPC_X, INV_NPC_Y, INV_NPC_Z + 1.1, 15.0, 0, true);
#if defined Inv_OnGameModeInit
return Inv_OnGameModeInit();
#else
return 1;
#endif
}
#if defined _ALS_OnGameModeInit
#undef OnGameModeInit
#else
#define _ALS_OnGameModeInit
#endif
#define OnGameModeInit Inv_OnGameModeInit
#if defined Inv_OnGameModeInit
forward Inv_OnGameModeInit();
#endif
public OnGameModeExit() {
// Persiste o estado de todos os jogadores antes do encerramento do modo.
for(new playerid = 0; playerid < MAX_PLAYERS; playerid++) {
    if(IsPlayerConnected(playerid) && InvInfo[playerid][invTipo] != 0) {
        Inv_SalvarJogador(playerid);
    }
}
if(TimerInvGlobal != -1) KillTimer(TimerInvGlobal);
if(ActorNuInvest != INVALID_ACTOR_ID) {
DestroyActor(ActorNuInvest);
ActorNuInvest = INVALID_ACTOR_ID;
}
if(LabelNuInvest != Text3D:INVALID_3DTEXT_ID) {
Delete3DTextLabel(LabelNuInvest);
LabelNuInvest = Text3D:INVALID_3DTEXT_ID;
}
for(new i = 0; i < sizeof(TD_Inv_Global); i++) {
TextDrawDestroy(TD_Inv_Global[i]);
}
#if defined Inv_OnGameModeExit
return Inv_OnGameModeExit();
#else
return 1;
#endif
}
#if defined _ALS_OnGameModeExit
#undef OnGameModeExit
#else
#define _ALS_OnGameModeExit
#endif
#define OnGameModeExit Inv_OnGameModeExit
#if defined Inv_OnGameModeExit
forward Inv_OnGameModeExit();
#endif
#pragma warning enable 217
