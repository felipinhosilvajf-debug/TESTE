<?php
declare(strict_types=1);

// Painel central Virtual Boost.
// As páginas administrativas ficam nesta mesma pasta: /site/admin/.
$pages = [
    'inicio' => [
        'label' => 'Visão geral',
        'file' => '',
        'icon' => '⌂',
        'description' => 'Central de administração do servidor.',
    ],
    'logs' => [
        'label' => 'Logs',
        'file' => 'logs.php',
        'icon' => '▤',
        'description' => 'Consulte e gerencie os registros do servidor.',
    ],
    'financeiro' => [
        'label' => 'Financeiro',
        'file' => 'financeiro.php',
        'icon' => '＄',
        'description' => 'Acompanhe as informações financeiras.',
    ],
    'controle' => [
        'label' => 'Controle',
        'file' => 'controle.php',
        'icon' => '◉',
        'description' => 'Acesse as ferramentas de controle.',
    ],
    'adms' => [
        'label' => 'Administradores',
        'file' => 'adms.php',
        'icon' => '♙',
        'description' => 'Consulte os membros com nível administrativo.',
    ],
];

$active = isset($_GET['pagina']) ? (string)$_GET['pagina'] : 'inicio';
if (!array_key_exists($active, $pages)) {
    $active = 'inicio';
}

// Só permite carregar os quatro arquivos explicitamente cadastrados acima.
$activePage = $pages[$active];
$pageExists = $activePage['file'] !== '' && is_file(__DIR__ . DIRECTORY_SEPARATOR . $activePage['file']);

