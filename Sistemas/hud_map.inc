#if defined _hud_armas_included
    #endinput
#endif
#define _hud_armas_included

new PlayerText:HudCard[MAX_PLAYERS];
new PlayerText:HudArmaIcon[MAX_PLAYERS];
new PlayerText:HudAmmoText[MAX_PLAYERS];
new PlayerText:HudVidaBg[MAX_PLAYERS];
new PlayerText:HudVidaBar[MAX_PLAYERS];
new PlayerText:HudColeteBg[MAX_PLAYERS];
new PlayerText:HudColeteBar[MAX_PLAYERS];
new PlayerText:HudWantedText[MAX_PLAYERS];
new HudStatusTimer[MAX_PLAYERS];
new bool:HudCriado[MAX_PLAYERS];

stock CriarHudStatus(playerid)
{
    if(HudCriado[playerid]) return 1;
    HudCriado[playerid] = true;

    // Caixa escura larga cobrindo todo o HUD superior direito nativo (X: 478..632, Y: 20..112)
    HudCard[playerid] = CreatePlayerTextDraw(playerid, 478.0, 20.0, "_");
    PlayerTextDrawUseBox(playerid, HudCard[playerid], 1);
    PlayerTextDrawBoxColor(playerid, HudCard[playerid], 0x0E1015FF);
    PlayerTextDrawTextSize(playerid, HudCard[playerid], 632.0, 0.0);
    PlayerTextDrawLetterSize(playerid, HudCard[playerid], 0.0, 10.2);

    // Icone compacto da Arma
    HudArmaIcon[playerid] = CreatePlayerTextDraw(playerid, 484.0, 24.0, "hud:fist");
    PlayerTextDrawFont(playerid, HudArmaIcon[playerid], 4);
    PlayerTextDrawTextSize(playerid, HudArmaIcon[playerid], 34.0, 34.0);
    PlayerTextDrawColor(playerid, HudArmaIcon[playerid], 0xFFFFFFFF);

    // Municao
    HudAmmoText[playerid] = CreatePlayerTextDraw(playerid, 624.0, 34.0, "DESARMADO");
    PlayerTextDrawAlignment(playerid, HudAmmoText[playerid], 3);
    PlayerTextDrawFont(playerid, HudAmmoText[playerid], 2);
    PlayerTextDrawLetterSize(playerid, HudAmmoText[playerid], 0.20, 1.0);
    PlayerTextDrawColor(playerid, HudAmmoText[playerid], 0xFFFFFFFF);

    // Barra de Vida (Compacta)
    HudVidaBg[playerid] = CreatePlayerTextDraw(playerid, 486.0, 64.0, "LD_SPAC:white");
    PlayerTextDrawFont(playerid, HudVidaBg[playerid], 4);
    PlayerTextDrawTextSize(playerid, HudVidaBg[playerid], 138.0, 5.5);
    PlayerTextDrawColor(playerid, HudVidaBg[playerid], 0x252830FF);

    HudVidaBar[playerid] = CreatePlayerTextDraw(playerid, 486.0, 64.0, "LD_SPAC:white");
    PlayerTextDrawFont(playerid, HudVidaBar[playerid], 4);
    PlayerTextDrawTextSize(playerid, HudVidaBar[playerid], 138.0, 5.5);
    PlayerTextDrawColor(playerid, HudVidaBar[playerid], 0x2EE59DFF);

    // Barra de Colete (Compacta)
    HudColeteBg[playerid] = CreatePlayerTextDraw(playerid, 486.0, 73.0, "LD_SPAC:white");
    PlayerTextDrawFont(playerid, HudColeteBg[playerid], 4);
    PlayerTextDrawTextSize(playerid, HudColeteBg[playerid], 138.0, 5.5);
    PlayerTextDrawColor(playerid, HudColeteBg[playerid], 0x252830FF);

    HudColeteBar[playerid] = CreatePlayerTextDraw(playerid, 486.0, 73.0, "LD_SPAC:white");
    PlayerTextDrawFont(playerid, HudColeteBar[playerid], 4);
    PlayerTextDrawTextSize(playerid, HudColeteBar[playerid], 138.0, 5.5);
    PlayerTextDrawColor(playerid, HudColeteBar[playerid], 0x00B4D8FF);

    // Nivel de Procurado
    HudWantedText[playerid] = CreatePlayerTextDraw(playerid, 624.0, 84.0, "~w~PROCURADO: ~y~0");
    PlayerTextDrawAlignment(playerid, HudWantedText[playerid], 3);
    PlayerTextDrawFont(playerid, HudWantedText[playerid], 2);
    PlayerTextDrawLetterSize(playerid, HudWantedText[playerid], 0.19, 0.95);
    PlayerTextDrawColor(playerid, HudWantedText[playerid], 0xFFFFFFFF);

    PlayerTextDrawShow(playerid, HudCard[playerid]);
    PlayerTextDrawShow(playerid, HudArmaIcon[playerid]);
    PlayerTextDrawShow(playerid, HudAmmoText[playerid]);
    PlayerTextDrawShow(playerid, HudVidaBg[playerid]);
    PlayerTextDrawShow(playerid, HudVidaBar[playerid]);
    PlayerTextDrawShow(playerid, HudColeteBg[playerid]);
    PlayerTextDrawShow(playerid, HudColeteBar[playerid]);
    PlayerTextDrawShow(playerid, HudWantedText[playerid]);

    HudStatusTimer[playerid] = SetTimerEx("AtualizarHudStatus", 300, true, "i", playerid);
    return 1;
}

