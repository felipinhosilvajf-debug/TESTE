#if defined _pecas_veiculos_included
    #endinput
#endif
#define _pecas_veiculos_included

// =========================================================================
// DEFINIÇÕES E CONSTANTES
// =========================================================================
#define MAX_PECAS_CARRO         10
#define ATTACH_SLOT_PECA        9       // Slot de anexo (0 a 9) para evitar conflito com armas/acessórios
#define MAX_PECAS_NO_CHAO       4       // Limite de peças soltas por jogador

// IDs 100% VERIFICADOS DE PEÇAS DE CARRO DO GTA SA
// Modelos grandes de tuning escolhidos como aproximação visual (não são peças OEM).
#define OBJ_PECA_PORTA          1103
#define OBJ_PECA_CAPO           1103
#define OBJ_PECA_PORTAMALAS     1130
#define OBJ_PECA_RODA           1073    // Roda Shadow (wheel_sr6)

#define TEMPO_EXPIRAR_PECA      300000  // 5 minutos sem recolhimento
#define DISTANCIA_LABEL_PECA    8.0



// Enumeração das peças
enum e_TipoPeca {
    PECA_NENHUMA = -1,
    PECA_CAPO = 0,
    PECA_PORTA_MALAS,
    PECA_PORTA_FE,      // Frente Esquerda (Motorista)
    PECA_PORTA_FD,      // Frente Direita (Carona)
    PECA_PORTA_TE,      // Traseira Esquerda
    PECA_PORTA_TD,      // Traseira Direita
    PECA_RODA_FE,       // Roda Frente Esquerda
    PECA_RODA_FD,       // Roda Frente Direita
    PECA_RODA_TE,       // Roda Traseira Esquerda
    PECA_RODA_TD        // Roda Traseira Direita
};

enum e_DadosMecanica {
    bool:mecModoAtivo,
    mecVeiculoAlvo,
    e_TipoPeca:mecPecaNaMao,
    mecOrigemVeiculo,
    bool:mecServicoAtivo,
    bool:mecServicoInstalando,
    mecServicoProgresso,
    mecServicoTimer,
    e_TipoPeca:mecPecaServico,
    Float:mecInicioX,
    Float:mecInicioY,
    Float:mecInicioZ,
    PlayerText:mecTD[16] // 0-2 painel, 3-12 pecas, 13-15 progresso
};
static PlayerMecanica[MAX_PLAYERS][e_DadosMecanica];
static bool:VeiculoPecaEmServico[MAX_VEHICLES][MAX_PECAS_CARRO];

// Até quatro peças soltas por jogador. Os objetos são globais: todos podem vê-los.
static ObjetoPecaNoChao[MAX_PLAYERS][MAX_PECAS_NO_CHAO];
static Text3D:LabelPecaNoChao[MAX_PLAYERS][MAX_PECAS_NO_CHAO];
static TimerPecaNoChao[MAX_PLAYERS][MAX_PECAS_NO_CHAO];
static e_TipoPeca:TipoPecaNoChao[MAX_PLAYERS][MAX_PECAS_NO_CHAO];
static VeiculoOrigemPecaNoChao[MAX_PLAYERS][MAX_PECAS_NO_CHAO];

stock ObterModeloObjetoPeca(e_TipoPeca:peca) {
    switch (peca) {
        case PECA_NENHUMA: return 0;
        case PECA_CAPO: return OBJ_PECA_CAPO;
        case PECA_PORTA_MALAS: return OBJ_PECA_PORTAMALAS;
        case PECA_PORTA_FE, PECA_PORTA_FD, PECA_PORTA_TE, PECA_PORTA_TD: return OBJ_PECA_PORTA;
        case PECA_RODA_FE, PECA_RODA_FD, PECA_RODA_TE, PECA_RODA_TD: return OBJ_PECA_RODA;
    }
    return 0;
}

forward _AtualizarServicoPeca(playerid);
forward _CancelarServicoPeca(playerid, const motivo[]);

static const NomePecas[MAX_PECAS_CARRO][24] = {
    "Capo",
    "Porta-Malas",
    "Porta Motorista",
    "Porta Carona",
    "Porta Tras. Esq.",
    "Porta Tras. Dir.",
    "Roda Diant. Esq.",
    "Roda Diant. Dir.",
    "Roda Tras. Esq.",
    "Roda Tras. Dir."
};

// =========================================================================
// FUNÇÕES DE EXTENSÃO (DECLARADAS ANTES PARA EVITAR WARNING 208)
// =========================================================================
stock e_TipoPeca:GetPlayerHoldingVehiclePart(playerid) {
    return PlayerMecanica[playerid][mecPecaNaMao];
}

stock bool:OnPlayerRemoveVehiclePart(playerid, vehicleid, e_TipoPeca:peca) {
    #pragma unused playerid, vehicleid, peca
    return true;
}

stock bool:OnPlayerInstallVehiclePart(playerid, vehicleid, e_TipoPeca:peca) {
    #pragma unused playerid, vehicleid, peca
    return true;
}

