#if defined _veiculo_menu_included
    #endinput
#endif
#define _veiculo_menu_included

#define DIALOG_VEH_VENDER_CONFIRMAR     19860

// Variáveis internas por jogador
static PlayerText:pVehTD[MAX_PLAYERS][15];
static bool:pVehMenuAberto[MAX_PLAYERS];
static pVehSlotSelecionado[MAX_PLAYERS];
static pVehMenuTickAbertura[MAX_PLAYERS];

// Nomes dos veículos (400 a 611) para exibição limpa
static const NomeVeiculosVB[][] = {
    "Landstalker","Bravura","Buffalo","Linerunner","Pereniel","Sentinel","Dumper","Firetruck","Trashmaster","Stretch",
    "Manana","Infernus","Voodoo","Pony","Mule","Cheetah","Ambulance","Leviathan","Moonbeam","Esperanto",
    "Taxi","Washington","Bobcat","Mr Whoopee","BF Injection","Hunter","Premier","Enforcer","Securicar","Banshee",
    "Predator","Bus","Rhino","Barracks","Hotknife","Trailer","Previon","Coach","Cabbie","Stallion",
    "Rumpo","RC Bandit","Romero","Packer","Monster Truck","Admiral","Squalo","Seasparrow","Pizzaboy","Tram",
    "Trailer","Turismo","Speeder","Reefer","Tropic","Flatbed","Yankee","Caddy","Solair","Berkley's RC Van",
    "Skimmer","PCJ-600","Faggio","Freeway","RC Baron","RC Raider","Glendale","Oceanic","Sanchez","Sparrow",
    "Patriot","Quad","Coastguard","Dinghy","Hermes","Sabre","Rustler","ZR-350","Walton","Regina",
    "Comet","BMX","Burrito","Camper","Marquis","Baggage","Dozer","Maverick","News Chopper","Rancher",
    "FBI Rancher","Virgo","Greenwood","Jetmax","Hotring","Sandking","Blista Compact","Police Maverick","Boxville","Benson",
    "Mesa","RC Goblin","Hotring Racer","Hotring Racer","Bloodring Banger","Rancher","Super GT","Elegant","Journey","Bike",
    "Mountain Bike","Beagle","Cropdust","Stunt","Tanker","RoadTrain","Nebula","Majestic","Buccaneer","Shamal",
    "Hydra","FCR-900","NRG-500","HPV1000","Cement Truck","Tow Truck","Fortune","Cadrona","FBI Truck","Willard",
    "Forklift","Tractor","Combine","Feltzer","Remington","Slamvan","Blade","Freight","Streak","Vortex",
    "Vincent","Bullet","Clover","Sadler","Firetruck","Hustler","Intruder","Primo","Cargobob","Tampa",
    "Sunrise","Merit","Utility","Nevada","Yosemite","Windsor","Monster Truck","Monster Truck","Uranus","Jester",
    "Sultan","Stratum","Elegy","Raindance","RC Tiger","Flash","Tahoma","Savanna","Bandito","Freight",
    "Trailer","Kart","Mower","Duneride","Sweeper","Broadway","Tornado","AT-400","DFT-30","Huntley",
    "Stafford","BF-400","Newsvan","Tug","Trailer","Emperor","Wayfarer","Euros","Hotdog","Club",
    "Trailer","Trailer","Andromada","Dodo","RC Cam","Launch","Police Car (LSPD)","Police Car (SFPD)","Police Car (LVPD)","Police Ranger",
    "Picador","S.W.A.T. Van","Alpha","Phoenix","Glendale","Sadler","Luggage Trailer","Luggage Trailer","Stair Trailer","Boxville",
    "Farm Plow","Utility Trailer"
};

stock GetNomeVeiculoMenu(modelid, dest[], len = 32)
{
    if(modelid >= 400 && modelid <= 611)
        format(dest, len, "%s", NomeVeiculosVB[modelid - 400]);
    else
        format(dest, len, "Desconhecido");
}

