<?php
declare(strict_types=1);

// Autenticacao central do painel: reutiliza as credenciais de mp_lib.php.
$isHttps = (!empty($_SERVER['HTTPS']) && $_SERVER['HTTPS'] !== 'off')
    || (($_SERVER['HTTP_X_FORWARDED_PROTO'] ?? '') === 'https');
if (session_status() !== PHP_SESSION_ACTIVE) {
    session_set_cookie_params([
        'lifetime' => 0,
        'path' => '/',
        'secure' => $isHttps,
        'httponly' => true,
        'samesite' => 'Lax',
    ]);
    session_start();
}

$mpLib = dirname(__DIR__) . DIRECTORY_SEPARATOR . 'mp_lib.php';
if (!is_file($mpLib)) {
    http_response_code(500);
    exit('Configuracao administrativa indisponivel: mp_lib.php nao encontrado.');
}
require_once $mpLib;

$config = mpConfig();
$adminUser = (string)($config['admin_user'] ?? '');
$adminHash = (string)($config['admin_password_hash'] ?? '');

if ($adminUser === '' || $adminHash === '') {
    http_response_code(500);
    exit('Credenciais administrativas nao configuradas no mp_lib.php.');
}

if (empty($_SESSION['vb_admin_authenticated'])) {
    $_SESSION['vb_admin_login_csrf'] ??= bin2hex(random_bytes(32));

    if ($_SERVER['REQUEST_METHOD'] === 'POST'
        && isset($_POST['vb_admin_login'])
        && hash_equals(
            (string)$_SESSION['vb_admin_login_csrf'],
            (string)($_POST['csrf_token'] ?? '')
        )
    ) {
        $submittedUser = trim((string)($_POST['username'] ?? ''));
        $submittedPass = (string)($_POST['password'] ?? '');

        if (hash_equals($adminUser, $submittedUser) && password_verify($submittedPass, $adminHash)) {
            session_regenerate_id(true);
            $_SESSION['vb_admin_authenticated'] = true;
            $_SESSION['vb_admin_login_csrf'] = bin2hex(random_bytes(32));
            header('Location: ' . strtok($_SERVER['REQUEST_URI'], '?'));
            exit;
        }
        $loginError = 'Usuário ou senha incorretos.';
    }

    http_response_code(200);
    ?>
    <!doctype html>
    <html lang="pt-BR">
    <head>
    <meta charset="utf-8">
    <meta name="viewport" content="width=device-width, initial-scale=1">
    <meta name="theme-color" content="#080d16">
    <title>Virtual Boost | Acesso administrativo</title>
    <style>
    *{box-sizing:border-box}body{margin:0;min-height:100vh;display:grid;place-items:center;padding:20px;background:radial-gradient(ellipse at 50% 0%,#12324a 0,transparent 55%),#080d16;color:#eaf5ff;font-family:Inter,Segoe UI,Arial,sans-serif}
    .login{width:min(100%,410px);padding:32px;border:1px solid #23445a;border-radius:18px;background:linear-gradient(145deg,#122238,#0b1421);box-shadow:0 24px 80px #0008}
    .logo{width:48px;height:48px;display:grid;place-items:center;border-radius:14px;background:linear-gradient(135deg,#0b8eb8,#17415d);font-weight:900;font-size:20px}
    h1{margin:22px 0 7px;font-size:23px}.sub{margin:0 0 25px;color:#91a9bd;font-size:13px;line-height:1.6}
    label{display:block;margin:15px 0 7px;color:#b9ccda;font-size:12px;font-weight:700}
    input{width:100%;padding:13px 14px;border:1px solid #29465d;border-radius:9px;background:#081321;color:#fff;font-size:14px;outline:none}
    input:focus{border-color:#32c9f4;box-shadow:0 0 0 3px #32c9f422}
    button{width:100%;margin-top:22px;padding:13px;border:0;border-radius:9px;background:linear-gradient(100deg,#087fa8,#20b9e7);color:#04121b;font-size:13px;font-weight:850;cursor:pointer}
    .error{padding:11px 12px;border:1px solid #743b48;border-radius:8px;background:#351b25;color:#ffb7c3;font-size:12px}
    .foot{margin-top:22px;color:#6f899e;font-size:10px;letter-spacing:1.3px;text-align:center}
    </style>
    </head>
    <body>
    <main class="login">
      <div class="logo">VB</div>
      <h1>Acesso administrativo</h1>
      <p class="sub">Entre com as credenciais administrativas do Virtual Boost.</p>
      <?php if (!empty($loginError)): ?><div class="error"><?= htmlspecialchars($loginError, ENT_QUOTES, 'UTF-8') ?></div><?php endif; ?>
      <form method="post" autocomplete="on">
        <input type="hidden" name="vb_admin_login" value="1">
        <input type="hidden" name="csrf_token" value="<?= htmlspecialchars((string)$_SESSION['vb_admin_login_csrf'], ENT_QUOTES, 'UTF-8') ?>">
        <label for="username">Usuário</label>
        <input id="username" name="username" type="text" autocomplete="username" required autofocus>
        <label for="password">Senha</label>
        <input id="password" name="password" type="password" autocomplete="current-password" required>
        <button type="submit">ENTRAR NO PAINEL</button>
      </form>
      <div class="foot">VIRTUAL BOOST ROLEPLAY · ADMIN CENTER</div>
    </main>
    </body>
    </html>
    <?php
    exit;
}

if ($_SERVER['REQUEST_METHOD'] === 'POST' && isset($_POST['vb_admin_logout'])) {
    if (!hash_equals(
        (string)($_SESSION['vb_admin_logout_csrf'] ?? ''),
        (string)($_POST['logout_csrf'] ?? '')
    )) {
        http_response_code(400);
        exit('Solicitacao invalida.');
    }
    $_SESSION = [];
    if (ini_get('session.use_cookies')) {
        $params = session_get_cookie_params();
        setcookie(session_name(), '', [
            'expires' => time() - 42000,
            'path' => $params['path'],
            'domain' => $params['domain'],
            'secure' => $params['secure'],
            'httponly' => $params['httponly'],
            'samesite' => 'Lax',
        ]);
    }
    session_destroy();
    header('Location: ' . strtok($_SERVER['REQUEST_URI'], '?'));
    exit;
}
$_SESSION['vb_admin_logout_csrf'] ??= bin2hex(random_bytes(32));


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
.logout-form{margin-left:10px}.logout-btn{border:1px solid #31516a;border-radius:9px;background:#122238;color:#c9e5f5;padding:9px 12px;font-size:11px;font-weight:750;cursor:pointer}.logout-btn:hover{border-color:#32c9f4;color:#fff}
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
            <form class="logout-form" method="post">
                <input type="hidden" name="vb_admin_logout" value="1">
                <input type="hidden" name="logout_csrf" value="<?= h((string)$_SESSION['vb_admin_logout_csrf']) ?>">
                <button class="logout-btn" type="submit">Sair</button>
            </form>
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