// =========================================================================
// MANIPULAÇÃO DE BITS DE DANO DO VEÍCULO
// =========================================================================
stock bool:VerificarPecaRemovida(vehicleid, e_TipoPeca:peca) {
    new panels, doors, lights, tires;
    GetVehicleDamageStatus(vehicleid, panels, doors, lights, tires);

    switch(peca) {
        case PECA_CAPO:         return ((doors & 0xFF) == 4);
        case PECA_PORTA_MALAS:  return (((doors >> 8) & 0xFF) == 4);
        case PECA_PORTA_FE:     return (((doors >> 16) & 0xFF) == 4);
        case PECA_PORTA_FD:     return (((doors >> 24) & 0xFF) == 4);
        
        case PECA_PORTA_TE:     return (((panels >> 24) & 0x0F) == 1);
        case PECA_PORTA_TD:     return (((panels >> 28) & 0x0F) == 1);

        case PECA_RODA_TD:      return ((tires & 1) != 0);
        case PECA_RODA_FD:      return (((tires >> 1) & 1) != 0);
        case PECA_RODA_TE:      return (((tires >> 2) & 1) != 0);
        case PECA_RODA_FE:      return (((tires >> 3) & 1) != 0);
        default:                return false;
    }
    return false;
}

// Timer auxiliar para evitar que o GTA ejete a peça física no chão
forward _RestaurarVWVeiculo(vehicleid, vw);
public _RestaurarVWVeiculo(vehicleid, vw) {
    if(IsValidVehicle(vehicleid)) {
        SetVehicleVirtualWorld(vehicleid, vw);
    }
    return 1;
}

stock DefinirEstadoPeca(vehicleid, e_TipoPeca:peca, bool:remover) {
    new panels, doors, lights, tires;
    GetVehicleDamageStatus(vehicleid, panels, doors, lights, tires);

    new valPorta = remover ? 4 : 0;

    switch(peca) {
        case PECA_CAPO:         doors = (doors & ~0x000000FF) | valPorta;
        case PECA_PORTA_MALAS:  doors = (doors & ~0x0000FF00) | (valPorta << 8);
        case PECA_PORTA_FE:     doors = (doors & ~0x00FF0000) | (valPorta << 16);
        case PECA_PORTA_FD:     doors = (doors & ~0xFF000000) | (valPorta << 24);
        
        case PECA_PORTA_TE:     panels = (panels & ~0x0F000000) | ((remover ? 1 : 0) << 24);
        case PECA_PORTA_TD:     panels = (panels & ~0xF0000000) | ((remover ? 1 : 0) << 28);

        case PECA_RODA_TD:      tires = remover ? (tires | 1) : (tires & ~1);
        case PECA_RODA_FD:      tires = remover ? (tires | (1 << 1)) : (tires & ~(1 << 1));
        case PECA_RODA_TE:      tires = remover ? (tires | (1 << 2)) : (tires & ~(1 << 2));
        case PECA_RODA_FE:      tires = remover ? (tires | (1 << 3)) : (tires & ~(1 << 3));
        default:                return 0;
    }

    // Truque de VirtualWorld: impede o cliente GTA SA de ejetar a peça física no chão
    if(remover && (peca == PECA_CAPO || peca == PECA_PORTA_MALAS || peca == PECA_PORTA_FE || peca == PECA_PORTA_FD)) {
        new vwAtual = GetVehicleVirtualWorld(vehicleid);
        SetVehicleVirtualWorld(vehicleid, vwAtual + 5000);
        UpdateVehicleDamageStatus(vehicleid, panels, doors, lights, tires);
        SetTimerEx("_RestaurarVWVeiculo", 60, false, "ii", vehicleid, vwAtual);
    } else {
        UpdateVehicleDamageStatus(vehicleid, panels, doors, lights, tires);
    }
    return 1;
}

stock DarPecaNaMao(playerid, vehid, e_TipoPeca:peca) {
    PlayerMecanica[playerid][mecPecaNaMao] = peca;
    PlayerMecanica[playerid][mecOrigemVeiculo] = vehid;

    SetPlayerSpecialAction(playerid, SPECIAL_ACTION_CARRY);

    switch(peca) {
        case PECA_CAPO: {
            SetPlayerAttachedObject(playerid, ATTACH_SLOT_PECA, OBJ_PECA_CAPO, 1, 0.05, 0.42, 0.0, 0.0, 90.0, 0.0, 0.85, 0.85, 0.85);
        }
        case PECA_PORTA_MALAS: {
            SetPlayerAttachedObject(playerid, ATTACH_SLOT_PECA, OBJ_PECA_PORTAMALAS, 1, 0.05, 0.42, 0.0, 0.0, 90.0, 0.0, 0.70, 0.70, 0.70);
        }
        case PECA_PORTA_FE, PECA_PORTA_FD, PECA_PORTA_TE, PECA_PORTA_TD: {
            // Para-choque/lataria segurado horizontalmente com as duas mãos
            SetPlayerAttachedObject(playerid, ATTACH_SLOT_PECA, OBJ_PECA_PORTA, 1, 0.05, 0.40, 0.0, 0.0, 90.0, 0.0, 0.65, 0.65, 0.65);
        }
        case PECA_RODA_FE, PECA_RODA_FD, PECA_RODA_TE, PECA_RODA_TD: {
            SetPlayerAttachedObject(playerid, ATTACH_SLOT_PECA, OBJ_PECA_RODA, 1, 0.05, 0.38, 0.0, 0.0, 90.0, 0.0, 0.72, 0.72, 0.72);
        }
        default: return 0;
    }
    return 1;
}