function h(string $value): string
{
    return htmlspecialchars($value, ENT_QUOTES | ENT_SUBSTITUTE, 'UTF-8');
}
?>
<!doctype html>
<html lang="pt-BR">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<meta name="theme-color" content="#080d16">
<title>Virtual Boost | Administração</title>
<style>
:root{color-scheme:dark;--bg:#080d16;--panel:#0d1725;--panel2:#111f30;--line:rgba(115,183,220,.14);--text:#eaf5ff;--muted:#91a9bd;--cyan:#32c9f4;--cyan2:#087fa8}
*{box-sizing:border-box}
html,body{margin:0;min-height:100%;background:var(--bg);color:var(--text);font-family:Inter,Segoe UI,Arial,sans-serif}
body{height:100vh;overflow:hidden}
.app{height:100vh;display:flex;overflow:hidden}
.sidebar{width:264px;flex:0 0 264px;background:linear-gradient(180deg,#0d1929,#09111d);border-right:1px solid var(--line);display:flex;flex-direction:column;z-index:5;transition:transform .25s ease}
.brand{height:82px;padding:0 22px;display:flex;align-items:center;gap:12px;border-bottom:1px solid var(--line)}
.brand-mark{width:39px;height:39px;display:grid;place-items:center;border-radius:12px;background:linear-gradient(135deg,#0b8eb8,#17415d);box-shadow:0 0 24px #13b9e833;font-size:20px;font-weight:900;color:white}
.brand-name{font-size:15px;font-weight:850;letter-spacing:1.1px}.brand-sub{font-size:10px;color:var(--muted);letter-spacing:2px;margin-top:4px}
.nav-label{padding:25px 22px 10px;color:#607b91;font-size:10px;font-weight:800;letter-spacing:1.6px;text-transform:uppercase}
.nav{padding:0 12px;display:grid;gap:6px}
.nav a{display:flex;align-items:center;gap:13px;padding:12px 13px;border:1px solid transparent;border-radius:10px;color:#a9bfd1;text-decoration:none;font-size:13px;font-weight:650;transition:.18s}
.nav a:hover{background:#14263a;color:#fff;border-color:#1d3c53}
.nav a.active{background:linear-gradient(100deg,#10344a,#10283a);border-color:#1c607a;color:#eafaff;box-shadow:inset 3px 0 0 var(--cyan)}
.nav-icon{width:22px;text-align:center;color:var(--cyan);font-size:17px}
.sidebar-bottom{margin-top:auto;padding:17px 20px;border-top:1px solid var(--line);color:#6f899e;font-size:11px;line-height:1.6}
.main{min-width:0;flex:1;display:flex;flex-direction:column;background:radial-gradient(ellipse at 75% 0%,#10243a55,transparent 42%),var(--bg)}
.topbar{height:82px;flex:0 0 82px;padding:0 27px;display:flex;align-items:center;gap:15px;border-bottom:1px solid var(--line);background:#0a1320cc;backdrop-filter:blur(12px)}
.menu-toggle{display:none;border:1px solid var(--line);background:#112238;color:#dff7ff;border-radius:9px;width:39px;height:39px;font-size:19px;cursor:pointer}
.crumb{font-size:12px;color:var(--muted)}.crumb strong{display:block;color:var(--text);font-size:17px;margin-top:4px}
.top-status{margin-left:auto;display:flex;align-items:center;gap:8px;padding:8px 11px;border:1px solid #1a4b42;border-radius:30px;background:#0d2925;color:#8ce5c1;font-size:11px;font-weight:700}
.status-dot{width:7px;height:7px;border-radius:50%;background:#42d69b;box-shadow:0 0 10px #42d69b}
.content{flex:1;min-height:0;padding:22px;overflow:hidden}
.welcome{height:100%;overflow:auto;max-width:1200px;margin:0 auto;padding:clamp(10px,2vw,25px)}
.eyebrow{color:var(--cyan);font-size:11px;font-weight:800;letter-spacing:2px;text-transform:uppercase}
h1{font-size:clamp(25px,3vw,36px);margin:10px 0 9px;letter-spacing:-.8px}.intro{max-width:650px;color:var(--muted);font-size:14px;line-height:1.7;margin:0}
.cards{display:grid;grid-template-columns:repeat(2,minmax(0,1fr));gap:15px;margin-top:30px;max-width:850px}
.card{position:relative;min-height:140px;padding:21px;border:1px solid var(--line);border-radius:15px;background:linear-gradient(145deg,#122238,#0d1725);text-decoration:none;color:var(--text);transition:transform .2s,border-color .2s,background .2s;overflow:hidden}
.card:after{content:"";position:absolute;width:130px;height:130px;border-radius:50%;right:-55px;bottom:-75px;background:#1db9ed12}
.card:hover{transform:translateY(-3px);border-color:#24789a;background:linear-gradient(145deg,#16304a,#0e1b2b)}
.card-icon{font-size:22px;color:var(--cyan);margin-bottom:15px}.card strong{display:block;font-size:15px}.card span{display:block;color:var(--muted);font-size:12px;line-height:1.5;margin-top:7px}
.frame-wrap{height:100%;width:100%;overflow:hidden;border:1px solid var(--line);border-radius:12px;background:#fff}
.frame-wrap iframe{display:block;width:100%;height:100%;border:0;background:#fff}
.missing{height:100%;display:grid;place-items:center;text-align:center;padding:25px;border:1px dashed #34516a;border-radius:14px;background:#0d1725}
.missing strong{display:block;font-size:18px;margin-bottom:9px}.missing p{color:var(--muted);font-size:13px;line-height:1.6;max-width:520px}
.overlay{display:none}
@media(max-width:760px){body{height:100dvh}.sidebar{position:fixed;inset:0 auto 0 0;height:100dvh;transform:translateX(-100%);box-shadow:20px 0 50px #0008}.sidebar.open{transform:translateX(0)}.overlay.show{display:block;position:fixed;inset:0;background:#0009;z-index:4}.menu-toggle{display:block}.topbar{height:70px;flex-basis:70px;padding:0 14px}.content{padding:12px}.cards{grid-template-columns:1fr;gap:10px;margin-top:22px}.card{min-height:120px;padding:17px}.top-status{font-size:0;padding:9px}.top-status .status-dot{width:8px;height:8px}.brand{height:70px}}
@media(max-width:420px){.crumb strong{font-size:15px}.welcome{padding:8px}}
</style>
</head>
<body>
<div class="app">
    <aside class="sidebar" id="sidebar">
        <div class="brand">
            <div class="brand-mark">VB</div>
            <div><div class="brand-name">VIRTUAL BOOST</div><div class="brand-sub">ADMIN CENTER</div></div>
        </div>
        <div class="nav-label">Painel principal</div>
        <nav class="nav" aria-label="Navegação administrativa">
            <?php foreach ($pages as $key => $page): ?>
                <a href="?pagina=<?= h($key) ?>" class="<?= $active === $key ? 'active' : '' ?>" <?= $active === $key ? 'aria-current="page"' : '' ?>>
                    <span class="nav-icon" aria-hidden="true"><?= h($page['icon']) ?></span>
                    <span><?= h($page['label']) ?></span>
                </a>
            <?php endforeach; ?>
        </nav>
        <div class="sidebar-bottom">VIRTUAL BOOST ROLEPLAY<br>Central administrativa · <?= date('Y') ?></div>
    </aside>
    <div class="overlay" id="overlay"></div>

    <main class="main">
        <header class="topbar">
            <button class="menu-toggle" id="menuToggle" type="button" aria-label="Abrir menu">☰</button>
            <div class="crumb">Virtual Boost / Administração<strong><?= h($activePage['label']) ?></strong></div>
            <div class="top-status"><span class="status-dot"></span> PAINEL ONLINE</div>
        </header>

        <section class="content">
            <?php if ($active === 'inicio'): ?>
                <div class="welcome">
                    <div class="eyebrow">Central de gerenciamento</div>
                    <h1>Bem-vindo ao painel administrativo</h1>
                    <p class="intro">Acesse as ferramentas do Virtual Boost em um único lugar. Selecione uma opção no menu lateral para abrir a página correspondente sem precisar digitar outro endereço.</p>
                    <div class="cards">
                        <?php foreach (array_slice($pages, 1, null, true) as $key => $page): ?>
                            <a class="card" href="?pagina=<?= h($key) ?>">
                                <div class="card-icon" aria-hidden="true"><?= h($page['icon']) ?></div>
                                <strong><?= h($page['label']) ?></strong>
                                <span><?= h($page['description']) ?></span>
                            </a>
                        <?php endforeach; ?>
                    </div>
                </div>
            <?php elseif ($pageExists): ?>
                <div class="frame-wrap">
                    <iframe
                        title="<?= h($activePage['label']) ?> - Virtual Boost"
                        src="<?= h(rawurlencode($activePage['file'])) ?>"
                        loading="eager"
                        referrerpolicy="same-origin"
                    ></iframe>
                </div>
            <?php else: ?>
                <div class="missing">
                    <div>
                        <strong>Não foi possível localizar <?= h($activePage['file']) ?></strong>
                        <p>Confira se o arquivo <code><?= h($activePage['file']) ?></code> já foi movido para a mesma pasta deste <code>admin.php</code>: <code>public/site/admin/</code>.</p>
                    </div>
                </div>
            <?php endif; ?>
        </section>
    </main>
</div>
<script>
(() => {
    const sidebar = document.getElementById('sidebar');
    const overlay = document.getElementById('overlay');
    const toggle = document.getElementById('menuToggle');
    const closeMenu = () => { sidebar.classList.remove('open'); overlay.classList.remove('show'); };
    toggle.addEventListener('click', () => { sidebar.classList.toggle('open'); overlay.classList.toggle('show'); });
    overlay.addEventListener('click', closeMenu);
    sidebar.querySelectorAll('a').forEach(link => link.addEventListener('click', closeMenu));
})();
</script>
</body>
</html>
