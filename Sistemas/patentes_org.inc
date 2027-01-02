/*
    Include: Sistema de Patentes, Hierarquia e Painel Visual TextDraw (COMPLETO)
*/

#if defined _patentes_org_included
    #endinput
#endif
#define _patentes_org_included

#define HIERARQUIA_POLICIAL     (1)
#define HIERARQUIA_CRIME        (2)
#define HIERARQUIA_CIVIL        (3)

#define PO_MAX_BG               (5)
#define PO_MAX_BTN              (8)
#define PO_MAX_NOME_BTN         (24)

#define BG_FUNDO                (0)
#define BG_HEADER               (1)
#define BG_SUBTITULO            (2)
#define BG_RESUMO               (3)
#define BG_FECHAR               (4)

static
    Text:OrgPainelBG[PO_MAX_BG],
    Text:OrgPainelBtn[PO_MAX_BTN],
    PlayerText:OrgPainelTituloTD[MAX_PLAYERS],
    PlayerText:OrgPainelInfoTD[MAX_PLAYERS],
    bool:OrgPainelAberto[MAX_PLAYERS],
    bool:OrgPainelCriado = false;

// ============================================================================
// 1. TABELA DE PATENTES E HIERARQUIA
// ============================================================================

stock GetTipoHierarquiaOrg(orgid)
{
    switch(orgid)
    {
        // Corporações Policiais / Militares (Ajuste os IDs conforme suas ORGs)
        case 1, 2, 3, 14, 16, 17, 25: 
            return HIERARQUIA_POLICIAL;

        // Orgs Legais / Governo / Médicos / Repórteres / Taxistas / Mecânicos
        case 4, 7, 8, 9, 10, 11, 20: 
            return HIERARQUIA_CIVIL;

        // Gangs, Máfias, Facções
        default: 
            return HIERARQUIA_CRIME;
    }
    return HIERARQUIA_CIVIL;
}

stock GetNomePatenteVaga(orgid, vagaSlot, destino[], tamanho = sizeof(destino))
{
    new tipo = GetTipoHierarquiaOrg(orgid);

    if(tipo == HIERARQUIA_POLICIAL)
    {
        switch(vagaSlot)
        {
            case 0:         format(destino, tamanho, "Coronel");
            case 1:         format(destino, tamanho, "Tenente-Coronel");
            case 2..3:      format(destino, tamanho, "Major");
            case 4..5:      format(destino, tamanho, "Capitao");
            case 6..7:      format(destino, tamanho, "1o Tenente");
            case 8..9:      format(destino, tamanho, "2o Tenente");
            case 10..11:    format(destino, tamanho, "Aspirante a Oficial");
            case 12..13:    format(destino, tamanho, "Subtenente");
            case 14..16:    format(destino, tamanho, "1o Sargento");
            case 17..19:    format(destino, tamanho, "2o Sargento");
            case 20..23:    format(destino, tamanho, "3o Sargento");
            case 24..29:    format(destino, tamanho, "Cabo");
            default:        format(destino, tamanho, "Soldado");
        }
    }
    else if(tipo == HIERARQUIA_CRIME)
    {
        switch(vagaSlot)
        {
            case 0:         format(destino, tamanho, "Chefe / Don");
            case 1:         format(destino, tamanho, "Sub-Chefe");
            case 2..3:      format(destino, tamanho, "Conselheiro");
            case 4..6:      format(destino, tamanho, "Gerente Geral");
            case 7..10:     format(destino, tamanho, "Gerente de Boca");
            case 11..16:    format(destino, tamanho, "Frente / Elite");
            case 17..25:    format(destino, tamanho, "Soldado");
            default:        format(destino, tamanho, "Aviaozinho");
        }
    }
    else
    {
        switch(vagaSlot)
        {
            case 0:         format(destino, tamanho, "Diretor Geral");
            case 1:         format(destino, tamanho, "Vice-Diretor");
            case 2..4:      format(destino, tamanho, "Coordenador");
            case 5..9:      format(destino, tamanho, "Supervisor");
            case 10..18:    format(destino, tamanho, "Especialista");
            case 19..29:    format(destino, tamanho, "Tecnico");
            default:        format(destino, tamanho, "Estagiario");
        }
    }
    return 1;
}