stock CriarTextDrawsVehMenu(playerid)
{
    // 0 = Caixa de Fundo Cinza Virtual Boost (sem contorno/sombra)
    pVehTD[playerid][0] = CreatePlayerTextDraw(playerid, 455.0, 130.0, "_");
    PlayerTextDrawUseBox(playerid, pVehTD[playerid][0], 1);
    PlayerTextDrawBoxColor(playerid, pVehTD[playerid][0], 0x2C2F33E6);
    PlayerTextDrawTextSize(playerid, pVehTD[playerid][0], 628.0, 0.0);
    PlayerTextDrawLetterSize(playerid, pVehTD[playerid][0], 0.0, 26.8);

    // 1 = Título
    pVehTD[playerid][1] = CreatePlayerTextDraw(playerid, 463.0, 135.0, "MEUS VEICULOS - VB");
    PlayerTextDrawFont(playerid, pVehTD[playerid][1], 2);
    PlayerTextDrawLetterSize(playerid, pVehTD[playerid][1], 0.24, 1.1);
    PlayerTextDrawColor(playerid, pVehTD[playerid][1], 0x00E5FFFF);
    PlayerTextDrawSetOutline(playerid, pVehTD[playerid][1], 0);
    PlayerTextDrawSetShadow(playerid, pVehTD[playerid][1], 0);

    // 2 = Botão Fechar X
    pVehTD[playerid][2] = CreatePlayerTextDraw(playerid, 612.0, 135.0, "X");
    PlayerTextDrawFont(playerid, pVehTD[playerid][2], 2);
    PlayerTextDrawLetterSize(playerid, pVehTD[playerid][2], 0.24, 1.1);
    PlayerTextDrawColor(playerid, pVehTD[playerid][2], 0xFF4757FF);
    PlayerTextDrawSetOutline(playerid, pVehTD[playerid][2], 0);
    PlayerTextDrawSetShadow(playerid, pVehTD[playerid][2], 0);
    PlayerTextDrawTextSize(playerid, pVehTD[playerid][2], 625.0, 12.0);
    PlayerTextDrawSetSelectable(playerid, pVehTD[playerid][2], 1);

    // 3 = Aba Slot 1
    pVehTD[playerid][3] = CreatePlayerTextDraw(playerid, 463.0, 152.0, "[ SLOT 1 ]");
    PlayerTextDrawFont(playerid, pVehTD[playerid][3], 1);
    PlayerTextDrawLetterSize(playerid, pVehTD[playerid][3], 0.22, 1.0);
    PlayerTextDrawColor(playerid, pVehTD[playerid][3], 0x00E5FFFF);
    PlayerTextDrawSetOutline(playerid, pVehTD[playerid][3], 0);
    PlayerTextDrawSetShadow(playerid, pVehTD[playerid][3], 0);
    PlayerTextDrawTextSize(playerid, pVehTD[playerid][3], 525.0, 12.0);
    PlayerTextDrawSetSelectable(playerid, pVehTD[playerid][3], 1);

    // 4 = Aba Slot 2
    pVehTD[playerid][4] = CreatePlayerTextDraw(playerid, 540.0, 152.0, "[ SLOT 2 ]");
    PlayerTextDrawFont(playerid, pVehTD[playerid][4], 1);
    PlayerTextDrawLetterSize(playerid, pVehTD[playerid][4], 0.22, 1.0);
    PlayerTextDrawColor(playerid, pVehTD[playerid][4], 0x95A5A6FF);
    PlayerTextDrawSetOutline(playerid, pVehTD[playerid][4], 0);
    PlayerTextDrawSetShadow(playerid, pVehTD[playerid][4], 0);
    PlayerTextDrawTextSize(playerid, pVehTD[playerid][4], 605.0, 12.0);
    PlayerTextDrawSetSelectable(playerid, pVehTD[playerid][4], 1);

    // 5 = Fundo escuro da foto 3D
    pVehTD[playerid][5] = CreatePlayerTextDraw(playerid, 463.0, 168.0, "_");
    PlayerTextDrawUseBox(playerid, pVehTD[playerid][5], 1);
    PlayerTextDrawBoxColor(playerid, pVehTD[playerid][5], 0x1E2124FF);
    PlayerTextDrawTextSize(playerid, pVehTD[playerid][5], 620.0, 0.0);
    PlayerTextDrawLetterSize(playerid, pVehTD[playerid][5], 0.0, 6.2);

    // 6 = Preview 3D do Veículo (Foto)
    pVehTD[playerid][6] = CreatePlayerTextDraw(playerid, 495.0, 165.0, "_");
    PlayerTextDrawFont(playerid, pVehTD[playerid][6], TEXT_DRAW_FONT_MODEL_PREVIEW);
    PlayerTextDrawUseBox(playerid, pVehTD[playerid][6], 0);
    PlayerTextDrawTextSize(playerid, pVehTD[playerid][6], 95.0, 62.0);
    PlayerTextDrawSetPreviewModel(playerid, pVehTD[playerid][6], 411);
    PlayerTextDrawSetPreviewRot(playerid, pVehTD[playerid][6], -15.0, 0.0, -35.0, 0.95);
    PlayerTextDrawBackgroundColor(playerid, pVehTD[playerid][6], 0x00000000);

    // 7, 8, 9 = Dados do Veículo (Modelo, Placa, Status)
    new Float:infoY = 230.0;
    for(new i = 7; i <= 9; i++)
    {
        pVehTD[playerid][i] = CreatePlayerTextDraw(playerid, 463.0, infoY, "---");
        PlayerTextDrawFont(playerid, pVehTD[playerid][i], 1);
        PlayerTextDrawLetterSize(playerid, pVehTD[playerid][i], 0.21, 1.0);
        PlayerTextDrawColor(playerid, pVehTD[playerid][i], 0xDCDDE1FF);
        PlayerTextDrawSetOutline(playerid, pVehTD[playerid][i], 0);
        PlayerTextDrawSetShadow(playerid, pVehTD[playerid][i], 0);
        infoY += 13.0;
    }

    // 10..14 = 5 Botões Clicáveis de Ação
    new Float:btnY = 276.0;
    for(new b = 10; b <= 14; b++)
    {
        pVehTD[playerid][b] = CreatePlayerTextDraw(playerid, 463.0, btnY, "Opcao");
        PlayerTextDrawFont(playerid, pVehTD[playerid][b], 1);
        PlayerTextDrawLetterSize(playerid, pVehTD[playerid][b], 0.22, 1.05);
        PlayerTextDrawColor(playerid, pVehTD[playerid][b], 0xF5F6FAFF);
        PlayerTextDrawSetOutline(playerid, pVehTD[playerid][b], 0);
        PlayerTextDrawSetShadow(playerid, pVehTD[playerid][b], 0);
        PlayerTextDrawTextSize(playerid, pVehTD[playerid][b], 624.0, 12.0);
        PlayerTextDrawSetSelectable(playerid, pVehTD[playerid][b], 1);
        btnY += 15.0;
    }
}

