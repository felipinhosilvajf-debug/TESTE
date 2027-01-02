#if defined _cnh_digital_included
    #endinput
#endif
#define _cnh_digital_included

new PlayerText:CnhTD[MAX_PLAYERS][18];
new PlayerText:CnhBtnX[MAX_PLAYERS];
new PlayerText:CnhBtnFechar[MAX_PLAYERS];
new bool:CnhAberta[MAX_PLAYERS];

// Funcao principal: "para_quem" ve a CNH de "dono_id"
stock ExibirCNH(para_quem, dono_id)
{
    if(!IsPlayerConnected(para_quem) || !IsPlayerConnected(dono_id)) return 0;

    if(CnhAberta[para_quem]) FecharCNH(para_quem);
    CnhAberta[para_quem] = true;

    // 0: Fundo principal (Azul Ciano Escuro)
    CnhTD[para_quem][0] = CreatePlayerTextDraw(para_quem, 175.0, 115.0, "LD_SPAC:white");
    PlayerTextDrawFont(para_quem, CnhTD[para_quem][0], 4);
    PlayerTextDrawTextSize(para_quem, CnhTD[para_quem][0], 290.0, 230.0);
    PlayerTextDrawColor(para_quem, CnhTD[para_quem][0], 0x0C1926F5);

    // 1: Cabecalho Azul Ciano Neon
    CnhTD[para_quem][1] = CreatePlayerTextDraw(para_quem, 175.0, 115.0, "LD_SPAC:white");
    PlayerTextDrawFont(para_quem, CnhTD[para_quem][1], 4);
    PlayerTextDrawTextSize(para_quem, CnhTD[para_quem][1], 290.0, 24.0);
    PlayerTextDrawColor(para_quem, CnhTD[para_quem][1], 0x00B4D8FF);

    // 2: Titulo
    CnhTD[para_quem][2] = CreatePlayerTextDraw(para_quem, 183.0, 121.0, "GOVERNO VIRTUAL BOOST - CNH DIGITAL");
    PlayerTextDrawFont(para_quem, CnhTD[para_quem][2], 2);
    PlayerTextDrawLetterSize(para_quem, CnhTD[para_quem][2], 0.20, 1.05);
    PlayerTextDrawColor(para_quem, CnhTD[para_quem][2], 0xFFFFFFFF);
    PlayerTextDrawSetShadow(para_quem, CnhTD[para_quem][2], 1);

    // 3: Botao X superior
    CnhTD[para_quem][3] = CreatePlayerTextDraw(para_quem, 452.0, 120.0, "X");
    PlayerTextDrawFont(para_quem, CnhTD[para_quem][3], 2);
    PlayerTextDrawLetterSize(para_quem, CnhTD[para_quem][3], 0.24, 1.15);
    PlayerTextDrawColor(para_quem, CnhTD[para_quem][3], 0xFF4D4DFF);
    PlayerTextDrawTextSize(para_quem, CnhTD[para_quem][3], 464.0, 134.0);
    PlayerTextDrawSetSelectable(para_quem, CnhTD[para_quem][3], 1);

    // 4: Moldura da Foto 3x4
    CnhTD[para_quem][4] = CreatePlayerTextDraw(para_quem, 184.0, 148.0, "LD_SPAC:white");
    PlayerTextDrawFont(para_quem, CnhTD[para_quem][4], 4);
    PlayerTextDrawTextSize(para_quem, CnhTD[para_quem][4], 66.0, 82.0);
    PlayerTextDrawColor(para_quem, CnhTD[para_quem][4], 0x060D14FF);

    // 5: Avatar / Skin Atual do Dono da CNH
    CnhTD[para_quem][5] = CreatePlayerTextDraw(para_quem, 185.0, 149.0, "_");
    PlayerTextDrawFont(para_quem, CnhTD[para_quem][5], 5);
    PlayerTextDrawBackgroundColor(para_quem, CnhTD[para_quem][5], 0x060D14FF);
    PlayerTextDrawTextSize(para_quem, CnhTD[para_quem][5], 64.0, 80.0);
    PlayerTextDrawSetPreviewModel(para_quem, CnhTD[para_quem][5], GetPlayerSkin(dono_id));
    PlayerTextDrawSetPreviewRot(para_quem, CnhTD[para_quem][5], -10.0, 0.0, -15.0, 1.0);

    // 6: Titular
    new strTitular[64];
    format(strTitular, sizeof(strTitular), "~b~TITULAR:~n~~w~%s", PlayerName(dono_id));
    CnhTD[para_quem][6] = CreatePlayerTextDraw(para_quem, 184.0, 235.0, strTitular);
    PlayerTextDrawFont(para_quem, CnhTD[para_quem][6], 2);
    PlayerTextDrawLetterSize(para_quem, CnhTD[para_quem][6], 0.15, 0.85);
    PlayerTextDrawColor(para_quem, CnhTD[para_quem][6], 0xFFFFFFFF);

    // 7, 8, 9: Cabecalhos das Colunas
    CnhTD[para_quem][7] = CreatePlayerTextDraw(para_quem, 260.0, 148.0, "CATEGORIA");
    PlayerTextDrawFont(para_quem, CnhTD[para_quem][7], 2);
    PlayerTextDrawLetterSize(para_quem, CnhTD[para_quem][7], 0.155, 0.85);
    PlayerTextDrawColor(para_quem, CnhTD[para_quem][7], 0x00E5FFFF);

    CnhTD[para_quem][8] = CreatePlayerTextDraw(para_quem, 355.0, 148.0, "STATUS");
    PlayerTextDrawFont(para_quem, CnhTD[para_quem][8], 2);
    PlayerTextDrawLetterSize(para_quem, CnhTD[para_quem][8], 0.155, 0.85);
    PlayerTextDrawColor(para_quem, CnhTD[para_quem][8], 0x00E5FFFF);

    CnhTD[para_quem][9] = CreatePlayerTextDraw(para_quem, 420.0, 148.0, "PONTOS");
    PlayerTextDrawFont(para_quem, CnhTD[para_quem][9], 2);
    PlayerTextDrawLetterSize(para_quem, CnhTD[para_quem][9], 0.155, 0.85);
    PlayerTextDrawColor(para_quem, CnhTD[para_quem][9], 0x00E5FFFF);

    // 10: Categorias
    CnhTD[para_quem][10] = CreatePlayerTextDraw(para_quem, 260.0, 163.0, "Motorista (B)~n~Motocicleta (A)~n~Caminhao/Onibus~n~Aerea (Piloto)~n~Navegacao~n~Porte de Armas");
    PlayerTextDrawFont(para_quem, CnhTD[para_quem][10], 2);
    PlayerTextDrawLetterSize(para_quem, CnhTD[para_quem][10], 0.15, 0.95);
    PlayerTextDrawColor(para_quem, CnhTD[para_quem][10], 0xFFFFFFFF);

    // 11: Coluna STATUS dinamica (Verde = Habilitado / Vermelho = Sem Permissao)
    new strStatus[160];
    format(strStatus, sizeof(strStatus), "%s~n~%s~n~%s~n~%s~n~%s~n~%s",
        (PlayerInfo[dono_id][pCarLic] == 1)    ? ("~g~Habilitado") : ("~r~Sem Permissao"),
        (PlayerInfo[dono_id][pMotoLic] == 1)   ? ("~g~Habilitado") : ("~r~Sem Permissao"),
        (PlayerInfo[dono_id][pCamOniLic] == 1) ? ("~g~Habilitado") : ("~r~Sem Permissao"),
        (PlayerInfo[dono_id][pFlyLic] == 1)    ? ("~g~Habilitado") : ("~r~Sem Permissao"),
        (PlayerInfo[dono_id][pBoatLic] == 1)   ? ("~g~Habilitado") : ("~r~Sem Permissao"),
        (PlayerInfo[dono_id][pGunLic] == 1)    ? ("~g~Habilitado") : ("~r~Sem Permissao")
    );
    CnhTD[para_quem][11] = CreatePlayerTextDraw(para_quem, 355.0, 163.0, strStatus);
    PlayerTextDrawFont(para_quem, CnhTD[para_quem][11], 2);
    PlayerTextDrawLetterSize(para_quem, CnhTD[para_quem][11], 0.145, 0.95);
    PlayerTextDrawColor(para_quem, CnhTD[para_quem][11], 0xFFFFFFFF);

    // 12: Coluna PONTOS (Validade) dinamica
    new strPontos[64];
    format(strPontos, sizeof(strPontos), "%d~n~%d~n~%d~n~%d~n~%d~n~---",
        PlayerInfo[dono_id][pValidadeCarro],
        PlayerInfo[dono_id][pValidadeMoto],
        PlayerInfo[dono_id][pValidadeOnibus],
        PlayerInfo[dono_id][pValidadeAviao],
        PlayerInfo[dono_id][pValidadeBarco]
    );
    CnhTD[para_quem][12] = CreatePlayerTextDraw(para_quem, 420.0, 163.0, strPontos);
    PlayerTextDrawFont(para_quem, CnhTD[para_quem][12], 2);
    PlayerTextDrawLetterSize(para_quem, CnhTD[para_quem][12], 0.15, 0.95);
    PlayerTextDrawColor(para_quem, CnhTD[para_quem][12], 0xFFFFFFFF);

    // 13: Linha divisoria ciano
    CnhTD[para_quem][13] = CreatePlayerTextDraw(para_quem, 184.0, 262.0, "LD_SPAC:white");
    PlayerTextDrawFont(para_quem, CnhTD[para_quem][13], 4);
    PlayerTextDrawTextSize(para_quem, CnhTD[para_quem][13], 272.0, 1.0);
    PlayerTextDrawColor(para_quem, CnhTD[para_quem][13], 0x00E5FF88);

    // 14: Observacao Essencial sobre Validade / PayDay
    CnhTD[para_quem][14] = CreatePlayerTextDraw(para_quem, 184.0, 268.0, "~r~OBSERVACAO: ~w~A cada +UP, um ponto sera descontado de cada licenca.~n~Quando a validade chegar a zero, sera necessario renovar a habilitacao.");
    PlayerTextDrawFont(para_quem, CnhTD[para_quem][14], 1);
    PlayerTextDrawLetterSize(para_quem, CnhTD[para_quem][14], 0.175, 0.88);
    PlayerTextDrawColor(para_quem, CnhTD[para_quem][14], 0xFFFFFFFF);

    // 15: Assinatura Oficial Governo Virtual Boost
    CnhTD[para_quem][15] = CreatePlayerTextDraw(para_quem, 184.0, 308.0, "~b~Assinado Digitalmente por:~n~~w~DETRAN / GOVERNO VIRTUAL BOOST");
    PlayerTextDrawFont(para_quem, CnhTD[para_quem][15], 1);
    PlayerTextDrawLetterSize(para_quem, CnhTD[para_quem][15], 0.175, 0.85);
    PlayerTextDrawColor(para_quem, CnhTD[para_quem][15], 0xFFFFFFFF);

    // 16: Fundo Botao Fechar
    CnhTD[para_quem][16] = CreatePlayerTextDraw(para_quem, 388.0, 311.0, "LD_SPAC:white");
    PlayerTextDrawFont(para_quem, CnhTD[para_quem][16], 4);
    PlayerTextDrawTextSize(para_quem, CnhTD[para_quem][16], 68.0, 18.0);
    PlayerTextDrawColor(para_quem, CnhTD[para_quem][16], 0xD32F2FFF);
    PlayerTextDrawSetSelectable(para_quem, CnhTD[para_quem][16], 1);

    // 17: Texto FECHAR
    CnhTD[para_quem][17] = CreatePlayerTextDraw(para_quem, 422.0, 314.0, "FECHAR");
    PlayerTextDrawAlignment(para_quem, CnhTD[para_quem][17], 2);
    PlayerTextDrawFont(para_quem, CnhTD[para_quem][17], 2);
    PlayerTextDrawLetterSize(para_quem, CnhTD[para_quem][17], 0.18, 0.95);
    PlayerTextDrawColor(para_quem, CnhTD[para_quem][17], 0xFFFFFFFF);
	
	CnhBtnX[para_quem] = CnhTD[para_quem][3];
    CnhBtnFechar[para_quem] = CnhTD[para_quem][16];


    for(new i = 0; i < 18; i++)
    {
        PlayerTextDrawShow(para_quem, CnhTD[para_quem][i]);
    }
    SelectTextDraw(para_quem, 0x00E5FFFF);
    return 1;
}