stock GetOcupanteVagaMembro(orgid, membroIndex, destino[], tamanho = sizeof(destino))
{
    switch(membroIndex)
    {
        case 1: format(destino, tamanho, "%s", InfoOrg[orgid][Membro1]);
        case 2: format(destino, tamanho, "%s", InfoOrg[orgid][Membro2]);
        case 3: format(destino, tamanho, "%s", InfoOrg[orgid][Membro3]);
        case 4: format(destino, tamanho, "%s", InfoOrg[orgid][Membro4]);
        case 5: format(destino, tamanho, "%s", InfoOrg[orgid][Membro5]);
        case 6: format(destino, tamanho, "%s", InfoOrg[orgid][Membro6]);
        case 7: format(destino, tamanho, "%s", InfoOrg[orgid][Membro7]);
        case 8: format(destino, tamanho, "%s", InfoOrg[orgid][Membro8]);
        case 9: format(destino, tamanho, "%s", InfoOrg[orgid][Membro9]);
        case 10: format(destino, tamanho, "%s", InfoOrg[orgid][Membro10]);
        case 11: format(destino, tamanho, "%s", InfoOrg[orgid][Membro11]);
        case 12: format(destino, tamanho, "%s", InfoOrg[orgid][Membro12]);
        case 13: format(destino, tamanho, "%s", InfoOrg[orgid][Membro13]);
        case 14: format(destino, tamanho, "%s", InfoOrg[orgid][Membro14]);
        case 15: format(destino, tamanho, "%s", InfoOrg[orgid][Membro15]);
        case 16: format(destino, tamanho, "%s", InfoOrg[orgid][Membro16]);
        case 17: format(destino, tamanho, "%s", InfoOrg[orgid][Membro17]);
        case 18: format(destino, tamanho, "%s", InfoOrg[orgid][Membro18]);
        case 19: format(destino, tamanho, "%s", InfoOrg[orgid][Membro19]);
        case 20: format(destino, tamanho, "%s", InfoOrg[orgid][Membro20]);
        case 21: format(destino, tamanho, "%s", InfoOrg[orgid][Membro21]);
        case 22: format(destino, tamanho, "%s", InfoOrg[orgid][Membro22]);
        case 23: format(destino, tamanho, "%s", InfoOrg[orgid][Membro23]);
        case 24: format(destino, tamanho, "%s", InfoOrg[orgid][Membro24]);
        case 25: format(destino, tamanho, "%s", InfoOrg[orgid][Membro25]);
        case 26: format(destino, tamanho, "%s", InfoOrg[orgid][Membro26]);
        case 27: format(destino, tamanho, "%s", InfoOrg[orgid][Membro27]);
        case 28: format(destino, tamanho, "%s", InfoOrg[orgid][Membro28]);
        case 29: format(destino, tamanho, "%s", InfoOrg[orgid][Membro29]);
        case 30: format(destino, tamanho, "%s", InfoOrg[orgid][Membro30]);
        case 31: format(destino, tamanho, "%s", InfoOrg[orgid][Membro31]);
        case 32: format(destino, tamanho, "%s", InfoOrg[orgid][Membro32]);
        case 33: format(destino, tamanho, "%s", InfoOrg[orgid][Membro33]);
        case 34: format(destino, tamanho, "%s", InfoOrg[orgid][Membro34]);
        case 35: format(destino, tamanho, "%s", InfoOrg[orgid][Membro35]);
        case 36: format(destino, tamanho, "%s", InfoOrg[orgid][Membro36]);
        case 37: format(destino, tamanho, "%s", InfoOrg[orgid][Membro37]);
        case 38: format(destino, tamanho, "%s", InfoOrg[orgid][Membro38]);
        case 39: format(destino, tamanho, "%s", InfoOrg[orgid][Membro39]);
        case 40: format(destino, tamanho, "%s", InfoOrg[orgid][Membro40]);
    }
    return 1;
}

stock GetSlotJogadorNaOrg(playerid, orgid)
{
    new pName[MAX_PLAYER_NAME], ocupante[MAX_PLAYER_NAME];
    GetPlayerName(playerid, pName, sizeof(pName));

    if(!strcmp(InfoOrg[orgid][Lider], pName, true)) return 0;
    if(!strcmp(InfoOrg[orgid][SubLider], pName, true)) return 1;

    for(new m = 1; m <= 40; m++)
    {
        GetOcupanteVagaMembro(orgid, m, ocupante, sizeof(ocupante));
        if(!strcmp(ocupante, pName, true)) return m + 1;
    }
    return -1;
}

stock GetStatusOcupanteOrg(const nome[], statusStr[], tamanho = sizeof(statusStr))
{
    if(!strcmp(nome, "Ninguem", true) || strlen(nome) < 2)
    {
        format(statusStr, tamanho, "{777777}Vaga Livre");
        return 0;
    }

    new pName[MAX_PLAYER_NAME];
    for(new i = 0; i < MAX_PLAYERS; i++)
    {
        if(IsPlayerConnected(i))
        {
            GetPlayerName(i, pName, sizeof(pName));
            if(!strcmp(pName, nome, true))
            {
                format(statusStr, tamanho, "{2ECC71}Online (ID %d)", i);
                return 1;
            }
        }
    }
    format(statusStr, tamanho, "{E74C3C}Offline");
    return 0;
}

