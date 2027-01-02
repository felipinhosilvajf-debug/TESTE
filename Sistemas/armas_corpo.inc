#if defined _armas_corpo_included
    #endinput
#endif
#define _armas_corpo_included

// Slots reservados (6 a 9 para não conflitar com VIP/Acessórios/Colete)
#define SLOT_ARMA_PRIMARIA      6   // Fuzis / Escopetas / Sniper (Costas)
#define SLOT_ARMA_SECUNDARIA    7   // Submetralhadoras / MP5 (Costas/Peito)
#define SLOT_ARMA_PISTOLA       8   // Pistolas / Desert Eagle (Coxa)
#define SLOT_ARMA_BRANCA        9   // Taco / Katana / Faca (Costas/Cintura)

static bool:pArmasCorpoAtivo[MAX_PLAYERS] = { true, ... };
static pUltimoObjArma[MAX_PLAYERS][4]; // Guarda o modelo atual anexado em cada categoria

stock GetModeloObjetoArma(weaponid)
{
    switch(weaponid)
    {
        case 4:  return 335; // Faca
        case 5:  return 336; // Taco de Baseball
        case 8:  return 339; // Katana
        case 22: return 346; // Colt 45
        case 23: return 347; // Silenced 9mm
        case 24: return 348; // Desert Eagle
        case 25: return 349; // Shotgun
        case 26: return 350; // Sawnoff Shotgun
        case 27: return 351; // Combat Shotgun
        case 28: return 352; // Micro Uzi
        case 29: return 353; // MP5
        case 30: return 355; // AK-47
        case 31: return 356; // M4
        case 32: return 372; // Tec-9
        case 33: return 357; // Country Rifle
        case 34: return 358; // Sniper Rifle
    }
    return 0;
}

stock LimparArmasNoCorpo(playerid)
{
    new slots[4] = { SLOT_ARMA_PRIMARIA, SLOT_ARMA_SECUNDARIA, SLOT_ARMA_PISTOLA, SLOT_ARMA_BRANCA };
    for(new i = 0; i < 4; i++)
    {
        if(IsPlayerAttachedObjectSlotUsed(playerid, slots[i]))
            RemovePlayerAttachedObject(playerid, slots[i]);
        pUltimoObjArma[playerid][i] = 0;
    }
}

stock AtualizarArmasNoCorpo(playerid)
{
    if(!pArmasCorpoAtivo[playerid] || GetPlayerState(playerid) == PLAYER_STATE_WASTED || GetPlayerState(playerid) == PLAYER_STATE_SPECTATING)
    {
        LimparArmasNoCorpo(playerid);
        return;
    }

    new armaNaMao = GetPlayerWeapon(playerid);
    new objEncontrado[4] = { 0, 0, 0, 0 };

    // Lê os 13 slots de armas do jogador
    for(new s = 1; s <= 7; s++)
    {
        new weap, ammo;
        GetPlayerWeaponData(playerid, s, weap, ammo);

        if(weap > 0 && ammo > 0 && weap != armaNaMao)
        {
            new model = GetModeloObjetoArma(weap);
            if(model == 0) continue;

            if(s == 3 || s == 5 || s == 6) // Escopetas, Fuzis e Rifles -> Costas
                objEncontrado[0] = model;
            else if(s == 4) // SMGs (MP5, Uzi, Tec-9)
                objEncontrado[1] = model;
            else if(s == 2) // Pistolas (Deagle, 9mm) -> Coxa
                objEncontrado[2] = model;
            else if(s == 1) // Armas Brancas (Katana, Taco, Faca)
                objEncontrado[3] = model;
        }
    }

    // 0: Primária (Costas - Osso 1: Spine)
    if(objEncontrado[0] != pUltimoObjArma[playerid][0])
    {
        if(IsPlayerAttachedObjectSlotUsed(playerid, SLOT_ARMA_PRIMARIA))
            RemovePlayerAttachedObject(playerid, SLOT_ARMA_PRIMARIA);

        if(objEncontrado[0] != 0)
            SetPlayerAttachedObject(playerid, SLOT_ARMA_PRIMARIA, objEncontrado[0], 1, 0.16, -0.14, 0.0, 0.0, 155.0, 0.0);

        pUltimoObjArma[playerid][0] = objEncontrado[0];
    }

    // 1: Secundária / SMG (Peito/Costas - Osso 1: Spine)
    if(objEncontrado[1] != pUltimoObjArma[playerid][1])
    {
        if(IsPlayerAttachedObjectSlotUsed(playerid, SLOT_ARMA_SECUNDARIA))
            RemovePlayerAttachedObject(playerid, SLOT_ARMA_SECUNDARIA);

        if(objEncontrado[1] != 0)
            SetPlayerAttachedObject(playerid, SLOT_ARMA_SECUNDARIA, objEncontrado[1], 1, 0.18, 0.13, -0.05, 0.0, -35.0, 0.0);

        pUltimoObjArma[playerid][1] = objEncontrado[1];
    }

    // 2: Pistola (Coxa Direita - Osso 8: Right Thigh)
    if(objEncontrado[2] != pUltimoObjArma[playerid][2])
    {
        if(IsPlayerAttachedObjectSlotUsed(playerid, SLOT_ARMA_PISTOLA))
            RemovePlayerAttachedObject(playerid, SLOT_ARMA_PISTOLA);

        if(objEncontrado[2] != 0)
            SetPlayerAttachedObject(playerid, SLOT_ARMA_PISTOLA, objEncontrado[2], 8, 0.0, -0.04, 0.09, -90.0, 0.0, 0.0);

        pUltimoObjArma[playerid][2] = objEncontrado[2];
    }

    // 3: Arma Branca (Costas - Osso 1: Spine)
    if(objEncontrado[3] != pUltimoObjArma[playerid][3])
    {
        if(IsPlayerAttachedObjectSlotUsed(playerid, SLOT_ARMA_BRANCA))
            RemovePlayerAttachedObject(playerid, SLOT_ARMA_BRANCA);

        if(objEncontrado[3] != 0)
            SetPlayerAttachedObject(playerid, SLOT_ARMA_BRANCA, objEncontrado[3], 1, 0.22, -0.13, -0.08, 0.0, 145.0, 0.0);

        pUltimoObjArma[playerid][3] = objEncontrado[3];
    }
}

