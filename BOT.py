import discord
from discord.ext import commands
from discord import ui
import io
import datetime
from collections import defaultdict, deque
import sqlite3
from discord.ext import commands, tasks

# --- CONFIGURAÇÕES ---
TOKEN = ""

ID_CANAL_BOAS_VINDAS = 1549997647354404905  # Coloque o ID do canal de boas-vindas
ID_CARGO_INICIAL = 1549997645181886508      # Coloque o ID do cargo inicial
ID_CARGO_STAFF = 1549997645181886512        # Coloque o ID do cargo da equipe

# IDs já configurados:
ID_CATEGORIA_TICKETS = 1552759812515958916
ID_CANAL_LOGS = 1575972983778844782        # Canal onde vão os transcripts
ID_CANAL_AVALIACOES = 1575989298316972174  # Canal onde vão as avaliações de 1 a 5
ID_CANAL_AUDITORIA = 1579939347732373665  # Central de auditoria administrativa
ID_CANAL_PUNICOES = 1576788740381348021  # Registro de punições automáticas

CAMINHO_DB_SYNC = r"C:\inetpub\wwwroot\public\scriptfiles\Discords\discord_sync.db"  # Local
ID_CANAL_VINCULOS = 1587213963719086150  # Canal de avisos de verificação
ID_CARGO_VERIFICADO = 1587215273025339542  # (Opcional) Coloque o ID do cargo de verificado ou deixe 0


# Limites da moderação automática
TEMPO_TIMEOUT_PUNICAO = datetime.timedelta(hours=1)
JANELA_FLOOD_SEGUNDOS = 5
LIMITE_MENSAGENS_FLOOD = 5
JANELA_REPETICAO_SEGUNDOS = 10
LIMITE_MENSAGENS_REPETIDAS = 3
LIMITE_MENCOES_MASSIVAS = 5
_historico_mensagens = defaultdict(deque)
_usuarios_punidos_automaticamente = set()

# --- PROTEÇÃO ANTI-NUKE (CONTRA ABUSO DE STAFF) ---
IDS_WHITELIST_ANTINUKE = {
    # Coloque aqui o SEU ID do Discord e o ID de outros bots confiáveis separados por vírgula
    # Exemplo: 123456789012345678,
}

LIMITE_ACOES_STAFF = 3       # Quantidade máxima de ações punitivas permitidas
JANELA_ANTINUKE_SEG = 60     # Intervalo de tempo em segundos (3 ações em 60s = bloqueio)

_historico_acoes_staff = defaultdict(deque)
_staff_bloqueados = set()

async def verificar_abuso_staff(guild: discord.Guild, responsavel: discord.User | discord.Member | None, acao_descricao: str):
    if not responsavel or responsavel.bot:
        return
    if responsavel.id == guild.owner_id or responsavel.id in IDS_WHITELIST_ANTINUKE:
        return

    agora = discord.utils.utcnow().timestamp()
    chave = (guild.id, responsavel.id)
    historico = _historico_acoes_staff[chave]

    # Limpa ações antigas fora da janela de tempo
    while historico and agora - historico[0] > JANELA_ANTINUKE_SEG:
        historico.popleft()

    historico.append(agora)

    if len(historico) >= LIMITE_ACOES_STAFF and chave not in _staff_bloqueados:
        _staff_bloqueados.add(chave)
        membro_staff = guild.get_member(responsavel.id)

        if membro_staff:
            # Filtra todos os cargos que o bot consegue remover (abaixo do cargo mais alto do bot)
            cargos_para_remover = [
                cargo for cargo in membro_staff.roles
                if cargo != guild.default_role and cargo < guild.me.top_role and not cargo.managed
            ]
            try:
                await membro_staff.remove_roles(
                    *cargos_para_remover,
                    reason=f"Anti-Nuke Virtual Boost: Abuso detectado ({acao_descricao})"
                )
                status_punicao = "✅ **Todos os cargos foram removidos automaticamente!**"
            except discord.Forbidden:
                status_punicao = "❌ **FALHA:** O cargo deste staff é maior ou igual ao meu!"
            except discord.HTTPException as erro:
                status_punicao = f"❌ **Erro ao remover cargos:** `{erro}`"

            await enviar_auditoria(
                guild,
                "🚨 ALERTA DE SEGURANÇA — ANTI-NUKE ATIVADO",
                (
                    f"**Staff Infrator:** {membro_staff.mention} (`{membro_staff.id}`)\n"
                    f"**Motivo:** Realizou **{len(historico)} ações** em menos de {JANELA_ANTINUKE_SEG}s.\n"
                    f"**Última ação:** {acao_descricao}\n\n"
                    f"{status_punicao}"
                ),
                discord.Color.dark_red()
            )


intents = discord.Intents.default()
intents.members = True
intents.message_content = True
intents.moderation = True

bot = commands.Bot(command_prefix="!", intents=intents)

# --- SISTEMA DE AVALIAÇÃO (ENVIADO NO PRIVADO DO MEMBRO) ---
class AvaliacaoView(ui.View):
    def __init__(self, categoria: str, staff_nome: str):
        super().__init__(timeout=86400) # Fica ativo por 24 horas
        self.categoria = categoria
        self.staff_nome = staff_nome

    async def registrar_nota(self, interaction: discord.Interaction, nota: int):
        # Desativa os botões após o voto para não votar duas vezes
        for item in self.children:
            item.disabled = True
        await interaction.response.edit_message(content=f"✅ Obrigado! Sua avaliação de **{nota} estrela(s)** foi enviada.", view=self)

        # Envia a avaliação no canal configurado
        canal_aval = bot.get_channel(ID_CANAL_AVALIACOES)
        if canal_aval:
            estrelas = "⭐" * nota
            embed = discord.Embed(
                title="🌟 Nova Avaliação de Atendimento",
                description=(
                    f"**Membro:** {interaction.user.name}\n"
                    f"**Categoria:** {self.categoria}\n"
                    f"**Encerrado por:** {self.staff_nome}\n"
                    f"**Nota:** {estrelas} ({nota}/5)"
                ),
                color=discord.Color.gold(),
                timestamp=datetime.datetime.now()
            )
            embed.set_thumbnail(url=interaction.user.display_avatar.url)
            embed.set_footer(text="Virtual Boost • Sistema de Avaliações")
            await canal_aval.send(embed=embed)

    @ui.button(label="1", style=discord.ButtonStyle.secondary, emoji="\U0001f517")
    async def nota_1(self, interaction: discord.Interaction, button: ui.Button):
        await self.registrar_nota(interaction, 1)

    @ui.button(label="2", style=discord.ButtonStyle.secondary, emoji="\U0001f517")
    async def nota_2(self, interaction: discord.Interaction, button: ui.Button):
        await self.registrar_nota(interaction, 2)

    @ui.button(label="3", style=discord.ButtonStyle.secondary, emoji="\U0001f517")
    async def nota_3(self, interaction: discord.Interaction, button: ui.Button):
        await self.registrar_nota(interaction, 3)

    @ui.button(label="4", style=discord.ButtonStyle.secondary, emoji="\U0001f517")
    async def nota_4(self, interaction: discord.Interaction, button: ui.Button):
        await self.registrar_nota(interaction, 4)

    @ui.button(label="5", style=discord.ButtonStyle.secondary, emoji="\U0001f517")
    async def nota_5(self, interaction: discord.Interaction, button: ui.Button):
        await self.registrar_nota(interaction, 5)