stock FormatarListaMembrosPatente(orgid, buffer[], tamanho = sizeof(buffer), bool:incluirLideres = true)
{
    format(buffer, tamanho, "");
    new patente[MAX_PLAYER_NAME + 16];
    new ocupante[MAX_PLAYER_NAME + 8];
    new status[MAX_PLAYER_NAME + 16];
    new linha[MAX_PLAYER_NAME * 3 + 32];

    strcat(buffer, "Vaga\tPatente\tJogador\tStatus\n", tamanho);

    if(incluirLideres)
    {
        GetNomePatenteVaga(orgid, 0, patente, sizeof(patente));
        GetStatusOcupanteOrg(InfoOrg[orgid][Lider], status, sizeof(status));
        format(linha, sizeof(linha), "{FFD700}Lider\t%s\t%s\t%s\n", patente, InfoOrg[orgid][Lider], status);
        strcat(buffer, linha, tamanho);

        GetNomePatenteVaga(orgid, 1, patente, sizeof(patente));
        GetStatusOcupanteOrg(InfoOrg[orgid][SubLider], status, sizeof(status));
        format(linha, sizeof(linha), "{00BFFF}Sub\t%s\t%s\t%s\n", patente, InfoOrg[orgid][SubLider], status);
        strcat(buffer, linha, tamanho);
    }

    for(new m = 1; m <= 40; m++)
    {
        GetNomePatenteVaga(orgid, m + 1, patente, sizeof(patente));
        GetOcupanteVagaMembro(orgid, m, ocupante, sizeof(ocupante));
        
        if(strlen(ocupante) < 2) format(ocupante, sizeof(ocupante), "Ninguem");
        GetStatusOcupanteOrg(ocupante, status, sizeof(status));

        format(linha, sizeof(linha), "#%02d\t{87CEFA}%s\t%s\t%s\n", m, patente, ocupante, status);
        strcat(buffer, linha, tamanho);
    }
    return 1;
}

// Retorna o valor exato do salário do jogador baseado na vaga/patente dele
stock GetSalarioPatenteJogador(playerid, orgid)
{
    if(orgid <= 0 || orgid >= MAX_ORGS) return 0;

    new slot = GetSlotJogadorNaOrg(playerid, orgid);
    if(slot == -1) slot = 41;

    new tipo = GetTipoHierarquiaOrg(orgid);

    if(tipo == HIERARQUIA_POLICIAL)
    {
        switch(slot)
        {
            case 0:         return 15000;
            case 1:         return 13500;
            case 2..3:      return 12000;
            case 4..5:      return 10500;
            case 6..7:      return 9200;
            case 8..9:      return 8500;
            case 10..11:    return 7800;
            case 12..13:    return 7000;
            case 14..16:    return 6200;
            case 17..19:    return 5600;
            case 20..23:    return 5000;
            case 24..29:    return 4200;
            default:        return 3500;
        }
    }
    else if(tipo == HIERARQUIA_CRIME)
    {
        switch(slot)
        {
            case 0:         return 12000;
            case 1:         return 10000;
            case 2..3:      return 8500;
            case 4..6:      return 7500;
            case 7..10:     return 6500;
            case 11..16:    return 5000;
            case 17..25:    return 3800;
            default:        return 2500;
        }
    }
    else
    {
        switch(slot)
        {
            case 0:         return 14000;
            case 1:         return 12000;
            case 2..4:      return 10000;
            case 5..9:      return 8500;
            case 10..18:    return 7000;
            case 19..29:    return 5500;
            default:        return 4000;
        }
    }
    return 0;
}


// Formata uma tabela visual com todas as patentes e seus respectivos salários atuais
#define PO_BUFFER_SALARIOS (1024)