stock RemoverPecaDaMao(playerid) {
    PlayerMecanica[playerid][mecPecaNaMao] = PECA_NENHUMA;
    PlayerMecanica[playerid][mecOrigemVeiculo] = INVALID_VEHICLE_ID;

    if(IsPlayerAttachedObjectSlotUsed(playerid, ATTACH_SLOT_PECA)) {
        RemovePlayerAttachedObject(playerid, ATTACH_SLOT_PECA);
    }
    SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
    ClearAnimations(playerid);
    return 1;
}

// =========================================================================
// INTERFACE TEXTDRAW E AUXILIARES
// =========================================================================
static stock ResetarVariaveisMecanica(playerid) {
    PlayerMecanica[playerid][mecModoAtivo] = false;
    PlayerMecanica[playerid][mecVeiculoAlvo] = INVALID_VEHICLE_ID;
    PlayerMecanica[playerid][mecPecaNaMao] = PECA_NENHUMA;
    PlayerMecanica[playerid][mecOrigemVeiculo] = INVALID_VEHICLE_ID;
    PlayerMecanica[playerid][mecServicoAtivo] = false;
    PlayerMecanica[playerid][mecServicoInstalando] = false;
    PlayerMecanica[playerid][mecServicoProgresso] = 0;
    PlayerMecanica[playerid][mecServicoTimer] = 0;
    PlayerMecanica[playerid][mecPecaServico] = PECA_NENHUMA;
    for(new slot = 0; slot < MAX_PECAS_NO_CHAO; slot++) {
        ObjetoPecaNoChao[playerid][slot] = INVALID_OBJECT_ID;
        LabelPecaNoChao[playerid][slot] = Text3D:INVALID_3DTEXT_ID;
        TimerPecaNoChao[playerid][slot] = 0;
        TipoPecaNoChao[playerid][slot] = PECA_NENHUMA;
        VeiculoOrigemPecaNoChao[playerid][slot] = INVALID_VEHICLE_ID;
    }
}

static stock ObterVeiculoProximo(playerid, Float:raio) {
    new Float:px, Float:py, Float:pz, Float:vx, Float:vy, Float:vz;
    GetPlayerPos(playerid, px, py, pz);

    for(new v = 1; v < MAX_VEHICLES; v++) {
        if(!IsValidVehicle(v)) continue;
        GetVehiclePos(v, vx, vy, vz);
        if(VectorSize(px - vx, py - vy, pz - vz) <= raio) {
            return v;
        }
    }
    return INVALID_VEHICLE_ID;
}

static stock CriarTextDrawsMecanica(playerid) {
    PlayerMecanica[playerid][mecTD][0] = CreatePlayerTextDraw(playerid, 490.0, 140.0, "_");
    PlayerTextDrawUseBox(playerid, PlayerMecanica[playerid][mecTD][0], 1);
    PlayerTextDrawBoxColor(playerid, PlayerMecanica[playerid][mecTD][0], 0x111111CC);
    PlayerTextDrawTextSize(playerid, PlayerMecanica[playerid][mecTD][0], 620.0, 0.0);
    PlayerTextDrawLetterSize(playerid, PlayerMecanica[playerid][mecTD][0], 0.0, 22.5);

    PlayerMecanica[playerid][mecTD][1] = CreatePlayerTextDraw(playerid, 495.0, 143.0, "PECAS DO VEICULO");
    PlayerTextDrawFont(playerid, PlayerMecanica[playerid][mecTD][1], 2);
    PlayerTextDrawLetterSize(playerid, PlayerMecanica[playerid][mecTD][1], 0.22, 1.1);
    PlayerTextDrawColor(playerid, PlayerMecanica[playerid][mecTD][1], 0xFFFFFFFF);
    PlayerTextDrawSetOutline(playerid, PlayerMecanica[playerid][mecTD][1], 1);

    PlayerMecanica[playerid][mecTD][2] = CreatePlayerTextDraw(playerid, 608.0, 143.0, "X");
    PlayerTextDrawFont(playerid, PlayerMecanica[playerid][mecTD][2], 2);
    PlayerTextDrawLetterSize(playerid, PlayerMecanica[playerid][mecTD][2], 0.25, 1.1);
    PlayerTextDrawColor(playerid, PlayerMecanica[playerid][mecTD][2], 0xFF4444FF);
    PlayerTextDrawTextSize(playerid, PlayerMecanica[playerid][mecTD][2], 620.0, 12.0);
    PlayerTextDrawSetSelectable(playerid, PlayerMecanica[playerid][mecTD][2], 1);

    // Painel de progresso do servico.
    PlayerMecanica[playerid][mecTD][13] = CreatePlayerTextDraw(playerid, 495.0, 350.0, "_");
    PlayerTextDrawUseBox(playerid, PlayerMecanica[playerid][mecTD][13], 1);
    PlayerTextDrawBoxColor(playerid, PlayerMecanica[playerid][mecTD][13], 0x080F1DDD);
    PlayerTextDrawTextSize(playerid, PlayerMecanica[playerid][mecTD][13], 615.0, 0.0);
    PlayerTextDrawLetterSize(playerid, PlayerMecanica[playerid][mecTD][13], 0.0, 2.0);

    PlayerMecanica[playerid][mecTD][14] = CreatePlayerTextDraw(playerid, 500.0, 354.0, "[                    ]");
    PlayerTextDrawFont(playerid, PlayerMecanica[playerid][mecTD][14], 1);
    PlayerTextDrawLetterSize(playerid, PlayerMecanica[playerid][mecTD][14], 0.20, 1.0);
    PlayerTextDrawColor(playerid, PlayerMecanica[playerid][mecTD][14], 0x29D6C7FF);

    PlayerMecanica[playerid][mecTD][15] = CreatePlayerTextDraw(playerid, 500.0, 373.0, "PREPARANDO SERVICO...");
    PlayerTextDrawFont(playerid, PlayerMecanica[playerid][mecTD][15], 1);
    PlayerTextDrawLetterSize(playerid, PlayerMecanica[playerid][mecTD][15], 0.16, 0.8);
    PlayerTextDrawColor(playerid, PlayerMecanica[playerid][mecTD][15], 0xFFFFFFFF);

    new Float:posY = 162.0;
    for(new i = 0; i < MAX_PECAS_CARRO; i++) {
        PlayerMecanica[playerid][mecTD][i + 3] = CreatePlayerTextDraw(playerid, 495.0, posY, NomePecas[i]);
        PlayerTextDrawFont(playerid, PlayerMecanica[playerid][mecTD][i + 3], 1);
        PlayerTextDrawLetterSize(playerid, PlayerMecanica[playerid][mecTD][i + 3], 0.23, 1.15);
        PlayerTextDrawColor(playerid, PlayerMecanica[playerid][mecTD][i + 3], 0x33AA33FF);
        PlayerTextDrawUseBox(playerid, PlayerMecanica[playerid][mecTD][i + 3], 1);
        PlayerTextDrawBoxColor(playerid, PlayerMecanica[playerid][mecTD][i + 3], 0x222222AA);
        PlayerTextDrawTextSize(playerid, PlayerMecanica[playerid][mecTD][i + 3], 615.0, 12.0);
        PlayerTextDrawSetSelectable(playerid, PlayerMecanica[playerid][mecTD][i + 3], 1);
        posY += 18.0;
    }
}

