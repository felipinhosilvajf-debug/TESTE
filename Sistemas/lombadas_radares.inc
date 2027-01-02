#if defined _lombadas_radares_included
    #endinput
#endif
#define _lombadas_radares_included

#include <open.mp>

// Configurações Gerais
#define MAX_LOMBADAS        100
#define MAX_RADARES         100
#define ARQUIVO_LOMBADAS    "lombadas.txt"
#define ARQUIVO_RADARES     "radares.txt"

// IDs dos Objetos (SA-MP / open.mp)
#define OBJETO_LOMBADA      19425 // Quebra-molas oficial
#define OBJETO_RADAR        18880 // Poste com câmera de radar (Speed Camera)

// Permissão de Admin (Ajuste conforme seu GM)
#define LR_IsAdmin(%0)      (PlayerInfo[%0][pAdmin] >= 3)

// =========================================================================
// ESTRUTURAS DE DADOS
// =========================================================================

enum eLombada {
    bool:lCriada,
    lObjeto,
    Float:lX,
    Float:lY,
    Float:lZ,
    Float:lRotX,
    Float:lRotY,
    Float:lRotZ
};
static Lombadas[MAX_LOMBADAS][eLombada];

enum eRadar {
    bool:rCriado,
    rObjeto,
    Text3D:rLabel,
    Float:rX,
    Float:rY,
    Float:rZ,
    Float:rRotZ,
    rLimite
};
static Radares[MAX_RADARES][eRadar];

static TimerRadares = -1;
static CooldownMulta[MAX_PLAYERS];
static EditandoLombada[MAX_PLAYERS] = {-1, ...};
static EditandoRadar[MAX_PLAYERS] = {-1, ...};

// =========================================================================
// PARSERS DE ARQUIVO
// =========================================================================

static stock bool:LR_Parse6(const str[], &Float:x, &Float:y, &Float:z, &Float:rx, &Float:ry, &Float:rz) {
    new p1 = strfind(str, "|"); if(p1 == -1) return false;
    new p2 = strfind(str, "|", false, p1 + 1); if(p2 == -1) return false;
    new p3 = strfind(str, "|", false, p2 + 1); if(p3 == -1) return false;
    new p4 = strfind(str, "|", false, p3 + 1); if(p4 == -1) return false;
    new p5 = strfind(str, "|", false, p4 + 1); if(p5 == -1) return false;

    new tmp[32];
    strmid(tmp, str, 0, p1); x = floatstr(tmp);
    strmid(tmp, str, p1 + 1, p2); y = floatstr(tmp);
    strmid(tmp, str, p2 + 1, p3); z = floatstr(tmp);
    strmid(tmp, str, p3 + 1, p4); rx = floatstr(tmp);
    strmid(tmp, str, p4 + 1, p5); ry = floatstr(tmp);
    strmid(tmp, str, p5 + 1, strlen(str)); rz = floatstr(tmp);
    return true;
}

static stock bool:LR_Parse5(const str[], &Float:x, &Float:y, &Float:z, &Float:rot, &lim) {
    new p1 = strfind(str, "|"); if(p1 == -1) return false;
    new p2 = strfind(str, "|", false, p1 + 1); if(p2 == -1) return false;
    new p3 = strfind(str, "|", false, p2 + 1); if(p3 == -1) return false;
    new p4 = strfind(str, "|", false, p3 + 1); if(p4 == -1) return false;

    new tmp[32];
    strmid(tmp, str, 0, p1); x = floatstr(tmp);
    strmid(tmp, str, p1 + 1, p2); y = floatstr(tmp);
    strmid(tmp, str, p2 + 1, p3); z = floatstr(tmp);
    strmid(tmp, str, p3 + 1, p4); rot = floatstr(tmp);
    strmid(tmp, str, p4 + 1, strlen(str)); lim = strval(tmp);
    return true;
}

// =========================================================================
// FUNÇÕES DE LOMBADAS
// =========================================================================