# --- MODAL PARA DIGITAR O MOTIVO DO ENCERRAMENTO ---
class MotivoFecharModal(ui.Modal, title="Encerrar Atendimento"):
    motivo = ui.TextInput(
        label="Motivo do encerramento",
        placeholder="Ex: Dúvida resolvida, problema solucionado...",
        style=discord.TextStyle.paragraph,
        required=True,
        max_length=300
    )

    async def on_submit(self, interaction: discord.Interaction):
        await interaction.response.send_message(f"🔒 Gerando transcript e fechando o atendimento em 5 segundos...\n**Motivo:** {self.motivo.value}")

        # 1. Coletar histórico de mensagens para o Transcript
        mensagens = []
        async for msg in interaction.channel.history(limit=None, oldest_first=True):
            data_hora = msg.created_at.strftime("%d/%m/%Y %H:%M")
            conteudo = msg.content if msg.content else "[Embed/Arquivo]"
            mensagens.append(f"[{data_hora}] {msg.author.name}: {conteudo}")

        texto_transcript = "\n".join(mensagens)
        arquivo = discord.File(io.BytesIO(texto_transcript.encode("utf-8")), filename=f"transcript-{interaction.channel.name}.txt")

        # 2. Recuperar quem abriu o ticket pelo tópico do canal
        autor_ticket = None
        if interaction.channel.topic and interaction.channel.topic.isdigit():
            autor_ticket = interaction.guild.get_member(int(interaction.channel.topic))

        # 3. Enviar Transcript + Motivo para o canal de Logs
        canal_logs = interaction.guild.get_channel(ID_CANAL_LOGS)
        if canal_logs:
            nome_autor = autor_ticket.name if autor_ticket else "Desconhecido"
            embed_log = discord.Embed(
                title="📑 Ticket Finalizado",
                description=(
                    f"**Canal:** {interaction.channel.name}\n"
                    f"**Aberto por:** {nome_autor}\n"
                    f"**Fechado por:** {interaction.user.name}\n"
                    f"**Motivo:** {self.motivo.value}"
                ),
                color=discord.Color.orange(),
                timestamp=datetime.datetime.now()
            )
            await canal_logs.send(embed=embed_log, file=arquivo)

        # 4. Enviar pedido de avaliação no privado (DM) do membro
        if autor_ticket:
            categoria_nome = interaction.channel.name.split("-")[0].capitalize()
            try:
                embed_dm = discord.Embed(
                    title="⭐ Avalie o nosso Atendimento",
                    description=(
                        f"Olá **{autor_ticket.name}**, seu ticket de **{categoria_nome}** no **Virtual Boost** foi encerrado.\n\n"
                        f"**Motivo:** {self.motivo.value}\n\n"
                        "Como você avalia o atendimento recebido? Clique em uma das notas abaixo de **1 a 5**:"
                    ),
                    color=discord.Color.from_rgb(0, 170, 255)
                )
                await autor_ticket.send(embed=embed_dm, view=AvaliacaoView(categoria=categoria_nome, staff_nome=interaction.user.name))
            except discord.Forbidden:
                pass # Ignora caso o usuário tenha a DM bloqueada para estranhos

        await discord.utils.sleep_until(discord.utils.utcnow() + datetime.timedelta(seconds=5))
        await interaction.channel.delete()


# --- BOTÃO DENTRO DO TICKET ---
class FecharTicketView(ui.View):
    def __init__(self):
        super().__init__(timeout=None)

    @ui.button(label="Fechar e Salvar Transcript", style=discord.ButtonStyle.red, emoji="\U0001f517", custom_id="fechar_ticket_btn")
    async def fechar_ticket(self, interaction: discord.Interaction, button: ui.Button):
        # Abre a janela pop-up (Modal) para digitar o motivo
        await interaction.response.send_modal(MotivoFecharModal())