stock FecharCNH(playerid)
{
    if(!CnhAberta[playerid]) return 0;
    CnhAberta[playerid] = false;

    for(new i = 0; i < 18; i++)
    {
        PlayerTextDrawDestroy(playerid, CnhTD[playerid][i]);
    }
    CancelSelectTextDraw(playerid);
    return 1;
}

// Funcao publica para o filterscript celular_vb chamar remotamente
forward AbrirCNHRemoto(playerid);
public AbrirCNHRemoto(playerid)
{
    return ExibirCNH(playerid, playerid);
}

// Fechar ao clicar no X ou no botao FECHAR
public OnPlayerClickPlayerTextDraw(playerid, PlayerText:playertextid)
{
        if(CnhAberta[playerid])
    {
        if(playertextid == CnhBtnX[playerid] || playertextid == CnhBtnFechar[playerid])
        {
            FecharCNH(playerid);
            return 1;
        }
    }
    #if defined CNH_OPCPTD
        return CNH_OPCPTD(playerid, playertextid);
    #else
        return 0;
    #endif
}
#if defined _ALS_OnPlayerClickPlayerTD
    #undef OnPlayerClickPlayerTextDraw
#else
    #define _ALS_OnPlayerClickPlayerTD
#endif
#define OnPlayerClickPlayerTextDraw CNH_OPCPTD
#if defined CNH_OPCPTD
    forward CNH_OPCPTD(playerid, PlayerText:playertextid);
#endif