stock CriarLombada(Float:x, Float:y, Float:z, Float:rx, Float:ry, Float:rz, bool:salvar = true) {
    for(new i = 0; i < MAX_LOMBADAS; i++) {
        if(!Lombadas[i][lCriada]) {
            Lombadas[i][lCriada] = true;
            Lombadas[i][lX] = x;
            Lombadas[i][lY] = y;
            Lombadas[i][lZ] = z;
            Lombadas[i][lRotX] = rx;
            Lombadas[i][lRotY] = ry;
            Lombadas[i][lRotZ] = rz;
            Lombadas[i][lObjeto] = CreateObject(OBJETO_LOMBADA, x, y, z, rx, ry, rz);
            
            if(salvar) SalvarLombadas();
            return i;
        }
    }
    return -1;
}

stock RemoverLombada(id, bool:salvar = true) {
    if(id < 0 || id >= MAX_LOMBADAS || !Lombadas[id][lCriada]) return 0;
    DestroyObject(Lombadas[id][lObjeto]);
    Lombadas[id][lCriada] = false;
    if(salvar) SalvarLombadas();
    return 1;
}

stock RemoverLombadaProxima(Float:x, Float:y, Float:z, Float:raio = 5.0) {
    for(new i = 0; i < MAX_LOMBADAS; i++) {
        if(Lombadas[i][lCriada]) {
            new Float:dx = x - Lombadas[i][lX];
            new Float:dy = y - Lombadas[i][lY];
            new Float:dz = z - Lombadas[i][lZ];
            if((dx * dx + dy * dy + dz * dz) <= (raio * raio)) {
                RemoverLombada(i, true);
                return i;
            }
        }
    }
    return -1;
}

static stock SalvarLombadas() {
    new File:arq = fopen(ARQUIVO_LOMBADAS, io_write);
    if(arq) {
        new linha[160];
        for(new i = 0; i < MAX_LOMBADAS; i++) {
            if(Lombadas[i][lCriada]) {
                format(linha, sizeof(linha), "%f|%f|%f|%f|%f|%f\r\n", 
                    Lombadas[i][lX], Lombadas[i][lY], Lombadas[i][lZ], 
                    Lombadas[i][lRotX], Lombadas[i][lRotY], Lombadas[i][lRotZ]);
                fwrite(arq, linha);
            }
        }
        fclose(arq);
    }
}

static stock CarregarLombadas() {
    if(!fexist(ARQUIVO_LOMBADAS)) return;
    new File:arq = fopen(ARQUIVO_LOMBADAS, io_read);
    if(arq) {
        new linha[160], Float:x, Float:y, Float:z, Float:rx, Float:ry, Float:rz;
        while(fread(arq, linha)) {
            if(LR_Parse6(linha, x, y, z, rx, ry, rz)) {
                CriarLombada(x, y, z, rx, ry, rz, false);
            }
        }
        fclose(arq);
    }
}

// =========================================================================
// FUNÇÕES DE RADARES
// =========================================================================

stock CriarRadar(Float:x, Float:y, Float:z, Float:rotZ, limite, bool:salvar = true, bool:criarLabel = true) {
    for(new i = 0; i < MAX_RADARES; i++) {
        if(!Radares[i][rCriado]) {
            Radares[i][rCriado] = true;
            Radares[i][rX] = x;
            Radares[i][rY] = y;
            Radares[i][rZ] = z;
            Radares[i][rRotZ] = rotZ;
            Radares[i][rLimite] = limite;
            
            Radares[i][rObjeto] = CreateObject(OBJETO_RADAR, x, y, z, 0.0, 0.0, rotZ);
            Radares[i][rLabel] = Text3D:INVALID_3DTEXT_ID;
            
            if(criarLabel) {
			new labelStr[64];
			format(labelStr, sizeof(labelStr), "{FFFF00}[ Radar ]\n{FFFFFF}Velocidade: {00FF00}%dkm", limite);
			Radares[i][rLabel] = Create3DTextLabel(labelStr, 0xFFFFFFFF, x, y, z + 5.8, 45.0, 0, false);
		}

            
            if(salvar) SalvarRadares();
            return i;
        }
    }
    return -1;
}

