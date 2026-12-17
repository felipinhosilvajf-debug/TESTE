<?php
declare(strict_types=1);

header('Content-Type: application/json; charset=utf-8');
header('Cache-Control: no-store, no-cache, must-revalidate, max-age=0');

try {
    require_once __DIR__ . '/site/mp_lib.php';
    $config = mpConfig();

    $coinsDir = rtrim((string)($config['coins_dir'] ?? ''), '\\/');
    $root = (string)($config['game_root'] ?? dirname($coinsDir));
    $playersDir = (string)($config['players_dir'] ?? ($root . DIRECTORY_SEPARATOR . 'Players'));
    $accountsDir = (string)($config['accounts_dir'] ?? ($root . DIRECTORY_SEPARATOR . 'Contas'));

    $dir = is_dir($playersDir) ? $playersDir : (is_dir($accountsDir) ? $accountsDir : '');
    if ($dir === '') {
        http_response_code(503);
        echo json_encode(['error' => 'Diretório de jogadores indisponível']);
        exit;
    }

    function vbCirculationIni(string $file): array {
        $data = [];
        foreach (@file($file, FILE_IGNORE_NEW_LINES | FILE_SKIP_EMPTY_LINES) ?: [] as $line) {
            $line = trim($line);
            if ($line === '' || $line[0] === ';' || $line[0] === '#') continue;
            $pos = strpos($line, '=');
            if ($pos === false) continue;
            $key = strtolower(trim(substr($line, 0, $pos)));
            $value = trim(trim(substr($line, $pos + 1)), " \t\r\n\"'");
            $data[$key] = $value;
        }
        return $data;
    }

    $total = 0;
    foreach (glob($dir . DIRECTORY_SEPARATOR . '*.ini') ?: [] as $file) {
        $data = vbCirculationIni($file);
        $level = $data['level adm'] ?? $data['padmin'] ?? 0;
        if (is_numeric($level) && (int)$level > 0) continue;

        $cash = $data['dinheiro mao'] ?? 0;
        if (is_numeric($cash)) $total += max(0, (int)$cash);
    }

    echo json_encode(['total' => $total], JSON_UNESCAPED_UNICODE);
} catch (Throwable $e) {
    error_log('[VB Dinheiro Circulacao] ' . $e->getMessage());
    http_response_code(500);
    echo json_encode(['error' => 'Não foi possível calcular o dinheiro em circulação']);
}