stock AtualizarTextDrawsMecanica(playerid) {
    new vehid = PlayerMecanica[playerid][mecVeiculoAlvo];
    if(!IsValidVehicle(vehid)) return;

    new str[40];
    for(new i = 0; i < MAX_PECAS_CARRO; i++) {
        new bool:removida = VerificarPecaRemovida(vehid, e_TipoPeca:i);
        if(removida) {
            format(str, sizeof(str), "[SEM] %s", NomePecas[i]);
            PlayerTextDrawColor(playerid, PlayerMecanica[playerid][mecTD][i + 3], 0xFF5555FF);
        }
		else 
		{
            format(str, sizeof(str), "[OK] %s", NomePecas[i]);
            PlayerTextDrawColor(playerid, PlayerMecanica[playerid][mecTD][i + 3], 0x55FF55FF);
        }
        PlayerTextDrawSetString(playerid, PlayerMecanica[playerid][mecTD][i + 3], str);
    }
}

stock AbrirPainelMecanica(playerid, vehid) {
    PlayerMecanica[playerid][mecModoAtivo] = true;
    PlayerMecanica[playerid][mecVeiculoAlvo] = vehid;

    AtualizarTextDrawsMecanica(playerid);

    for(new i = 0; i < 13; i++) {
        PlayerTextDrawShow(playerid, PlayerMecanica[playerid][mecTD][i]);
    }
    SelectTextDraw(playerid, 0xFFA500FF);
}

stock FecharPainelMecanica(playerid) {
    PlayerMecanica[playerid][mecModoAtivo] = false;
    PlayerMecanica[playerid][mecVeiculoAlvo] = INVALID_VEHICLE_ID;

    for(new i = 0; i < 13; i++) {
        PlayerTextDrawHide(playerid, PlayerMecanica[playerid][mecTD][i]);
    }
    for(new i = 13; i < 16; i++) {
        PlayerTextDrawHide(playerid, PlayerMecanica[playerid][mecTD][i]);
    }
    CancelSelectTextDraw(playerid);
}