stock RemoverRadar(id, bool:salvar = true) {
    if(id < 0 || id >= MAX_RADARES || !Radares[id][rCriado]) return 0;
    DestroyObject(Radares[id][rObjeto]);
    if(Radares[id][rLabel] != Text3D:INVALID_3DTEXT_ID) {
        Delete3DTextLabel(Radares[id][rLabel]);
        Radares[id][rLabel] = Text3D:INVALID_3DTEXT_ID;
    }
    Radares[id][rCriado] = false;
    if(salvar) SalvarRadares();
    return 1;
}

stock RemoverRadarProximo(Float:x, Float:y, Float:z, Float:raio = 6.0) {
    for(new i = 0; i < MAX_RADARES; i++) {
        if(Radares[i][rCriado]) {
            new Float:dx = x - Radares[i][rX];
            new Float:dy = y - Radares[i][rY];
            new Float:dz = z - Radares[i][rZ];
            if((dx * dx + dy * dy + dz * dz) <= (raio * raio)) {
                RemoverRadar(i, true);
                return i;
            }
        }
    }
    return -1;
}

static stock SalvarRadares() {
    new File:arq = fopen(ARQUIVO_RADARES, io_write);
    if(arq) {
        new linha[128];
        for(new i = 0; i < MAX_RADARES; i++) {
            if(Radares[i][rCriado]) {
                format(linha, sizeof(linha), "%f|%f|%f|%f|%d\r\n", Radares[i][rX], Radares[i][rY], Radares[i][rZ], Radares[i][rRotZ], Radares[i][rLimite]);
                fwrite(arq, linha);
            }
        }
        fclose(arq);
    }
}

static stock CarregarRadares() {
    if(!fexist(ARQUIVO_RADARES)) return;
    new File:arq = fopen(ARQUIVO_RADARES, io_read);
    if(arq) {
        new linha[128], Float:x, Float:y, Float:z, Float:rot, lim;
        while(fread(arq, linha)) {
            if(LR_Parse5(linha, x, y, z, rot, lim)) {
                CriarRadar(x, y, z, rot, lim, false, true);
            }
        }
        fclose(arq);
    }
}

// =========================================================================
// VERIFICAÇÃO DE VELOCIDADE E MULTA
// =========================================================================

forward LR_VerificarRadares();
public LR_VerificarRadares() {
    new agora = gettime();
    for(new playerid = 0; playerid < MAX_PLAYERS; playerid++) {
        if(!IsPlayerConnected(playerid) || GetPlayerState(playerid) != PLAYER_STATE_DRIVER) continue;
        if(agora < CooldownMulta[playerid]) continue;

        new veh = GetPlayerVehicleID(playerid);
        new Float:vx, Float:vy, Float:vz;
        GetVehicleVelocity(veh, vx, vy, vz);
        new vel = floatround(floatsqroot(vx * vx + vy * vy + vz * vz) * 180.0);

        if(vel < 15) continue;

        for(new r = 0; r < MAX_RADARES; r++) {
            if(!Radares[r][rCriado] || Radares[r][rLabel] == Text3D:INVALID_3DTEXT_ID) continue;

            if(IsPlayerInRangeOfPoint(playerid, 15.0, Radares[r][rX], Radares[r][rY], Radares[r][rZ])) {
                if(vel > Radares[r][rLimite]) {
                    CooldownMulta[playerid] = agora + 5;
                    
                    new multa = (vel - Radares[r][rLimite]) * 15;
                    if(multa < 100) multa = 100;
                    
                    GivePlayerMoney(playerid, -multa);
                    PlayerPlaySound(playerid, 1132, 0.0, 0.0, 0.0);

                    new msg[128];
                    format(msg, sizeof(msg), "{FF3333}[RADAR] {FFFFFF}Você passou a {FFFF00}%dkm {FFFFFF}(Limite: %dkm) e foi multado em {FF3333}R$%d{FFFFFF}!", vel, Radares[r][rLimite], multa);
                    SendClientMessage(playerid, -1, msg);
                    break;
                }
            }
        }
    }
    return 1;
}

// =========================================================================
// LÓGICA INTERNA DOS COMANDOS
// =========================================================================