# --- MENU DE SELEÇÃO DO PAINEL PRINCIPAL ---
class SelectSuporte(ui.Select):
    def __init__(self):
        options = [
            discord.SelectOption(label="Suporte", description="Dúvidas gerais e ajuda técnica", emoji="\U0001f517"),
            discord.SelectOption(label="Denúncia", description="Reportar usuários ou problemas graves", emoji="\U0001f517"),
            discord.SelectOption(label="Financeiro", description="Assuntos sobre pagamentos, VIPs ou boosts", emoji="\U0001f517")
        ]
        super().__init__(placeholder="Escolha uma opção de atendimento...", min_values=1, max_values=1, options=options, custom_id="select_suporte_vboost")

    async def callback(self, interaction: discord.Interaction):
        await interaction.response.defer(ephemeral=True)

        categoria_escolhida = self.values[0]
        guild = interaction.guild
        categoria = guild.get_channel(ID_CATEGORIA_TICKETS)
        cargo_staff = guild.get_role(ID_CARGO_STAFF)

        overwrites = {
            guild.default_role: discord.PermissionOverwrite(read_messages=False),
            interaction.user: discord.PermissionOverwrite(read_messages=True, send_messages=True),
            guild.me: discord.PermissionOverwrite(read_messages=True, send_messages=True)
        }
        if cargo_staff:
            overwrites[cargo_staff] = discord.PermissionOverwrite(read_messages=True, send_messages=True)

        nome_canal = f"{categoria_escolhida.lower()}-{interaction.user.name}"
        
        # Salva o ID de quem abriu no 'topic' do canal para saber para quem mandar a avaliação depois
        canal_ticket = await guild.create_text_channel(
            name=nome_canal,
            category=categoria,
            overwrites=overwrites,
            topic=str(interaction.user.id)
        )

        embed_ticket = discord.Embed(
            title=f"Atendimento - {categoria_escolhida}",
            description=f"Olá {interaction.user.mention}, bem-vindo ao seu atendimento.\nDescreva o seu problema com o máximo de detalhes possível para agilizar.",
            color=discord.Color.from_rgb(0, 170, 255)
        )
        embed_ticket.set_footer(text="Virtual Boost • Atendimento ao Cliente")

        mencao_staff = cargo_staff.mention if cargo_staff else ""
        await canal_ticket.send(content=f"{interaction.user.mention} {mencao_staff}", embed=embed_ticket, view=FecharTicketView())
        
        await interaction.followup.send(f"✅ Seu ticket de **{categoria_escolhida}** foi criado: {canal_ticket.mention}", ephemeral=True)


class PainelView(ui.View):
    def __init__(self):
        super().__init__(timeout=None)
        self.add_item(SelectSuporte())


# --- EVENTOS DO BOT ---
@bot.event
async def on_ready():
    bot.add_view(PainelView())
    bot.add_view(FecharTicketView())
    bot.add_view(PainelVincularView())
    
    # Inicia a sincronização automática de nicks com o servidor
    if not checar_troca_nicks.is_running():
        checar_troca_nicks.start()
    
    atividade = discord.Game(name="Virtual Boost • RolePlay")
    await bot.change_presence(status=discord.Status.online, activity=atividade)

    try:
        comandos = await bot.tree.sync()
        print(f"Comandos slash sincronizados: {len(comandos)}")
    except discord.HTTPException as erro:
        print(f"Falha ao sincronizar comandos slash: {erro}")
    
    print(f"VBoost conectado como {bot.user}!")
@bot.event
async def on_member_join(member):
    cargo = member.guild.get_role(ID_CARGO_INICIAL)
    if cargo:
        await member.add_roles(cargo)

    canal = bot.get_channel(ID_CANAL_BOAS_VINDAS)
    if canal:
        await canal.send(f"**{member.name}**, entrou na cidade.")

# --- CENTRAL DE AUDITORIA DA ADMINISTRAÇÃO ---
async def enviar_auditoria(guild, titulo, descricao, cor=discord.Color.from_rgb(0, 170, 255)):
    canal = guild.get_channel(ID_CANAL_AUDITORIA) or bot.get_channel(ID_CANAL_AUDITORIA)
    if not canal:
        return
    embed = discord.Embed(title=titulo, description=descricao, color=cor, timestamp=discord.utils.utcnow())
    embed.set_footer(text="Virtual Boost • Auditoria Administrativa")
    try:
        await canal.send(embed=embed)
    except discord.Forbidden:
        print("Sem permissão para enviar logs no canal de auditoria.")
    except discord.HTTPException as erro:
        print(f"Falha ao enviar auditoria: {erro}")

async def buscar_responsavel(guild, acao, alvo_id=None, canal_id=None, janela=12):
    try:
        async for entry in guild.audit_logs(limit=8, action=acao):
            idade = (discord.utils.utcnow() - entry.created_at).total_seconds()
            if idade > janela:
                continue
            if alvo_id is not None and getattr(entry.target, "id", None) != alvo_id:
                continue
            if canal_id is not None:
                extra_canal = getattr(getattr(entry, "extra", None), "channel", None)
                if getattr(extra_canal, "id", None) != canal_id:
                    continue
            return entry
    except (discord.Forbidden, discord.HTTPException):
        pass
    return None

def nome_responsavel(entry):
    return entry.user.mention if entry and entry.user else "Não identificado (verifique a permissão Ver registro de auditoria)"

# --- MODERAÇÃO AUTOMÁTICA: SPAM, FLOOD E ABUSOS ---
def membro_equipe_ou_moderador(member):
    cargo_staff = member.guild.get_role(ID_CARGO_STAFF)
    return (
        member.guild_permissions.administrator
        or member.guild_permissions.manage_messages
        or member.guild_permissions.moderate_members
        or (cargo_staff is not None and cargo_staff in member.roles)
    )

def detectar_infracao_automatica(message):
    agora = discord.utils.utcnow().timestamp()
    chave = (message.guild.id, message.author.id)
    historico = _historico_mensagens[chave]
    texto = " ".join((message.content or "").lower().split())

    # Mantém somente os últimos 10 segundos de atividade.
    while historico and agora - historico[0][0] > JANELA_REPETICAO_SEGUNDOS:
        historico.popleft()

    historico.append((agora, texto))

    mensagens_recentes = [item for item in historico if agora - item[0] <= JANELA_FLOOD_SEGUNDOS]
    if len(mensagens_recentes) >= LIMITE_MENSAGENS_FLOOD:
        return "Flood: envio de 5 ou mais mensagens em até 5 segundos."

    if texto:
        repetidas = sum(1 for _, conteudo in historico if conteudo and conteudo == texto)
        if repetidas >= LIMITE_MENSAGENS_REPETIDAS:
            return "Spam: envio repetido da mesma mensagem 3 ou mais vezes em até 10 segundos."

    if len(message.mentions) + len(message.role_mentions) >= LIMITE_MENCOES_MASSIVAS:
        return "Spam de menções: marcação excessiva de membros ou cargos em uma única mensagem."

    return None

