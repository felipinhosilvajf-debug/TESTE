<?php
declare(strict_types=1);

require_once __DIR__ . '/mp_lib.php';

$config = mpConfig();

// Autenticação administrativa (mesmo padrão do controle.php)
$adminUser = (string)($config['admin_user'] ?? '');
$adminHash = (string)($config['admin_password_hash'] ?? '');

if (
    !isset($_SERVER['PHP_AUTH_USER'], $_SERVER['PHP_AUTH_PW']) ||
    $_SERVER['PHP_AUTH_USER'] !== $adminUser ||
    !password_verify($_SERVER['PHP_AUTH_PW'], $adminHash)
) {
    header('WWW-Authenticate: Basic realm="Virtual Boost - Administração"');
    http_response_code(401);
    exit('Acesso restrito.');
}

// Pasta dos arquivos dos jogadores
$playersDir = 'C:/inetpub/wwwroot/public/scriptfiles/Players';

if (!is_dir($playersDir)) {
    http_response_code(503);
    exit('Pasta Players não encontrada: ' . htmlspecialchars($playersDir));
}

$admins = [];
$files = glob($playersDir . '/*.ini') ?: [];

foreach ($files as $file) {
    $data = parse_ini_file($file, true, INI_SCANNER_RAW);

    if ($data === false) {
        $data = parse_ini_file($file, false, INI_SCANNER_RAW);
    }

    if ($data === false) {
        continue;
    }

    // Procura Level ADM em qualquer seção do INI
    $level = null;

    $findLevel = function(array $values) use (&$findLevel, &$level): void {
        foreach ($values as $key => $value) {
            if (strcasecmp((string)$key, 'Level ADM') === 0) {
                $level = $value;
                return;
            }

            if (is_array($value)) {
                $findLevel($value);
                if ($level !== null) {
                    return;
                }
            }
        }
    };

    $findLevel($data);

    if ($level === null || !is_numeric($level) || (int)$level <= 0) {
        continue;
    }

    $admins[] = [
        'nick' => pathinfo($file, PATHINFO_FILENAME),
        'level' => (int)$level
    ];
}

// Maior nível primeiro
usort($admins, fn($a, $b) => $b['level'] <=> $a['level']);

$total = count($admins);
$search = trim((string)($_GET['q'] ?? ''));
$filter = trim((string)($_GET['nivel'] ?? ''));

$filtered = array_filter($admins, function($admin) use ($search, $filter) {
    if ($search !== '' && stripos($admin['nick'], $search) === false) {
        return false;
    }

    if ($filter !== '' && (string)$admin['level'] !== $filter) {
        return false;
    }

    return true;
});

$filtered = array_values($filtered);
?>
<!DOCTYPE html>
<html lang="pt-BR">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>Administradores | Virtual Boost</title>
<style>
*{box-sizing:border-box}
body{
    margin:0;
    background:#070b13;
    color:#eaf3ff;
    font-family:Arial,sans-serif;
}
header{
    padding:28px 5%;
    background:linear-gradient(120deg,#0b1425,#102d45);
    border-bottom:1px solid #123d59;
}
header h1{margin:0;color:#38cfff;font-size:27px}
header p{color:#9eb4c9;margin:8px 0 0}
.container{max-width:1150px;margin:30px auto;padding:0 18px}
.stats{
    display:grid;
    grid-template-columns:repeat(auto-fit,minmax(190px,1fr));
    gap:15px;margin-bottom:22px
}
.stat{
    background:#101a29;
    border:1px solid #1b344b;
    border-radius:12px;
    padding:22px;
}
.stat small{color:#91a9bf}
.stat strong{display:block;font-size:30px;color:#38cfff;margin-top:9px}
.filters{
    display:flex;gap:10px;flex-wrap:wrap;margin-bottom:18px
}
input,select,button{
    background:#101a29;color:#fff;
    border:1px solid #24435b;
    border-radius:8px;padding:12px;
}
input{flex:1;min-width:180px}
button{
    background:#087fa8;border:0;
    cursor:pointer;font-weight:bold
}
button:hover{background:#079bc9}
.table-wrap{
    overflow-x:auto;background:#101a29;
    border:1px solid #1b344b;border-radius:12px
}
table{width:100%;border-collapse:collapse;min-width:450px}
th,td{text-align:left;padding:16px;border-bottom:1px solid #203044}
th{color:#72dfff;background:#132438}
tr:last-child td{border-bottom:0}
.nick{font-weight:bold}
.level{
    display:inline-block;padding:6px 12px;
    background:#123e55;color:#58dfff;
    border-radius:20px;font-weight:bold
}
.empty{text-align:center;padding:35px;color:#91a9bf}
.footer{color:#668198;text-align:center;padding:25px}
</style>
</head>
<body>

<header>
    <h1>VIRTUAL BOOST — ADMINISTRAÇÃO</h1>
    <p>Central de consulta dos membros com nível administrativo.</p>
</header>

<main class="container">

    <section class="stats">
        <div class="stat">
            <small>Total de administradores</small>
            <strong><?= $total ?></strong>
        </div>
        <div class="stat">
            <small>Resultados encontrados</small>
            <strong><?= count($filtered) ?></strong>
        </div>
        <div class="stat">
            <small>Arquivos de jogadores</small>
            <strong><?= count($files) ?></strong>
        </div>
    </section>

    <form class="filters" method="get">
        <input
            type="search"
            name="q"
            placeholder="Pesquisar administrador pelo nick..."
            value="<?= htmlspecialchars($search, ENT_QUOTES, 'UTF-8') ?>"
        >

        <select name="nivel">
            <option value="">Todos os níveis</option>
            <?php
            $levels = array_unique(array_column($admins, 'level'));
            sort($levels);
            foreach ($levels as $n):
            ?>
                <option value="<?= $n ?>" <?= $filter === (string)$n ? 'selected' : '' ?>>
                    Nível <?= $n ?>
                </option>
            <?php endforeach; ?>
        </select>

        <button type="submit">Pesquisar</button>
    </form>

    <div class="table-wrap">
        <table>
            <thead>
                <tr>
                    <th>Administrador</th>
                    <th>Nível ADM</th>
                </tr>
            </thead>
            <tbody>
            <?php if (!$filtered): ?>
                <tr>
                    <td colspan="2" class="empty">
                        Nenhum administrador encontrado.
                    </td>
                </tr>
            <?php else: ?>
                <?php foreach ($filtered as $admin): ?>
                    <tr>
                        <td class="nick">
                            <?= htmlspecialchars($admin['nick'], ENT_QUOTES, 'UTF-8') ?>
                        </td>
                        <td>
                            <span class="level">
                                Nível <?= $admin['level'] ?>
                            </span>
                        </td>
                    </tr>
                <?php endforeach; ?>
            <?php endif; ?>
            </tbody>
        </table>
    </div>

    <div class="footer">
        Virtual Boost RolePlay — Sistema de Administração
    </div>

</main>
</body>
</html>