static stock LR_Cmd_CriarLombada(playerid) {
    if(!LR_IsAdmin(playerid)) return SendClientMessage(playerid, 0xFF0000FF, "Erro: Você não tem permissão para usar este comando.");
    if(EditandoLombada[playerid] != -1 || EditandoRadar[playerid] != -1) return SendClientMessage(playerid, 0xFF0000FF, "Erro: Termine a edição atual antes de criar outro objeto.");

    new Float:x, Float:y, Float:z, Float:ang;
    GetPlayerPos(playerid, x, y, z);
    GetPlayerFacingAngle(playerid, ang);

    x += (2.0 * floatsin(-ang, degrees));
    y += (2.0 * floatcos(-ang, degrees));

    new id = CriarLombada(x, y, z - 0.85, 0.0, 0.0, ang, false);
    if(id == -1) return SendClientMessage(playerid, 0xFF0000FF, "Erro: Limite máximo de lombadas atingido.");

    EditandoLombada[playerid] = id;
    EditObject(playerid, Lombadas[id][lObjeto]);

    SendClientMessage(playerid, 0x00FF00FF, "[LOMBADAS] Ajuste a lombada. Clique no disquete para SALVAR ou ESC para CANCELAR.");
    return 1;
}

static stock LR_Cmd_DeletarLombada(playerid) {
    if(!LR_IsAdmin(playerid)) return SendClientMessage(playerid, 0xFF0000FF, "Erro: Você não tem permissão para usar este comando.");
    new Float:x, Float:y, Float:z;
    GetPlayerPos(playerid, x, y, z);

    new id = RemoverLombadaProxima(x, y, z, 5.0);
    if(id == -1) return SendClientMessage(playerid, 0xFF0000FF, "Nenhuma lombada encontrada num raio de 5 metros.");

    new msg[80];
    format(msg, sizeof(msg), "{FFFF00}[LOMBADAS] {FFFFFF}Lombada ID %d removida!", id);
    SendClientMessage(playerid, -1, msg);
    return 1;
}

static stock LR_Cmd_CriarRadar(playerid, const params[]) {
    if(!LR_IsAdmin(playerid)) return SendClientMessage(playerid, 0xFF0000FF, "Erro: Você não tem permissão para usar este comando.");
    if(EditandoLombada[playerid] != -1 || EditandoRadar[playerid] != -1) return SendClientMessage(playerid, 0xFF0000FF, "Erro: Termine a edição atual antes de criar outro objeto.");

    new limite = strval(params);
    if(limite < 20 || limite > 300) return SendClientMessage(playerid, 0xFFFF00FF, "Use: /cradar [velocidade entre 20 e 300]");

    new Float:x, Float:y, Float:z, Float:ang;
    GetPlayerPos(playerid, x, y, z);
    GetPlayerFacingAngle(playerid, ang);

    x += (2.0 * floatsin(-ang, degrees));
    y += (2.0 * floatcos(-ang, degrees));

    // Cria o poste sem salvar e sem ativar a label até confirmar no disquete
    new id = CriarRadar(x, y, z - 1.0, ang, limite, false, false);
    if(id == -1) return SendClientMessage(playerid, 0xFF0000FF, "Erro: Limite máximo de radares atingido.");

    EditandoRadar[playerid] = id;
    EditObject(playerid, Radares[id][rObjeto]);

    SendClientMessage(playerid, 0x00FF00FF, "[RADAR] Posicione o poste na calçada. Clique no disquete para SALVAR ou ESC para CANCELAR.");
    return 1;
}

static stock LR_Cmd_DeletarRadar(playerid) {
    if(!LR_IsAdmin(playerid)) return SendClientMessage(playerid, 0xFF0000FF, "Erro: Você não tem permissão para usar este comando.");
    new Float:x, Float:y, Float:z;
    GetPlayerPos(playerid, x, y, z);

    new id = RemoverRadarProximo(x, y, z, 6.0);
    if(id == -1) return SendClientMessage(playerid, 0xFF0000FF, "Nenhum radar encontrado num raio de 6 metros.");

    new msg[80];
    format(msg, sizeof(msg), "{FFFF00}[RADAR] {FFFFFF}Radar ID %d removido!", id);
    SendClientMessage(playerid, -1, msg);
    return 1;
}