stock MostrarTabelaSalariosOrg(playerid, orgid)
{
    new buffer[PO_BUFFER_SALARIOS];
    new tipo = GetTipoHierarquiaOrg(orgid);

    if(tipo == HIERARQUIA_POLICIAL)
    {
        format(buffer, sizeof(buffer),
            "{FFD700}Patente Militar\t{FFD700}Salario Fixo (Hora)\n\
            {FFD700}Coronel (Lider)\t{2ECC71}R$ 15.000\n\
            {00BFFF}Tenente-Coronel (Sub)\t{2ECC71}R$ 13.500\n\
            {87CEFA}Major\t{2ECC71}R$ 12.000\n\
            {87CEFA}Capitao\t{2ECC71}R$ 10.500\n\
            {FFFFFF}1o Tenente / 2o Tenente\t{2ECC71}R$ 9.200 / R$ 8.500\n\
            {FFFFFF}Aspirante / Subtenente\t{2ECC71}R$ 7.800 / R$ 7.000\n\
            {CCCCCC}1o, 2o e 3o Sargento\t{2ECC71}R$ 6.200 / R$ 5.600 / R$ 5.000\n\
            {AAAAAA}Cabo / Soldado\t{2ECC71}R$ 4.200 / R$ 3.500"
        );
    }
    else if(tipo == HIERARQUIA_CRIME)
    {
        format(buffer, sizeof(buffer),
            "{FFD700}Hierarquia da Faccao\t{FFD700}Salario Fixo (Hora)\n\
            {FFD700}Chefe / Don\t{2ECC71}R$ 12.000\n\
            {00BFFF}Sub-Chefe\t{2ECC71}R$ 10.000\n\
            {87CEFA}Conselheiro\t{2ECC71}R$ 8.500\n\
            {FFFFFF}Gerente Geral / Boca\t{2ECC71}R$ 7.500 / R$ 6.500\n\
            {CCCCCC}Frente / Elite\t{2ECC71}R$ 5.000\n\
            {AAAAAA}Soldado / Aviaozinho\t{2ECC71}R$ 3.800 / R$ 2.500"
        );
    }
    else
    {
        format(buffer, sizeof(buffer),
            "{FFD700}Cargo Civil\t{FFD700}Salario Fixo (Hora)\n\
            {FFD700}Diretor Geral\t{2ECC71}R$ 14.000\n\
            {00BFFF}Vice-Diretor\t{2ECC71}R$ 12.000\n\
            {87CEFA}Coordenador / Supervisor\t{2ECC71}R$ 10.000 / R$ 8.500\n\
            {CCCCCC}Especialista / Tecnico\t{2ECC71}R$ 7.000 / R$ 5.500\n\
            {AAAAAA}Estagiario\t{2ECC71}R$ 4.000"
        );
    }

    ShowPlayerDialog(playerid, 8899, DIALOG_STYLE_TABLIST_HEADERS,
        "Tabela Oficial de Salarios Fixos", buffer, "Fechar", "");
    return 1;
}



// ============================================================================
// 2. CRIAÇÃO DINÂMICA E DESTRUIÇÃO DO PAINEL (ZERO BUGS NO LOGIN)
// ============================================================================