@bot.event
async def on_message(message):
    if message.guild is None or message.author.bot:
        return

    # Não aplica punições automáticas à equipe nem a moderadores.
    if not membro_equipe_ou_moderador(message.author):
        chave = (message.guild.id, message.author.id)
        if chave not in _usuarios_punidos_automaticamente:
            motivo = detectar_infracao_automatica(message)
            if motivo:
                _usuarios_punidos_automaticamente.add(chave)
                try:
                    await message.author.timeout(
                        TEMPO_TIMEOUT_PUNICAO,
                        reason=f"Punição automática Virtual Boost: {motivo}"
                    )
                    try:
                        await message.delete()
                    except (discord.Forbidden, discord.NotFound, discord.HTTPException):
                        pass

                    canal_punicoes = message.guild.get_channel(ID_CANAL_PUNICOES) or bot.get_channel(ID_CANAL_PUNICOES)
                    if canal_punicoes:
                        embed = discord.Embed(
                            title="🔨 PUNIÇÃO AUTOMÁTICA — VIRTUAL BOOST",
                            description=(
                                f"{message.author.mention} foi punido por **1 hora** pelo seguinte motivo:\n\n"
                                f"**Motivo:** {motivo}\n\n"
                                "-# Caso você se sinta injustiçado ou acredite que houve algum engano, "
                                "abra um ticket em nosso atendimento para solicitar uma revisão da punição."
                            ),
                            color=discord.Color.red(),
                            timestamp=discord.utils.utcnow()
                        )
                        embed.set_thumbnail(url=message.author.display_avatar.url)
                        embed.set_footer(text="Virtual Boost • Sistema de Moderação")
                        await canal_punicoes.send(embed=embed)
                except discord.Forbidden:
                    print(f"Sem permissão para aplicar timeout automático em {message.author} ({message.author.id}).")
                except discord.HTTPException as erro:
                    print(f"Falha ao aplicar punição automática em {message.author}: {erro}")
                finally:
                    _usuarios_punidos_automaticamente.discard(chave)

    # Mantém funcionando os comandos prefixados do bot.
    await bot.process_commands(message)


@bot.event
async def on_message_delete(message):
    if not message.guild or message.author.bot:
        return
    entry = await buscar_responsavel(message.guild, discord.AuditLogAction.message_delete,
                                     alvo_id=message.author.id, canal_id=message.channel.id)
    conteudo = message.content or "[Mensagem sem texto, embed ou anexo]"
    await enviar_auditoria(message.guild, "🗑️ Mensagem apagada",
        f"**Responsável:** {nome_responsavel(entry)}\n**Autor:** {message.author.mention}\n"
        f"**Canal:** {message.channel.mention}\n**Conteúdo:**\n{conteudo[:900]}",
        discord.Color.orange())

@bot.event
async def on_bulk_message_delete(messages):
    mensagens = list(messages)
    if not mensagens or not mensagens[0].guild:
        return
    guild, canal = mensagens[0].guild, mensagens[0].channel
    entry = await buscar_responsavel(guild, discord.AuditLogAction.message_bulk_delete, canal_id=canal.id)
    await enviar_auditoria(guild, "🧹 Exclusão em massa de mensagens",
        f"**Responsável:** {nome_responsavel(entry)}\n**Canal:** {canal.mention}\n"
        f"**Quantidade removida:** {len(mensagens)}", discord.Color.orange())

@bot.event
async def on_message_edit(before, after):
    if not before.guild or before.author.bot or before.content == after.content:
        return
    await enviar_auditoria(before.guild, "✏️ Mensagem editada",
        f"**Membro:** {before.author.mention}\n**Canal:** {before.channel.mention}\n"
        f"**Antes:**\n{(before.content or '[vazio]')[:700]}\n"
        f"**Depois:**\n{(after.content or '[vazio]')[:700]}", discord.Color.gold())

@bot.event
async def on_member_update(before, after):
    guild = after.guild
    adicionados = [c for c in after.roles if c not in before.roles and c.name != "@everyone"]
    removidos = [c for c in before.roles if c not in after.roles and c.name != "@everyone"]
    if adicionados or removidos:
        entry = await buscar_responsavel(guild, discord.AuditLogAction.member_role_update, after.id)
        partes = []
        if adicionados:
            partes.append("**Cargos adicionados:** " + ", ".join(c.mention for c in adicionados))
        if removidos:
            partes.append("**Cargos removidos:** " + ", ".join(c.mention for c in removidos))
        await enviar_auditoria(guild, "🎖️ Cargos de membro alterados",
            f"**Administrador:** {nome_responsavel(entry)}\n**Membro:** {after.mention}\n" + "\n".join(partes),
            discord.Color.blurple())

    if before.nick != after.nick:
        entry = await buscar_responsavel(guild, discord.AuditLogAction.member_update, after.id)
        await enviar_auditoria(guild, "📝 Apelido alterado",
            f"**Administrador:** {nome_responsavel(entry)}\n**Membro:** {after.mention}\n"
            f"**Antes:** {before.nick or before.name}\n**Agora:** {after.nick or after.name}",
            discord.Color.blurple())

    castigo_antes = getattr(before, "timed_out_until", None)
    castigo_depois = getattr(after, "timed_out_until", None)
    if castigo_antes != castigo_depois:
        entry = await buscar_responsavel(guild, discord.AuditLogAction.member_update, after.id)
        if castigo_depois and castigo_depois > discord.utils.utcnow():
            await enviar_auditoria(guild, "🔇 Membro colocado de castigo",
                f"**Administrador:** {nome_responsavel(entry)}\n**Membro:** {after.mention}\n"
                f"**Castigo até:** {discord.utils.format_dt(castigo_depois, style='F')}", discord.Color.red())
            
            # --- VERIFICAÇÃO ANTI-NUKE ---
            if entry:
                await verificar_abuso_staff(guild, entry.user, f"Colocou {after.name} de castigo")
        else:
            await enviar_auditoria(guild, "🔊 Castigo removido",
                f"**Administrador:** {nome_responsavel(entry)}\n**Membro:** {after.mention}", discord.Color.green())

@bot.event
async def on_member_remove(member):
    entry = await buscar_responsavel(member.guild, discord.AuditLogAction.kick, member.id)
    if entry:
        await enviar_auditoria(member.guild, "👢 Membro expulso",
            f"**Administrador:** {nome_responsavel(entry)}\n**Membro:** {member} (ID: {member.id})",
            discord.Color.red())
        
        # --- VERIFICAÇÃO ANTI-NUKE ---
        await verificar_abuso_staff(member.guild, entry.user, f"Expulsou {member.name}")
        return
    ban = await buscar_responsavel(member.guild, discord.AuditLogAction.ban, member.id)
    if ban:
        return
    canal = bot.get_channel(ID_CANAL_BOAS_VINDAS)
    if canal:
        await canal.send(f"**{member.name}**, saiu da cidade.")