// =========================================================================
// REGISTRO DE COMANDOS (Compatível com Pawn.CMD, ZCMD e Padrão)
// =========================================================================

#if defined CMD
    CMD:clombada(playerid, params[]) return LR_Cmd_CriarLombada(playerid);
    CMD:dlombada(playerid, params[]) return LR_Cmd_DeletarLombada(playerid);
    CMD:cradar(playerid, params[])   return LR_Cmd_CriarRadar(playerid, params);
    CMD:dradar(playerid, params[])   return LR_Cmd_DeletarRadar(playerid);
#else
    public OnPlayerCommandText(playerid, cmdtext[]) {
        new cmd[32], params[64], pos = strfind(cmdtext, " ");
        if(pos == -1) {
            strmid(cmd, cmdtext, 0, strlen(cmdtext));
        } else {
            strmid(cmd, cmdtext, 0, pos);
            strmid(params, cmdtext, pos + 1, strlen(cmdtext));
        }

        if(strcmp(cmd, "/clombada", true) == 0) return LR_Cmd_CriarLombada(playerid);
        if(strcmp(cmd, "/dlombada", true) == 0) return LR_Cmd_DeletarLombada(playerid);
        if(strcmp(cmd, "/cradar", true) == 0)   return LR_Cmd_CriarRadar(playerid, params);
        if(strcmp(cmd, "/dradar", true) == 0)   return LR_Cmd_DeletarRadar(playerid);

        #if defined LR_OnPlayerCommandText
            return LR_OnPlayerCommandText(playerid, cmdtext);
        #else
            return 0;
        #endif
    }
    #if defined _ALS_OnPlayerCommandText
        #undef OnPlayerCommandText
    #else
        #define _ALS_OnPlayerCommandText
    #endif
    #define OnPlayerCommandText LR_OnPlayerCommandText
    #if defined LR_OnPlayerCommandText
        forward LR_OnPlayerCommandText(playerid, cmdtext);
    #endif
#endif

// =========================================================================
// HOOKS DE EDIÇÃO DE OBJETO, CONEXÃO E GAMEMODE (open.mp)
// =========================================================================

public OnPlayerEditObject(playerid, playerobject, objectid, response, Float:fX, Float:fY, Float:fZ, Float:fRotX, Float:fRotY, Float:fRotZ) {
    // 1. Edição de Lombada
    new idL = EditandoLombada[playerid];
    if(idL != -1 && Lombadas[idL][lCriada] && Lombadas[idL][lObjeto] == objectid) {
        if(response == EDIT_RESPONSE_FINAL) {
            SetObjectPos(objectid, fX, fY, fZ);
            SetObjectRot(objectid, fRotX, fRotY, fRotZ);

            Lombadas[idL][lX] = fX;
            Lombadas[idL][lY] = fY;
            Lombadas[idL][lZ] = fZ;
            Lombadas[idL][lRotX] = fRotX;
            Lombadas[idL][lRotY] = fRotY;
            Lombadas[idL][lRotZ] = fRotZ;

            SalvarLombadas();
            EditandoLombada[playerid] = -1;

            new msg[96];
            format(msg, sizeof(msg), "{00FF00}[LOMBADAS] {FFFFFF}Posição da lombada ID %d salva com sucesso!", idL);
            SendClientMessage(playerid, -1, msg);
            return 1;
        }
        else if(response == EDIT_RESPONSE_CANCEL) {
            RemoverLombada(idL, false);
            EditandoLombada[playerid] = -1;
            SendClientMessage(playerid, 0xFFFF00FF, "[LOMBADAS] Criação cancelada e lombada removida.");
            return 1;
        }
    }

    // 2. Edição de Radar
    new idR = EditandoRadar[playerid];
    if(idR != -1 && Radares[idR][rCriado] && Radares[idR][rObjeto] == objectid) {
        if(response == EDIT_RESPONSE_FINAL) {
            SetObjectPos(objectid, fX, fY, fZ);
            SetObjectRot(objectid, 0.0, 0.0, fRotZ);

            Radares[idR][rX] = fX;
            Radares[idR][rY] = fY;
            Radares[idR][rZ] = fZ;
            Radares[idR][rRotZ] = fRotZ;

            new labelStr[64];
			format(labelStr, sizeof(labelStr), "{FFFF00}[ Radar ]\n{FFFFFF}Velocidade: {00FF00}%dkm", Radares[idR][rLimite]);
			Radares[idR][rLabel] = Create3DTextLabel(labelStr, 0xFFFFFFFF, fX, fY, fZ + 5.8, 45.0, 0, false);

            SalvarRadares();
            EditandoRadar[playerid] = -1;

            new msg[128];
            format(msg, sizeof(msg), "{00FF00}[RADAR] {FFFFFF}Radar ID %d salvo na posição com limite de {FFFF00}%dkm{FFFFFF}!", idR, Radares[idR][rLimite]);
            SendClientMessage(playerid, -1, msg);
            return 1;
        }
        else if(response == EDIT_RESPONSE_CANCEL) {
            RemoverRadar(idR, false);
            EditandoRadar[playerid] = -1;
            SendClientMessage(playerid, 0xFFFF00FF, "[RADAR] Criação cancelada e radar removido.");
            return 1;
        }
    }

    #if defined LR_OnPlayerEditObject
        return LR_OnPlayerEditObject(playerid, playerobject, objectid, response, fX, fY, fZ, fRotX, fRotY, fRotZ);
    #else
        return 0;
    #endif
}
#if defined _ALS_OnPlayerEditObject
    #undef OnPlayerEditObject