stock AbrirPainelOrgTD(playerid, orgid)
{
    // Se já estiver aberto, destrói antes para recriar limpo
    if(OrgPainelAberto[playerid]) FecharPainelOrgTD(playerid);

    OrgCofre[playerid] = orgid;

    // 1. Cria as TextDraws Globais apenas se ninguém estiver com o painel aberto
    if(!OrgPainelCriado)
    {
        OrgPainelBG[BG_FUNDO] = TextDrawCreate(185.0, 115.0, "_");
        TextDrawLetterSize(OrgPainelBG[BG_FUNDO], 0.0, 23.0);
        TextDrawTextSize(OrgPainelBG[BG_FUNDO], 455.0, 0.0);
        TextDrawUseBox(OrgPainelBG[BG_FUNDO], 1);
        TextDrawBoxColor(OrgPainelBG[BG_FUNDO], 0x161920EE);
        TextDrawFont(OrgPainelBG[BG_FUNDO], 1);

        OrgPainelBG[BG_HEADER] = TextDrawCreate(185.0, 115.0, "_");
        TextDrawLetterSize(OrgPainelBG[BG_HEADER], 0.0, 3.2);
        TextDrawTextSize(OrgPainelBG[BG_HEADER], 455.0, 0.0);
        TextDrawUseBox(OrgPainelBG[BG_HEADER], 1);
        TextDrawBoxColor(OrgPainelBG[BG_HEADER], 0x1E88E5FF);
        TextDrawFont(OrgPainelBG[BG_HEADER], 1);

        OrgPainelBG[BG_SUBTITULO] = TextDrawCreate(320.0, 133.0, "PAINEL DE GESTAO E HIERARQUIA");
        TextDrawLetterSize(OrgPainelBG[BG_SUBTITULO], 0.14, 0.72);
        TextDrawAlignment(OrgPainelBG[BG_SUBTITULO], 2);
        TextDrawColor(OrgPainelBG[BG_SUBTITULO], 0xBBDEFBFF);
        TextDrawFont(OrgPainelBG[BG_SUBTITULO], 1);
        TextDrawSetProportional(OrgPainelBG[BG_SUBTITULO], 1);
        TextDrawSetShadow(OrgPainelBG[BG_SUBTITULO], 0);

        OrgPainelBG[BG_RESUMO] = TextDrawCreate(193.0, 152.0, "_");
        TextDrawLetterSize(OrgPainelBG[BG_RESUMO], 0.0, 3.5);
        TextDrawTextSize(OrgPainelBG[BG_RESUMO], 447.0, 0.0);
        TextDrawUseBox(OrgPainelBG[BG_RESUMO], 1);
        TextDrawBoxColor(OrgPainelBG[BG_RESUMO], 0x222733FF);
        TextDrawFont(OrgPainelBG[BG_RESUMO], 1);

        OrgPainelBG[BG_FECHAR] = TextDrawCreate(444.0, 120.0, "X");
        TextDrawLetterSize(OrgPainelBG[BG_FECHAR], 0.22, 1.0);
        TextDrawTextSize(OrgPainelBG[BG_FECHAR], 14.0, 16.0);
        TextDrawAlignment(OrgPainelBG[BG_FECHAR], 2);
        TextDrawColor(OrgPainelBG[BG_FECHAR], 0xFFFFFFFF);
        TextDrawUseBox(OrgPainelBG[BG_FECHAR], 1);
        TextDrawBoxColor(OrgPainelBG[BG_FECHAR], 0xD32F2FFF);
        TextDrawFont(OrgPainelBG[BG_FECHAR], 2);
        TextDrawSetProportional(OrgPainelBG[BG_FECHAR], 1);
        TextDrawSetShadow(OrgPainelBG[BG_FECHAR], 0);
        TextDrawSetSelectable(OrgPainelBG[BG_FECHAR], 1);

        static const nomesBotoes[PO_MAX_BTN][PO_MAX_NOME_BTN] =
        {
            "MEMBROS E PATENTES",
            "INFORMACOES HQ",
            "GESTAO DE MEMBROS",
            "AREA VENDEDORES",
            "COFRE E SALARIOS",
            "CANDIDATOS",
            "EQUIPAR",
            "PEDIR PARA ENTRAR"
        };

        static const coresBotoes[PO_MAX_BTN] =
        {
            0x1976D2FF, 0x00838FFF, 0x5E35B1FF, 0xEF6C00FF,
            0x2E7D32FF, 0x0277BDFF, 0x37474FFF, 0x00695CFF
        };

        for(new b = 0; b < PO_MAX_BTN; b++)
        {
            new col = b % 2;
            new lin = b / 2;
            new Float:bx = 255.0 + (col * 130.0);
            new Float:by = 196.0 + (lin * 28.0);

            OrgPainelBtn[b] = TextDrawCreate(bx, by, nomesBotoes[b]);
            TextDrawLetterSize(OrgPainelBtn[b], 0.16, 0.85);
            TextDrawTextSize(OrgPainelBtn[b], 18.0, 120.0);
            TextDrawAlignment(OrgPainelBtn[b], 2);
            TextDrawColor(OrgPainelBtn[b], 0xFFFFFFFF);
            TextDrawUseBox(OrgPainelBtn[b], 1);
            TextDrawBoxColor(OrgPainelBtn[b], coresBotoes[b]);
            TextDrawFont(OrgPainelBtn[b], 2);
            TextDrawSetProportional(OrgPainelBtn[b], 1);
            TextDrawSetShadow(OrgPainelBtn[b], 0);
            TextDrawSetSelectable(OrgPainelBtn[b], 1);
        }

        OrgPainelCriado = true;
    }

    // 2. Cria as PlayerTextDraws dinâmicas deste jogador
    new titulo[MAX_PLAYER_NAME + 16];
    format(titulo, sizeof(titulo), "%s", GetOrgName(orgid));

    OrgPainelTituloTD[playerid] = CreatePlayerTextDraw(playerid, 320.0, 119.0, titulo);
    PlayerTextDrawLetterSize(playerid, OrgPainelTituloTD[playerid], 0.24, 1.15);
    PlayerTextDrawAlignment(playerid, OrgPainelTituloTD[playerid], 2);
    PlayerTextDrawColor(playerid, OrgPainelTituloTD[playerid], 0xFFFFFFFF);
    PlayerTextDrawFont(playerid, OrgPainelTituloTD[playerid], 2);
    PlayerTextDrawSetProportional(playerid, OrgPainelTituloTD[playerid], 1);
    PlayerTextDrawSetShadow(playerid, OrgPainelTituloTD[playerid], 0);

    new patente[MAX_PLAYER_NAME + 16];
    new strInfo[MAX_PLAYER_NAME * 4 + 64];
    new slot = GetSlotJogadorNaOrg(playerid, orgid);

    if(slot != -1)
        GetNomePatenteVaga(orgid, slot, patente, sizeof(patente));
    else
        format(patente, sizeof(patente), "Visitante");

    format(strInfo, sizeof(strInfo), "~g~Cofre: R$%s ~w~| ~b~Patente: %s~n~~y~Materiais: %d ~w~| ~p~Drogas: %d",
        ConvertMoney(CofreOrg[orgid][Dinheiro]),
        patente,
        CofreOrg[orgid][Materiais],
        (CofreOrg[orgid][Maconha] + CofreOrg[orgid][Cocaina] + CofreOrg[orgid][Crack])
    );

    OrgPainelInfoTD[playerid] = CreatePlayerTextDraw(playerid, 320.0, 155.0, strInfo);
    PlayerTextDrawLetterSize(playerid, OrgPainelInfoTD[playerid], 0.145, 0.80);
    PlayerTextDrawAlignment(playerid, OrgPainelInfoTD[playerid], 2);
    PlayerTextDrawColor(playerid, OrgPainelInfoTD[playerid], 0xE0E0E0FF);
    PlayerTextDrawFont(playerid, OrgPainelInfoTD[playerid], 1);
    PlayerTextDrawSetProportional(playerid, OrgPainelInfoTD[playerid], 1);
    PlayerTextDrawSetShadow(playerid, OrgPainelInfoTD[playerid], 0);

    // 3. Exibe tudo para o jogador
    for(new i = 0; i < PO_MAX_BG; i++) TextDrawShowForPlayer(playerid, OrgPainelBG[i]);
    for(new b = 0; b < PO_MAX_BTN; b++) TextDrawShowForPlayer(playerid, OrgPainelBtn[b]);
    PlayerTextDrawShow(playerid, OrgPainelTituloTD[playerid]);
    PlayerTextDrawShow(playerid, OrgPainelInfoTD[playerid]);

    OrgPainelAberto[playerid] = true;
    SelectTextDraw(playerid, 0x1E88E5FF);
    return 1;
}