static stock IniciarServicoPeca(playerid, e_TipoPeca:peca, bool:instalando) {
    new vehid = PlayerMecanica[playerid][mecVeiculoAlvo];
    if(!IsValidVehicle(vehid)) return 0;
    if(VeiculoPecaEmServico[vehid][_: peca]) {
        SendClientMessage(playerid, 0xFF6347FF, "[MECANICA] Alguem ja esta trabalhando nessa peca.");
        return 0;
    }

    VeiculoPecaEmServico[vehid][_: peca] = true;
    PlayerMecanica[playerid][mecServicoAtivo] = true;
    PlayerMecanica[playerid][mecServicoInstalando] = instalando;
    PlayerMecanica[playerid][mecServicoProgresso] = 0;
    PlayerMecanica[playerid][mecPecaServico] = peca;
    GetPlayerPos(playerid, PlayerMecanica[playerid][mecInicioX], PlayerMecanica[playerid][mecInicioY], PlayerMecanica[playerid][mecInicioZ]);

    new acao[24], texto[96];
    if(instalando) format(acao, sizeof(acao), "INSTALANDO");
    else format(acao, sizeof(acao), "DESMONTANDO");
    format(texto, sizeof(texto), "%s: %s", acao, NomePecas[_:peca]);
    PlayerTextDrawSetString(playerid, PlayerMecanica[playerid][mecTD][15], texto);
    PlayerTextDrawSetString(playerid, PlayerMecanica[playerid][mecTD][14], "[                    ]");
    PlayerTextDrawShow(playerid, PlayerMecanica[playerid][mecTD][13]);
    PlayerTextDrawShow(playerid, PlayerMecanica[playerid][mecTD][14]);
    PlayerTextDrawShow(playerid, PlayerMecanica[playerid][mecTD][15]);

    ApplyAnimation(playerid, "CAR", "Fixn_Car_Loop", 4.1, 1, 0, 0, 0, 0);
    PlayerMecanica[playerid][mecServicoTimer] = SetTimerEx("_AtualizarServicoPeca", 1000, true, "i", playerid);
    SendClientMessage(playerid, 0x29D6C7FF, "[MECANICA] Servico iniciado. Fique na posicao ate concluir.");
    return 1;
}

static stock ProcessarInteracaoPeca(playerid, e_TipoPeca:peca) {
    new vehid = PlayerMecanica[playerid][mecVeiculoAlvo];
    if(!IsValidVehicle(vehid)) {
        FecharPainelMecanica(playerid);
        return 0;
    }
    if(PlayerMecanica[playerid][mecServicoAtivo]) return 0;

    new bool:estaRemovida = VerificarPecaRemovida(vehid, peca);
    if(!estaRemovida) {
        if(PlayerMecanica[playerid][mecPecaNaMao] != PECA_NENHUMA && !PlayerMecanica[playerid][mecServicoAtivo]) {
            SendClientMessage(playerid, 0xFF6347FF, "[MECANICA] Suas maos ja estao ocupadas! Instale ou guarde a peca atual.");
            return 0;
        }
        if(!OnPlayerRemoveVehiclePart(playerid, vehid, peca)) return 0;
        return IniciarServicoPeca(playerid, peca, false);
    }

    if(PlayerMecanica[playerid][mecPecaNaMao] != peca) {
        new msg[110];
        format(msg, sizeof(msg), "[MECANICA] Voce precisa estar segurando um(a) %s para instalar aqui.", NomePecas[_: peca]);
        SendClientMessage(playerid, 0xFF6347FF, msg);
        return 0;
    }
    if(!OnPlayerInstallVehiclePart(playerid, vehid, peca)) return 0;
    return IniciarServicoPeca(playerid, peca, true);
}

public _AtualizarServicoPeca(playerid) {
    if(!IsPlayerConnected(playerid) || !PlayerMecanica[playerid][mecServicoAtivo]) return 0;
    new vehid = PlayerMecanica[playerid][mecVeiculoAlvo];
    new e_TipoPeca:peca = PlayerMecanica[playerid][mecPecaServico];
    if(!IsValidVehicle(vehid)) {
        _CancelarServicoPeca(playerid, "O veiculo nao esta mais disponivel.");
        return 0;
    }

    new Float:px, Float:py, Float:pz, Float:vx, Float:vy, Float:vz;
    GetPlayerPos(playerid, px, py, pz);
    GetVehiclePos(vehid, vx, vy, vz);
    if(!IsPlayerInRangeOfPoint(playerid, 4.5, vx, vy, vz) ||
       VectorSize(px - PlayerMecanica[playerid][mecInicioX], py - PlayerMecanica[playerid][mecInicioY], pz - PlayerMecanica[playerid][mecInicioZ]) > 0.35 ||
       GetPlayerState(playerid) == PLAYER_STATE_WASTED) {
        _CancelarServicoPeca(playerid, "Servico cancelado: voce saiu da posicao ou foi incapacitado.");
        return 0;
    }

    PlayerMecanica[playerid][mecServicoProgresso] += 20;
    new progresso = PlayerMecanica[playerid][mecServicoProgresso];
    new barra[32], preenchido = progresso / 5;
    format(barra, sizeof(barra), "[");
    for(new i = 0; i < 20; i++) {
        strcat(barra, (i < preenchido) ? "|" : ".");
    }
    strcat(barra, "]");
    PlayerTextDrawSetString(playerid, PlayerMecanica[playerid][mecTD][14], barra);

    if(progresso >= 100) {
        KillTimer(PlayerMecanica[playerid][mecServicoTimer]);
        PlayerMecanica[playerid][mecServicoTimer] = 0;
        PlayerMecanica[playerid][mecServicoAtivo] = false;
        VeiculoPecaEmServico[vehid][_: peca] = false;
        ClearAnimations(playerid);

        if(PlayerMecanica[playerid][mecServicoInstalando]) {
            if(!VerificarPecaRemovida(vehid, peca) || PlayerMecanica[playerid][mecPecaNaMao] != peca) {
                _CancelarServicoPeca(playerid, "A peca mudou de estado durante o servico.");
                return 0;
            }
            DefinirEstadoPeca(vehid, peca, false);
            RemoverPecaDaMao(playerid);
            SendClientMessage(playerid, 0x33AA33FF, "[MECANICA] Peca instalada com sucesso!");
        } else {
            if(VerificarPecaRemovida(vehid, peca) || PlayerMecanica[playerid][mecPecaNaMao] != PECA_NENHUMA) {
                _CancelarServicoPeca(playerid, "A peca mudou de estado durante o servico.");
                return 0;
            }
            DefinirEstadoPeca(vehid, peca, true);
            DarPecaNaMao(playerid, vehid, peca);
            SendClientMessage(playerid, 0x33AA33FF, "[MECANICA] Peca removida com sucesso!");
        }
        for(new i = 13; i < 16; i++) PlayerTextDrawHide(playerid, PlayerMecanica[playerid][mecTD][i]);
        AtualizarTextDrawsMecanica(playerid);
        ApplyAnimation(playerid, "CARRY", "putdwn", 4.1, 0, 0, 0, 0, 0);
    }
    return 1;
}