#else
    #define _ALS_OnPlayerEditObject
#endif
#define OnPlayerEditObject LR_OnPlayerEditObject
#if defined LR_OnPlayerEditObject
    forward LR_OnPlayerEditObject(playerid, playerobject, objectid, response, Float:fX, Float:fY, Float:fZ, Float:fRotX, Float:fRotY, Float:fRotZ);
#endif

public OnPlayerDisconnect(playerid, reason) {
    if(EditandoLombada[playerid] != -1) {
        RemoverLombada(EditandoLombada[playerid], false);
        EditandoLombada[playerid] = -1;
    }
    if(EditandoRadar[playerid] != -1) {
        RemoverRadar(EditandoRadar[playerid], false);
        EditandoRadar[playerid] = -1;
    }

    #if defined LR_OnPlayerDisconnect
        return LR_OnPlayerDisconnect(playerid, reason);
    #else
        return 1;
    #endif
}
#if defined _ALS_OnPlayerDisconnect
    #undef OnPlayerDisconnect
#else
    #define _ALS_OnPlayerDisconnect
#endif
#define OnPlayerDisconnect LR_OnPlayerDisconnect
#if defined LR_OnPlayerDisconnect
    forward LR_OnPlayerDisconnect(playerid, reason);
#endif

public OnGameModeInit() {
    CarregarLombadas();
    CarregarRadares();
    TimerRadares = SetTimer("LR_VerificarRadares", 300, true);

    #if defined LR_OnGameModeInit
        return LR_OnGameModeInit();
    #else
        return 1;
    #endif
}
#if defined _ALS_OnGameModeInit
    #undef OnGameModeInit
#else
#define _ALS_OnGameModeInit
#endif
#define OnGameModeInit LR_OnGameModeInit
#if defined LR_OnGameModeInit
forward LR_OnGameModeInit();
#endif
public OnGameModeExit() {
if(TimerRadares != -1) KillTimer(TimerRadares);
for(new i = 0; i < MAX_LOMBADAS; i++) {
if(Lombadas[i][lCriada]) {
DestroyObject(Lombadas[i][lObjeto]);
Lombadas[i][lCriada] = false;
}
}
for(new i = 0; i < MAX_RADARES; i++) {
if(Radares[i][rCriado]) {
RemoverRadar(i, false);
}
}
#if defined LR_OnGameModeExit
return LR_OnGameModeExit();
#else
return 1;
#endif
}
#if defined _ALS_OnGameModeExit
#undef OnGameModeExit
#else
#define _ALS_OnGameModeExit
#endif
#define OnGameModeExit LR_OnGameModeExit
#if defined LR_OnGameModeExit
forward LR_OnGameModeExit();
#endif