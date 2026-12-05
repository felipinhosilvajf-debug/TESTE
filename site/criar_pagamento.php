<?php
require __DIR__ . '/leitor.php';
require __DIR__ . '/mp_lib.php';

if (!isset($_SESSION['jogador_nick'])) { header('Location: login.php'); exit; }
if ($_SERVER['REQUEST_METHOD'] !== 'POST' || !hash_equals($_SESSION['loja_csrf'] ?? '', $_POST['csrf'] ?? '')) {
    http_response_code(403); exit('Solicitação inválida.');
}
$nick = mpSafeNick((string)$_SESSION['jogador_nick']);
$tipo = (string)($_POST['tipo'] ?? 'coins');

try {
    $config = mpConfig();
    mpEnsureDir($config['private_dir']);
    $ordersDir = rtrim($config['private_dir'], '\\/') . DIRECTORY_SEPARATOR . 'orders';
    mpEnsureDir($ordersDir);

    if ($tipo === 'lideranca') {
        $org = filter_var($_POST['organizacao'] ?? null, FILTER_VALIDATE_INT);
        if ($org === false || $org < 1 || $org > 26) { http_response_code(400); exit('Organização inválida.'); }

        // Revalida a vaga no servidor antes de criar a cobrança.
        $orgFile = dirname(__DIR__) . DIRECTORY_SEPARATOR . 'scriptfiles' . DIRECTORY_SEPARATOR . 'OrgsSV' . DIRECTORY_SEPARATOR . $org . '.ini';
        if (is_file($orgFile)) {
            $contents = (string)file_get_contents($orgFile);
            if (preg_match('/^\s*Lider\s*=\s*(.*?)\s*$/mi', $contents, $m)) {
                $leader = trim($m[1], " \\t\\r\\n\\0\\x0B\\\"'");
                if ($leader !== '' && strcasecmp($leader, 'Ninguem') !== 0 && $leader !== '0') {
                    http_response_code(409); exit('Essa liderança acabou de ser ocupada. Atualize a página.');
                }
            }
        }

        $amount = 50.00;
        $order = [
            'reference' => bin2hex(random_bytes(16)), 'type' => 'lideranca',
            'nick' => $nick, 'organization_id' => $org, 'amount' => $amount,
            'currency' => 'BRL', 'status' => 'pending', 'created_at' => date(DATE_ATOM)
        ];
        $title = 'Liderança da organização #' . $org . ' - Virtual Boost RP';
    } elseif ($tipo === 'coins') {
        $coins = filter_var($_POST['pacote'] ?? null, FILTER_VALIDATE_INT);
        if ($coins === false || $coins < 5000 || $coins > 250000 || $coins % 5000 !== 0) {
            http_response_code(400); exit('Quantidade de Coins inválida.');
        }
        $originalAmount = ($coins / 5000) * 2.00;
        $discountPercent = ($coins >= 50000) ? 10 : 0;
        $amount = $discountPercent > 0 ? round($originalAmount * 0.90, 2) : $originalAmount;
        $order = [
            'reference' => bin2hex(random_bytes(16)), 'type' => 'coins',
            'nick' => $nick, 'coins' => $coins, 'amount' => $amount,
            'original_amount' => $originalAmount, 'discount_percent' => $discountPercent,
            'currency' => 'BRL', 'status' => 'pending', 'created_at' => date(DATE_ATOM)
        ];
        $title = number_format($coins, 0, ',', '.') . ' Coins - Virtual Boost RP';
    } else { http_response_code(400); exit('Tipo de compra inválido.'); }

    $orderPath = $ordersDir . DIRECTORY_SEPARATOR . $order['reference'] . '.json';
    mpWriteJsonAtomic($orderPath, $order);
    $base = rtrim($config['base_url'], '/');
    $preference = mpApi('POST', 'https://api.mercadopago.com/checkout/preferences', $config['access_token'], [
        'items' => [[ 'id' => $tipo === 'coins' ? 'coins-' . $coins : 'lideranca-' . $org,
            'title' => $title, 'quantity' => 1, 'currency_id' => 'BRL', 'unit_price' => $amount ]],
        'external_reference' => $order['reference'],
        'notification_url' => $base . '/site/webhook_mercadopago.php',
        'back_urls' => [
            'success' => $base . '/site/retorno_pagamento.php?status=success',
            'pending' => $base . '/site/retorno_pagamento.php?status=pending',
            'failure' => $base . '/site/retorno_pagamento.php?status=failure'
        ],
        'auto_return' => 'approved', 'statement_descriptor' => 'VIRTUAL BOOST RP'
    ]);
    if (empty($preference['init_point'])) throw new RuntimeException('Mercado Pago não retornou o endereço de pagamento.');
    header('Location: ' . $preference['init_point'], true, 303); exit;
} catch (Throwable $e) {
    error_log('[VirtualBoost MercadoPago] ' . $e->getMessage());
    http_response_code(500); echo 'Não foi possível iniciar o pagamento. Tente novamente ou contate a administração.';
}
