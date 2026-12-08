import discord
from discord.ext import commands
from discord import ui
import io
import datetime

# --- CONFIGURAÇÕES ---
TOKEN = ""

ID_CANAL_BOAS_VINDAS = 1549997647354404905  # Coloque o ID do canal de boas-vindas
ID_CARGO_INICIAL = 1549997645181886508      # Coloque o ID do cargo inicial
ID_CARGO_STAFF = 1549997645181886512        # Coloque o ID do cargo da equipe

# IDs já configurados:
ID_CATEGORIA_TICKETS = 1552759812515958916
ID_CANAL_LOGS = 1575972983778844782        # Canal onde vão os transcripts
ID_CANAL_AVALIACOES = 1575989298316972174  # Canal onde vão as avaliações de 1 a 5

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

    @ui.button(label="1", style=discord.ButtonStyle.secondary, emoji="⭐")
    async def nota_1(self, interaction: discord.Interaction, button: ui.Button):
        await self.registrar_nota(interaction, 1)

    @ui.button(label="2", style=discord.ButtonStyle.secondary, emoji="⭐")
    async def nota_2(self, interaction: discord.Interaction, button: ui.Button):
        await self.registrar_nota(interaction, 2)

    @ui.button(label="3", style=discord.ButtonStyle.secondary, emoji="⭐")
    async def nota_3(self, interaction: discord.Interaction, button: ui.Button):
        await self.registrar_nota(interaction, 3)

    @ui.button(label="4", style=discord.ButtonStyle.secondary, emoji="⭐")
    async def nota_4(self, interaction: discord.Interaction, button: ui.Button):
        await self.registrar_nota(interaction, 4)

    @ui.button(label="5", style=discord.ButtonStyle.secondary, emoji="⭐")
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

    @ui.button(label="Fechar e Salvar Transcript", style=discord.ButtonStyle.red, emoji="🔒", custom_id="fechar_ticket_btn")
    async def fechar_ticket(self, interaction: discord.Interaction, button: ui.Button):
        # Abre a janela pop-up (Modal) para digitar o motivo
        await interaction.response.send_modal(MotivoFecharModal())


# --- MENU DE SELEÇÃO DO PAINEL PRINCIPAL ---
class SelectSuporte(ui.Select):
    def __init__(self):
        options = [
            discord.SelectOption(label="Suporte", description="Dúvidas gerais e ajuda técnica", emoji="🛠️"),
            discord.SelectOption(label="Denúncia", description="Reportar usuários ou problemas graves", emoji="🚨"),
            discord.SelectOption(label="Financeiro", description="Assuntos sobre pagamentos, VIPs ou boosts", emoji="💰")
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
    
    atividade = discord.Game(name="Virtual Boost • RolePlay")
    await bot.change_presence(status=discord.Status.online, activity=atividade)
    
    print(f"VBoost conectado como {bot.user}!")

@bot.event
async def on_member_join(member):
    cargo = member.guild.get_role(ID_CARGO_INICIAL)
    if cargo:
        await member.add_roles(cargo)

    canal = bot.get_channel(ID_CANAL_BOAS_VINDAS)
    if canal:
        await canal.send(f"**{member.name}**, entrou na cidade.")

@bot.event
async def on_member_remove(member):
    async for entry in member.guild.audit_logs(limit=1, action=discord.AuditLogAction.ban):
        if entry.target.id == member.id and (discord.utils.utcnow() - entry.created_at).total_seconds() < 5:
            return

    canal = bot.get_channel(ID_CANAL_BOAS_VINDAS)
    if canal:
        await canal.send(f"**{member.name}**, saiu da cidade.")

@bot.event
async def on_member_ban(guild, user):
    canal = bot.get_channel(ID_CANAL_BOAS_VINDAS)
    if not canal:
        return

    staff_nome = "Desconhecido"
    async for entry in guild.audit_logs(limit=1, action=discord.AuditLogAction.ban):
        if entry.target.id == user.id:
            staff_nome = entry.user.display_name
            break

    await canal.send(f"**{user.name}** foi banido da cidade. **STAFF :** @{staff_nome}.")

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

bot.run(TOKEN)