stock DestruirTextDrawsVehMenu(playerid)
{
    for(new i = 0; i <= 14; i++)
    {
        if(pVehTD[playerid][i] != PlayerText:INVALID_TEXT_DRAW)
        {
            PlayerTextDrawDestroy(playerid, pVehTD[playerid][i]);
            pVehTD[playerid][i] = PlayerText:INVALID_TEXT_DRAW;
        }
    }
    pVehMenuAberto[playerid] = false;
    pVehSlotSelecionado[playerid] = 0;
}

stock AtualizarDadosSlotVehMenu(playerid, slot)
{
    pVehSlotSelecionado[playerid] = slot;

    PlayerTextDrawColor(playerid, pVehTD[playerid][3], (slot == 0) ? 0x00E5FFFF : 0x95A5A6FF);
    PlayerTextDrawColor(playerid, pVehTD[playerid][4], (slot == 1) ? 0x00E5FFFF : 0x95A5A6FF);
    PlayerTextDrawShow(playerid, pVehTD[playerid][3]);
    PlayerTextDrawShow(playerid, pVehTD[playerid][4]);

    if(VeiculoInfo[playerid][slot][vDono] == 1)
    {
        new modelo = VeiculoInfo[playerid][slot][vModelo];
        new nome[32];
        GetNomeVeiculoMenu(modelo, nome);

        PlayerTextDrawSetPreviewModel(playerid, pVehTD[playerid][6], modelo);
        PlayerTextDrawShow(playerid, pVehTD[playerid][6]);

        new str[64];
        format(str, sizeof(str), "Modelo: ~w~%s (%d)", nome, modelo);
        PlayerTextDrawSetString(playerid, pVehTD[playerid][7], str);

        if(strlen(VeiculoInfo[playerid][slot][vPlaca]) < 3)
            format(str, sizeof(str), "Placa: ~r~SEM PLACA");
        else
            format(str, sizeof(str), "Placa: ~g~%s", VeiculoInfo[playerid][slot][vPlaca]);
        PlayerTextDrawSetString(playerid, pVehTD[playerid][8], str);

        new bool:spawnado = (VeiculoPessoal[playerid][slot] != INVALID_VEHICLE_ID && IsValidVehicle(VeiculoPessoal[playerid][slot]));
        format(str, sizeof(str), "Status: %s", spawnado ? ("~g~Na Cidade") : ("~y~Guardado"));
        PlayerTextDrawSetString(playerid, pVehTD[playerid][9], str);

        PlayerTextDrawSetString(playerid, pVehTD[playerid][10], "~w~1. Localizar Veiculo");
        PlayerTextDrawSetString(playerid, pVehTD[playerid][11], "~w~2. Trancar / Destrancar");
		PlayerTextDrawSetString(playerid, pVehTD[playerid][12], "~w~3. Estacionar Aqui");
		PlayerTextDrawSetString(playerid, pVehTD[playerid][13], "~w~4. Registrar / Atualizar Placa");
		PlayerTextDrawSetString(playerid, pVehTD[playerid][14], "~r~5. Vender Veiculo");
	}
	else
	{
		PlayerTextDrawHide(playerid, pVehTD[playerid][6]);
		PlayerTextDrawSetString(playerid, pVehTD[playerid][7], "Modelo: ~w~Slot Vazio");
		PlayerTextDrawSetString(playerid, pVehTD[playerid][8], "Placa: ---");
		PlayerTextDrawSetString(playerid, pVehTD[playerid][9], "Status: Disponivel");
		PlayerTextDrawSetString(playerid, pVehTD[playerid][10], "---");
		PlayerTextDrawSetString(playerid, pVehTD[playerid][11], "---");
		PlayerTextDrawSetString(playerid, pVehTD[playerid][12], "---");
		PlayerTextDrawSetString(playerid, pVehTD[playerid][13], "---");
		PlayerTextDrawSetString(playerid, pVehTD[playerid][14], "---");
	}
	for(new i = 7; i <= 14; i++)
	PlayerTextDrawShow(playerid, pVehTD[playerid][i]);
	}
	stock AbrirVehMenu(playerid)
	{
		if(pVehMenuAberto[playerid])
		{
			DestruirTextDrawsVehMenu(playerid);
		}

		CriarTextDrawsVehMenu(playerid);
		for(new i = 0; i <= 14; i++)
		{
			PlayerTextDrawShow(playerid, pVehTD[playerid][i]);
		}

		pVehMenuAberto[playerid] = true;
		pVehMenuTickAbertura[playerid] = GetTickCount();
		AtualizarDadosSlotVehMenu(playerid, 0);
		SelectTextDraw(playerid, 0x00E5FFFF);
	}

	stock FecharVehMenu(playerid)
	{
		if(pVehMenuAberto[playerid])
		{
			pVehMenuAberto[playerid] = false;
			CancelSelectTextDraw(playerid);
			DestruirTextDrawsVehMenu(playerid);
		}
	}

