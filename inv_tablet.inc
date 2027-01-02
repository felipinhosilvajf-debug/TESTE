// Moldura do inventario em formato de tablet (TextDraws globais).
// Use:  InvTablet_Mostrar(playerid)  ao ABRIR o inventario
//       InvTablet_Esconder(playerid) ao FECHAR o inventario
#if defined _INV_TABLET_INC
	#endinput
#endif
#define _INV_TABLET_INC

#define INVTAB_MAX      (60)
#define INVTAB_BOTAO    (0x2B3752FF)

new Text:g_InvTab[INVTAB_MAX];
new g_InvTabTotal;

stock InvTab_Guardar(Text:td)
{
	if(td != Text:INVALID_TEXT_DRAW && g_InvTabTotal < INVTAB_MAX) g_InvTab[g_InvTabTotal++] = td;
}

stock InvTab_Sprite(Float:x, Float:y, Float:l, Float:a, const nome[], cor)
{
	new Text:td = TextDrawCreate(x, y, nome);
	TextDrawFont(td, 4);
	TextDrawTextSize(td, l, a);
	TextDrawColor(td, cor);
	InvTab_Guardar(td);
}

stock InvTab_Circulo(Float:x, Float:y, Float:l, Float:a, cor)
{
	InvTab_Sprite(x - l * 0.08, y - a * 0.08, l * 1.16, a * 1.16, "LD_BEAT:chit", cor);
}

stock InvTab_Caixa(Float:x, Float:y, Float:l, Float:a, Float:r, cor)
{
	new Float:rx = r * 0.8;
	InvTab_Sprite(x + rx, y, l - rx * 2.0, a, "LD_SPAC:white", cor);
	InvTab_Sprite(x, y + r, l, a - r * 2.0, "LD_SPAC:white", cor);
	InvTab_Circulo(x, y, rx * 2.0, r * 2.0, cor);
	InvTab_Circulo(x + l - rx * 2.0, y, rx * 2.0, r * 2.0, cor);
	InvTab_Circulo(x, y + a - r * 2.0, rx * 2.0, r * 2.0, cor);
	InvTab_Circulo(x + l - rx * 2.0, y + a - r * 2.0, rx * 2.0, r * 2.0, cor);
}

stock InvTab_Pilula(Float:x, Float:y, Float:l, Float:a, cor)
{
	new Float:d = a * 0.8;
	InvTab_Circulo(x, y, d, a, cor);
	InvTab_Circulo(x + l - d, y, d, a, cor);
	InvTab_Sprite(x + d / 2.0, y, l - d, a, "LD_SPAC:white", cor);
}

stock InvTab_Texto(Float:x, Float:y, const txt[], Float:lx, Float:ly, cor)
{
	new Text:td = TextDrawCreate(x, y, txt);
	TextDrawFont(td, 2);
	TextDrawLetterSize(td, lx, ly);
	TextDrawColor(td, cor);
	TextDrawSetOutline(td, 0);
	TextDrawSetShadow(td, 0);
	TextDrawSetProportional(td, 1);
	InvTab_Guardar(td);
}

// Poucos sprites de proposito: com muitos o jogo para de desenha-los
stock InvTab_Criar()
{
	if(g_InvTabTotal > 0) return;

	InvTab_Caixa(110.0, 82.0, 420.0, 304.0, 18.0, 0x0B0D12FF);   // carcaca
	InvTab_Caixa(118.0, 91.0, 404.0, 286.0, 10.0, 0x131A2BFF);   // tela
	InvTab_Sprite(295.0, 380.5, 50.0, 2.0, "LD_SPAC:white", 0x9FB3C8FF);
	InvTab_Texto(128.0, 101.0, "INVENTARIO", 0.28, 1.25, 0x65D9F5FF);

	// Painel de acoes
	InvTab_Caixa(421.0, 99.0, 95.0, 270.0, 9.0, 0x1B2439FF);
	InvTab_Texto(430.0, 107.0, "ACOES", 0.18, 0.9, -1);

	static const acoes[6][16] = { "Usar_item", "Juntar Item", "Mover", "Trocar_item", "Dropar", "Separar" };
	for(new i = 0; i < 6; i++)
	{
		new Float:y = 128.0 + i * 31.0;
		InvTab_Pilula(427.0, y, 83.0, 23.0, INVTAB_BOTAO);
		InvTab_Texto(436.0, y + 7.0, acoes[i], 0.17, 0.95, 0x6F819AFF); // apagado ate selecionar
	}

	InvTab_Pilula(126.0, 343.0, 100.0, 26.0, 0x167FA8FF);   // Organizar
	InvTab_Pilula(312.0, 343.0, 100.0, 26.0, 0xC0392BFF);   // Fechar
}

stock InvTablet_Mostrar(playerid)
{
	InvTab_Criar();
	for(new i = 0; i < g_InvTabTotal; i++) TextDrawShowForPlayer(playerid, g_InvTab[i]);
}

stock InvTablet_Esconder(playerid)
{
	for(new i = 0; i < g_InvTabTotal; i++) TextDrawHideForPlayer(playerid, g_InvTab[i]);
}