@bot.event
async def on_member_ban(guild, user):
    entry = await buscar_responsavel(guild, discord.AuditLogAction.ban, user.id)
    await enviar_auditoria(guild, "🔨 Membro banido",
        f"**Administrador:** {nome_responsavel(entry)}\n**Membro:** {user} (ID: {user.id})", discord.Color.red())
    
    # --- VERIFICAÇÃO ANTI-NUKE ---
    if entry:
        await verificar_abuso_staff(guild, entry.user, f"Baniu {user.name}")

    canal = bot.get_channel(ID_CANAL_BOAS_VINDAS)
    if canal:
        await canal.send(f"**{user.name}** foi banido da cidade. **STAFF:** {entry.user.display_name if entry and entry.user else 'Desconhecido'}.")

@bot.event
async def on_member_unban(guild, user):
    entry = await buscar_responsavel(guild, discord.AuditLogAction.unban, user.id)
    await enviar_auditoria(guild, "♻️ Banimento removido",
        f"**Administrador:** {nome_responsavel(entry)}\n**Membro:** {user} (ID: {user.id})", discord.Color.green())

@bot.event
async def on_guild_role_create(role):
    entry = await buscar_responsavel(role.guild, discord.AuditLogAction.role_create, role.id)
    await enviar_auditoria(role.guild, "➕ Cargo criado",
        f"**Administrador:** {nome_responsavel(entry)}\n**Cargo:** {role.name} (ID: {role.id})")

@bot.event
async def on_guild_role_delete(role):
    entry = await buscar_responsavel(role.guild, discord.AuditLogAction.role_delete, role.id)
    await enviar_auditoria(role.guild, "➖ Cargo excluído",
        f"**Administrador:** {nome_responsavel(entry)}\n**Cargo:** {role.name} (ID: {role.id})", discord.Color.orange())

@bot.event
async def on_guild_role_update(before, after):
    entry = await buscar_responsavel(after.guild, discord.AuditLogAction.role_update, after.id)
    mudancas = []
    if before.name != after.name:
        mudancas.append(f"**Nome:** {before.name} → {after.name}")
    if before.permissions != after.permissions:
        mudancas.append("**Permissões:** alteradas")
    if before.color != after.color:
        mudancas.append("**Cor:** alterada")
    if before.hoist != after.hoist or before.mentionable != after.mentionable:
        mudancas.append("**Exibição/mencionável:** configuração alterada")
    if mudancas:
        await enviar_auditoria(after.guild, "⚙️ Cargo modificado",
            f"**Administrador:** {nome_responsavel(entry)}\n**Cargo:** {after.name}\n" + "\n".join(mudancas),
            discord.Color.blurple())

@bot.event
async def on_guild_channel_create(channel):
    entry = await buscar_responsavel(channel.guild, discord.AuditLogAction.channel_create, channel.id)
    await enviar_auditoria(channel.guild, "📁 Canal criado",
        f"**Administrador:** {nome_responsavel(entry)}\n**Canal:** {channel.name}")

@bot.event
async def on_guild_channel_delete(channel):
    entry = await buscar_responsavel(channel.guild, discord.AuditLogAction.channel_delete, channel.id)
    await enviar_auditoria(channel.guild, "🗑️ Canal excluído",
        f"**Administrador:** {nome_responsavel(entry)}\n**Canal:** {channel.name} (ID: {channel.id})",
        discord.Color.orange())

@bot.event
async def on_guild_channel_update(before, after):
    entry = await buscar_responsavel(after.guild, discord.AuditLogAction.channel_update, after.id)
    mudancas = []
    if before.name != after.name:
        mudancas.append(f"**Nome:** {before.name} → {after.name}")
    if getattr(before, "topic", None) != getattr(after, "topic", None):
        mudancas.append("**Descrição/tópico:** alterado")
    if getattr(before, "category_id", None) != getattr(after, "category_id", None):
        mudancas.append("**Categoria:** alterada")
    if mudancas:
        await enviar_auditoria(after.guild, "🛠️ Canal modificado",
            f"**Administrador:** {nome_responsavel(entry)}\n**Canal:** {after.name}\n" + "\n".join(mudancas),
            discord.Color.blurple())


# --- COMANDO DO PAINEL ---
@bot.command()
@commands.has_permissions(administrator=True)
async def painel(ctx):
    await ctx.message.delete()
    
    embed = discord.Embed(
        title="⚡ Bem-vindo ao Virtual Boost",
        description=(
            "Precisa de ajuda ou quer falar com nossa equipe? Escolha a opção que melhor se encaixa no seu atendimento no menu abaixo:\n\n"
            "🛠️ **Suporte:** Dúvidas gerais e problemas técnicos.\n"
            "🚨 **Denúncia:** Reportar membros ou quebra de regras.\n"
            "💰 **Financeiro:** Dúvidas sobre compras, boosts e pagamentos."
        ),
        color=discord.Color.from_rgb(0, 170, 255)
    )
    if ctx.guild.icon:
        embed.set_thumbnail(url=ctx.guild.icon.url)
    embed.set_footer(text="Virtual Boost • Selecione uma categoria abaixo")
    
    await ctx.send(embed=embed, view=PainelView())