forward AbrirVehMenuCelular(playerid);
public AbrirVehMenuCelular(playerid)
{
    AbrirVehMenu(playerid);
    return 1;
}


CMD:veiculo(playerid, params[])
{
    if(!IsPlayerConnected(playerid)) return 1;

    new x_Emprego[34];
    if(sscanf(params, "s[34]", x_Emprego))
    {
        AbrirVehMenu(playerid);
        return 1;
    }
    if(strcmp(x_Emprego, "ajuda", true) == 0)
    {
        AbrirVehMenu(playerid);
        return 1;
    }
    if(strcmp(x_Emprego, "estacionar", true) == 0)
    {
        new vehicle = GetPlayerVehicleID(playerid);
        new slotEncontrado = -1;
        for(new s = 0; s < MAX_VEICULOS_PLAYER; s++)
        {
            if(VeiculoInfo[playerid][s][vDono] == 1 && VeiculoPessoal[playerid][s] == vehicle)
            {
                slotEncontrado = s;
                break;
            }
        }
        if(GetPlayerState(playerid) == PLAYER_STATE_DRIVER && slotEncontrado != -1)
            EstacionarVeh(playerid, slotEncontrado);
        else
            SendClientMessage(playerid, COR_START, "ERRO, INFO: {818689}Voce precisa estar dirigindo um dos seus veiculos pessoais{ffffff}!");
        return 1;
    }
    if(strcmp(x_Emprego, "trancar", true) == 0)
    {
        TrancarCarroConce(playerid);
        return 1;
    }
    if(strcmp(x_Emprego, "localizar", true) == 0)
    {
        AbrirVehMenu(playerid);
        return 1;
    }
    if(strcmp(x_Emprego, "placa", true) == 0)
    {
        AbrirVehMenu(playerid);
        return 1;
    }
    if(strcmp(x_Emprego, "vender", true) == 0)
    {
        AbrirVehMenu(playerid);
        return 1;
    }
    return 1;
}

