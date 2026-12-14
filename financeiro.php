<?php
declare(strict_types=1);
require __DIR__ . '/mp_lib.php';

try {
    $config = mpConfig();
    $adminUser = (string)($config['admin_user'] ?? '');
    $passwordHash = (string)($config['admin_password_hash'] ?? '');
    if ($adminUser === '' || $passwordHash === '' || strpos($passwordHash, 'COLOQUE_AQUI') === 0) {
        http_response_code(503);
        exit('Acesso financeiro ainda não configurado no arquivo privado.');
    }

    $providedUser = (string)($_SERVER['PHP_AUTH_USER'] ?? '');
    $providedPass = (string)($_SERVER['PHP_AUTH_PW'] ?? '');
    if (!hash_equals($adminUser, $providedUser) || !password_verify($providedPass, $passwordHash)) {
        header('WWW-Authenticate: Basic realm="Virtual Boost - Financeiro", charset="UTF-8"');
        http_response_code(401);
        exit('Autenticação necessária.');
    }

    if (session_status() !== PHP_SESSION_ACTIVE) session_start();
    if (empty($_SESSION['financeiro_csrf'])) $_SESSION['financeiro_csrf'] = bin2hex(random_bytes(32));
    $csrfToken = (string)$_SESSION['financeiro_csrf'];
    $allowedFilters = ['all', 'approved', 'pending', 'in_process', 'rejected', 'cancelled', 'refunded', 'charged_back'];
    $terminalStatuses = ['credited', 'approved', 'rejected', 'cancelled', 'refunded', 'charged_back'];
    $activeFilter = (string)($_GET['status'] ?? 'all');
    if (!in_array($activeFilter, $allowedFilters, true)) $activeFilter = 'all';
    $notice = '';

    if ($_SERVER['REQUEST_METHOD'] === 'POST') {
        if (!hash_equals($csrfToken, (string)($_POST['csrf_token'] ?? ''))) {
            http_response_code(403);
            exit('Solicitação inválida. Atualize a página e tente novamente.');
        }
        $actionName = (string)($_POST['action'] ?? '');
        $postFilter = (string)($_POST['filter'] ?? 'all');
        if (!in_array($postFilter, $allowedFilters, true)) $postFilter = 'all';
        $ordersDir = rtrim($config['private_dir'], '\\\\/') . DIRECTORY_SEPARATOR . 'orders';
        $deleted = 0;

        if ($actionName === 'delete_one') {
            $reference = (string)($_POST['reference'] ?? '');
            if (preg_match('/^[a-f0-9-]{30,40}$/i', $reference)) {
                $path = $ordersDir . DIRECTORY_SEPARATOR . $reference . '.json';
                if (is_file($path)) {
                    $record = json_decode((string)file_get_contents($path), true);
                    $recordStatus = is_array($record) ? (string)($record['status'] ?? '') : '';
                    if (in_array($recordStatus, $terminalStatuses, true) && unlink($path)) $deleted = 1;
                }
            }
        } elseif ($actionName === 'clear_finished' && is_dir($ordersDir)) {
            foreach (glob($ordersDir . DIRECTORY_SEPARATOR . '*.json') ?: [] as $path) {
                if (strpos(basename($path), 'payment-') === 0) continue;
                $record = json_decode((string)file_get_contents($path), true);
                if (!is_array($record)) continue;
                $recordStatus = (string)($record['status'] ?? '');
                if (!in_array($recordStatus, $terminalStatuses, true)) continue;
                $matchesFilter = $postFilter === 'all'
                    || ($postFilter === 'approved' && in_array($recordStatus, ['approved', 'credited'], true))
                    || $recordStatus === $postFilter;
                if ($matchesFilter && unlink($path)) $deleted++;
            }
        }

        $message = $deleted > 0 ? $deleted . ' registro(s) excluído(s).' : 'Nenhum registro finalizado foi excluído.';
        header('Location: financeiro.php?status=' . rawurlencode($postFilter) . '&msg=' . rawurlencode($message), true, 303);
        exit;
    }
    if (isset($_GET['msg'])) $notice = (string)$_GET['msg'];

    $ordersDir = rtrim($config['private_dir'], '\\\\/') . DIRECTORY_SEPARATOR . 'orders';
    $orders = [];
    if (is_dir($ordersDir)) {
        foreach (glob($ordersDir . DIRECTORY_SEPARATOR . '*.json') ?: [] as $file) {
            if (basename($file) === 'credits.lock' || strpos(basename($file), 'payment-') === 0) continue;
            $row = json_decode((string)file_get_contents($file), true);
            if (is_array($row) && !empty($row['reference'])) $orders[] = $row;
        }
    }
    usort($orders, static function(array $a, array $b): int {
        return strcmp((string)($b['last_payment_update'] ?? $b['created_at'] ?? ''), (string)($a['last_payment_update'] ?? $a['created_at'] ?? ''));
    });

    $visibleOrders = array_values(array_filter($orders, static function(array $row) use ($activeFilter): bool {
        $status = (string)($row['status'] ?? '');
        if ($activeFilter === 'all') return true;
        if ($activeFilter === 'approved') return in_array($status, ['approved', 'credited'], true);
        return $status === $activeFilter;
    }));
    $filterLabels = ['all'=>'Todas', 'approved'=>'Aprovadas', 'pending'=>'Pendentes', 'in_process'=>'Em análise', 'rejected'=>'Recusadas', 'cancelled'=>'Canceladas', 'refunded'=>'Estornadas', 'charged_back'=>'Contestadas'];

    $totalApproved = 0.0;
    $countApproved = 0;
    $totalDinheiroAprovado = 0;
    foreach ($orders as $row) {
        if (($row['status'] ?? '') === 'credited' || ($row['status'] ?? '') === 'approved') {
            $totalApproved += (float)($row['amount'] ?? 0);
            $countApproved++;
            if (($row['status'] ?? '') === 'credited' && ($row['type'] ?? 'coins') === 'dinheiro') {
                $totalDinheiroAprovado += (int)($row['dinheiro'] ?? 0);
            }
        }
    }
    function eh($v): string { return htmlspecialchars((string)$v, ENT_QUOTES, 'UTF-8'); }
    function statusLabel(string $status): string {
        $map = ['credited'=>'APROVADO · CRÉDITO CONCLUÍDO','approved'=>'APROVADO','pending'=>'PENDENTE','in_process'=>'EM ANÁLISE','rejected'=>'RECUSADO','cancelled'=>'CANCELADO','refunded'=>'ESTORNADO','charged_back'=>'CONTESTADO'];
        return $map[$status] ?? strtoupper($status ?: 'DESCONHECIDO');
    }
} catch (Throwable $e) {
    error_log('[VirtualBoost Financeiro] ' . $e->getMessage());
    http_response_code(500);
    exit('Não foi possível carregar o histórico financeiro.');
}
?>
<!DOCTYPE html>
<html lang="pt-BR"><head><meta charset="UTF-8"><meta name="viewport" content="width=device-width,initial-scale=1"><meta name="robots" content="noindex,nofollow"><title>Financeiro · Virtual Boost RP</title>
<link rel="preconnect" href="https://fonts.googleapis.com"><link href="https://fonts.googleapis.com/css2?family=Barlow+Condensed:wght@600;700;800;900&family=Inter:wght@400;500;600;700;800&display=swap" rel="stylesheet">
<style>
:root{--bg:#07131d;--panel:#102936;--line:rgba(112,207,222,.18);--cyan:#28d9ef;--gold:#e9c879;--text:#edf8fb;--muted:#91aab4;--green:#70e0b0;--red:#ff8585}*{box-sizing:border-box}body{margin:0;min-height:100vh;background:radial-gradient(ellipse at 15% 0%,rgba(28,169,190,.13),transparent 35%),var(--bg);color:var(--text);font-family:Inter,Arial,sans-serif}.shell{width:min(1200px,94%);margin:auto}.top{padding:25px 0;border-bottom:1px solid var(--line);font:900 24px 'Barlow Condensed';letter-spacing:1px}.top span{color:var(--cyan)}main{padding:35px 0 70px}.eyebrow{font-size:10px;letter-spacing:2px;color:var(--gold);font-weight:800}h1{font:900 clamp(34px,5vw,48px) 'Barlow Condensed';margin:8px 0 22px;text-transform:uppercase}.stats{display:grid;grid-template-columns:repeat(4,1fr);gap:14px;margin-bottom:22px}.stat,.table-wrap{background:linear-gradient(145deg,#102936,#0b202c);border:1px solid var(--line);border-radius:8px}.stat{padding:20px}.stat small{display:block;color:var(--muted);font-size:9px;letter-spacing:1.5px;text-transform:uppercase}.stat strong{display:block;margin-top:8px;font:800 30px 'Barlow Condensed';color:var(--gold)}.stat strong.cash{color:var(--cyan)}.table-wrap{overflow:auto}table{width:100%;border-collapse:collapse;min-width:900px}th,td{text-align:left;padding:14px 15px;border-bottom:1px solid rgba(112,207,222,.1);font-size:11px}th{font-size:9px;letter-spacing:1.2px;color:var(--cyan);text-transform:uppercase;background:rgba(4,16,24,.35)}td{color:#d8e8ec}td small{display:block;color:var(--muted);margin-top:4px}.status{font-weight:800;font-size:9px;letter-spacing:.3px}.approved,.credited{color:var(--green)}.rejected,.cancelled,.refunded,.charged_back{color:var(--red)}.pending,.in_process{color:var(--gold)}.empty{padding:28px;text-align:center;color:var(--muted)}.foot{margin-top:18px;color:#688590;font-size:10px}.toolbar{display:flex;flex-wrap:wrap;align-items:center;gap:8px;margin:0 0 16px}.filters{display:flex;flex-wrap:wrap;gap:7px;flex:1}.filter{display:inline-flex;align-items:center;justify-content:center;padding:9px 12px;border:1px solid var(--line);border-radius:6px;color:var(--muted);text-decoration:none;font-size:10px;font-weight:800;letter-spacing:.4px;background:#0b202c;transition:.2s}.filter:hover,.filter.active{color:var(--cyan);border-color:rgba(40,217,239,.55);background:rgba(40,217,239,.08)}.danger-btn{border:1px solid rgba(255,133,133,.4);background:rgba(255,80,80,.09);color:#ffaaaa;border-radius:5px;padding:8px 10px;font:800 9px Inter,Arial;letter-spacing:.4px;cursor:pointer;white-space:nowrap}.danger-btn:hover{background:rgba(255,80,80,.2);border-color:var(--red)}.row-action{min-width:105px}.notice{padding:11px 14px;margin:0 0 14px;border:1px solid var(--line);border-radius:6px;color:var(--green);font-size:11px;background:rgba(112,224,176,.06)}.filter-count{color:var(--muted);font-size:10px;margin:0 0 10px}@media(max-width:900px){.stats{grid-template-columns:repeat(2,1fr)}}@media(max-width:650px){.stats{grid-template-columns:1fr}.stat{padding:15px}}
</style></head><body><header class="top"><div class="shell">BRASIL <span>VIRTUAL BOOST</span> · FINANCEIRO</div></header><main class="shell">
<div class="eyebrow">PAINEL PRIVADO · REGISTRO DE TRANSAÇÕES</div><h1>Histórico de pagamentos</h1>
<?php if ($notice !== ''): ?><div class="notice"><?= eh($notice) ?></div><?php endif; ?>
<nav class="toolbar" aria-label="Filtrar transações"><div class="filters">
<?php foreach ($filterLabels as $key=>$label): ?><a class="filter <?= $activeFilter === $key ? 'active' : '' ?>" href="financeiro.php?status=<?= eh($key) ?>" <?= $activeFilter === $key ? 'aria-current="page"' : '' ?>><?= eh($label) ?></a><?php endforeach; ?>
</div><form method="post" onsubmit="return confirm('Apagar os registros finalizados deste filtro? Pedidos pendentes e em análise serão preservados. Esta ação não pode ser desfeita.');"><input type="hidden" name="csrf_token" value="<?= eh($csrfToken) ?>"><input type="hidden" name="action" value="clear_finished"><input type="hidden" name="filter" value="<?= eh($activeFilter) ?>"><button class="danger-btn" type="submit">APAGAR FINALIZADOS</button></form></nav>
<p class="filter-count">Exibindo <?= count($visibleOrders) ?> de <?= count($orders) ?> transação(ões).</p>
<section class="stats"><article class="stat"><small>Pedidos registrados</small><strong><?= count($orders) ?></strong></article><article class="stat"><small>Pagamentos aprovados</small><strong><?= $countApproved ?></strong></article><article class="stat"><small>Total aprovado</small><strong>R$ <?= number_format($totalApproved,2,',','.') ?></strong></article><article class="stat"><small>Dinheiro creditado no banco</small><strong class="cash">$ <?= number_format($totalDinheiroAprovado,0,',','.') ?></strong></article></section>
<div class="table-wrap"><?php if (!$visibleOrders): ?><div class="empty">Nenhuma transação encontrada neste filtro.</div><?php else: ?><table><thead><tr><th>Data do pedido</th><th>Jogador</th><th>Produto / Quantidade</th><th>Valor pago</th><th>Status</th><th>Pagamento</th><th>Atualização</th><th>Ações</th></tr></thead><tbody>
<?php foreach ($visibleOrders as $row): $st=(string)($row['status']??'unknown'); $productType=(string)($row['type']??'coins'); ?><tr>
<td><?= eh(isset($row['created_at']) ? date('d/m/Y H:i', strtotime((string)$row['created_at'])) : '—') ?></td>
<td><?= eh($row['nick']??'—') ?><small><?= eh($row['reference']??'') ?></small></td>
<td><?php if ($productType === 'dinheiro'): ?><strong style="color:var(--cyan)">DINHEIRO · BANCO</strong><small>$ <?= number_format((int)($row['dinheiro']??0),0,',','.') ?> no jogo</small><?php else: ?><strong>COINS</strong><small><?= number_format((int)($row['coins']??0),0,',','.') ?> Coins</small><?php endif; ?></td><td>R$ <?= number_format((float)($row['amount']??0),2,',','.') ?></td>
<td><span class="status <?= eh($st) ?>"><?= eh(statusLabel($st)) ?></span><?php if (!empty($row['status_detail'])): ?><small><?= eh($row['status_detail']) ?></small><?php endif; ?></td>
<td><?= eh($row['payment_method_id']??'—') ?><small>ID: <?= eh($row['payment_id']??'—') ?></small></td>
<td><?= eh(isset($row['last_payment_update']) ? date('d/m/Y H:i', strtotime((string)$row['last_payment_update'])) : '—') ?></td>
<td class="row-action"><?php if (in_array($st, $terminalStatuses, true)): ?><form method="post" onsubmit="return confirm('Excluir este registro do histórico? Esta ação não pode ser desfeita.');"><input type="hidden" name="csrf_token" value="<?= eh($csrfToken) ?>"><input type="hidden" name="action" value="delete_one"><input type="hidden" name="filter" value="<?= eh($activeFilter) ?>"><input type="hidden" name="reference" value="<?= eh($row['reference']??'') ?>"><button class="danger-btn" type="submit">APAGAR</button></form><?php else: ?><small>Em processamento</small><?php endif; ?></td>
</tr><?php endforeach; ?></tbody></table><?php endif; ?></div>
<p class="foot">Dados registrados pelo checkout e pelas notificações do Mercado Pago. Horários conforme o servidor.</p>
</main></body></html>