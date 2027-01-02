#if defined _hud_armas_included
    #endinput
#endif
#define _hud_armas_included

new PlayerText:MiniCelCorpo[MAX_PLAYERS];
new PlayerText:MiniCelTela[MAX_PLAYERS];
new PlayerText:MiniCelTopo[MAX_PLAYERS];
new PlayerText:MiniCelIcone[MAX_PLAYERS];
new PlayerText:MiniCelDica[MAX_PLAYERS];
new PlayerText:MiniCelBotao[MAX_PLAYERS];
new bool:MiniCelCriado[MAX_PLAYERS];
new bool:MiniCelVisivel[MAX_PLAYERS];

stock CriarMiniCelular(playerid)
{
    if(MiniCelCriado[playerid]) return 1;
    MiniCelCriado[playerid] = true;

    // 1. Corpo Branco do Mini Celular (X: 594.0 -> 598.2)
    MiniCelCorpo[playerid] = CreatePlayerTextDraw(playerid, 598.2, 366.0, "LD_SPAC:white");
    PlayerTextDrawFont(playerid, MiniCelCorpo[playerid], 4);
    PlayerTextDrawTextSize(playerid, MiniCelCorpo[playerid], 28.0, 52.0);
    PlayerTextDrawColor(playerid, MiniCelCorpo[playerid], 0xF5F7FAFF);
    PlayerTextDrawSetSelectable(playerid, MiniCelCorpo[playerid], 1);

    // 2. Tela Interna (Azul Ciano Escuro) (X: 596.0 -> 600.2)
    MiniCelTela[playerid] = CreatePlayerTextDraw(playerid, 600.2, 371.0, "LD_SPAC:white");
    PlayerTextDrawFont(playerid, MiniCelTela[playerid], 4);
    PlayerTextDrawTextSize(playerid, MiniCelTela[playerid], 24.0, 41.0);
    PlayerTextDrawColor(playerid, MiniCelTela[playerid], 0x0C1926FF);
    PlayerTextDrawSetSelectable(playerid, MiniCelTela[playerid], 1);

    // 3. Alto-falante superior (X: 604.0 -> 608.2)
    MiniCelTopo[playerid] = CreatePlayerTextDraw(playerid, 608.2, 368.0, "LD_SPAC:white");
    PlayerTextDrawFont(playerid, MiniCelTopo[playerid], 4);
    PlayerTextDrawTextSize(playerid, MiniCelTopo[playerid], 8.0, 1.2);
    PlayerTextDrawColor(playerid, MiniCelTopo[playerid], 0x90A4AEFF);

    // 4. Logo VB na tela (X: 608.0 -> 612.2)
    MiniCelIcone[playerid] = CreatePlayerTextDraw(playerid, 612.2, 381.0, "VB");
    PlayerTextDrawAlignment(playerid, MiniCelIcone[playerid], 2);
    PlayerTextDrawFont(playerid, MiniCelIcone[playerid], 2);
    PlayerTextDrawLetterSize(playerid, MiniCelIcone[playerid], 0.16, 0.85);
    PlayerTextDrawColor(playerid, MiniCelIcone[playerid], 0x00E5FFFF);

    // 5. Mini frase "APERTE H" dentro da tela (X: 608.0 -> 612.2)
    MiniCelDica[playerid] = CreatePlayerTextDraw(playerid, 612.2, 394.0, "APERTE~n~~y~H");
    PlayerTextDrawAlignment(playerid, MiniCelDica[playerid], 2);
    PlayerTextDrawFont(playerid, MiniCelDica[playerid], 2);
    PlayerTextDrawLetterSize(playerid, MiniCelDica[playerid], 0.10, 0.65);
    PlayerTextDrawColor(playerid, MiniCelDica[playerid], 0xFFFFFFFF);

    // 6. Botao Home inferior (X: 606.0 -> 610.2)
    MiniCelBotao[playerid] = CreatePlayerTextDraw(playerid, 610.2, 413.5, "LD_POOL:ball");
    PlayerTextDrawFont(playerid, MiniCelBotao[playerid], 4);
    PlayerTextDrawTextSize(playerid, MiniCelBotao[playerid], 4.0, 3.5);
    PlayerTextDrawColor(playerid, MiniCelBotao[playerid], 0xB0BEC5FF);

    return 1;
}