stock FecharPainelOrgTD(playerid)
{
    if(!OrgPainelAberto[playerid]) return 1;

    OrgPainelAberto[playerid] = false;
    CancelSelectTextDraw(playerid);

    // Destrói as PlayerTextDraws deste jogador
    PlayerTextDrawDestroy(playerid, OrgPainelTituloTD[playerid]);
    PlayerTextDrawDestroy(playerid, OrgPainelInfoTD[playerid]);

    // Verifica se mais alguém está com o painel aberto; se ninguém estiver, destrói as globais!
    new bool:alguemUsando = false;
    for(new i = 0; i < MAX_PLAYERS; i++)
    {
        if(IsPlayerConnected(i) && OrgPainelAberto[i])
        {
            alguemUsando = true;
            break;
        }
    }

    if(!alguemUsando && OrgPainelCriado)
    {
        for(new i = 0; i < PO_MAX_BG; i++) TextDrawDestroy(OrgPainelBG[i]);
        for(new b = 0; b < PO_MAX_BTN; b++) TextDrawDestroy(OrgPainelBtn[b]);
        OrgPainelCriado = false;
    }
    else if(OrgPainelCriado)
    {
        for(new i = 0; i < PO_MAX_BG; i++) TextDrawHideForPlayer(playerid, OrgPainelBG[i]);
        for(new b = 0; b < PO_MAX_BTN; b++) TextDrawHideForPlayer(playerid, OrgPainelBtn[b]);
    }
    return 1;
}

// ============================================================================
// 3. HOOKS E INTERCEPTADOR DA DIALOG 1200
// ============================================================================

public OnPlayerDisconnect(playerid, reason)
{
    if(OrgPainelAberto[playerid]) FecharPainelOrgTD(playerid);

    #if defined PO_OnPlayerDisconnect
        return PO_OnPlayerDisconnect(playerid, reason);
    #else
        return 1;
    #endif
}
#if defined _ALS_OnPlayerDisconnect
    #undef OnPlayerDisconnect
#else
    #define _ALS_OnPlayerDisconnect
#endif
#define OnPlayerDisconnect PO_OnPlayerDisconnect
#if defined PO_OnPlayerDisconnect
    forward PO_OnPlayerDisconnect(playerid, reason);
#endif

public OnPlayerClickTextDraw(playerid, Text:clickedid)
{
    if(OrgPainelAberto[playerid])
    {
        if(clickedid == Text:INVALID_TEXT_DRAW || clickedid == OrgPainelBG[BG_FECHAR])
        {
            FecharPainelOrgTD(playerid);
            return 1;
        }

        for(new b = 0; b < PO_MAX_BTN; b++)
        {
            if(clickedid == OrgPainelBtn[b])
            {
                FecharPainelOrgTD(playerid);
                OnDialogResponse(playerid, 1200, 1, b, "");
                return 1;
            }
        }
        return 1;
    }

    #if defined PO_OnPlayerClickTextDraw
        return PO_OnPlayerClickTextDraw(playerid, clickedid);
    #else
        return 0;
    #endif
}
#if defined _ALS_OnPlayerClickTextDraw
    #undef OnPlayerClickTextDraw
#else
    #define _ALS_OnPlayerClickTextDraw
#endif
#define OnPlayerClickTextDraw PO_OnPlayerClickTextDraw
#if defined PO_OnPlayerClickTextDraw
    forward PO_OnPlayerClickTextDraw(playerid, Text:clickedid);
#endif

