<?php
require 'leitor.php';

if (!isset($_SESSION['jogador_nick'])) {
    header("Location: login.php");
    exit;
}

$nick = $_SESSION['jogador_nick'];
$d = carregarConta($nick);

if (!$d) {
    session_destroy();
    header("Location: login.php");
    exit;
}

$dinheiroMao = (int)($d['Dinheiro Mao'] ?? 0);
$dinheiroBanco = (int)($d['Dinheiro Banco'] ?? 0);
$coins = (int)($d['Coins'] ?? 0);
$nivel = (int)($d['Level'] ?? 0);
$respeito = (int)($d['Respeito'] ?? 0);
$horas = (int)($d['HorasJogadas'] ?? 0);

$ultimoLogin = $d['LU'] ?? 'Desconhecido';

/*
 * Dados complementares do BHC.db.
 * dashboard.php está em /public/site e o banco em /public/scriptfiles.
 * O caminho relativo correto é ../scriptfiles/BHC.db.
 */
$investimentoJogador = null;
$veiculosJogador = [];
$erroBancoJogo = false;
$caminhoBancoJogo = dirname(__DIR__) . DIRECTORY_SEPARATOR . 'scriptfiles' . DIRECTORY_SEPARATOR . 'BHC.db';

try {
    if (!is_file($caminhoBancoJogo) || !is_readable($caminhoBancoJogo)) {
        throw new RuntimeException('BHC.db não encontrado ou sem permissão de leitura: ' . $caminhoBancoJogo);
    }

    if (!in_array('sqlite', PDO::getAvailableDrivers(), true)) {
        throw new RuntimeException('A extensão PDO_SQLITE não está habilitada no PHP.');
    }

    $pdoJogo = new PDO('sqlite:' . $caminhoBancoJogo, null, null, [
        PDO::ATTR_ERRMODE => PDO::ERRMODE_EXCEPTION,
        PDO::ATTR_DEFAULT_FETCH_MODE => PDO::FETCH_ASSOC,
    ]);

    $stmtInvestimento = $pdoJogo->prepare(
        'SELECT Tipo, Capital, SaldoAtual, SegundosOnline, SegundosCiclo
         FROM investimentos_pessoais WHERE DonoNome = :nick COLLATE NOCASE LIMIT 1'
    );
    $stmtInvestimento->execute([':nick' => $nick]);
    $investimentoJogador = $stmtInvestimento->fetch() ?: null;

    $stmtVeiculos = $pdoJogo->prepare(
        'SELECT Modelo, Placa, Gasolina, Estacionou, Trancado
         FROM veiculos_pessoais WHERE DonoNome = :nick COLLATE NOCASE ORDER BY Slot ASC'
    );
    $stmtVeiculos->execute([':nick' => $nick]);
    $veiculosJogador = $stmtVeiculos->fetchAll();
} catch (Throwable $e) {
    $erroBancoJogo = true;
    error_log('[VirtualBoost Dashboard/BHC.db] ' . $e->getMessage());
}

$nomePlanoInvestimento = 'Sem investimento ativo';
if ($investimentoJogador) {
    $nomePlanoInvestimento = ((int)($investimentoJogador['Tipo'] ?? 0) === 1)
        ? 'Curto Prazo · 1% por ciclo'
        : (((int)($investimentoJogador['Tipo'] ?? 0) === 2)
            ? 'Profissional · 2% por ciclo'
            : 'Plano não identificado');
}


// Exibe o aviso enquanto houver Coins aguardando resgate no arquivo do jogador.
$moedasAguardando = 0;
try {
    require_once __DIR__ . '/mp_lib.php';
    $mpCfgDashboard = mpConfig();
    $nickSeguroDashboard = mpSafeNick($nick);
    $arquivoAgendado = rtrim($mpCfgDashboard['coins_dir'], '\\\\/') . DIRECTORY_SEPARATOR . $nickSeguroDashboard . '.ini';
    if (is_file($arquivoAgendado)) {
        $linhasAgendadas = file($arquivoAgendado, FILE_IGNORE_NEW_LINES | FILE_SKIP_EMPTY_LINES) ?: [];
        foreach ($linhasAgendadas as $linhaAgendada) {
            if (strpos($linhaAgendada, '=') !== false) {
                [$chaveAgendada, $valorAgendado] = explode('=', $linhaAgendada, 2);
                if (trim($chaveAgendada) === 'Coins') $moedasAguardando = max(0, (int)trim($valorAgendado));
            }
        }
    }
} catch (Throwable $e) {
    error_log('[VirtualBoost Dashboard] ' . $e->getMessage());
}
// Coins concedidas pela administração através do /darmoedas.
$coinsDarmoedas = 0;

try {
    $diretorioPlayers = dirname(__DIR__)
        . DIRECTORY_SEPARATOR . 'scriptfiles'
        . DIRECTORY_SEPARATOR . 'Players';

    $nickArquivo = preg_replace('/[^a-zA-Z0-9_]/', '', $nick);

    $arquivoPlayer = $diretorioPlayers
        . DIRECTORY_SEPARATOR . $nickArquivo . '.ini';

    if (is_file($arquivoPlayer) && is_readable($arquivoPlayer)) {
        $linhasPlayer = file(
            $arquivoPlayer,
            FILE_IGNORE_NEW_LINES | FILE_SKIP_EMPTY_LINES
        ) ?: [];

        foreach ($linhasPlayer as $linhaPlayer) {
            if (strpos($linhaPlayer, '=') === false) {
                continue;
            }

            [$chave, $valor] = explode('=', $linhaPlayer, 2);

            if (trim($chave) === 'ReceberCoins') {
                $coinsDarmoedas = max(0, (int)trim($valor));
                break;
            }
        }
    }
} catch (Throwable $e) {
    error_log('[VirtualBoost Dashboard/ReceberCoins] ' . $e->getMessage());
}

// Skin atual salva na conta (ID SA-MP).
$skinId = isset($d['Skin']) ? (int)$d['Skin'] : (isset($d['pSkin']) ? (int)$d['pSkin'] : (isset($d['SkinID']) ? (int)$d['SkinID'] : null));
$skinImagem = null;
if ($skinId !== null && $skinId >= 0 && $skinId <= 311 && $skinId !== 74) {
    // O SA-MP Wiki organiza as imagens usando o hash MD5 do nome do arquivo.
    $skinArquivo = 'Skin_' . $skinId . '.png';
    $skinHash = md5($skinArquivo);
    $skinImagem = 'https://sampwiki.blast.hk/wroot/images2/' . substr($skinHash, 0, 1) . '/' . substr($skinHash, 0, 2) . '/' . $skinArquivo;
}