public _CancelarServicoPeca(playerid, const motivo[]) {
    if(PlayerMecanica[playerid][mecServicoTimer]) {
        KillTimer(PlayerMecanica[playerid][mecServicoTimer]);
        PlayerMecanica[playerid][mecServicoTimer] = 0;
    }
    new vehid = PlayerMecanica[playerid][mecVeiculoAlvo];
    new e_TipoPeca:peca = PlayerMecanica[playerid][mecPecaServico];
    if(IsValidVehicle(vehid) && peca != PECA_NENHUMA) VeiculoPecaEmServico[vehid][_: peca] = false;
    PlayerMecanica[playerid][mecServicoAtivo] = false;
    PlayerMecanica[playerid][mecServicoProgresso] = 0;
    ClearAnimations(playerid);
    for(new i = 13; i < 16; i++) PlayerTextDrawHide(playerid, PlayerMecanica[playerid][mecTD][i]);
    SendClientMessage(playerid, 0xFF6347FF, motivo);
    return 1;
}

// =========================================================================
// HOOKS PRINCIPAIS (PADRÃO YSI / HOOK__)
// =========================================================================
// =========================================================================
// HOOKS PRINCIPAIS (PADRÃO YSI / HOOK__)
// =========================================================================
#pragma warning disable 218
HOOK__ OnPlayerConnect(playerid) {
    ResetarVariaveisMecanica(playerid);
    CriarTextDrawsMecanica(playerid);
    return 1;
}

HOOK__ OnPlayerDisconnect(playerid, reason) {
    for(new slot = 0; slot < MAX_PECAS_NO_CHAO; slot++) {
        if(TimerPecaNoChao[playerid][slot]) KillTimer(TimerPecaNoChao[playerid][slot]);
        if(LabelPecaNoChao[playerid][slot] != Text3D:INVALID_3DTEXT_ID)
            Delete3DTextLabel(LabelPecaNoChao[playerid][slot]);
        if(ObjetoPecaNoChao[playerid][slot] != INVALID_OBJECT_ID)
            DestroyObject(ObjetoPecaNoChao[playerid][slot]);
        TimerPecaNoChao[playerid][slot] = 0;
        LabelPecaNoChao[playerid][slot] = Text3D:INVALID_3DTEXT_ID;
        ObjetoPecaNoChao[playerid][slot] = INVALID_OBJECT_ID;
    }
    if(PlayerMecanica[playerid][mecServicoAtivo]) _CancelarServicoPeca(playerid, "Servico interrompido.");
    if(PlayerMecanica[playerid][mecPecaNaMao] != PECA_NENHUMA) {
        RemoverPecaDaMao(playerid);
    }
    for(new i = 0; i < 16; i++) PlayerTextDrawDestroy(playerid, PlayerMecanica[playerid][mecTD][i]);
    return 1;
}

HOOK__ OnPlayerKeyStateChange(playerid, newkeys, oldkeys) {
    if(PlayerMecanica[playerid][mecServicoAtivo] && ((newkeys & KEY_JUMP) || (newkeys & KEY_SPRINT))) {
        _CancelarServicoPeca(playerid, "Servico cancelado pelo jogador.");
        return 1;
    }
    if((newkeys & KEY_YES) && !(oldkeys & KEY_YES)) {
        if(PlayerMecanica[playerid][mecServicoAtivo]) {
            _CancelarServicoPeca(playerid, "Servico cancelado pelo jogador.");
            return 1;
        }
        if(!IsPlayerInAnyVehicle(playerid)) {
            if(PlayerMecanica[playerid][mecModoAtivo]) {
                FecharPainelMecanica(playerid);
            } else {
                new vehid = ObterVeiculoProximo(playerid, 4.0);
                if(vehid != INVALID_VEHICLE_ID) {
                    AbrirPainelMecanica(playerid, vehid);
                }
            }
        }
    }

    if(PlayerMecanica[playerid][mecPecaNaMao] != PECA_NENHUMA) {
        if((newkeys & KEY_JUMP) || (newkeys & KEY_SPRINT)) {
            SetPlayerSpecialAction(playerid, SPECIAL_ACTION_CARRY);
            SendClientMessage(playerid, 0xFF6347FF, "[MECANICA] Voce esta carregando uma peca pesada e nao pode correr ou pular!");
        }
    }
    return 1;
}