stock PO_ShowPlayerDialog(playerid, dialogid, style, caption[], info[], button1[], button2[])
{
    if(dialogid == 1200)
    {
        return AbrirPainelOrgTD(playerid, OrgCofre[playerid]);
    }
    return ShowPlayerDialog(playerid, dialogid, style, caption, info, button1, button2);
}
#if defined _ALS_ShowPlayerDialog
    #undef ShowPlayerDialog
#else
    #define _ALS_ShowPlayerDialog
#endif
#define ShowPlayerDialog PO_ShowPlayerDialog

// Grava o nome do jogador em um slot específico (1 a 40)
stock SetOcupanteVagaMembro(orgid, membroIndex, const nome[])
{
    switch(membroIndex)
    {
        case 1: format(InfoOrg[orgid][Membro1], MAX_PLAYER_NAME, "%s", nome);
        case 2: format(InfoOrg[orgid][Membro2], MAX_PLAYER_NAME, "%s", nome);
        case 3: format(InfoOrg[orgid][Membro3], MAX_PLAYER_NAME, "%s", nome);
        case 4: format(InfoOrg[orgid][Membro4], MAX_PLAYER_NAME, "%s", nome);
        case 5: format(InfoOrg[orgid][Membro5], MAX_PLAYER_NAME, "%s", nome);
        case 6: format(InfoOrg[orgid][Membro6], MAX_PLAYER_NAME, "%s", nome);
        case 7: format(InfoOrg[orgid][Membro7], MAX_PLAYER_NAME, "%s", nome);
        case 8: format(InfoOrg[orgid][Membro8], MAX_PLAYER_NAME, "%s", nome);
        case 9: format(InfoOrg[orgid][Membro9], MAX_PLAYER_NAME, "%s", nome);
        case 10: format(InfoOrg[orgid][Membro10], MAX_PLAYER_NAME, "%s", nome);
        case 11: format(InfoOrg[orgid][Membro11], MAX_PLAYER_NAME, "%s", nome);
        case 12: format(InfoOrg[orgid][Membro12], MAX_PLAYER_NAME, "%s", nome);
        case 13: format(InfoOrg[orgid][Membro13], MAX_PLAYER_NAME, "%s", nome);
        case 14: format(InfoOrg[orgid][Membro14], MAX_PLAYER_NAME, "%s", nome);
        case 15: format(InfoOrg[orgid][Membro15], MAX_PLAYER_NAME, "%s", nome);
        case 16: format(InfoOrg[orgid][Membro16], MAX_PLAYER_NAME, "%s", nome);
        case 17: format(InfoOrg[orgid][Membro17], MAX_PLAYER_NAME, "%s", nome);
        case 18: format(InfoOrg[orgid][Membro18], MAX_PLAYER_NAME, "%s", nome);
        case 19: format(InfoOrg[orgid][Membro19], MAX_PLAYER_NAME, "%s", nome);
        case 20: format(InfoOrg[orgid][Membro20], MAX_PLAYER_NAME, "%s", nome);
        case 21: format(InfoOrg[orgid][Membro21], MAX_PLAYER_NAME, "%s", nome);
        case 22: format(InfoOrg[orgid][Membro22], MAX_PLAYER_NAME, "%s", nome);
        case 23: format(InfoOrg[orgid][Membro23], MAX_PLAYER_NAME, "%s", nome);
        case 24: format(InfoOrg[orgid][Membro24], MAX_PLAYER_NAME, "%s", nome);
        case 25: format(InfoOrg[orgid][Membro25], MAX_PLAYER_NAME, "%s", nome);
        case 26: format(InfoOrg[orgid][Membro26], MAX_PLAYER_NAME, "%s", nome);
        case 27: format(InfoOrg[orgid][Membro27], MAX_PLAYER_NAME, "%s", nome);
        case 28: format(InfoOrg[orgid][Membro28], MAX_PLAYER_NAME, "%s", nome);
        case 29: format(InfoOrg[orgid][Membro29], MAX_PLAYER_NAME, "%s", nome);
        case 30: format(InfoOrg[orgid][Membro30], MAX_PLAYER_NAME, "%s", nome);
        case 31: format(InfoOrg[orgid][Membro31], MAX_PLAYER_NAME, "%s", nome);
        case 32: format(InfoOrg[orgid][Membro32], MAX_PLAYER_NAME, "%s", nome);
        case 33: format(InfoOrg[orgid][Membro33], MAX_PLAYER_NAME, "%s", nome);
        case 34: format(InfoOrg[orgid][Membro34], MAX_PLAYER_NAME, "%s", nome);
        case 35: format(InfoOrg[orgid][Membro35], MAX_PLAYER_NAME, "%s", nome);
        case 36: format(InfoOrg[orgid][Membro36], MAX_PLAYER_NAME, "%s", nome);
        case 37: format(InfoOrg[orgid][Membro37], MAX_PLAYER_NAME, "%s", nome);
        case 38: format(InfoOrg[orgid][Membro38], MAX_PLAYER_NAME, "%s", nome);
        case 39: format(InfoOrg[orgid][Membro39], MAX_PLAYER_NAME, "%s", nome);
        case 40: format(InfoOrg[orgid][Membro40], MAX_PLAYER_NAME, "%s", nome);
    }
    CallLocalFunction("SaveOrg", "i", orgid);
    return 1;
}