// Comando opcional para o jogador ativar/desativar visualmente para si
CMD:armascorpo(playerid, params[])
{
    pArmasCorpoAtivo[playerid] = !pArmasCorpoAtivo[playerid];
    if(pArmasCorpoAtivo[playerid])
    {
        AtualizarArmasNoCorpo(playerid);
        SendClientMessage(playerid, -1, "{00E5FF}[INFO]{FFFFFF} Exibicao de armas no corpo {2ECC71}ATIVADA{FFFFFF}.");
    }
    else
    {
        LimparArmasNoCorpo(playerid);
        SendClientMessage(playerid, -1, "{00E5FF}[INFO]{FFFFFF} Exibicao de armas no corpo {FF4757}DESATIVADA{FFFFFF}.");
    }
    return 1;
}

// =========================================================================
// HOOKS ALS (OPEN.MP)
// =========================================================================

public OnPlayerConnect(playerid)
{
    pArmasCorpoAtivo[playerid] = true;
    for(new i = 0; i < 4; i++) pUltimoObjArma[playerid][i] = 0;

    #if defined AC_OnPlayerConnect
        return AC_OnPlayerConnect(playerid);
    #else
        return 1;
    #endif
}
#if defined _ALS_OnPlayerConnect
    #undef OnPlayerConnect
#else
    #define _ALS_OnPlayerConnect
#endif
#define OnPlayerConnect AC_OnPlayerConnect
#if defined AC_OnPlayerConnect
    forward AC_OnPlayerConnect(playerid);
#endif

public OnPlayerUpdate(playerid)
{
    AtualizarArmasNoCorpo(playerid);

    #if defined AC_OnPlayerUpdate
        return AC_OnPlayerUpdate(playerid);
    #else
        return 1;
    #endif
}
#if defined _ALS_OnPlayerUpdate
    #undef OnPlayerUpdate
#else
    #define _ALS_OnPlayerUpdate
#endif
#define OnPlayerUpdate AC_OnPlayerUpdate
#if defined AC_OnPlayerUpdate
    forward AC_OnPlayerUpdate(playerid);
#endif

public OnPlayerDeath(playerid, killerid, reason)
{
    LimparArmasNoCorpo(playerid);

    #if defined AC_OnPlayerDeath
        return AC_OnPlayerDeath(playerid, killerid, reason);
    #else
        return 1;
    #endif
}
#if defined _ALS_OnPlayerDeath
    #undef OnPlayerDeath
#else
    #define _ALS_OnPlayerDeath
#endif
#define OnPlayerDeath AC_OnPlayerDeath
#if defined AC_OnPlayerDeath
    forward AC_OnPlayerDeath(playerid, killerid, reason);
#endif
