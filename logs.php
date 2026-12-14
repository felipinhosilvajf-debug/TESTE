<?php
declare(strict_types=1);

/*
 * Virtual Boost - Gerenciador de logs
 * Instalar em /site/logs.php.
 * Usa a mesma autenticação HTTP Basic e mpConfig() do controle.php.
 */
require __DIR__ . '/mp_lib.php';

try {
    $config = mpConfig();
    $admin = (string)($config['admin_user'] ?? '');
    $hash  = (string)($config['admin_password_hash'] ?? '');

    if ($admin === '' || $hash === '' || strpos($hash, 'COLOQUE_AQUI') === 0) {
        http_response_code(503);
        exit('Acesso administrativo não configurado.');
    }

    if (
        !hash_equals($admin, (string)($_SERVER['PHP_AUTH_USER'] ?? '')) ||
        !password_verify((string)($_SERVER['PHP_AUTH_PW'] ?? ''), $hash)
    ) {
        header('WWW-Authenticate: Basic realm="Virtual Boost - Logs", charset="UTF-8"');
        http_response_code(401);
        exit('Autenticação necessária.');
    }

    function lgEsc($value): string {
        return htmlspecialchars((string)$value, ENT_QUOTES | ENT_SUBSTITUTE, 'UTF-8');
    }

    $logsDir = 'C:/inetpub/wwwroot/public/scriptfiles/Logs';

	$base = realpath($logsDir);

	if ($base === false || !is_dir($base)) {
		http_response_code(503);
		exit('Pasta de logs não encontrada: ' . htmlspecialchars($logsDir));
	}

    if (session_status() !== PHP_SESSION_ACTIVE) {
        session_start();
    }
    if (empty($_SESSION['vb_logs_csrf'])) {
        $_SESSION['vb_logs_csrf'] = bin2hex(random_bytes(32));
    }
    $csrf = (string)$_SESSION['vb_logs_csrf'];

    $allowedExtensions = ['log', 'txt', 'ini'];
    $categories = [
        'administracao' => ['AvisoAdmin', 'ChatAdmin', 'ParticularAdmin', 'PromocaoAdmin', 'DeuAcessorio', 'Divulgou', 'editor'],
        'punicoes' => ['Ban', 'Ban.ini', 'Ban.txt', 'kick', 'kick.ini', 'kick.txt', 's_ban', 'AntiXiter'],
        'economia' => ['Cupom', 'Loja VIP', 'moedas', 'MoedasAgendadas', 'recebeumeda', 'Graná'],
        'jogadores' => ['IP', 'Serial', 'Lideres', 'sms'],
        'sistemas' => ['MySQL', 'CasaVendida', 'CarandiruAgendado', 'Gmx', 'chatdep', 'cnn', 'VipRetirado'],
    ];
    $categoryLabels = [
        'todos' => 'Todos os logs',
        'administracao' => 'Administração',
        'punicoes' => 'Punições',
        'economia' => 'Economia e loja',
        'jogadores' => 'Jogadores',
        'sistemas' => 'Sistemas',
        'outros' => 'Outros',
    ];

    $relativePath = static function(string $input): string {
        $input = str_replace('\\', '/', $input);
        $parts = explode('/', $input);
        if ($input === '' || str_starts_with($input, '/') || preg_match('/^[A-Za-z]:/', $input)) {
            throw new RuntimeException('Caminho inválido.');
        }
        foreach ($parts as $part) {
            if ($part === '' || $part === '.' || $part === '..' || !preg_match('/^[\pL\pN _().@-]+$/u', $part)) {
                throw new RuntimeException('Caminho inválido.');
            }
        }
        return implode(DIRECTORY_SEPARATOR, $parts);
    };

    $getFile = static function(string $relative) use ($base, $allowedExtensions, $relativePath): string {
        $safe = $relativePath($relative);
        $full = $base . DIRECTORY_SEPARATOR . $safe;
        $parent = realpath(dirname($full));
        if ($parent === false || ($parent !== $base && !str_starts_with($parent, $base . DIRECTORY_SEPARATOR))) {
            throw new RuntimeException('Acesso fora da pasta de logs bloqueado.');
        }
        $ext = strtolower(pathinfo($full, PATHINFO_EXTENSION));
        if (!in_array($ext, $allowedExtensions, true) || is_link($full)) {
            throw new RuntimeException('Tipo de arquivo não permitido.');
        }
        return $full;
    };

    // Download protegido: somente arquivos permitidos dentro da pasta de logs.
    if (isset($_GET['download'])) {
        $downloadPath = $getFile((string)$_GET['download']);
        if (!is_file($downloadPath) || !is_readable($downloadPath)) {
            http_response_code(404);
            exit('Arquivo não encontrado.');
        }
        $downloadName = basename($downloadPath);
        header('Content-Type: application/octet-stream');
        header('Content-Disposition: attachment; filename="' . rawurlencode($downloadName) . '"');
        header('Content-Length: ' . (string)filesize($downloadPath));
        header('X-Content-Type-Options: nosniff');
        readfile($downloadPath);
        exit;
    }

    $message = '';
    $messageType = 'ok';
    if ($_SERVER['REQUEST_METHOD'] === 'POST') {
        $postedToken = (string)($_POST['csrf'] ?? '');
        if (!hash_equals($csrf, $postedToken)) {
            throw new RuntimeException('Sessão expirada. Atualize a página e tente novamente.');
        }
        $action = (string)($_POST['action'] ?? '');
        $relative = (string)($_POST['file'] ?? '');
        $full = $getFile($relative);

        if (!is_file($full) || !is_readable($full)) {
            throw new RuntimeException('Arquivo não encontrado ou sem permissão de leitura.');
        }
        if ($action === 'clear') {
            if (!is_writable($full) || file_put_contents($full, '') === false) {
                throw new RuntimeException('Não foi possível limpar o arquivo.');
            }
            $message = 'Conteúdo do log apagado. O arquivo foi mantido.';
        } elseif ($action === 'delete') {
            if (!is_writable(dirname($full)) || !unlink($full)) {
                throw new RuntimeException('Não foi possível excluir o arquivo.');
            }
            $message = 'Arquivo de log excluído.';
        } else {
            throw new RuntimeException('Ação inválida.');
        }
    }

    $category = (string)($_GET['cat'] ?? 'todos');
    if (!isset($categoryLabels[$category])) $category = 'todos';
    $search = trim((string)($_GET['q'] ?? ''));
    $selected = (string)($_GET['file'] ?? '');

    $allFiles = [];
    $iterator = new RecursiveIteratorIterator(
        new RecursiveDirectoryIterator($base, FilesystemIterator::SKIP_DOTS),
        RecursiveIteratorIterator::LEAVES_ONLY
    );
    foreach ($iterator as $item) {
        if (!$item->isFile() || $item->isLink()) continue;
        $ext = strtolower($item->getExtension());
        if (!in_array($ext, $allowedExtensions, true)) continue;
        $full = $item->getPathname();
        $relative = str_replace(DIRECTORY_SEPARATOR, '/', substr($full, strlen($base) + 1));
        $name = basename($relative);
        $stem = pathinfo($name, PATHINFO_FILENAME);
        $catForFile = 'outros';
        foreach ($categories as $cat => $names) {
            foreach ($names as $known) {
                if (strcasecmp($stem, pathinfo($known, PATHINFO_FILENAME)) === 0 ||
                    strcasecmp($name, $known) === 0) {
                    $catForFile = $cat;
                    break 2;
                }
            }
        }
        $allFiles[] = [
            'path' => $relative,
            'name' => $name,
            'category' => $catForFile,
            'size' => (int)$item->getSize(),
            'modified' => (int)$item->getMTime(),
        ];
    }
    usort($allFiles, static fn($a, $b) => strcasecmp($a['name'], $b['name']));

    $files = array_values(array_filter($allFiles, static function($file) use ($category, $search) {
        if ($category !== 'todos' && $file['category'] !== $category) return false;
        return $search === '' || stripos($file['name'], $search) !== false || stripos($file['path'], $search) !== false;
    }));

    $view = null;
    if ($selected !== '') {
        $viewPath = $getFile($selected);
        if (is_file($viewPath) && is_readable($viewPath)) {
            $size = filesize($viewPath);
            if ($size !== false && $size > 2 * 1024 * 1024) {
                $view = "Este arquivo tem mais de 2 MB. Baixe o arquivo para consultar o conteúdo completo.";
            } else {
                $view = (string)file_get_contents($viewPath);
            }
        }
    }

    $totalBytes = array_sum(array_column($allFiles, 'size'));
    $formatBytes = static function(int $bytes): string {
        if ($bytes >= 1048576) return number_format($bytes / 1048576, 2, ',', '.') . ' MB';
        if ($bytes >= 1024) return number_format($bytes / 1024, 1, ',', '.') . ' KB';
        return $bytes . ' B';
    };
} catch (Throwable $e) {
    if ($e instanceof RuntimeException) {
        $message = $e->getMessage();
        $messageType = 'error';
    } else {
        error_log('[VB Logs] ' . $e->getMessage());
        http_response_code(500);
        exit('Não foi possível carregar o gerenciador de logs.');
    }
}
?>
<!doctype html>
<html lang="pt-BR">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<meta name="robots" content="noindex,nofollow">
<title>Logs · Virtual Boost</title>
<link rel="preconnect" href="https://fonts.googleapis.com">
<link href="https://fonts.googleapis.com/css2?family=Barlow+Condensed:wght@600;700;800;900&family=Inter:wght@400;500;600;700;800&display=swap" rel="stylesheet">
<style>
:root{--bg:#07131d;--line:rgba(112,207,222,.18);--cyan:#28d9ef;--gold:#e9c879;--text:#edf8fb;--muted:#91aab4;--green:#70e0b0;--red:#ff8585}
*{box-sizing:border-box}body{margin:0;background:radial-gradient(ellipse at 15% 0%,rgba(28,169,190,.13),transparent 35%),var(--bg);color:var(--text);font-family:Inter,Arial,sans-serif}
.shell{width:min(1320px,94%);margin:auto}.top{padding:24px 0;border-bottom:1px solid var(--line);font:900 24px 'Barlow Condensed';letter-spacing:1px}.top span{color:var(--cyan)}
main{padding:34px 0 65px}.eyebrow{font-size:10px;letter-spacing:2px;color:var(--gold);font-weight:800}h1{font:900 clamp(36px,5vw,50px) 'Barlow Condensed';margin:7px 0 5px;text-transform:uppercase}.sub{color:var(--muted);font-size:11px;margin:0 0 17px}
.stats{display:grid;grid-template-columns:repeat(3,1fr);gap:12px;margin:20px 0}.stat,.panel{background:linear-gradient(145deg,#102936,#0b202c);border:1px solid var(--line);border-radius:8px}.stat{padding:17px}.stat small{display:block;color:var(--muted);font-size:9px;letter-spacing:1.2px;text-transform:uppercase}.stat strong{display:block;margin-top:8px;font:800 29px 'Barlow Condensed';color:var(--gold)}
.toolbar{display:flex;justify-content:space-between;align-items:center;gap:12px;flex-wrap:wrap;margin:20px 0 12px}.tabs{display:flex;gap:7px;flex-wrap:wrap}.tab{padding:10px 13px;border:1px solid var(--line);border-radius:6px;background:#0b202c;color:var(--muted);font-size:10px;font-weight:800;text-decoration:none}.tab.active,.tab:hover{color:var(--cyan);border-color:rgba(40,217,239,.55);background:rgba(40,217,239,.08)}
.search{display:flex;gap:7px}.search input{width:min(260px,55vw);background:#091d28;border:1px solid var(--line);border-radius:6px;padding:10px 12px;color:var(--text);font:12px Inter}.search button,.btn{border:1px solid rgba(40,217,239,.45);background:rgba(40,217,239,.1);color:var(--cyan);border-radius:6px;padding:10px 12px;font-size:10px;font-weight:800;cursor:pointer;text-decoration:none}
.panel{padding:16px;margin-top:14px}.file-list{display:grid;gap:8px}.file{display:flex;align-items:center;justify-content:space-between;gap:14px;padding:13px;border:1px solid rgba(112,207,222,.12);border-radius:6px;background:rgba(4,16,24,.25)}.file-main{min-width:0}.file-name{font-size:12px;font-weight:800;overflow-wrap:anywhere}.meta{font-size:9px;color:var(--muted);margin-top:5px}.actions{display:flex;gap:6px;flex-wrap:wrap;justify-content:flex-end}.btn.danger{color:var(--red);border-color:rgba(255,133,133,.4);background:rgba(255,80,80,.08)}.btn.view{color:var(--green);border-color:rgba(112,224,176,.35);background:rgba(112,224,176,.07)}
.notice{padding:12px 14px;margin:0 0 16px;border:1px solid rgba(112,224,176,.25);border-radius:6px;background:rgba(112,224,176,.06);font-size:11px;color:var(--green)}.notice.error{color:var(--red);border-color:rgba(255,133,133,.3);background:rgba(255,80,80,.06)}
.viewer{margin-top:16px}.viewer pre{white-space:pre-wrap;overflow-wrap:anywhere;max-height:650px;overflow:auto;background:#06111a;border:1px solid var(--line);border-radius:6px;padding:16px;color:#d8e8ec;font:11px/1.65 Consolas,monospace}.empty{padding:28px;text-align:center;color:var(--muted)}.foot{margin-top:15px;color:#688590;font-size:10px;line-height:1.7}
@media(max-width:700px){.stats{grid-template-columns:1fr 1fr}.file{align-items:flex-start;flex-direction:column}.actions{justify-content:flex-start}.search{width:100%}.search input{flex:1;width:1px}}@media(max-width:420px){.stats{grid-template-columns:1fr}}
</style>
</head>
<body>
<header class="top"><div class="shell">BRASIL <span>VIRTUAL BOOST</span> · LOG MANAGER</div></header>
<main class="shell">
<div class="eyebrow">ÁREA RESTRITA · ADMINISTRAÇÃO</div>
<h1>Gerenciador de logs</h1>
<p class="sub">Visualize, pesquise, baixe, limpe ou exclua os registros do servidor.</p>

<?php if (!empty($message)): ?><div class="notice <?= ($messageType ?? '') === 'error' ? 'error' : '' ?>"><?= lgEsc($message) ?></div><?php endif; ?>

<section class="stats">
<article class="stat"><small>Arquivos encontrados</small><strong><?= number_format(count($allFiles ?? []),0,',','.') ?></strong></article>
<article class="stat"><small>Espaço ocupado</small><strong><?= lgEsc($formatBytes($totalBytes ?? 0)) ?></strong></article>
<article class="stat"><small>Exibindo nesta categoria</small><strong><?= number_format(count($files ?? []),0,',','.') ?></strong></article>
</section>

<div class="toolbar">
<nav class="tabs">
<?php foreach (($categoryLabels ?? []) as $key=>$label): ?>
<a class="tab <?= ($category ?? '') === $key ? 'active' : '' ?>" href="?<?= http_build_query(['cat'=>$key,'q'=>$search ?? '']) ?>"><?= lgEsc($label) ?></a>
<?php endforeach; ?>
</nav>
<form class="search" method="get">
<input type="hidden" name="cat" value="<?= lgEsc($category ?? 'todos') ?>">
<input type="search" name="q" value="<?= lgEsc($search ?? '') ?>" placeholder="Pesquisar arquivo...">
<button type="submit">BUSCAR</button>
</form>
</div>

<section class="panel">
<div class="file-list">
<?php if (empty($files)): ?><div class="empty">Nenhum arquivo encontrado nesta categoria.</div>
<?php else: foreach ($files as $file): ?>
<div class="file">
<div class="file-main">
<div class="file-name"><?= lgEsc($file['name']) ?></div>
<div class="meta"><?= lgEsc($file['path']) ?> · <?= lgEsc($formatBytes($file['size'])) ?> · Alterado em <?= date('d/m/Y H:i:s',$file['modified']) ?></div>
</div>
<div class="actions">
<a class="btn view" href="?<?= http_build_query(['cat'=>$category,'q'=>$search,'file'=>$file['path']]) ?>">VISUALIZAR</a>
<a class="btn" href="?<?= http_build_query(['download'=>$file['path']]) ?>">BAIXAR</a>
<form method="post" onsubmit="return confirm('Tem certeza que deseja APAGAR TODO O CONTEÚDO deste log? O arquivo será mantido.');">
<input type="hidden" name="csrf" value="<?= lgEsc($csrf) ?>"><input type="hidden" name="file" value="<?= lgEsc($file['path']) ?>"><input type="hidden" name="action" value="clear">
<button class="btn" type="submit">LIMPAR</button>
</form>
<form method="post" onsubmit="return confirm('ATENÇÃO: deseja EXCLUIR permanentemente este arquivo de log?');">
<input type="hidden" name="csrf" value="<?= lgEsc($csrf) ?>"><input type="hidden" name="file" value="<?= lgEsc($file['path']) ?>"><input type="hidden" name="action" value="delete">
<button class="btn danger" type="submit">EXCLUIR</button>
</form>
</div>
</div>
<?php endforeach; endif; ?>
</div>
</section>

<?php if (($selected ?? '') !== '' && $view !== null): ?>
<section class="panel viewer">
<div class="toolbar"><strong><?= lgEsc(basename($selected)) ?></strong><a class="tab" href="?<?= http_build_query(['cat'=>$category,'q'=>$search]) ?>">FECHAR VISUALIZAÇÃO</a></div>
<pre><?= lgEsc($view) ?></pre>
</section>
<?php endif; ?>

<p class="foot">Ações disponíveis: visualizar e limpar preservando o arquivo, ou excluir permanentemente. O painel aceita arquivos LOG, TXT e INI dentro da pasta de logs, inclusive em subpastas. Não altera arquivos fora desse diretório. Faça backup antes de apagar registros importantes.</p>
</main>
</body>
</html>