stock MostrarHudStatus(playerid)
{
	if(GetPVarInt(playerid, "EmTutorial") == 1) return 1;
    if(!MiniCelCriado[playerid]) CriarMiniCelular(playerid);
    if(MiniCelVisivel[playerid]) return 1;

    MiniCelVisivel[playerid] = true;

    PlayerTextDrawShow(playerid, MiniCelCorpo[playerid]);
    PlayerTextDrawShow(playerid, MiniCelTela[playerid]);
    PlayerTextDrawShow(playerid, MiniCelTopo[playerid]);
    PlayerTextDrawShow(playerid, MiniCelIcone[playerid]);
    PlayerTextDrawShow(playerid, MiniCelDica[playerid]);
    PlayerTextDrawShow(playerid, MiniCelBotao[playerid]);
    return 1;
}

stock EsconderHudStatus(playerid)
{
    if(!MiniCelVisivel[playerid]) return 1;

    MiniCelVisivel[playerid] = false;

    PlayerTextDrawHide(playerid, MiniCelCorpo[playerid]);
    PlayerTextDrawHide(playerid, MiniCelTela[playerid]);
    PlayerTextDrawHide(playerid, MiniCelTopo[playerid]);
    PlayerTextDrawHide(playerid, MiniCelIcone[playerid]);
    PlayerTextDrawHide(playerid, MiniCelDica[playerid]);
    PlayerTextDrawHide(playerid, MiniCelBotao[playerid]);
    return 1;
}

stock ExecutarComandoCelular(playerid)
{
    CallRemoteFunction("AbrirCelularRemoto", "i", playerid);
    return 1;
}


// --- HOOK: Apertar N (KEY_NO) abre o /celular ---
public OnPlayerKeyStateChange(playerid, newkeys, oldkeys)
{
    if(MiniCelVisivel[playerid] && (newkeys & KEY_CTRL_BACK) && !(oldkeys & KEY_CTRL_BACK))
    {
        if(!IsPlayerInAnyVehicle(playerid))
        {
            ExecutarComandoCelular(playerid);
        }
    }
    #if defined MiniCel_OnPlayerKeyStateChange
        return MiniCel_OnPlayerKeyStateChange(playerid, newkeys, oldkeys);
    #else
        return 1;
    #endif
}
#if defined _ALS_OnPlayerKeyStateChange
    #undef OnPlayerKeyStateChange
#else
    #define _ALS_OnPlayerKeyStateChange
#endif
#define OnPlayerKeyStateChange MiniCel_OnPlayerKeyStateChange
#if defined MiniCel_OnPlayerKeyStateChange
    forward MiniCel_OnPlayerKeyStateChange(playerid, newkeys, oldkeys);
#endif

// --- HOOK: Clicar no Mini Celular tambem abre o /celular ---
public OnPlayerClickPlayerTextDraw(playerid, PlayerText:playertextid)
{
    if(MiniCelVisivel[playerid])
    {
        if(playertextid == MiniCelCorpo[playerid] || playertextid == MiniCelTela[playerid])
        {
            CancelSelectTextDraw(playerid);
            ExecutarComandoCelular(playerid);
            return 1;
        }
    }
    #if defined MiniCel_OPCPTD
        return MiniCel_OPCPTD(playerid, playertextid);
    #else
        return 0;
    #endif
}
#if defined _ALS_OnPlayerClickPlayerTD
    #undef OnPlayerClickPlayerTextDraw
#else
    #define _ALS_OnPlayerClickPlayerTD
#endif
#define OnPlayerClickPlayerTextDraw MiniCel_OPCPTD
#if defined MiniCel_OPCPTD
    forward MiniCel_OPCPTD(playerid, PlayerText:playertextid);
#endif

public OnPlayerDisconnect(playerid, reason)
{
    MiniCelCriado[playerid] = false;
    MiniCelVisivel[playerid] = false;
    #if defined MiniCel_OnPlayerDisconnect
        return MiniCel_OnPlayerDisconnect(playerid, reason);
    #else
        return 1;
    #endif
}
#if defined _ALS_OnPlayerDisconnect
    #undef OnPlayerDisconnect
#else
    #define _ALS_OnPlayerDisconnect
#endif
#define OnPlayerDisconnect MiniCel_OnPlayerDisconnect
#if defined MiniCel_OnPlayerDisconnect
    forward MiniCel_OnPlayerDisconnect(playerid, reason);
#endif