# --- COMANDO SLASH /BOOTVB ---
@bot.tree.command(name="bootvb", description="Publica o comunicado oficial do Virtual Boost neste canal.")
@discord.app_commands.checks.has_permissions(administrator=True)
async def bootvb(interaction: discord.Interaction):
    if interaction.guild is None or interaction.channel is None:
        await interaction.response.send_message("Este comando só pode ser usado em um canal do servidor.", ephemeral=True)
        return

    # A confirmação é privada; a mensagem pública aparece somente no canal atual.
    await interaction.response.defer(ephemeral=True)

    embed = discord.Embed(
        title="⚡ VIRTUAL BOOST — A EVOLUÇÃO NÃO PARA!",
        description=(
            "🚀 **Acabei de receber mais um upgrade pelo desenvolvedor!**\n"
            "Cada atualização me deixa mais forte, mais preparado e com novidades para nossa cidade.\n\n"
            "🛡️ **SEGURANÇA E ATENÇÃO REDOBRADA**\n"
            "Nossa equipe Virtual Boost está sempre de olho para manter um ambiente seguro, organizado e justo para todos. "
            "Respeite as regras, fique atento e aproveite a experiência!\n\n"
            "🌐 **Acesse:** https://VirtualBoost.Online\n\n"
            "🔥 **Virtual Boost: em constante evolução. O próximo nível começa agora!**"
        ),
        color=discord.Color.from_rgb(0, 170, 255),
        timestamp=discord.utils.utcnow()
    )
    embed.set_footer(text="Virtual Boost • Segurança, evolução e RolePlay")

    try:
        await interaction.channel.send(embed=embed)
        await interaction.followup.send("✅ Comunicado publicado neste canal. Seu comando ficou privado.", ephemeral=True)
    except discord.Forbidden:
        await interaction.followup.send("❌ Não tenho permissão para enviar mensagens ou embeds neste canal.", ephemeral=True)
    except discord.HTTPException:
        await interaction.followup.send("❌ Não foi possível publicar o comunicado. Tente novamente.", ephemeral=True)
        
# --- COMANDO SLASH /BOOTVB1 ---
@bot.tree.command(name="bootvb1", description="Publica o aviso de servidor reiniciado e otimizado.")
@discord.app_commands.checks.has_permissions(administrator=True)
async def bootvb1(interaction: discord.Interaction):
    if interaction.guild is None or interaction.channel is None:
        await interaction.response.send_message("Este comando só pode ser usado em um canal do servidor.", ephemeral=True)
        return

    await interaction.response.defer(ephemeral=True)

    mensagem = (
        "## ✅ SERVIDOR REINICIADO E ATUALIZADO — VIRTUAL BOOST 🚀\n"
        "> Fala, rapaziada! Passando para avisar que o servidor acabou de ser **reiniciado** com sucesso após uma nova bateria de **otimizações e melhorias** para deixar a jogabilidade cada vez mais fluida, leve e estável para todos! Confira o que foi aplicado:\n\n"
        "> ⚙️ **Resumo da Manutenção & Otimizações**\n"
        "> -# • ⚡ **Desempenho e Estabilidade:** Ajustes internos no servidor para garantir mais fluidez, menos lag e melhor sincronização.\n"
        "> -# • 🔧 **Correções Gerais:** Pequenos bugs e detalhes corrigidos para melhorar sua experiência no roleplay.\n"
        "> -# • ✨ **Preparação para Novidades:** Estrutura atualizada para receber os próximos sistemas e conteúdos da cidade!\n\n"
        "> 🌐 **Acesse nosso Site Oficial:**\n"
        "> • `virtualboost.online`\n\n"
        "> 🆘 **Precisa de ajuda ou quer reportar algo?**\n"
        "> -# • 🎫 **Suporte Geral:** <#1552759623096733696>\n"
        "> -# • 🐞 **Encontrou algum bug?** <#1584281440567165213>\n\n"
        "-# 🔌 O servidor já está **ONLINE**! Entre agora e bom jogo a todos!\n"
        "-# [ **COMPATÍVEL COM PC E MOBILE** ]\n"
        "@everyone"
    )

    try:
        await interaction.channel.send(
            content=mensagem,
            allowed_mentions=discord.AllowedMentions(everyone=True)
        )
        await interaction.followup.send("✅ Comunicado de reinício publicado neste canal.", ephemeral=True)
    except discord.Forbidden:
        await interaction.followup.send("❌ Não tenho permissão para enviar mensagens ou marcar @everyone neste canal.", ephemeral=True)
    except discord.HTTPException:
        await interaction.followup.send("❌ Não foi possível publicar o comunicado. Tente novamente.", ephemeral=True)
        
        # --- JANELA POP-UP (MODAL) PARA ESCREVER O TEXTO ---
class AnuncioModal(discord.ui.Modal, title="Enviar Mensagem pelo Bot"):
    texto = discord.ui.TextInput(
        label="Mensagem",
        style=discord.TextStyle.paragraph,
        placeholder="Digite o texto aqui (suporta Markdown, emojis e quebras de linha)...",
        required=False,
        max_length=2000,
    )

    def __init__(self, anexo: discord.Attachment | None = None, marcar_everyone: bool = False):
        super().__init__()
        self.anexo = anexo
        self.marcar_everyone = marcar_everyone

    async def on_submit(self, interaction: discord.Interaction):
        conteudo = self.texto.value.strip() if self.texto.value else ""

        if not conteudo and not self.anexo:
            await interaction.response.send_message(
                "❌ Você precisa escrever um texto ou anexar um arquivo.",
                ephemeral=True
            )
            return

        await interaction.response.defer(ephemeral=True)

        if self.marcar_everyone:
            conteudo = f"{conteudo}\n\n@everyone".strip()

        arquivo_discord = None
        if self.anexo:
            arquivo_discord = await self.anexo.to_file()

        try:
            await interaction.channel.send(
                content=conteudo if conteudo else None,
                file=arquivo_discord,
                allowed_mentions=discord.AllowedMentions(everyone=self.marcar_everyone)
            )
            await interaction.followup.send("✅ Mensagem enviada com sucesso!", ephemeral=True)
        except discord.Forbidden:
            await interaction.followup.send("❌ Sem permissão para enviar mensagens ou arquivos neste canal.", ephemeral=True)
        except discord.HTTPException:
            await interaction.followup.send("❌ Erro ao enviar (o arquivo pode ser muito grande para o servidor).", ephemeral=True)