CMD:meusveiculos(playerid, params[])
{
    return cmd_veiculo(playerid, "");
}

// =========================================================================
// HOOKS DAS CALLBACKS (ALS - COMPATÍVEL COM OPEN.MP)
// =========================================================================

public OnPlayerDisconnect(playerid, reason)
{
    if(pVehMenuAberto[playerid])
    {
        DestruirTextDrawsVehMenu(playerid);
    }

    #if defined VM_OnPlayerDisconnect
        return VM_OnPlayerDisconnect(playerid, reason);
    #else
        return 1;
    #endif
}
#if defined _ALS_OnPlayerDisconnect
    #undef OnPlayerDisconnect
#else
    #define _ALS_OnPlayerDisconnect
#endif
#define OnPlayerDisconnect VM_OnPlayerDisconnect
#if defined VM_OnPlayerDisconnect
    forward VM_OnPlayerDisconnect(playerid, reason);
#endif

public OnPlayerClickTextDraw(playerid, Text:clickedid)
{
    if(pVehMenuAberto[playerid] && clickedid == Text:INVALID_TEXT_DRAW)
    {
        if(GetTickCount() - pVehMenuTickAbertura[playerid] < 500)
            return 1;

        FecharVehMenu(playerid);
        return 1;
    }

    #if defined VM_OnPlayerClickTextDraw
        return VM_OnPlayerClickTextDraw(playerid, clickedid);
    #else
        return 0;
    #endif
}
#if defined _ALS_OnPlayerClickTextDraw
    #undef OnPlayerClickTextDraw
#else
    #define _ALS_OnPlayerClickTextDraw
#endif
#define OnPlayerClickTextDraw VM_OnPlayerClickTextDraw
#if defined VM_OnPlayerClickTextDraw
    forward VM_OnPlayerClickTextDraw(playerid, Text:clickedid);
#endif