stock GetWeaponSpriteName(weaponid, dest[], len = sizeof(dest))
{
    switch(weaponid)
    {
        case 22: format(dest, len, "hud:colt45");
        case 23: format(dest, len, "hud:silenced");
        case 24: format(dest, len, "hud:desert_eagle");
        case 25: format(dest, len, "hud:chromegun");
        case 26: format(dest, len, "hud:sawnoff");
        case 27: format(dest, len, "hud:shotgspa");
        case 28: format(dest, len, "hud:micro_uzi");
        case 29: format(dest, len, "hud:mp5lng");
        case 30: format(dest, len, "hud:ak47");
        case 31: format(dest, len, "hud:m4");
        case 32: format(dest, len, "hud:tec9");
        case 33: format(dest, len, "hud:cuntgun");
        case 34: format(dest, len, "hud:sniper");
        default: format(dest, len, "hud:fist");
    }
}

forward AtualizarHudStatus(playerid);
public AtualizarHudStatus(playerid)
{
    if(!IsPlayerConnected(playerid)) return 0;

    new Float:hp, Float:armour;
    GetPlayerHealth(playerid, hp);
    GetPlayerArmour(playerid, armour);
    if(hp > 100.0) hp = 100.0;
    if(armour > 100.0) armour = 100.0;

    PlayerTextDrawTextSize(playerid, HudVidaBar[playerid], (hp / 100.0) * 138.0, 5.5);
    PlayerTextDrawShow(playerid, HudVidaBar[playerid]);

    PlayerTextDrawTextSize(playerid, HudColeteBar[playerid], (armour / 100.0) * 138.0, 5.5);
    PlayerTextDrawShow(playerid, HudColeteBar[playerid]);

    new wanted = GetPlayerWantedLevel(playerid);
    new wStr;
    format(wStr, sizeof(wStr), "~w~PROCURADO: ~y~%d", wanted);
    PlayerTextDrawSetString(playerid, HudWantedText[playerid], wStr);

    new weap = GetPlayerWeapon(playerid);
    new ammo = GetPlayerAmmo(playerid);
    new sprite, aStr;
    GetWeaponSpriteName(weap, sprite);

    PlayerTextDrawSetString(playerid, HudArmaIcon[playerid], sprite);
    if(weap == 0 || weap == 1) format(aStr, sizeof(aStr), "DESARMADO");
    else format(aStr, sizeof(aStr), "%d", ammo);
    PlayerTextDrawSetString(playerid, HudAmmoText[playerid], aStr);

    return 1;
}

public OnPlayerSpawn(playerid)
{
    CriarHudStatus(playerid);
    #if defined HUDArmas_OnPlayerSpawn
        return HUDArmas_OnPlayerSpawn(playerid);
    #else
        return 1;
    #endif
}
#if defined _ALS_OnPlayerSpawn
    #undef OnPlayerSpawn
#else
    #define _ALS_OnPlayerSpawn
#endif
#define OnPlayerSpawn HUDArmas_OnPlayerSpawn
#if defined HUDArmas_OnPlayerSpawn
    forward HUDArmas_OnPlayerSpawn(playerid);
#endif

public OnPlayerDisconnect(playerid, reason)
{
    HudCriado[playerid] = false;
    KillTimer(HudStatusTimer[playerid]);
    #if defined HUDArmas_OnPlayerDisconnect
        return HUDArmas_OnPlayerDisconnect(playerid, reason);
    #else
        return 1;
    #endif
}
#if defined _ALS_OnPlayerDisconnect
    #undef OnPlayerDisconnect
#else
    #define _ALS_OnPlayerDisconnect
#endif
#define OnPlayerDisconnect HUDArmas_OnPlayerDisconnect
#if defined HUDArmas_OnPlayerDisconnect
    forward HUDArmas_OnPlayerDisconnect(playerid, reason);
#endif