class AnuncioModal(discord.ui.Modal, title="Novo Anúncio - Virtual Boost"):
    texto = discord.ui.TextInput(
        label="Texto do Anúncio (com Markdown e Emojis)",
        style=discord.TextStyle.paragraph,
        placeholder="Cole aqui seu anúncio com ##, >, -# e menções de canais...",
        required=False,
        max_length=2000,
    )

    def __init__(self, arquivos: list[discord.Attachment], marcar_everyone: bool = False):
        super().__init__()
        self.arquivos = arquivos
        self.marcar_everyone = marcar_everyone

    async def on_submit(self, interaction: discord.Interaction):
        conteudo = self.texto.value.strip() if self.texto.value else ""

        if not conteudo and not self.arquivos:
            await interaction.response.send_message(
                "❌ Você precisa escrever um texto ou anexar pelo menos uma imagem.",
                ephemeral=True
            )
            return

        await interaction.response.defer(ephemeral=True)

        if self.marcar_everyone and "@everyone" not in conteudo:
            conteudo = f"{conteudo}\n@everyone".strip()

        # Prepara as imagens anexadas
        files_para_enviar = [await arq.to_file() for arq in self.arquivos]

        try:
            await interaction.channel.send(
                content=conteudo if conteudo else None,
                files=files_para_enviar,
                allowed_mentions=discord.AllowedMentions(everyone=True)
            )
            await interaction.followup.send("✅ Atualização publicada com sucesso!", ephemeral=True)
        except discord.Forbidden:
            await interaction.followup.send("❌ O bot não tem permissão para enviar mensagens ou arquivos aqui.", ephemeral=True)
        except discord.HTTPException:
            await interaction.followup.send("❌ Erro ao enviar (verifique se as imagens não são muito pesadas).", ephemeral=True)


# --- COMANDO SLASH /ANUNCIAR ---
@bot.tree.command(name="anunciar", description="Posta uma atualização completa (texto + imagens) pelo bot.")
@discord.app_commands.describe(
    imagem1="Banner principal ou divisória (opcional)",
    imagem2="Segunda imagem ou banner (opcional)",
    everyone="Adicionar @everyone no final automaticamente? (Padrão: Não)"
)
@discord.app_commands.checks.has_permissions(administrator=True)
async def anunciar(
    interaction: discord.Interaction,
    imagem1: discord.Attachment | None = None,
    imagem2: discord.Attachment | None = None,
    everyone: bool = False
):
    if interaction.guild is None or interaction.channel is None:
        await interaction.response.send_message("Este comando só pode ser usado dentro do servidor.", ephemeral=True)
        return

    lista_arquivos = [img for img in (imagem1, imagem2) if img is not None]
    await interaction.response.send_modal(AnuncioModal(arquivos=lista_arquivos, marcar_everyone=everyone))

# --- COMANDO SLASH /LIMPAR ---
@bot.tree.command(name="limpar", description="Apaga as mensagens do chat atual e envia um aviso bonito.")
@discord.app_commands.describe(
    quantidade="Quantidade de mensagens para apagar (Padrão: 100 | Máx: 1000)"
)
@discord.app_commands.checks.has_permissions(administrator=True)
async def limpar(
    interaction: discord.Interaction,
    quantidade: discord.app_commands.Range[int, 1, 1000] = 100
):
    if interaction.guild is None or not isinstance(interaction.channel, discord.TextChannel):
        await interaction.response.send_message("Este comando só pode ser usado dentro de um canal de texto.", ephemeral=True)
        return

    # Evita erro de timeout enquanto o Discord apaga as mensagens
    await interaction.response.defer(ephemeral=True)

    try:
        apagadas = await interaction.channel.purge(limit=quantidade)

        embed = discord.Embed(
            title="🧹 Chat Limpo com Sucesso!",
            description=(
                f"A limpeza deste canal foi realizada pela administração.\n\n"
                f"🗑️ **Mensagens removidas:** `{len(apagadas)}`\n"
                f"👮 **Responsável:** {interaction.user.mention}"
            ),
            color=discord.Color.from_rgb(46, 204, 113)  # Verde moderno
        )
        embed.set_footer(text=f"{interaction.guild.name} • Organização e Moderação")
        embed.timestamp = discord.utils.utcnow()

        # Envia a mensagem bonita no chat para todos verem
        await interaction.channel.send(embed=embed)

        # Confirma de forma discreta só para você
        await interaction.followup.send(f"✅ Pronto! {len(apagadas)} mensagens foram apagadas.", ephemeral=True)

    except discord.Forbidden:
        await interaction.followup.send("❌ Não tenho permissão de **Gerenciar Mensagens** neste canal.", ephemeral=True)
    except discord.HTTPException as e:
        await interaction.followup.send(f"❌ Erro ao limpar o chat: `{e}`", ephemeral=True)

# --- SINCRONIZAÇÃO DE CONTAS SA-MP (SQLITE) ---
CAMINHO_DB_SYNC = r"C:\inetpub\wwwroot\public\scriptfiles\Discords\discord_sync.db" # <-- Ajuste para o caminho real da sua VPS
ID_CANAL_VERIFICADOS = 1587252856979853462
ID_CARGO_VERIFICADO = 1587215273025339542 # Usando seu ID_CARGO_INICIAL (ou troque pelo ID de um cargo específico)

def conectar_db_sync():
    conn = sqlite3.connect(CAMINHO_DB_SYNC, timeout=10)
    conn.row_factory = sqlite3.Row
    conn.execute("""
        CREATE TABLE IF NOT EXISTS vinculos (
            nick TEXT PRIMARY KEY,
            codigo TEXT,
            discord_id TEXT DEFAULT '',
            atualizar_nick INTEGER DEFAULT 0
        )
    """)
    conn.commit()
    return conn