// Coloca o recruta na primeira vaga livre de BAIXO PARA CIMA (Soldado primeiro!)
stock AdicionarRecrutaBaseOrg(playerid, orgid)
{
    new pName[MAX_PLAYER_NAME], ocupante[MAX_PLAYER_NAME];
    GetPlayerName(playerid, pName, sizeof(pName));

    for(new m = 40; m >= 1; m--)
    {
        GetOcupanteVagaMembro(orgid, m, ocupante, sizeof(ocupante));
        if(!strcmp(ocupante, "Ninguem", true) || strlen(ocupante) < 2)
        {
            SetOcupanteVagaMembro(orgid, m, pName);
            return m;
        }
    }
    return 0;
}

// Move um membro para a primeira vaga livre dentro de uma faixa (ex: Sargento = 13 a 22)
stock PromoverMembroFaixaVaga(targetid, orgid, vagaInicio, vagaFim)
{
    new pName[MAX_PLAYER_NAME], ocupante[MAX_PLAYER_NAME];
    GetPlayerName(targetid, pName, sizeof(pName));

    // 1. Limpa TODAS as vagas onde o nome do jogador estiver (evita duplicados!)
    for(new m = 1; m <= 40; m++)
    {
        GetOcupanteVagaMembro(orgid, m, ocupante, sizeof(ocupante));
        if(!strcmp(ocupante, pName, true))
        {
            SetOcupanteVagaMembro(orgid, m, "Ninguem");
        }
    }

    // 2. Procura a primeira vaga livre na faixa desejada
    new vagaDestino = -1;
    for(new m = vagaInicio; m <= vagaFim; m++)
    {
        GetOcupanteVagaMembro(orgid, m, ocupante, sizeof(ocupante));
        if(!strcmp(ocupante, "Ninguem", true) || strlen(ocupante) < 2)
        {
            vagaDestino = m;
            break;
        }
    }

    if(vagaDestino == -1) return 0;

    // 3. Grava o jogador apenas na nova vaga
    SetOcupanteVagaMembro(orgid, vagaDestino, pName);
    return vagaDestino;
}

// Troca os ocupantes de duas vagas (vaga1 e vaga2 de 1 a 40) e atualiza o cargo se estiverem online
stock TrocarVagasMembrosOrg(orgid, vaga1, vaga2)
{
    if(vaga1 < 1 || vaga1 > 40 || vaga2 < 1 || vaga2 > 40) return 0;
    if(vaga1 == vaga2) return 0;

    new nome1[MAX_PLAYER_NAME], nome2[MAX_PLAYER_NAME];
    GetOcupanteVagaMembro(orgid, vaga1, nome1, sizeof(nome1));
    GetOcupanteVagaMembro(orgid, vaga2, nome2, sizeof(nome2));

    SetOcupanteVagaMembro(orgid, vaga1, nome2);
    SetOcupanteVagaMembro(orgid, vaga2, nome1);

    // Atualiza o pCargo dos jogadores caso estejam online no servidor
    AtualizarCargoPorVagaOnline(nome1, vaga2);
    AtualizarCargoPorVagaOnline(nome2, vaga1);
    return 1;
}

stock AtualizarCargoPorVagaOnline(const nome[], novaVaga)
{
    if(!strcmp(nome, "Ninguem", true) || strlen(nome) < 2) return 0;

    new cargoNum = 1;
    if(novaVaga >= 1 && novaVaga <= 4)        cargoNum = 5; // Major / Capitão
    else if(novaVaga >= 5 && novaVaga <= 12)  cargoNum = 4; // Tenente / Asp / SubTen
    else if(novaVaga >= 13 && novaVaga <= 22) cargoNum = 3; // Sargento
    else if(novaVaga >= 23 && novaVaga <= 28) cargoNum = 2; // Cabo
    else                                      cargoNum = 1; // Soldado

    new pName[MAX_PLAYER_NAME];
    for(new i = 0; i < MAX_PLAYERS; i++)
    {
        if(IsPlayerConnected(i))
        {
            GetPlayerName(i, pName, sizeof(pName));
            if(!strcmp(pName, nome, true))
            {
                PlayerInfo[i][pCargo] = cargoNum;
                break;
            }
        }
    }
    return 1;
}