HOOK__ OnPlayerEditObject(playerid, objectid, response, Float:x, Float:y, Float:z, Float:rx, Float:ry, Float:rz) {
    new slotEncontrado = -1;
    for(new slot = 0; slot < MAX_PECAS_NO_CHAO; slot++) {
        if(ObjetoPecaNoChao[playerid][slot] == objectid) {
            slotEncontrado = slot;
            break;
        }
    }
    if(slotEncontrado == -1) return 0;

    if(response == EDIT_RESPONSE_FINAL) {
        if(LabelPecaNoChao[playerid][slotEncontrado] != Text3D:INVALID_3DTEXT_ID)
            Delete3DTextLabel(LabelPecaNoChao[playerid][slotEncontrado]);
        new textoLabel[32];
        format(textoLabel, sizeof(textoLabel), "%s", NomePecas[_:TipoPecaNoChao[playerid][slotEncontrado]]);
        LabelPecaNoChao[playerid][slotEncontrado] = Create3DTextLabel(textoLabel, 0xFFFFFFFF, x, y, z + 0.15, DISTANCIA_LABEL_PECA, GetPlayerVirtualWorld(playerid), 0);
        SendClientMessage(playerid, 0x33AA33FF, "[MECANICA] Posicao e rotacao da peca salvas no mundo.");
    } else if(response == EDIT_RESPONSE_CANCEL) {
        SendClientMessage(playerid, 0xFFA500FF, "[MECANICA] Edicao cancelada. A peca continua no local anterior.");
    }
    return 1;
}

HOOK__ OnPlayerClickPlayerTextDraw(playerid, PlayerText:playertextid) {
    if(!PlayerMecanica[playerid][mecModoAtivo] || PlayerMecanica[playerid][mecServicoAtivo]) return 0;

    if(playertextid == PlayerMecanica[playerid][mecTD][2]) {
        FecharPainelMecanica(playerid);
        return 1;
    }

    for(new i = 0; i < MAX_PECAS_CARRO; i++) {
        if(playertextid == PlayerMecanica[playerid][mecTD][i + 3]) {
            ProcessarInteracaoPeca(playerid, e_TipoPeca:i);
            return 1;
        }
    }
    return 0;
}
#pragma warning enable 218

// =========================================================================
// COMANDOS (COMPATÍVEL COM ZCMD / PAWN.CMD)
// =========================================================================
CMD:mecanica(playerid, params[]) {
    #pragma unused params
    if(IsPlayerInAnyVehicle(playerid))
        return SendClientMessage(playerid, 0xFF6347FF, "[ERRO] Saia do veiculo para mexer nas pecas.");

    if(PlayerMecanica[playerid][mecModoAtivo]) {
        FecharPainelMecanica(playerid);
        return 1;
    }

    new vehid = ObterVeiculoProximo(playerid, 4.0);
    if(vehid == INVALID_VEHICLE_ID)
        return SendClientMessage(playerid, 0xFF6347FF, "[ERRO] Nenhum veiculo encontrado por perto.");

    AbrirPainelMecanica(playerid, vehid);
    return 1;
}

CMD:desmontar(playerid, params[]) {
    return cmd_mecanica(playerid, params);
}

forward _ExpirarPecaNoChao(playerid, slot, objectid);
public _ExpirarPecaNoChao(playerid, slot, objectid) {
    if(playerid < 0 || playerid >= MAX_PLAYERS || slot < 0 || slot >= MAX_PECAS_NO_CHAO) return 0;
    if(ObjetoPecaNoChao[playerid][slot] != objectid) return 0;

    TimerPecaNoChao[playerid][slot] = 0;
    if(LabelPecaNoChao[playerid][slot] != Text3D:INVALID_3DTEXT_ID)
        Delete3DTextLabel(LabelPecaNoChao[playerid][slot]);
    if(ObjetoPecaNoChao[playerid][slot] != INVALID_OBJECT_ID)
        DestroyObject(ObjetoPecaNoChao[playerid][slot]);

    LabelPecaNoChao[playerid][slot] = Text3D:INVALID_3DTEXT_ID;
    ObjetoPecaNoChao[playerid][slot] = INVALID_OBJECT_ID;
    TipoPecaNoChao[playerid][slot] = PECA_NENHUMA;
    VeiculoOrigemPecaNoChao[playerid][slot] = INVALID_VEHICLE_ID;

    if(IsPlayerConnected(playerid))
        SendClientMessage(playerid, 0xFFA500FF, "[MECANICA] Uma peca ficou 5 minutos no chao e foi removida automaticamente.");
    return 1;
}

