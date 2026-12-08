<?php
require __DIR__ . '/leitor.php';
require __DIR__ . '/mp_lib.php';

if (!isset($_SESSION['jogador_nick'])) {
    header('Location: login.php');
    exit;
}
if ($_SERVER['REQUEST_METHOD'] !== 'POST' || !hash_equals($_SESSION['loja_csrf'] ?? '', $_POST['csrf'] ?? '')) {
    http_response_code(403);
    exit('Solicitação inválida.');
}
$nick = mpSafeNick($_SESSION['jogador_nick']);
$purchaseType = (string)($_POST['tipo'] ?? 'coins');
$coins = 0;
$cash = 0;
if ($purchaseType === 'dinheiro') {
    $cash = filter_var($_POST['dinheiro'] ?? null, FILTER_VALIDATE_INT);
    if ($cash === false || $cash < 10000 || $cash > 5000000 || $cash % 10000 !== 0) {
        http_response_code(400);
        exit('Quantidade de dinheiro inválida.');
    }
    // R$ 20,00 por 1.000.000 de dinheiro no jogo; máximo de R$ 100,00.
    $originalAmount = round(($cash / 1000000) * 20, 2);
    $discountPercent = 0;
    $productTitle = number_format($cash, 0, ',', '.') . ' Dinheiro no Banco - Virtual Boost RP';
    $itemId = 'dinheiro-' . $cash;
} elseif ($purchaseType === 'coins') {
    $coins = filter_var($_POST['pacote'] ?? null, FILTER_VALIDATE_INT);
    if ($coins === false || $coins < 5000 || $coins > 250000 || $coins % 5000 !== 0) {
        http_response_code(400);
        exit('Quantidade de Coins inválida.');
    }
    $originalAmount = ($coins / 5000) * 2.00;
    $discountPercent = ($coins >= 50000) ? 10 : 0;
    $productTitle = number_format($coins, 0, ',', '.') . ' Coins - Virtual Boost RP';
    $itemId = 'coins-' . $coins;
} else {
    http_response_code(400);
    exit('Tipo de compra inválido.');
}
$amount = $discountPercent > 0 ? round($originalAmount * 0.90, 2) : $originalAmount;
try {
    $config = mpConfig();
    mpEnsureDir($config['private_dir']);
    mpEnsureDir(rtrim($config['private_dir'], '\\/') . DIRECTORY_SEPARATOR . 'orders');

    $reference = bin2hex(random_bytes(16));
    $order = [
        'reference' => $reference,
        'nick' => $nick,
        'type' => $purchaseType,
        'coins' => $coins,
        'dinheiro' => $cash,
        'amount' => $amount,
        'original_amount' => $originalAmount,
        'discount_percent' => $discountPercent,
        'currency' => 'BRL',
        'status' => 'pending',
        'created_at' => date(DATE_ATOM),
    ];
    $orderPath = rtrim($config['private_dir'], '\\/') . DIRECTORY_SEPARATOR . 'orders' . DIRECTORY_SEPARATOR . $reference . '.json';
    mpWriteJsonAtomic($orderPath, $order);

    $base = rtrim($config['base_url'], '/');
    $preference = mpApi('POST', 'https://api.mercadopago.com/checkout/preferences', $config['access_token'], [
        'items' => [[
            'id' => $itemId,
            'title' => $productTitle,
            'quantity' => 1,
            'currency_id' => 'BRL',
            'unit_price' => $amount,
        ]],
        'external_reference' => $reference,
        'notification_url' => $base . '/site/webhook_mercadopago.php',
        'back_urls' => [
            'success' => $base . '/site/retorno_pagamento.php?status=success',
            'pending' => $base . '/site/retorno_pagamento.php?status=pending',
            'failure' => $base . '/site/retorno_pagamento.php?status=failure',
        ],
        'auto_return' => 'approved',
        'statement_descriptor' => 'VIRTUAL BOOST RP',
    ]);
    if (empty($preference['init_point'])) {
        throw new RuntimeException('Mercado Pago não retornou o endereço de pagamento.');
    }
    header('Location: ' . $preference['init_point'], true, 303);
    exit;
} catch (Throwable $e) {
    error_log('[VirtualBoost MercadoPago] ' . $e->getMessage());
    http_response_code(500);
    echo 'Não foi possível iniciar o pagamento. Tente novamente ou contate a administração.';
}