public OnPlayerClickPlayerTextDraw(playerid, PlayerText:playertextid)
{
    if(pVehMenuAberto[playerid])
    {
        // Fechar [X]
        if(playertextid == pVehTD[playerid][2])
        {
            FecharVehMenu(playerid);
            return 1;
        }

        // Trocar para Slot 1 ou Slot 2
        if(playertextid == pVehTD[playerid][3])
        {
            AtualizarDadosSlotVehMenu(playerid, 0);
            return 1;
        }
        if(playertextid == pVehTD[playerid][4])
        {
            AtualizarDadosSlotVehMenu(playerid, 1);
            return 1;
        }

        new slot = pVehSlotSelecionado[playerid];
        if(VeiculoInfo[playerid][slot][vDono] != 1)
            return SendClientMessage(playerid, 0xfa4c4cff, "{fa4c4c}ERRO: {ffffff}Este slot esta vazio!");

        // 1. Localizar Veículo
        if(playertextid == pVehTD[playerid][10])
        {
            FecharVehMenu(playerid);
            LocalizarVeiculoSlot(playerid, slot);
            return 1;
        }

        // 2. Trancar / Destrancar
        if(playertextid == pVehTD[playerid][11])
        {
            TrancarCarroConce(playerid);
            return 1;
        }

        // 3. Estacionar Aqui
        if(playertextid == pVehTD[playerid][12])
        {
            new vehicle = GetPlayerVehicleID(playerid);
            if(GetPlayerState(playerid) == PLAYER_STATE_DRIVER && VeiculoPessoal[playerid][slot] == vehicle)
            {
                FecharVehMenu(playerid);
                EstacionarVeh(playerid, slot);
            }
            else
            {
                SendClientMessage(playerid, COR_START, "ERRO, INFO: {818689}Voce precisa estar dirigindo este veiculo para estacionar{ffffff}!");
            }
            return 1;
        }

        // 4. Registrar / Atualizar Placa
        if(playertextid == pVehTD[playerid][13])
        {
            if(strlen(VeiculoInfo[playerid][slot][vPlaca]) < 5 || (strfind(VeiculoInfo[playerid][slot][vPlaca], "AVK-", true) != 0 && strfind(VeiculoInfo[playerid][slot][vPlaca], "VB-", true) != 0))
            {
                new numero = 1 + random(9999);
                format(VeiculoInfo[playerid][slot][vPlaca], 128, "VB-%04d", numero);
                SalvarVeiculosConce(playerid);

                new veh = VeiculoPessoal[playerid][slot];
                if(veh != INVALID_VEHICLE_ID && IsValidVehicle(veh))
                {
                    new cor1, cor2;
                    GetVehicleColor(veh, cor1, cor2);
                    SetVehicleNumberPlate(veh, VeiculoInfo[playerid][slot][vPlaca]);
                    ChangeVehicleColor(veh, cor1, cor2);
                }
                SendClientMessage(playerid, COR_START, "{00E5FF}[DETRAN]{ffffff} Placa registrada e atualizada com sucesso!");
            }
            else
            {
                new Str2[128];
                format(Str2, sizeof(Str2), "{00E5FF}[DETRAN]{ffffff} Seu veiculo do Slot %d ja possui a placa registrada: {df5454}%s", slot + 1, VeiculoInfo[playerid][slot][vPlaca]);
                SendClientMessage(playerid, COR_START, Str2);
            }
            AtualizarDadosSlotVehMenu(playerid, slot);
            return 1;
        }

        // 5. Vender Veículo (Abre diálogo de confirmação)
        if(playertextid == pVehTD[playerid][14])
        {
            FecharVehMenu(playerid);
            new nome[32], strConf[180];
            GetNomeVeiculoMenu(VeiculoInfo[playerid][slot][vModelo], nome);
            format(strConf, sizeof(strConf), "{FFFFFF}Tem certeza que deseja vender o seu veiculo do {00E5FF}Slot %d{FFFFFF}?\n\nModelo: {00E5FF}%s\n{FFFFFF}Placa: {df5454}%s", slot + 1, nome, VeiculoInfo[playerid][slot][vPlaca]);
            ShowPlayerDialog(playerid, DIALOG_VEH_VENDER_CONFIRMAR, DIALOG_STYLE_MSGBOX, "Confirmar Venda de Veiculo", strConf, "Vender", "Cancelar");
            return 1;
        }
        return 1;
    }

    #if defined VM_OnPlayerClickPlayerTextDraw
        return VM_OnPlayerClickPlayerTextDraw(playerid, playertextid);
    #else
        return 0;
    #endif
}

#if defined _ALS_OnPlayerClickPlayerTextDraw
    #undef OnPlayerClickPlayerTextDraw
#else
    #define _ALS_OnPlayerClickPlayerTextDraw
#endif
#define OnPlayerClickPlayerTextDraw VM_OnPlayerClickPlayerTextDraw
#if defined VM_OnPlayerClickPlayerTextDraw
    forward VM_OnPlayerClickPlayerTextDraw(playerid, PlayerText:playertextid);
#endif

public OnDialogResponse(playerid, dialogid, response, listitem, inputtext[])
{
    if(dialogid == DIALOG_VEH_VENDER_CONFIRMAR)
    {
        if(!response) return 1;
        new slot = pVehSlotSelecionado[playerid];
        if(VeiculoInfo[playerid][slot][vDono] == 1)
        {
            VenderVeiculo(playerid, slot);
        }
        return 1;
    }

    #if defined VM_OnDialogResponse
        return VM_OnDialogResponse(playerid, dialogid, response, listitem, inputtext);
    #else
        return 0;
    #endif
}
#if defined _ALS_OnDialogResponse
    #undef OnDialogResponse
#else
    #define _ALS_OnDialogResponse
#endif
#define OnDialogResponse VM_OnDialogResponse
#if defined VM_OnDialogResponse
    forward VM_OnDialogResponse(playerid, dialogid, response, listitem, inputtext[]);
#endif