$casa = ($d['ChaveCasa'] ?? 255) != 255 && ($d['ChaveCasa'] ?? 0) > 0 ? "Casa ID #" . $d['ChaveCasa'] : "Não possui";
$empresa = ($d['ChaveEmpresa'] ?? 255) != 255 && ($d['ChaveEmpresa'] ?? 0) > 0 ? "Empresa ID #" . $d['ChaveEmpresa'] : "Não possui";
$fazenda = ($d['ChaveFazenda'] ?? 255) != 255 && ($d['ChaveFazenda'] ?? 0) > 0 ? "Fazenda ID #" . $d['ChaveFazenda'] : "Não possui";

function h($value) {
    return htmlspecialchars((string)$value, ENT_QUOTES, 'UTF-8');
}
function statusLicenca($ativa, $validade = null) {
    if (!$ativa) return '<span class="status off">NÃO POSSUI</span>';
    $texto = $validade !== null ? 'ATIVA · ' . (int)$validade . ' DIAS' : 'ATIVA';
    return '<span class="status on">' . h($texto) . '</span>';
}

function nomeVeiculoSA($modelo) {
    static $nomes = [
        400=>'Landstalker',401=>'Bravura',402=>'Buffalo',403=>'Linerunner',
        404=>'Perennial',405=>'Sentinel',406=>'Dumper',407=>'Firetruck',
        408=>'Trashmaster',409=>'Stretch',410=>'Manana',411=>'Infernus',
        412=>'Voodoo',413=>'Pony',414=>'Mule',415=>'Cheetah',
        416=>'Ambulance',417=>'Leviathan',418=>'Moonbeam',419=>'Esperanto',
        420=>'Taxi',421=>'Washington',422=>'Bobcat',423=>'Mr. Whoopee',
        424=>'BF Injection',425=>'Hunter',426=>'Premier',427=>'Enforcer',
        428=>'Securicar',429=>'Banshee',430=>'Predator',431=>'Bus',
        432=>'Rhino',433=>'Barracks',434=>'Hotknife',435=>'Trailer',
        436=>'Previon',437=>'Coach',438=>'Cabbie',439=>'Stallion',
        440=>'Rumpo',441=>'RC Bandit',442=>'Romero',443=>'Packer',
        444=>'Monster',445=>'Admiral',446=>'Squalo',447=>'Seasparrow',
        448=>'Pizzaboy',449=>'Tram',450=>'Trailer 2',451=>'Turismo',
        452=>'Speeder',453=>'Reefer',454=>'Tropic',455=>'Flatbed',
        456=>'Yankee',457=>'Caddy',458=>'Solair',459=>'RC Van',
        460=>'Skimmer',461=>'PCJ-600',462=>'Faggio',463=>'Freeway',
        464=>'RC Baron',465=>'RC Raider',466=>'Glendale',467=>'Oceanic',
        468=>'Sanchez',469=>'Sparrow',470=>'Patriot',471=>'Quad',
        472=>'Coastguard',473=>'Dinghy',474=>'Hermes',475=>'Sabre',
        476=>'Rustler',477=>'ZR-350',478=>'Walton',479=>'Regina',
        480=>'Comet',481=>'BMX',482=>'Burrito',483=>'Camper',
        484=>'Marquis',485=>'Baggage',486=>'Dozer',487=>'Maverick',
        488=>'News Chopper',489=>'Rancher',490=>'FBI Rancher',491=>'Virgo',
        492=>'Greenwood',493=>'Jetmax',494=>'Hotring C',495=>'Sandking',
        496=>'Blista Compact',497=>'Police Maverick',498=>'Boxville',499=>'Benson',
        500=>'Mesa',501=>'RC Goblin',502=>'Hotring A',503=>'Hotring B',
        504=>'Bloodring Banger',505=>'Rancher Lure',506=>'Super GT',507=>'Elegant',
        508=>'Journey',509=>'Bike',510=>'Mountain Bike',511=>'Beagle',
        512=>'Cropduster',513=>'Stuntplane',514=>'Tanker',515=>'RoadTrain',
        516=>'Nebula',517=>'Majestic',518=>'Buccaneer',519=>'Shamal',
        520=>'Hydra',521=>'FCR-900',522=>'NRG-500',523=>'HPV1000',
        524=>'Cement Truck',525=>'Towtruck',526=>'Fortune',527=>'Cadrona',
        528=>'FBI Truck',529=>'Willard',530=>'Forklift',531=>'Tractor',
        532=>'Combine Harvester',533=>'Feltzer',534=>'Remington',535=>'Slamvan',
        536=>'Blade',537=>'Freight',538=>'Brownstreak',539=>'Vortex',
        540=>'Vincent',541=>'Bullet',542=>'Clover',543=>'Sadler',
        544=>'Firetruck LA',545=>'Hustler',546=>'Intruder',547=>'Primo',
        548=>'Cargobob',549=>'Tampa',550=>'Sunrise',551=>'Merit',
        552=>'Utility Van',553=>'Nevada',554=>'Yosemite',555=>'Windsor',
        556=>'Monster A',557=>'Monster B',558=>'Uranus',559=>'Jester',
        560=>'Sultan',561=>'Stratum',562=>'Elegy',563=>'Raindance',
        564=>'RC Tiger',565=>'Flash',566=>'Tahoma',567=>'Savanna',
        568=>'Bandito',569=>'Freight Trailer',570=>'Streak Trailer',571=>'Kart',
        572=>'Mower',573=>'Dune',574=>'Sweeper',575=>'Broadway',
        576=>'Tornado',577=>'AT-400',578=>'DFT-30',579=>'Huntley',
        580=>'Stafford',581=>'BF-400',582=>'Newsvan',583=>'Tug',
        584=>'Petrol Trailer',585=>'Emperor',586=>'Wayfarer',587=>'Euros',
        588=>'Hotdog',589=>'Club',590=>'Freight Trailer',591=>'Trailer 3',
        592=>'Andromada',593=>'Dodo',594=>'RC Cam',595=>'Launch',
        596=>'LSPD Police Car',597=>'SFPD Police Car',598=>'LVPD Police Car',
        599=>'Ranger',600=>'Picador',601=>'SWAT',602=>'Alpha',
        603=>'Phoenix',604=>'Glendale Damaged',605=>'Sadler Damaged',
        606=>'Baggage Trailer A',607=>'Baggage Trailer B',608=>'Stairs Trailer',
        609=>'Boxville',610=>'Farm Trailer',611=>'Utility Trailer'
    ];

    $id = (int)$modelo;
    return $nomes[$id] ?? 'Veículo desconhecido';
}
?>
<!DOCTYPE html>
<html lang="pt-BR">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<meta name="theme-color" content="#07131d">
<title>Documento do cidadão · <?= h($nick) ?></title>
<link rel="icon" type="image/x-icon" href="../img/ico.ico">
<link rel="preconnect" href="https://fonts.googleapis.com">
<link rel="preconnect" href="https://fonts.gstatic.com" crossorigin>
<link href="https://fonts.googleapis.com/css2?family=Barlow+Condensed:wght@600;700;800;900&family=Inter:wght@400;500;600;700;800&display=swap" rel="stylesheet">
<style>
:root{--bg:#07131d;--panel:#0d202c;--panel2:#102936;--cyan:#28d9ef;--cyan2:#8af4ff;--text:#edf8fb;--muted:#8faab5;--line:rgba(112,207,222,.17);--green:#70e0b0;--red:#ff8585;--gold:#e9c879}
*{box-sizing:border-box}body{margin:0;background:radial-gradient(ellipse at 15% 0%,rgba(28,169,190,.13),transparent 35%),var(--bg);color:var(--text);font-family:Inter,Arial,sans-serif;min-height:100vh}.brand-logo{display:block;width:154px;height:auto;max-height:52px;object-fit:contain}
a{color:inherit;text-decoration:none}.vb-support-btn{position:relative;isolation:isolate;overflow:hidden;display:inline-flex;align-items:center;gap:7px;padding:12px 17px;border:1px solid rgba(157,130,255,.72);border-radius:6px;background:linear-gradient(105deg,#7138c8 0%,#4659d8 52%,#16bcd6 100%);color:#fff;font-size:10px;font-weight:900;letter-spacing:.8px;text-decoration:none;box-shadow:0 0 12px rgba(115,67,220,.38),0 0 25px rgba(28,195,226,.2),inset 0 1px rgba(255,255,255,.28);animation:supportGlow 2.4s ease-in-out infinite;transition:transform .25s,filter .25s}.vb-support-btn:before{content:"";position:absolute;z-index:-1;top:-80%;left:-55%;width:45%;height:260%;transform:rotate(25deg);background:linear-gradient(90deg,transparent,rgba(255,255,255,.65),transparent);animation:supportShine 3.2s ease-in-out infinite}.vb-support-btn:hover{transform:translateY(-2px);filter:brightness(1.18);box-shadow:0 0 18px rgba(132,85,255,.65),0 0 34px rgba(30,210,239,.38),inset 0 1px rgba(255,255,255,.35)}.vb-support-btn span{color:#d9faff;text-shadow:0 0 9px #fff}@keyframes supportGlow{0%,100%{box-shadow:0 0 10px rgba(115,67,220,.3),0 0 19px rgba(28,195,226,.14),inset 0 1px rgba(255,255,255,.2)}50%{box-shadow:0 0 17px rgba(140,92,255,.62),0 0 30px rgba(28,195,226,.38),inset 0 1px rgba(255,255,255,.35)}}@keyframes supportShine{0%,45%{left:-60%;opacity:0}60%{opacity:1}100%{left:130%;opacity:0}}@media(prefers-reduced-motion:reduce){.vb-support-btn,.vb-support-btn:before{animation:none}}.shell{width:min(1180px,92%);margin:auto}.topbar{border-bottom:1px solid var(--line);background:rgba(5,17,25,.88);backdrop-filter:blur(14px)}.topinner{min-height:72px;display:flex;align-items:center;justify-content:space-between;gap:18px}.brand{font:900 25px "Barlow Condensed",sans-serif;letter-spacing:1.4px}.brand span{color:var(--cyan)}.topmeta{font-size:10px;letter-spacing:1.8px;color:var(--muted);text-transform:uppercase}.logout{padding:11px 16px;border:1px solid rgba(255,133,133,.35);border-radius:5px;color:#ffaaaa;font-size:11px;font-weight:800;letter-spacing:.8px}.logout:hover{background:rgba(255,133,133,.1)}
main{padding:38px 0 70px}.eyebrow,.section-kicker{font-size:10px;font-weight:800;letter-spacing:2px;color:var(--cyan);text-transform:uppercase}.pagehead{display:flex;justify-content:space-between;align-items:end;gap:20px;margin-bottom:22px}.pagehead h1{font:800 clamp(34px,5vw,52px)/.95 "Barlow Condensed",sans-serif;text-transform:uppercase;margin:8px 0 0}.pagehead p{color:var(--muted);font-size:12px;margin:8px 0 0}
.id-card{position:relative;overflow:hidden;display:grid;grid-template-columns:160px 1fr 190px;gap:24px;align-items:center;padding:25px;background:linear-gradient(115deg,rgba(15,53,67,.98),rgba(10,29,41,.98));border:1px solid rgba(40,217,239,.42);border-radius:9px;box-shadow:0 18px 55px rgba(0,0,0,.22);margin-bottom:22px}.id-card:after{content:"BR";position:absolute;right:175px;top:-50px;font:900 230px "Barlow Condensed";color:rgba(138,244,255,.035);pointer-events:none}.portrait{height:145px;border:1px solid rgba(138,244,255,.5);border-radius:5px;background:linear-gradient(145deg,#1c5261,#0b2634);display:flex;align-items:center;justify-content:center;position:relative;overflow:hidden}.portrait img{display:block;width:100%;height:100%;object-fit:contain;object-position:center bottom}.portrait img.skin-fallback{width:78%;height:78%;object-fit:contain;object-position:center;}.portrait .skin-missing{padding:10px;color:#a3cbd3;font:700 9px Inter;letter-spacing:1px;text-align:center}.id-data{position:relative;z-index:1}.id-label{font-size:9px;color:#9ab9c2;letter-spacing:1.7px;text-transform:uppercase}.id-name{font:800 clamp(29px,4vw,42px)/1 "Barlow Condensed";margin:7px 0 17px;text-transform:uppercase;overflow-wrap:anywhere}.id-fields{display:grid;grid-template-columns:repeat(3,minmax(0,1fr));gap:15px}.field small{display:block;color:#8daeb8;font-size:8px;letter-spacing:1.4px;text-transform:uppercase;margin-bottom:5px}.field strong{font-size:12px}.id-stamp{position:relative;z-index:1;border-left:1px solid var(--line);padding-left:22px}.stamp{border:1px solid rgba(138,244,255,.4);color:var(--cyan2);padding:13px 10px;text-align:center;font:800 13px "Barlow Condensed";letter-spacing:1.5px;transform:rotate(-4deg)}.stamp small{display:block;font:700 8px Inter;letter-spacing:1.4px;margin-top:5px;color:#a1c6cf}
.payment-notice{position:relative;overflow:hidden;margin:0 0 22px;padding:21px 24px;border:1px solid rgba(233,200,121,.72);border-radius:8px;background:linear-gradient(115deg,rgba(83,61,20,.92),rgba(35,31,22,.96));box-shadow:0 12px 38px rgba(0,0,0,.22),inset 0 0 28px rgba(233,200,121,.07)}.payment-notice:after{content:'✓';position:absolute;right:22px;top:50%;transform:translateY(-55%);font:900 68px 'Barlow Condensed';color:rgba(255,220,140,.12)}.payment-notice strong{display:block;color:#ffe3a0;font:800 25px 'Barlow Condensed';letter-spacing:.5px;text-transform:uppercase}.payment-notice p{position:relative;z-index:1;margin:7px 0 0;color:#f2dfb7;font-size:12px;line-height:1.7}.payment-notice b{color:#fff0c8}.payment-notice .pending-coins{color:#ffe3a0;font-weight:900}.stats{display:grid;grid-template-columns:repeat(3,1fr);gap:14px;margin-bottom:22px}.stat{padding:20px;background:linear-gradient(145deg,var(--panel2),var(--panel));border:1px solid var(--line);border-radius:7px}.stat small{display:block;color:var(--muted);font-size:9px;letter-spacing:1.5px;text-transform:uppercase}.stat strong{display:block;font:800 31px "Barlow Condensed";margin-top:7px}.stat.money strong{color:var(--green)}.stat.bank strong{color:var(--cyan2)}.stat.coins strong{color:var(--gold)}
.content-grid{display:grid;grid-template-columns:1fr 1fr;gap:16px}.panel{background:linear-gradient(145deg,rgba(15,35,47,.98),rgba(10,26,37,.98));border:1px solid var(--line);border-radius:7px;padding:23px}.panel-head{display:flex;align-items:center;justify-content:space-between;gap:12px;border-bottom:1px solid var(--line);padding-bottom:14px;margin-bottom:8px}.panel h2{font:800 23px "Barlow Condensed";text-transform:uppercase;margin:0}.panel-head span{font-size:8px;color:var(--cyan);letter-spacing:1.4px}.data-row{display:flex;justify-content:space-between;align-items:center;gap:15px;padding:13px 0;border-bottom:1px solid rgba(112,207,222,.09);font-size:11px}.data-row:last-child{border:0}.data-row .label{color:#a9c0c7}.data-row strong{text-align:right;font-size:11px;overflow-wrap:anywhere}.status{font-size:9px;font-weight:800;letter-spacing:.7px}.status.on{color:var(--green)}.status.off{color:var(--red)}.footer-note{margin-top:24px;text-align:center;color:#617f8a;font-size:9px;letter-spacing:1px}
@media(max-width:760px){.id-card{grid-template-columns:105px 1fr;gap:16px;padding:17px}.portrait{height:125px;font-size:43px}.id-stamp{grid-column:1/-1;border-left:0;border-top:1px solid var(--line);padding:14px 0 0}.stamp{max-width:210px;margin:auto}.id-fields{grid-template-columns:1fr 1fr}.content-grid{grid-template-columns:1fr}.pagehead{align-items:flex-start;flex-direction:column}}
@media(max-width:480px){.stats{grid-template-columns:1fr;gap:9px}.stat{padding:15px}.stat strong{font-size:26px}.topmeta{display:none}.id-card{grid-template-columns:1fr}.portrait{width:112px}.id-fields{grid-template-columns:1fr 1fr}.panel{padding:17px}.data-row{font-size:10px}}

/* CARTEIRA DIGITAL VIRTUAL BOOST */
.wallet-wrap{position:relative;isolation:isolate;margin:8px 0 30px;padding:30px;border:1px solid rgba(40,217,239,.28);border-radius:16px;background:linear-gradient(115deg,rgba(5,17,27,.97),rgba(10,35,49,.94));box-shadow:0 25px 70px #0007;overflow:hidden}
.wallet-wrap:before{content:"";position:absolute;inset:0;background:radial-gradient(circle at 80% 15%,rgba(40,217,239,.18),transparent 35%),linear-gradient(125deg,transparent 45%,rgba(40,217,239,.05));pointer-events:none}
.wallet-art{position:absolute;right:-15px;bottom:-70px;width:min(43%,390px);height:115%;object-fit:contain;object-position:right bottom;opacity:.32;filter:drop-shadow(0 0 28px rgba(40,217,239,.22));pointer-events:none;mask-image:linear-gradient(90deg,transparent 0%,#000 32%)}
.wallet-top,.wallet-content{position:relative;z-index:1}.wallet-top{display:flex;align-items:center;justify-content:space-between;gap:16px}.wallet-brand{display:flex;align-items:center;gap:12px}.wallet-brand img{width:52px;height:52px;object-fit:contain;filter:drop-shadow(0 0 12px #28d9ef55)}.wallet-brand small{display:block;color:#82aab7;font-size:9px;letter-spacing:2px}.wallet-brand strong{display:block;font:800 23px "Barlow Condensed";letter-spacing:1.2px}.wallet-chip{padding:8px 12px;border:1px solid #28d9ef66;border-radius:5px;color:#8af4ff;font-size:9px;font-weight:900;letter-spacing:1.5px;background:#071b27aa}
.wallet-content{margin-top:30px;max-width:660px}.wallet-label{color:#82aab7;font-size:9px;letter-spacing:2px;text-transform:uppercase}.wallet-name{margin:5px 0 20px;font:900 clamp(35px,6vw,58px)/.95 "Barlow Condensed";text-transform:uppercase;overflow-wrap:anywhere;text-shadow:0 5px 24px #000}.wallet-numbers{display:flex;flex-wrap:wrap;gap:34px}.wallet-number small{display:block;color:#86aab5;font-size:8px;letter-spacing:1.4px;text-transform:uppercase}.wallet-number strong{display:block;margin-top:5px;font:800 23px "Barlow Condensed";color:#eafcff}.wallet-number.primary strong{color:#8af4ff}.wallet-footer{position:relative;z-index:1;display:flex;justify-content:space-between;gap:12px;margin-top:28px;padding-top:15px;border-top:1px solid #8af4ff25;color:#7296a2;font-size:8px;letter-spacing:1.4px}
.documents-head{display:flex;justify-content:space-between;align-items:end;gap:15px;margin:28px 0 16px}.documents-head h2{margin:5px 0 0;font:800 28px "Barlow Condensed";text-transform:uppercase}.documents-head p{margin:0;color:var(--muted);font-size:10px}.document-grid{display:grid;grid-template-columns:repeat(4,minmax(0,1fr));gap:17px;perspective:1000px}
.document-card{--tilt:0deg;position:relative;min-height:190px;padding:18px 16px 15px;text-align:left;color:#eafaff;border:1px solid rgba(112,207,222,.3);border-radius:9px;background:linear-gradient(145deg,rgba(18,48,62,.98),rgba(7,23,34,.98));cursor:pointer;overflow:hidden;box-shadow:0 12px 25px #0004;transform:rotate(var(--tilt));transition:transform .35s cubic-bezier(.2,.8,.2,1),border-color .3s,box-shadow .3s}
.document-card:nth-child(1){--tilt:-1.5deg}.document-card:nth-child(2){--tilt:1.2deg}.document-card:nth-child(3){--tilt:-.8deg}.document-card:nth-child(4){--tilt:1.7deg}.document-card:hover,.document-card:focus-visible{transform:translateY(-12px) rotate(0) scale(1.035);border-color:#49e8fa;box-shadow:0 22px 42px #0008,0 0 24px #28d9ef22;z-index:2;outline:none}.document-card:before{content:"";position:absolute;inset:0;background:linear-gradient(120deg,transparent 20%,#8af4ff12 50%,transparent 75%);transform:translateX(-120%);transition:transform .65s}.document-card:hover:before{transform:translateX(120%)}.doc-top{display:flex;align-items:center;justify-content:space-between}.doc-icon{display:grid;place-items:center;width:38px;height:38px;border:1px solid #53ddec55;border-radius:7px;background:#28d9ef12;color:#8af4ff;font-size:18px}.doc-code{font-size:8px;color:#668e9b;letter-spacing:1px}.doc-title{position:relative;margin:22px 0 5px;font:800 22px "Barlow Condensed";text-transform:uppercase}.doc-sub{color:#8baab5;font-size:9px;line-height:1.5}.doc-open{display:block;margin-top:15px;color:#55ddec;font-size:8px;font-weight:900;letter-spacing:1.5px}.doc-card-watermark{position:absolute;right:8px;bottom:-17px;font:900 90px "Barlow Condensed";color:#8af4ff08;pointer-events:none}
.doc-overlay{position:fixed;inset:0;z-index:9999;display:none;align-items:center;justify-content:center;padding:20px;background:rgba(1,8,13,.82);backdrop-filter:blur(10px)}.doc-overlay.open{display:flex;animation:docFade .2s ease}.doc-modal{position:relative;width:min(650px,100%);max-height:min(82vh,760px);overflow:auto;padding:26px;border:1px solid #36d9ec66;border-radius:13px;background:linear-gradient(145deg,#102d3b,#071923);box-shadow:0 30px 100px #000b,0 0 35px #28d9ef16;animation:docRise .3s ease}.doc-modal:before{content:"VIRTUAL BOOST";position:absolute;right:20px;top:18px;color:#8af4ff13;font:900 30px "Barlow Condensed";pointer-events:none}.doc-modal-head{position:relative;display:flex;justify-content:space-between;align-items:start;gap:15px;padding-bottom:17px;border-bottom:1px solid #8af4ff22}.doc-modal-head small{color:#4dddec;font-size:9px;font-weight:900;letter-spacing:2px}.doc-modal-head h2{margin:5px 0 0;font:800 32px "Barlow Condensed";text-transform:uppercase}.doc-close{width:34px;height:34px;border:1px solid #8af4ff44;border-radius:6px;background:#0b2532;color:#a8f6ff;font-size:20px;cursor:pointer}.doc-body{position:relative;padding-top:14px}.doc-line{display:flex;justify-content:space-between;gap:18px;padding:13px 0;border-bottom:1px solid #8af4ff15;font-size:11px}.doc-line span{color:#91adb7}.doc-line strong{text-align:right;color:#eafaff;overflow-wrap:anywhere}.doc-empty{padding:20px 0;color:#91adb7;font-size:12px;line-height:1.7}.doc-pill{display:inline-block;padding:5px 8px;border:1px solid #47d9e766;border-radius:4px;color:#8af4ff;font-size:8px;font-weight:900;letter-spacing:1px}
@keyframes docFade{from{opacity:0}to{opacity:1}}@keyframes docRise{from{opacity:0;transform:translateY(18px) scale(.98)}to{opacity:1;transform:none}}
@media(max-width:850px){.document-grid{grid-template-columns:repeat(2,minmax(0,1fr))}.wallet-art{width:55%;opacity:.22}}
@media(max-width:520px){.wallet-wrap{padding:20px}.wallet-art{width:80%;right:-35px;opacity:.16}.wallet-content{margin-top:24px}.wallet-numbers{gap:18px}.wallet-number strong{font-size:20px}.wallet-footer{font-size:7px}.documents-head{align-items:flex-start;flex-direction:column}.document-grid{gap:11px}.document-card{min-height:170px;padding:14px}.doc-title{font-size:19px;margin-top:17px}.doc-modal{padding:20px}.doc-line{font-size:10px}}
@media(prefers-reduced-motion:reduce){.document-card,.doc-overlay,.doc-modal{animation:none;transition:none}}

</style>
<link rel="stylesheet" href="visual.css?v=1">

<style id="vb-white-template">
/* Tema branco — somente apresentação visual */
:root{color-scheme:light;--bg:#f5f7fa;--panel:#fff;--panel2:#fff;--cyan:#2563eb;--cyan2:#1d4ed8;--text:#172033;--muted:#64748b;--line:#e2e8f0;--green:#15803d;--red:#dc2626;--gold:#a16207}
html,body{background:#f5f7fa!important;color:#172033!important}
body{background:#f5f7fa!important;color:#172033!important}
.vb-background,#vbParticles{display:none!important}
.topbar{background:#fff!important;border-bottom:1px solid #e2e8f0!important;backdrop-filter:none!important}
.brand,.brand span,.topmeta,.pagehead h1,.pagehead p,.id-label,.id-name,.field small,.field strong,.stamp,.stamp small,
.section-kicker,.documents-head h2,.documents-head p,.panel h2,.panel-head span,.data-row,.data-row .label,.data-row strong,
.wallet-label,.wallet-name,.wallet-brand small,.wallet-brand strong,.wallet-number small,.wallet-number strong,
.wallet-footer,.doc-title,.doc-sub,.doc-code,.doc-open,.doc-line,.doc-line span,.doc-line strong,.doc-modal-head h2,
.doc-modal-head small,.doc-empty,.footer-note{color:#172033!important}
.topmeta,.pagehead p,.field small,.id-label,.stamp small,.documents-head p,.data-row .label,.wallet-label,
.wallet-brand small,.wallet-number small,.wallet-footer,.doc-sub,.doc-code,.doc-line span,.doc-empty,.footer-note{color:#64748b!important}
.logout{color:#b91c1c!important;border-color:#fecaca!important}
.vb-support-btn{background:#fff!important;color:#1d4ed8!important;border:1px solid #bfdbfe!important;box-shadow:none!important;animation:none!important}
.vb-support-btn:before{display:none!important}
.vb-support-btn span{color:#1d4ed8!important;text-shadow:none!important}
.id-card,.wallet-wrap,.panel,.stat,.document-card,.doc-modal,.payment-notice{
 background:#fff!important;background-image:none!important;color:#172033!important;
 border:1px solid #e2e8f0!important;box-shadow:0 4px 18px rgba(15,23,42,.06)!important
}
.id-card:after,.wallet-wrap:before,.doc-modal:before{display:none!important}
.portrait{background:#f1f5f9!important;border-color:#cbd5e1!important}
.portrait .skin-missing{color:#64748b!important}
.id-stamp{border-color:#e2e8f0!important}
.stamp{border-color:#bfdbfe!important;color:#1d4ed8!important}
.payment-notice{background:#eff6ff!important;border-color:#bfdbfe!important}
.payment-notice strong,.payment-notice p,.payment-notice b,.payment-notice .pending-coins{color:#1e40af!important}
.payment-notice:after{color:rgba(37,99,235,.10)!important}
.stat.money strong{color:#15803d!important}.stat.bank strong{color:#1d4ed8!important}.stat.coins strong{color:#a16207!important}
.panel-head,.data-row,.wallet-footer,.doc-modal-head{border-color:#e2e8f0!important}
.wallet-wrap{border-radius:12px!important}
.wallet-art{opacity:.07!important;filter:none!important}
.wallet-brand img{filter:none!important}
.wallet-chip,.doc-icon,.doc-pill{background:#eff6ff!important;border-color:#bfdbfe!important;color:#1d4ed8!important}
.document-card{color:#172033!important;transform:none!important}
.document-card:nth-child(n){--tilt:0deg!important}
.document-card:hover,.document-card:focus-visible{border-color:#93c5fd!important;box-shadow:0 8px 24px rgba(37,99,235,.10)!important}
.document-card:before{display:none!important}
.doc-card-watermark{color:rgba(37,99,235,.06)!important}
.doc-open{color:#1d4ed8!important}
.doc-overlay{background:rgba(15,23,42,.35)!important;backdrop-filter:blur(4px)!important}
.doc-modal{background:#fff!important}
.doc-modal-head small{color:#1d4ed8!important}
.doc-close{background:#f8fafc!important;color:#334155!important;border-color:#cbd5e1!important}
.status.on{color:#15803d!important}.status.off{color:#dc2626!important}
@media(prefers-reduced-motion:reduce){.vb-support-btn{animation:none!important}}
</style>


<style id="vb-white-theme">
:root{--bg:#fff;--panel:#fff;--panel2:#fff;--cyan:#333;--cyan2:#222;--text:#202124;--muted:#6b7280;--line:#e5e7eb;--green:#16834a;--red:#c62828;--gold:#8a6d1d;color-scheme:light}
html,body{background:#fff!important;color:#202124!important}
body{background:#fff!important}
.vb-background,#vbParticles{display:none!important}
.topbar{background:#fff!important;border-bottom:1px solid #e5e7eb!important;backdrop-filter:none!important}
.brand,.brand span,.topmeta,.eyebrow,.section-kicker,.pagehead h1,.pagehead p,
.id-label,.id-name,.field small,.field strong,.stamp,.stamp small,
.payment-notice strong,.payment-notice p,.payment-notice b,.payment-notice .pending-coins,
.stat small,.stat strong,.panel h2,.panel-head span,.data-row,.data-row .label,.data-row strong,
.status,.footer-note,.wallet-brand small,.wallet-brand strong,.wallet-chip,.wallet-label,
.wallet-name,.wallet-number small,.wallet-number strong,.wallet-footer,.documents-head h2,
.documents-head p,.doc-code,.doc-title,.doc-sub,.doc-open,.doc-modal-head small,
.doc-modal-head h2,.doc-line,.doc-line span,.doc-line strong,.doc-empty,.doc-pill{color:#202124!important}
.logout{color:#333!important;border-color:#d1d5db!important;background:#fff!important}
.logout:hover{background:#f3f4f6!important}
.vb-support-btn{background:#fff!important;color:#202124!important;border:1px solid #d1d5db!important;box-shadow:none!important;animation:none!important}
.vb-support-btn:before{display:none!important}.vb-support-btn span{color:#555!important;text-shadow:none!important}
.id-card,.wallet-wrap,.stat,.panel,.document-card,.doc-modal{
 background:#fff!important;background-image:none!important;color:#202124!important;
 border:1px solid #e5e7eb!important;box-shadow:0 4px 16px rgba(0,0,0,.05)!important
}
.id-card:after,.wallet-wrap:before,.doc-modal:before{color:rgba(0,0,0,.035)!important}
.portrait{background:#f8f9fa!important;border:1px solid #e5e7eb!important}
.portrait .skin-missing{color:#6b7280!important}
.id-stamp{border-color:#e5e7eb!important}
.stamp{border-color:#d1d5db!important;color:#333!important}
.payment-notice{background:#fff!important;border:1px solid #e5e7eb!important;box-shadow:0 4px 14px rgba(0,0,0,.04)!important}
.payment-notice:after{color:rgba(0,0,0,.06)!important}
.stats .stat.money strong,.stats .stat.bank strong,.stats .stat.coins strong{color:#202124!important}
.panel-head,.data-row,.wallet-footer,.doc-modal-head,.doc-line{border-color:#e5e7eb!important}
.wallet-art{opacity:.06!important;filter:none!important}
.wallet-brand img{filter:none!important}
.wallet-chip,.doc-icon,.doc-pill{background:#f8f9fa!important;border:1px solid #e5e7eb!important;color:#333!important}
.document-card{color:#202124!important;transform:none!important}
.document-card:hover,.document-card:focus-visible{transform:translateY(-4px)!important;border-color:#bfc5cc!important;box-shadow:0 8px 22px rgba(0,0,0,.08)!important}
.document-card:before{display:none!important}
.doc-card-watermark{color:rgba(0,0,0,.045)!important}
.doc-overlay{background:rgba(255,255,255,.88)!important;backdrop-filter:blur(8px)!important}
.doc-modal{background:#fff!important}
.doc-close{background:#f8f9fa!important;border:1px solid #d1d5db!important;color:#333!important}
.doc-pill{color:#333!important}
.status.on{color:#16834a!important}.status.off{color:#c62828!important}
a{color:inherit}
@media(max-width:760px){.id-card,.wallet-wrap,.panel,.stat,.document-card,.doc-modal{box-shadow:0 3px 12px rgba(0,0,0,.04)!important}}
</style>

</head>
<body>
<div class="vb-background" aria-hidden="true"><video autoplay muted loop playsinline preload="metadata" poster="/img/back.png"><source src="/img/video.mp4" type="video/mp4"></video></div>
<canvas id="vbParticles" aria-hidden="true"></canvas>

<header class="topbar"><div class="shell topinner">
  <a class="brand" href="../index.html" aria-label="Virtual Boost início"><img class="brand-logo" src="/img/logo.png" alt="Virtual Boost"></a>
  <div class="topmeta">Central do cidadão · Área autenticada</div>
  <a class="vb-support-btn" href="loja.php">ACESSAR LOJA <span>✦</span></a>
  <a class="logout" href="logout.php">SAIR DA CONTA ↗</a>
</div></header>

<main class="shell">
  <div class="pagehead"><div><div class="eyebrow">VIRTUAL BOOST · CENTRAL DO CIDADÃO</div><h1>Carteira digital</h1><p>Seus documentos, registros e patrimônio em um só lugar.</p></div></div>
  <section class="wallet-wrap" aria-label="Carteira digital Virtual Boost">
    <img class="wallet-art" src="artwork/loja1.png" alt="" onerror="this.style.display='none'">
    <div class="wallet-top"><div class="wallet-brand"><img src="/img/logo.png" alt="Virtual Boost"><div><small>DOCUMENTO OFICIAL DIGITAL</small><strong>VIRTUAL BOOST</strong></div></div><span class="wallet-chip">CIDADÃO REGISTRADO</span></div>
    <div class="wallet-content"><div class="wallet-label">Titular da carteira</div><div class="wallet-name"><?= h($nick) ?></div>
      <div class="wallet-numbers">
        <div class="wallet-number primary"><small>Dinheiro em mãos</small><strong>R$ <?= number_format($dinheiroMao, 0, ',', '.') ?></strong></div>
        <div class="wallet-number"><small>Saldo bancário</small><strong>R$ <?= number_format($dinheiroBanco, 0, ',', '.') ?></strong></div>
        <div class="wallet-number"><small>Moedas</small><strong><?= number_format($coins, 0, ',', '.') ?> VB</strong></div>
      </div>
    </div>
    <div class="wallet-footer"><span>ID CIVIL · #<?= h($nivel) ?>-<?= h($respeito) ?></span><span>EMITIDO PELO SISTEMA MUNICIPAL RP</span></div>
  </section>

  <?php if ($moedasAguardando > 0): ?>
  <section class="payment-notice" role="status" aria-live="polite"><strong>✓ Pagamento confirmado!</strong><p>Suas <span class="pending-coins"><?= number_format($moedasAguardando, 0, ',', '.') ?> Coins</span> estão aguardando seu resgate. Entre no servidor e use <b>/menuvip</b> → <b>Receber Moedas</b>.</p></section>
  <?php endif; ?>
	<?php if ($coinsDarmoedas > 0): ?>
<section class="payment-notice" role="status" aria-live="polite">
    <strong>🎁 Você tem Coins para resgatar!</strong>
    <p>
        A administração disponibilizou
        <span class="pending-coins">
            <?= number_format($coinsDarmoedas, 0, ',', '.') ?> Coins
        </span>
        para sua conta!

        Entre no servidor e resgate suas moedas pelo sistema de recebimento.
    </p>
</section>
<?php endif; ?>

  <div class="documents-head"><div><div class="section-kicker">ARQUIVO PESSOAL</div><h2>Seus documentos</h2></div><p>Passe o mouse para visualizar · Clique para abrir</p></div>
  <section class="document-grid" aria-label="Documentos do cidadão">
    <button class="document-card" type="button" data-document="identidade"><span class="doc-top"><span class="doc-icon">▤</span><span class="doc-code">VB · 001</span></span><span class="doc-title">Identidade</span><span class="doc-sub">Documento civil e identificação pessoal.</span><span class="doc-open">ABRIR DOCUMENTO ↗</span><span class="doc-card-watermark">ID</span></button>
    <button class="document-card" type="button" data-document="habilitacao"><span class="doc-top"><span class="doc-icon">⌁</span><span class="doc-code">DETRAN · 002</span></span><span class="doc-title">Habilitação</span><span class="doc-sub">CNH, categorias e licenças registradas.</span><span class="doc-open">ABRIR DOCUMENTO ↗</span><span class="doc-card-watermark">CNH</span></button>
    <button class="document-card" type="button" data-document="registros"><span class="doc-top"><span class="doc-icon">▧</span><span class="doc-code">RP · 003</span></span><span class="doc-title">Registros</span><span class="doc-sub">Histórico, atividade e dados de cidadão.</span><span class="doc-open">ABRIR DOCUMENTO ↗</span><span class="doc-card-watermark">RP</span></button>
    <button class="document-card" type="button" data-document="patrimonio"><span class="doc-top"><span class="doc-icon">⌂</span><span class="doc-code">BENS · 004</span></span><span class="doc-title">Patrimônio</span><span class="doc-sub">Garagem, propriedades e investimentos.</span><span class="doc-open">ABRIR DOCUMENTO ↗</span><span class="doc-card-watermark">BENS</span></button>
  </section>

  <section class="stats" style="margin-top:25px" aria-label="Resumo financeiro">
    <article class="stat money"><small>Dinheiro total</small><strong>R$ <?= number_format($dinheiroMao + $dinheiroBanco, 0, ',', '.') ?></strong></article>
    <article class="stat bank"><small>Capital investido</small><strong>R$ <?= number_format((int)($investimentoJogador['Capital'] ?? 0), 0, ',', '.') ?></strong></article>
    <article class="stat coins"><small>Veículos registrados</small><strong><?= count($veiculosJogador) ?> <span style="font:700 11px Inter">VEÍCULO(S)</span></strong></article>
  </section>

  <div class="doc-overlay" id="documentOverlay" role="dialog" aria-modal="true" aria-labelledby="documentTitle">
    <div class="doc-modal"><div class="doc-modal-head"><div><small id="documentKicker">VIRTUAL BOOST · DOCUMENTO DIGITAL</small><h2 id="documentTitle">Documento</h2></div><button class="doc-close" type="button" aria-label="Fechar documento">×</button></div><div class="doc-body" id="documentBody"></div></div>
  </div>

  <div class="footer-note">VIRTUAL BOOST ROLEPLAY · IDENTIFICAÇÃO DIGITAL DO CIDADÃO</div>
</main>
<script>
(function(){
 const overlay=document.getElementById('documentOverlay'), body=document.getElementById('documentBody'), title=document.getElementById('documentTitle');
 const docs={
 identidade:{title:'Identidade civil',html:`<div class="doc-line"><span>Nome completo</span><strong><?= h($nick) ?></strong></div><div class="doc-line"><span>Número de registro</span><strong>#<?= h($nivel) ?>-<?= h($respeito) ?></strong></div><div class="doc-line"><span>Skin registrada</span><strong><?= $skinId !== null ? h($skinId) : 'Não identificada' ?></strong></div><div class="doc-line"><span>Estado civil</span><strong><?= ($d['Married'] ?? 0) == 1 ? 'Casado com ' . h($d['MarriedTo'] ?? '') : 'Solteiro(a)' ?></strong></div><div class="doc-line"><span>Telefone</span><strong><?= ($d['Celular'] ?? 0) > 0 ? h($d['Celular']) : 'Não possui' ?></strong></div><div class="doc-line"><span>Situação</span><strong><span class="doc-pill">CADASTRO ATIVO</span></strong></div>`},
 habilitacao:{title:'Carteira de habilitação',html:`<div class="doc-line"><span>Automóvel</span><strong><?= statusLicenca(!empty($d['CarLic']), $d['ValidadeCarro'] ?? 0) ?></strong></div><div class="doc-line"><span>Motocicleta</span><strong><?= statusLicenca(!empty($d['MotoLic']), $d['ValidadeMoto'] ?? 0) ?></strong></div><div class="doc-line"><span>Caminhão / ônibus</span><strong><?= statusLicenca(!empty($d['CamOniLic']), $d['ValidadeOnibus'] ?? 0) ?></strong></div><div class="doc-line"><span>Aeronaves</span><strong><?= statusLicenca(!empty($d['FlyLic']), $d['ValidadeAviao'] ?? 0) ?></strong></div><div class="doc-line"><span>Embarcações</span><strong><?= statusLicenca(!empty($d['BoatLic']), $d['ValidadeBarco'] ?? 0) ?></strong></div><div class="doc-line"><span>Porte de arma</span><strong><?= statusLicenca(!empty($d['GunLic'])) ?></strong></div>`},
 registros:{title:'Registros do cidadão',html:`<div class="doc-line"><span>Nível / respeito</span><strong><?= h($nivel) ?> / <?= h($respeito) ?></strong></div><div class="doc-line"><span>Horas jogadas</span><strong><?= h($horas) ?> horas</strong></div><div class="doc-line"><span>Último acesso</span><strong><?= h($ultimoLogin) ?></strong></div><div class="doc-line"><span>Abates / mortes</span><strong><?= h($d['Kills'] ?? 0) ?> / <?= h($d['Deaths'] ?? 0) ?></strong></div><div class="doc-line"><span>Dinheiro em mãos</span><strong>R$ <?= number_format($dinheiroMao,0,',','.') ?></strong></div><div class="doc-line"><span>Saldo bancário</span><strong>R$ <?= number_format($dinheiroBanco,0,',','.') ?></strong></div>`},
 patrimonio:{title:'Patrimônio registrado',html:`<div class="doc-line"><span>Residência</span><strong><?= h($casa) ?></strong></div><div class="doc-line"><span>Empresa</span><strong><?= h($empresa) ?></strong></div><div class="doc-line"><span>Propriedade rural</span><strong><?= h($fazenda) ?></strong></div><div class="doc-line"><span>Plano de investimento</span><strong><?= h($nomePlanoInvestimento) ?></strong></div><div class="doc-line"><span>Capital investido</span><strong>R$ <?= number_format((int)($investimentoJogador['Capital'] ?? 0),0,',','.') ?></strong></div><div class="doc-line"><span>Saldo do investimento</span><strong>R$ <?= number_format((int)($investimentoJogador['SaldoAtual'] ?? 0),0,',','.') ?></strong></div><?php if ($veiculosJogador): ?><?php foreach ($veiculosJogador as $v): ?><div class="doc-line"><span><?= h(nomeVeiculoSA($v['Modelo'] ?? 0)) ?> · <?= h($v['Modelo'] ?? '') ?></span><strong><?= h(($v['Placa'] ?? '') !== '' ? $v['Placa'] : 'SEM PLACA') ?></strong></div><?php endforeach; ?><?php else: ?><div class="doc-line"><span>Garagem</span><strong>Nenhum veículo registrado</strong></div><?php endif; ?>`}
 };
 function close(){overlay.classList.remove('open');document.body.style.overflow=''}
 document.querySelectorAll('[data-document]').forEach(btn=>btn.addEventListener('click',()=>{const d=docs[btn.dataset.document];if(!d)return;title.textContent=d.title;body.innerHTML=d.html;overlay.classList.add('open');document.body.style.overflow='hidden'}));
 overlay.querySelector('.doc-close').addEventListener('click',close);overlay.addEventListener('click',e=>{if(e.target===overlay)close()});
 document.addEventListener('keydown',e=>{if(e.key==='Escape'&&overlay.classList.contains('open'))close()});
})();
</script>

<script src="visual.js?v=1" defer></script>
<script>
  // 1. Bloqueia o clique com o botão direito do mouse
  document.addEventListener('contextmenu', function (e) {
    e.preventDefault();
  });

  // 2. Bloqueia atalhos de teclado (F12, Ctrl+Shift+I, Ctrl+Shift+J, Ctrl+U)
  document.addEventListener('keydown', function (e) {
    // F12
    if (e.key === 'F12' || e.keyCode === 123) {
      e.preventDefault();
      return false;
    }
    // Ctrl + Shift + I (Inspecionar)
    if (e.ctrlKey && e.shiftKey && (e.key === 'I' || e.key === 'i')) {
      e.preventDefault();
      return false;
    }
    // Ctrl + Shift + J (Console)
    if (e.ctrlKey && e.shiftKey && (e.key === 'J' || e.key === 'j')) {
      e.preventDefault();
      return false;
    }
    // Ctrl + Shift + C (Selecionar elemento)
    if (e.ctrlKey && e.shiftKey && (e.key === 'C' || e.key === 'c')) {
      e.preventDefault();
      return false;
    }
    // Ctrl + U (Ver código-fonte)
    if (e.ctrlKey && (e.key === 'U' || e.key === 'u')) {
      e.preventDefault();
      return false;
    }
  });
</script>

</body>
</html>