CMD:soltarpeca(playerid, params[]) {
    #pragma unused params
    new e_TipoPeca:pecaAtual = PlayerMecanica[playerid][mecPecaNaMao];
    if(pecaAtual == PECA_NENHUMA)
        return SendClientMessage(playerid, 0xFF6347FF, "[MECANICA] Voce nao esta segurando nenhuma peca.");

    new slotLivre = -1;
    for(new slot = 0; slot < MAX_PECAS_NO_CHAO; slot++) {
        if(ObjetoPecaNoChao[playerid][slot] == INVALID_OBJECT_ID) {
            slotLivre = slot;
            break;
        }
    }
    if(slotLivre == -1)
        return SendClientMessage(playerid, 0xFF6347FF, "[MECANICA] Limite de 4 pecas no chao atingido. Recolha uma antes de soltar outra.");

    new modelo = ObterModeloObjetoPeca(pecaAtual);
    if(modelo <= 0)
        return SendClientMessage(playerid, 0xFF6347FF, "[MECANICA] Modelo visual indisponivel para esta peca.");

    new Float:x, Float:y, Float:z, Float:angulo;
    GetPlayerPos(playerid, x, y, z);
    GetPlayerFacingAngle(playerid, angulo);
    x += 1.0 * floatsin(-angulo, degrees);
    y += 1.0 * floatcos(-angulo, degrees);

    new objeto = CreateObject(modelo, x, y, z - 0.65, 0.0, 0.0, angulo, 100.0);
    if(objeto == INVALID_OBJECT_ID)
        return SendClientMessage(playerid, 0xFF6347FF, "[MECANICA] Nao foi possivel criar a peca no mundo.");

    ObjetoPecaNoChao[playerid][slotLivre] = objeto;
    TipoPecaNoChao[playerid][slotLivre] = pecaAtual;
    VeiculoOrigemPecaNoChao[playerid][slotLivre] = PlayerMecanica[playerid][mecOrigemVeiculo];

    new textoLabel[32];
    format(textoLabel, sizeof(textoLabel), "%s", NomePecas[_:pecaAtual]);
    LabelPecaNoChao[playerid][slotLivre] = Create3DTextLabel(textoLabel, 0xFFFFFFFF, x, y, z + 0.15, DISTANCIA_LABEL_PECA, GetPlayerVirtualWorld(playerid), 0);

    TimerPecaNoChao[playerid][slotLivre] = SetTimerEx("_ExpirarPecaNoChao", TEMPO_EXPIRAR_PECA, false, "iii", playerid, slotLivre, objeto);
    RemoverPecaDaMao(playerid);

    EditObject(playerid, objeto);
    SendClientMessage(playerid, 0x29D6C7FF, "[MECANICA] Peca colocada no mundo. Use o editor para posicionar na bancada, parede ou suporte.");
    SendClientMessage(playerid, 0xFFFFFFFF, "[MECANICA] Voce pode manter ate 4 pecas no chao. Use /pegarpeca para recolher.");
    return 1;
}

CMD:pegarpeca(playerid, params[]) {
    #pragma unused params
    if(PlayerMecanica[playerid][mecPecaNaMao] != PECA_NENHUMA)
        return SendClientMessage(playerid, 0xFF6347FF, "[MECANICA] Suas maos ja estao ocupadas. Solte ou instale a peca atual antes de pegar outra.");

    new slotPerto = -1;
    new Float:menorDistancia = 999999.0;

    for(new slot = 0; slot < MAX_PECAS_NO_CHAO; slot++) {
        if(ObjetoPecaNoChao[playerid][slot] == INVALID_OBJECT_ID) continue;
        new Float:x, Float:y, Float:z;
        GetObjectPos(ObjetoPecaNoChao[playerid][slot], x, y, z);
        new Float:distancia;
        if(IsPlayerInRangeOfPoint(playerid, 2.5, x, y, z)) {
            // Entre as pecas ao alcance, escolhe a mais proxima.
            new Float:px, Float:py, Float:pz;
            GetPlayerPos(playerid, px, py, pz);
            distancia = VectorSize(px - x, py - y, pz - z);
            if(distancia < menorDistancia) {
                menorDistancia = distancia;
                slotPerto = slot;
            }
        }
    }
    if(slotPerto == -1)
        return SendClientMessage(playerid, 0xFF6347FF, "[MECANICA] Nenhuma peca sua esta ao alcance. Chegue a ate 2.5 metros.");

    new e_TipoPeca:peca = TipoPecaNoChao[playerid][slotPerto];
    new veiculo = VeiculoOrigemPecaNoChao[playerid][slotPerto];

    if(TimerPecaNoChao[playerid][slotPerto]) {
        KillTimer(TimerPecaNoChao[playerid][slotPerto]);
        TimerPecaNoChao[playerid][slotPerto] = 0;
    }
    if(LabelPecaNoChao[playerid][slotPerto] != Text3D:INVALID_3DTEXT_ID)
        Delete3DTextLabel(LabelPecaNoChao[playerid][slotPerto]);
    DestroyObject(ObjetoPecaNoChao[playerid][slotPerto]);

    ObjetoPecaNoChao[playerid][slotPerto] = INVALID_OBJECT_ID;
    LabelPecaNoChao[playerid][slotPerto] = Text3D:INVALID_3DTEXT_ID;
    TipoPecaNoChao[playerid][slotPerto] = PECA_NENHUMA;
    VeiculoOrigemPecaNoChao[playerid][slotPerto] = INVALID_VEHICLE_ID;

    DarPecaNaMao(playerid, veiculo, peca);
    SendClientMessage(playerid, 0x33AA33FF, "[MECANICA] Peca recolhida. Voce pode instala-la ou posiciona-la novamente.");
    return 1;
}

CMD:largarpeca(playerid, params[]) {
    return cmd_soltarpeca(playerid, params);
}