async def processar_vinculo(guild: discord.Guild, membro: discord.Member, codigo: str) -> tuple[bool, str]:
    codigo = codigo.strip().upper()
    try:
        conn = conectar_db_sync()
        cursor = conn.cursor()
        cursor.execute("SELECT nick, discord_id FROM vinculos WHERE codigo = ?", (codigo,))
        registro = cursor.fetchone()

        if not registro:
            conn.close()
            return False, "❌ Código inválido ou expirado. Digite `/vincular` no servidor para gerar um novo."

        if registro["discord_id"]:
            conn.close()
            return False, "⚠️ Este código já foi utilizado."

        nick_jogo = registro["nick"]
        discord_id = str(membro.id)

        cursor.execute(
            "UPDATE vinculos SET discord_id = ?, codigo = '' WHERE nick = ?",
            (discord_id, nick_jogo)
        )
        conn.commit()
        conn.close()
    except Exception as e:
        return False, f"❌ Erro ao acessar o banco de sincronização: `{e}`"

    # Altera o apelido para o nick do jogo
    aviso_nick = ""
    try:
        await membro.edit(nick=nick_jogo)
    except discord.Forbidden:
        aviso_nick = "\n⚠️ *(Não consegui alterar seu apelido pois seu cargo é maior ou igual ao meu)*"

    # Entrega o cargo
    cargo = guild.get_role(ID_CARGO_VERIFICADO)
    if cargo and cargo not in membro.roles:
        try:
            await membro.add_roles(cargo)
        except discord.Forbidden:
            pass

    # Emite a mensagem no canal 1587213963719086150
    canal_log = guild.get_channel(ID_CANAL_VERIFICADOS) or bot.get_channel(ID_CANAL_VERIFICADOS)
    if canal_log:
        embed = discord. Embed(
            title="✅ Conta Sincronizada — Virtual Boost",
            description=(
                f"**Membro:** {membro.mention} (`{membro.name}`)\n"
                f"**Personagem no Jogo:** `{nick_jogo}`"
            ),
            color=discord.Color.from_rgb(0, 255, 255),
            timestamp=discord.utils.utcnow()
        )
        embed.set_thumbnail(url=membro.display_avatar.url)
        embed.set_footer(text="Virtual Boost • Sincronização SA-MP")
        try:
            await canal_log.send(embed=embed)
        except (discord.Forbidden, discord.HTTPException):
            pass

    return True, f"✅ Conta sincronizada com sucesso ao personagem **{nick_jogo}**!{aviso_nick}"

# Comando Slash: /vincular
@bot.tree.command(name="vincular", description="Sincroniza sua conta do Discord com seu personagem no SA-MP.")
@discord.app_commands.describe(codigo="Código gerado no jogo com /vincular (Ex: VB-1234)")
async def slash_vincular(interaction: discord.Interaction, codigo: str):
    if interaction.guild is None:
        return await interaction.response.send_message("Use este comando dentro do servidor Discord.", ephemeral=True)

    await interaction.response.defer(ephemeral=True)
    membro = interaction.guild.get_member(interaction.user.id) or interaction.user
    _, resposta = await processar_vinculo(interaction.guild, membro, codigo)
    await interaction.followup.send(resposta, ephemeral=True)

# Comando com prefixo: !vincular
@bot.command(name="vincular")
async def cmd_vincular(ctx, codigo: str = None):
    if not codigo:
        return await ctx.send("❌ Use: `!vincular VB-0000` (pegue o código digitando `/vincular` no jogo).")
    _, resposta = await processar_vinculo(ctx.guild, ctx.author, codigo)
    await ctx.send(resposta)

# Tarefa automática: atualiza apelido se o jogador trocar de nick no jogo
@tasks.loop(seconds=15)
async def checar_troca_nicks():
    try:
        conn = conectar_db_sync()
        cursor = conn.cursor()
        cursor.execute("SELECT nick, discord_id FROM vinculos WHERE atualizar_nick = 1 AND discord_id != ''")
        pendentes = cursor.fetchall()

        if pendentes:
            for linha in pendentes:
                for guild in bot.guilds:
                    membro = guild.get_member(int(linha["discord_id"]))
                    if membro:
                        try:
                            await membro.edit(nick=linha["nick"])
                        except discord.Forbidden:
                            pass
                cursor.execute(
                    "UPDATE vinculos SET atualizar_nick = 0 WHERE discord_id = ?",
                    (linha["discord_id"],)
                )
            conn.commit()
        conn.close()
    except Exception:
        pass

# --- MODAL (JANELA POP-UP) PARA DIGITAR O CÓDIGO ---
class VincularModal(ui.Modal, title="Vincular Conta — Virtual Boost"):
    codigo = ui.TextInput(
        label="Código gerado na cidade",
        placeholder="Ex: VB-1234 (digite /vincular dentro do jogo)",
        style=discord.TextStyle.short,
        required=True,
        min_length=4,
        max_length=15
    )

    async def on_submit(self, interaction: discord.Interaction):
        if interaction.guild is None:
            return await interaction.response.send_message("Use este botão dentro do servidor.", ephemeral=True)

        await interaction.response.defer(ephemeral=True)
        membro = interaction.guild.get_member(interaction.user.id) or interaction.user
        _, resposta = await processar_vinculo(interaction.guild, membro, self.codigo.value)
        await interaction.followup.send(resposta, ephemeral=True)

# --- BOTÃO PERSISTENTE DO PAINEL DE VINCULAÇÃO ---
class PainelVincularView(ui.View):
    def __init__(self):
        super().__init__(timeout=None)

    @ui.button(
        label="Vincular Conta",
        style=discord.ButtonStyle.primary,
        emoji="\U0001f517",
        custom_id="btn_vincular_conta_vb"
    )
    async def abrir_modal_vincular(self, interaction: discord.Interaction, button: ui.Button):
        await interaction.response.send_modal(VincularModal())

# --- COMANDO PARA POSTAR O PAINEL NO CANAL (!painelvincular) ---
@bot.command(name="painelvincular")
@commands.has_permissions(administrator=True)
async def painelvincular(ctx):
    await ctx.message.delete()
    embed = discord.Embed(
        title="\U0001f517 Sincronização de Conta — Virtual Boost",
        description=(
            "Vincule seu personagem da cidade ao nosso Discord para sincronizar seu nome automaticamente e liberar novidades!\n\n"
            "**Como funciona:**\n"
            "1️⃣ Entre no servidor **Virtual Boost** e digite **`/vincular`**.\n"
            "2️⃣ Copie o código gerado (ex: `VB-4829`).\n"
            "3️⃣ Clique no botão **Vincular Conta** abaixo e cole o código."
        ),
        color=discord.Color.from_rgb(0, 255, 255)
    )
    if ctx.guild.icon:
        embed.set_thumbnail(url=ctx.guild.icon.url)
    embed.set_footer(text="Virtual Boost • Sistema de Sincronização")
    await ctx.send(embed=embed, view=PainelVincularView())


bot.run(TOKEN)

