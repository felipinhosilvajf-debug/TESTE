<?php
require __DIR__ . '/leitor.php';
if (!isset($_SESSION['jogador_nick'])) {
    header('Location: login.php');
    exit;
}
$nick = $_SESSION['jogador_nick'];
$dados = carregarConta($nick);
if ($dados === false) {
    session_destroy();
    header('Location: login.php');
    exit;
}
if (empty($_SESSION['loja_csrf'])) $_SESSION['loja_csrf'] = bin2hex(random_bytes(32));
$coinsMin = 5000;
$coinsMax = 250000;
$coinsDiscountStart = 50000;
$coinsDiscount = 0.10;
$coinsStep = 5000;
function hLoja($v) { return htmlspecialchars((string)$v, ENT_QUOTES, 'UTF-8'); }
?>
<!DOCTYPE html>
<html lang="pt-BR">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<meta name="theme-color" content="#080b0e">
<title>Virtual Boost | Loja</title>
<link rel="preconnect" href="https://fonts.googleapis.com">
<link rel="preconnect" href="https://fonts.gstatic.com" crossorigin>
<link href="https://fonts.googleapis.com/css2?family=Barlow+Condensed:wght@600;700;800;900&family=Inter:wght@400;500;600;700;800;900&display=swap" rel="stylesheet">
<style>
:root{--cyan:#22d3ee;--cyan-light:#a5f3fc;--ink:#05090d;--muted:#a9b8c0;--green:#73e0a1}
*{box-sizing:border-box}
html{scroll-behavior:smooth}
body{margin:0;min-height:100vh;background:#05090d;color:#eafaff;font-family:Inter,Arial,sans-serif;overflow-x:hidden}
body:before{content:"";position:fixed;inset:0;z-index:-3;background:radial-gradient(ellipse at 72% 35%,rgba(8,145,178,.24),transparent 38%),radial-gradient(ellipse at 12% 80%,rgba(8,80,110,.16),transparent 36%),linear-gradient(120deg,#05090d,#08141b 58%,#05090d)}
body:after{content:"";position:fixed;inset:0;z-index:-2;pointer-events:none;opacity:.12;background-image:url("data:image/svg+xml,%3Csvg viewBox='0 0 180 180' xmlns='http://www.w3.org/2000/svg'%3E%3Cfilter id='n'%3E%3CfeTurbulence type='fractalNoise' baseFrequency='.9' numOctaves='3' stitchTiles='stitch'/%3E%3C/filter%3E%3Crect width='100%25' height='100%25' filter='url(%23n)' opacity='.24'/%3E%3C/svg%3E")}
button,input{font:inherit}
.page{width:min(1380px,94%);margin:auto;padding:24px 0 60px}
.topbar{height:76px;display:flex;justify-content:space-between;align-items:center;position:relative;z-index:20;padding:12px 4.2%;background:linear-gradient(90deg,rgba(3,12,18,.92),rgba(3,12,18,.58));backdrop-filter:blur(8px)}
.brand-logo{display:block;width:auto;height:48px;max-width:min(220px,48vw);object-fit:contain;object-position:left center;filter:drop-shadow(0 0 12px rgba(34,211,238,.18))}
.back{display:inline-flex;align-items:center;gap:8px;padding:12px 15px;background:rgba(34,211,238,.1);border:1px solid rgba(34,211,238,.35);color:#dffaff;border-radius:3px}.back:hover{background:rgba(34,211,238,.2);color:#fff}
.brand{font:900 20px 'Barlow Condensed';letter-spacing:2px;text-transform:uppercase;color:#f8f3e8}.brand span{color:var(--cyan)}
.back{color:#c6c0b2;text-decoration:none;font-size:10px;font-weight:800;letter-spacing:1.5px;transition:.2s}.back:hover{color:var(--cyan)}
.stage{position:relative;isolation:isolate;min-height:690px;margin-top:12px;overflow:hidden;border-radius:8px;background:rgba(3,10,15,.28);box-shadow:0 18px 70px rgba(0,0,0,.32)}
.stage:before{content:"";position:absolute;inset:0;z-index:-2;background:radial-gradient(ellipse at 78% 54%,rgba(20,184,220,.2),transparent 36%),linear-gradient(90deg,rgba(5,9,13,.98) 0%,rgba(5,9,13,.91) 34%,rgba(5,9,13,.32) 66%,rgba(5,9,13,.16) 100%)}
.stage:after{content:"";position:absolute;inset:auto 0 0;height:32%;z-index:2;pointer-events:none;background:linear-gradient(0deg,#080b0e,transparent)}
.artwork-main{position:absolute;z-index:-1;right:-1.5%;bottom:-3%;height:108%;width:66%;object-fit:contain;object-position:right bottom;filter:drop-shadow(-22px 8px 42px rgba(0,0,0,.7));animation:characterEnter 1.1s cubic-bezier(.2,.8,.2,1) both}
.artwork-ghost{position:absolute;z-index:-2;right:37%;bottom:0;width:34%;height:78%;object-fit:contain;object-position:right bottom;opacity:.12;filter:grayscale(.35) blur(1px);mask-image:linear-gradient(90deg,transparent,#000 45%,transparent)}
.hero-copy{position:relative;z-index:5;width:min(570px,54%);padding:55px 0 34px 4.2%}
.eyebrow{display:flex;align-items:center;gap:12px;color:var(--cyan);font-size:9px;font-weight:900;letter-spacing:3px;text-transform:uppercase}.eyebrow:before{content:"";width:34px;height:1px;background:var(--cyan)}
.hero-title{margin:17px 0 8px;font:900 clamp(52px,7.4vw,104px)/.78 'Barlow Condensed';letter-spacing:-1.5px;text-transform:uppercase;text-shadow:0 8px 30px #000}.hero-title span{display:block;color:var(--cyan)}
.hero-sub{max-width:410px;color:#b9b5aa;font-size:12px;line-height:1.8;margin:18px 0 25px}
.speech{position:absolute;z-index:9;right:29%;top:46%;width:min(310px,29vw);padding:16px 20px;background:#f5edda;color:#171713;border-radius:18px;clip-path:none;filter:drop-shadow(0 12px 20px rgba(0,0,0,.35));animation:speechIn .8s .45s both}
.speech:after{content:"";position:absolute;right:24px;bottom:-12px;width:0;height:0;border-top:14px solid #f5edda;border-left:14px solid transparent}
.speech small{display:block;color:#087e99;font-size:8px;font-weight:900;letter-spacing:2px;text-transform:uppercase;margin-bottom:5px}
.speech strong{display:block;font:800 clamp(16px,2vw,22px)/1.1 'Barlow Condensed';text-transform:uppercase}
.speech em{font-style:normal;color:#087e99}
.shop-layout{position:relative;z-index:10;width:min(570px,100%);margin-top:30px}
.tabs{display:flex;gap:26px;border-bottom:1px solid rgba(255,255,255,.15);margin-bottom:22px}
.tab{position:relative;padding:0 0 13px;border:0;background:none;color:#8e8b83;cursor:pointer;text-align:left;font:800 17px 'Barlow Condensed';letter-spacing:1px;text-transform:uppercase;transition:.2s}
.tab:after{content:"";position:absolute;left:0;right:100%;bottom:-1px;height:2px;background:var(--cyan);transition:.25s}
.tab.active,.tab:hover{color:#fff}.tab.active:after{right:0}
.panel{animation:panelIn .35s ease both}.panel[hidden]{display:none}
.panel-heading{display:flex;justify-content:space-between;align-items:end;gap:15px;margin-bottom:15px}
.panel-heading h2{margin:0;font:900 29px 'Barlow Condensed';text-transform:uppercase;letter-spacing:.5px}
.panel-heading p{margin:4px 0 0;color:#aaa69b;font-size:10px;line-height:1.5}
.live-tag{white-space:nowrap;color:var(--green);font-size:8px;font-weight:900;letter-spacing:1.5px}
.amount-line{display:flex;align-items:center;gap:12px;margin:12px 0 6px}
.amount-line strong{font:900 clamp(45px,6vw,66px)/.9 'Barlow Condensed';letter-spacing:-1px;color:#fff;text-shadow:0 0 25px rgba(34,211,238,.14);font-variant-numeric:tabular-nums}
.amount-line small{display:block;color:var(--cyan);font-size:9px;font-weight:900;letter-spacing:2px}
.money-gif{width:39px;height:39px;object-fit:contain;filter:drop-shadow(0 0 10px rgba(34,211,238,.4))}
.range-head{display:flex;justify-content:space-between;gap:12px;margin-top:20px;color:#aaa69b;font-size:10px}.range-head b{color:var(--cyan);font-size:10px}
input[type=range]{appearance:none;width:100%;height:4px;margin:15px 0 9px;background:linear-gradient(90deg,var(--cyan),#765b2a);border-radius:9px;outline:none;cursor:pointer}
input[type=range]::-webkit-slider-thumb{appearance:none;width:17px;height:17px;border-radius:50%;background:var(--cyan-light);border:3px solid #17140e;box-shadow:0 0 0 1px var(--cyan),0 0 18px rgba(34,211,238,.45)}
input[type=range]::-moz-range-thumb{width:12px;height:12px;border-radius:50%;background:var(--cyan-light);border:3px solid #17140e;box-shadow:0 0 0 1px var(--cyan)}
.range-limits{display:flex;justify-content:space-between;color:#716e65;font-size:9px}
.presets{display:flex;flex-wrap:wrap;gap:8px;margin:18px 0 17px}
.preset{padding:8px 11px;border:0;border-bottom:1px solid rgba(255,255,255,.2);background:rgba(255,255,255,.045);color:#bcb7aa;font-size:9px;font-weight:800;cursor:pointer;transition:.2s}
.preset:hover,.preset.active{color:#17130a;background:var(--cyan);border-color:var(--cyan);transform:translateY(-2px)}
.price-row{display:flex;align-items:center;justify-content:space-between;gap:15px;padding:15px 0;border-top:1px solid rgba(255,255,255,.13);border-bottom:1px solid rgba(255,255,255,.13)}
.price-label{color:#aaa69b;font-size:10px;text-transform:uppercase;letter-spacing:1px}
.price-stack{display:flex;align-items:center;gap:9px;flex-wrap:wrap;justify-content:flex-end}
.old-price{color:#777267;font:700 17px 'Barlow Condensed';text-decoration:line-through}.new-price{color:var(--cyan-light);font:900 34px 'Barlow Condensed';font-variant-numeric:tabular-nums}
.discount{color:#8de5ad;font-size:8px;font-weight:900;letter-spacing:1px}.discount-info{display:none;color:#8de5ad;font-size:9px;margin:10px 0}.discount-info.visible{display:block}
.buy-button{position:relative;display:flex;align-items:center;justify-content:space-between;width:100%;margin-top:17px;padding:16px 18px;border:0;background:var(--cyan);color:#17130a;font-size:10px;font-weight:900;letter-spacing:1.6px;cursor:pointer;overflow:hidden;transition:background .2s,transform .2s}
.buy-button:before{content:"";position:absolute;top:-80%;left:-30%;width:20%;height:260%;background:rgba(255,255,255,.42);transform:rotate(25deg);transition:left .6s}
.buy-button:hover{background:#67e8f9;transform:translateY(-2px)}.buy-button:hover:before{left:120%}
.buy-button span:last-child{font-size:18px}
.helper{margin:12px 0 0;color:#888579;font-size:9px;line-height:1.7}
.cash-note{color:#a7c7a8}
.benefits{display:grid;grid-template-columns:1fr 1fr;gap:17px;margin-top:25px}
.benefit{display:flex;gap:10px;align-items:flex-start}.benefit-icon{color:var(--cyan);font-size:18px}.benefit b{display:block;font-size:10px}.benefit small{display:block;color:#918d82;font-size:9px;line-height:1.6;margin-top:4px}
.rain-layer{position:absolute;inset:0;z-index:8;overflow:hidden;pointer-events:none}
.cash-drop{position:absolute;top:-50px;left:var(--x);width:35px;height:17px;border:1px solid rgba(242,218,148,.8);background:linear-gradient(135deg,#b7f4ff,#22a9c8);color:#06475a;display:grid;place-items:center;font:900 8px Arial;box-shadow:0 4px 9px rgba(0,0,0,.25);opacity:0;transform:rotate(var(--rot))}
.rain-layer.active .cash-drop{animation:fall var(--speed,2.5s) linear var(--delay,0s) infinite}
.rain-flash{position:absolute;z-index:7;right:13%;bottom:8%;width:300px;height:150px;pointer-events:none;background:radial-gradient(ellipse,rgba(34,211,238,.16),transparent 70%);opacity:0;transition:opacity .3s}
.rain-flash.on{opacity:1}
.footnote{position:relative;z-index:10;margin:28px 0 0;color:#69675f;font-size:9px;text-align:left}
@keyframes fall{0%{opacity:0;transform:translate3d(0,-20px,0) rotate(var(--rot))}10%{opacity:.95}85%{opacity:.9}100%{opacity:0;transform:translate3d(-55px,760px,0) rotate(430deg)}}
@keyframes characterEnter{from{opacity:0;transform:translateX(55px) scale(1.025)}to{opacity:1;transform:translateX(0) scale(1)}}
@keyframes speechIn{from{opacity:0;transform:translateY(12px) scale(.94)}to{opacity:1;transform:translateY(0) scale(1)}}
@keyframes panelIn{from{opacity:0;transform:translateY(8px)}to{opacity:1;transform:translateY(0)}}
@media(max-width:900px){.stage{min-height:740px}.artwork-main{right:-12%;height:83%;width:78%;opacity:.82}.artwork-ghost{display:none}.hero-copy{width:68%;padding-top:35px}.speech{right:20%;top:37%;width:260px}.shop-layout{width:min(560px,80%);margin-top:15px}.stage:before{background:linear-gradient(90deg,rgba(8,11,14,.98),rgba(8,11,14,.8) 52%,rgba(8,11,14,.2))}}
@media(max-width:600px){.page{width:92%;padding-top:14px}.topbar{height:62px;padding:9px 4%}.brand-logo{height:38px;max-width:46vw}.back{padding:9px 10px;font-size:8px;letter-spacing:.8px}.brand{font-size:17px}.stage{min-height:890px;margin-top:0}.hero-copy{width:100%;padding:38px 0 20px}.hero-title{font-size:65px}.hero-sub{max-width:300px;font-size:11px}.artwork-main{height:57%;width:115%;right:-23%;bottom:0;opacity:.62;object-position:right bottom}.speech{top:67%;right:3%;width:215px;padding:12px 15px 16px}.speech strong{font-size:18px}.shop-layout{width:100%;margin-top:245px}.tabs{gap:20px;margin-bottom:18px}.tab{font-size:15px}.panel-heading h2{font-size:25px}.amount-line strong{font-size:52px}.benefits{grid-template-columns:1fr;gap:12px}.rain-flash{right:0}.footnote{text-align:center}}
@media(max-width:380px){.brand-logo{height:32px}.back{font-size:7px;padding:8px}.stage{min-height:920px}.hero-title{font-size:57px}.shop-layout{margin-top:245px}.tabs{gap:13px}.tab{font-size:14px}.speech{top:66%;width:195px}}
/* Ajustes de leitura e empilhamento para telas pequenas */
@media(max-width:600px){
 .page{width:min(100% - 24px,520px);padding:10px 0 28px}
 .stage{min-height:0;margin-top:0;border-radius:10px;padding-bottom:22px;overflow:hidden}
 .topbar{height:58px;padding:8px 12px}
 .brand-logo{height:34px;max-width:48vw}
 .back{padding:9px 10px;font-size:8px;white-space:nowrap}
 .hero-copy{width:100%;padding:30px 16px 0}
 .hero-title{font-size:clamp(54px,15vw,68px);line-height:.82;max-width:100%}
 .hero-sub{max-width:290px;margin:16px 0 0;font-size:11px;line-height:1.65}
 .artwork-main{top:168px;bottom:auto;right:-12%;width:88%;height:270px;opacity:.24;object-fit:contain;object-position:right top}
 .speech{top:190px;right:12px;width:min(205px,58%);padding:11px 13px 14px;border-radius:14px}
 .speech strong{font-size:17px;line-height:1.08}
 .speech small{font-size:7px;letter-spacing:1.3px}
 .shop-layout{width:100%;margin-top:170px}
 .tabs{display:flex;justify-content:space-between;gap:8px;margin:0 0 17px}
 .tab{font-size:clamp(13px,3.8vw,16px);padding-bottom:11px;letter-spacing:.5px}
 .panel-heading{align-items:flex-start;gap:8px;flex-wrap:wrap}
 .panel-heading h2{font-size:25px}
 .panel-heading p{font-size:10px}
 .live-tag{font-size:7px;margin-top:5px}
 .amount-line{gap:9px;margin-top:15px}
 .amount-line strong{font-size:clamp(45px,13vw,58px)}
 .money-gif{width:32px;height:32px}
 .range-head{margin-top:17px;font-size:9px}
 .presets{display:grid;grid-template-columns:repeat(3,minmax(0,1fr));gap:7px;margin:15px 0}
 .preset{min-height:36px;padding:8px 5px;font-size:8px;text-align:center}
 .price-row{align-items:center;padding:13px 0}
 .price-label{font-size:9px}
 .new-price{font-size:30px}
 .buy-button{min-height:50px;padding:14px 13px;font-size:9px;letter-spacing:1px}
 .helper{font-size:9px;line-height:1.6}
 .benefits{grid-template-columns:1fr;gap:13px}
 .footnote{margin:16px 8px 0;font-size:8px;line-height:1.6}
 .rain-flash{width:180px;height:100px;right:0;bottom:3%}
}
@media(max-width:380px){
 .page{width:calc(100% - 18px)}
 .hero-copy{padding-left:13px;padding-right:13px}
 .hero-title{font-size:54px}
 .hero-sub{max-width:255px}
 .shop-layout{margin-top:155px}
 .speech{top:184px;right:8px;width:190px}
 .tabs{gap:5px}
 .tab{font-size:12px}
 .panel-heading h2{font-size:23px}
 .preset{font-size:7px}
 .price-label{max-width:85px;line-height:1.4}
}
@media(prefers-reduced-motion:reduce){*,*:before,*:after{scroll-behavior:auto!important;animation-duration:.01ms!important;animation-iteration-count:1!important;transition-duration:.01ms!important}.rain-layer.active .cash-drop{display:none}}

/* No celular, ocultar apenas o balão de fala; desktop permanece igual. */
@media(max-width:600px){.speech{display:none!important}}
</style>
</head>
<body>
<main class="page">
<section class="stage" aria-label="Loja Virtual Boost">
<header class="topbar"><a href="/site/dashboard.php" aria-label="Voltar ao painel"><img class="brand-logo" src="/site/artwork/logo.png" alt="Virtual Boost"></a><a class="back" href="/site/dashboard.php">← VOLTAR AO PAINEL</a></header>
<img class="artwork-ghost" src="/site/artwork/loja2.png" alt="" aria-hidden="true" onerror="this.style.display='none'">
<img class="artwork-main" src="/site/artwork/loja3.png" alt="Personagem da arte da loja Virtual Boost" fetchpriority="high">
<div class="speech" aria-live="polite"><small>Mensagem do parceiro · Virtual Boost</small><strong id="speechLine">E aí, irmão? <em>Quanto vai querer?</em></strong></div>
<div class="hero-copy">
<div class="eyebrow">Sua cidade. Suas escolhas.</div>
<h1 class="hero-title">FAÇA SEU <span>MOVIMENTO.</span></h1>
<p class="hero-sub">Escolha suas Coins ou coloque mais dinheiro no bolso do seu personagem. Você decide o tamanho do corre.</p>
<div class="shop-layout">
<nav class="tabs" aria-label="Categorias da loja">
<button class="tab active" type="button" data-category="coins" aria-selected="true">COINS</button>
<button class="tab" type="button" data-category="dinheiro" aria-selected="false">DINHEIRO</button>
<button class="tab" type="button" data-category="beneficios" aria-selected="false">BENEFÍCIOS</button>
</nav>
<section class="panel" id="category-coins">
<div class="panel-heading"><div><h2>Quanto vai querer?</h2><p>Escolhe o pacote. O valor atualiza na hora.</p></div><span class="live-tag">● LOJA ONLINE</span></div>
<div class="amount-line"><div><strong id="coinAmount">5.000</strong><small>COINS</small></div><img class="money-gif" src="/site/money.gif" alt="" aria-hidden="true" onerror="this.style.display='none'"></div>
<div class="range-head"><span>Arraste para escolher</span><b>5.000 — 250.000</b></div>
<input id="coinRange" type="range" min="<?= $coinsMin ?>" max="<?= $coinsMax ?>" step="<?= $coinsStep ?>" value="<?= $coinsMin ?>" data-discount-start="<?= $coinsDiscountStart ?>" data-discount-rate="<?= $coinsDiscount ?>">
<div class="range-limits"><span>5.000</span><span>250.000</span></div>
<div class="presets" aria-label="Quantidades rápidas"><button class="preset" type="button" data-coins="50000">50 MIL</button><button class="preset" type="button" data-coins="100000">100 MIL</button><button class="preset" type="button" data-coins="150000">150 MIL</button><button class="preset" type="button" data-coins="200000">200 MIL</button><button class="preset" type="button" data-coins="250000">250 MIL</button></div>
<div class="price-row"><span class="price-label">Total da compra</span><div class="price-stack"><del class="old-price" id="coinOldPrice" hidden></del><strong class="new-price" id="coinPrice">R$ 2,00</strong><span class="discount" id="coinDiscount" hidden>−10% OFF</span></div></div>
<div class="discount-info" id="discountInfo" aria-live="polite">Você economiza <b id="coinSavings">R$ 0,00</b> neste pacote.</div>
<form method="post" action="criar_pagamento.php">
<input type="hidden" name="csrf" value="<?= hLoja($_SESSION['loja_csrf']) ?>">
<input type="hidden" name="pacote" id="coinPackage" value="<?= $coinsMin ?>">
<button class="buy-button" type="submit"><span>FECHAR MEU PACOTE</span><span>↗</span></button>
</form>
<p class="helper">Preço base: R$ 2,00 a cada 5.000 Coins. A partir de 50.000 Coins, desconto automático de 10%.</p>
</section>
<section class="panel" id="category-dinheiro" hidden>
<div class="panel-heading"><div><h2>Mais dinheiro no bolso.</h2><p>Escolha quanto quer adicionar ao banco do personagem.</p></div><span class="live-tag">● ENTREGA AUTOMÁTICA</span></div>
<div class="amount-line"><div><strong id="cashAmount">10.000</strong><small>DINHEIRO NO JOGO</small></div><img class="money-gif" src="/money.gif" alt="" aria-hidden="true" onerror="this.style.display='none'"></div>
<div class="range-head"><span>Arraste para escolher</span><b>10.000 — 5.000.000</b></div>
<input id="cashRange" type="range" min="10000" max="5000000" step="10000" value="10000" data-discount-start="5000000" data-discount-rate="0.10">
<div class="range-limits"><span>10.000</span><span>5.000.000</span></div>
<div class="presets" aria-label="Quantidades rápidas"><button class="preset" type="button" data-cash="500000">500 MIL</button><button class="preset" type="button" data-cash="1000000">1 MILHÃO</button><button class="preset" type="button" data-cash="2000000">2 MILHÕES</button><button class="preset" type="button" data-cash="3000000">3 MILHÕES</button><button class="preset" type="button" data-cash="4000000">4 MILHÕES</button><button class="preset" type="button" data-cash="5000000">5 MILHÕES</button></div>
<div class="price-row"><span class="price-label">Total da compra</span><div class="price-stack"><del class="old-price" id="cashOldPrice" hidden></del><strong class="new-price" id="cashPrice">R$ 0,20</strong><span class="discount" id="cashDiscount" hidden>−10% OFF</span></div></div>
<div class="discount-info" id="cashDiscountInfo" aria-live="polite">Você economiza <b id="cashSavings">R$ 0,00</b> nesta compra.</div>
<form method="post" action="criar_pagamento.php">
<input type="hidden" name="csrf" value="<?= hLoja($_SESSION['loja_csrf']) ?>">
<input type="hidden" name="tipo" value="dinheiro">
<input type="hidden" name="dinheiro" id="cashPackage" value="10000">
<button class="buy-button" type="submit"><span>QUERO ESSE DINHEIRO</span><span>↗</span></button>
</form>
<p class="helper cash-note">Cada 1 milhão custa R$ 20,00. Escolha até 5 milhões (R$ 100,00). Após a aprovação do Mercado Pago, o valor será adicionado ao Banco automaticamente. Seu dinheiro em mãos não será alterado.</p>
</section>
<section class="panel" id="category-beneficios" hidden>
<div class="panel-heading"><div><h2>Você fortalece a cidade.</h2><p>Seu apoio ajuda a manter o Virtual Boost evoluindo.</p></div></div>
<div class="benefits">
<div class="benefit"><span class="benefit-icon">✦</span><div><b>Acesso ao Menu VIP</b><small>Desbloqueie opções especiais dentro do jogo.</small></div></div>
<div class="benefit"><span class="benefit-icon">◈</span><div><b>Itens e acessórios</b><small>Personalize seu personagem com opções diferenciadas.</small></div></div>
<div class="benefit"><span class="benefit-icon">⌁</span><div><b>Mais possibilidades</b><small>Explore itens e veículos disponíveis no Menu VIP.</small></div></div>
<div class="benefit"><span class="benefit-icon">★</span><div><b>Ajude o projeto</b><small>Seu apoio contribui para novas atualizações e melhorias.</small></div></div>
</div>
</section>
</div>
<div class="rain-flash" id="rainFlash"></div>
<div class="rain-layer" id="rainLayer" aria-hidden="true">
<span class="cash-drop" style="--x:4%;--rot:-17deg;--delay:-.2s">＄</span><span class="cash-drop" style="--x:18%;--rot:12deg;--delay:-1.4s">VB</span><span class="cash-drop" style="--x:34%;--rot:-8deg;--delay:-.8s">＄</span><span class="cash-drop" style="--x:49%;--rot:21deg;--delay:-2.1s">VB</span><span class="cash-drop" style="--x:65%;--rot:-13deg;--delay:-.5s">＄</span><span class="cash-drop" style="--x:79%;--rot:17deg;--delay:-1.8s">VB</span><span class="cash-drop" style="--x:92%;--rot:-20deg;--delay:-1.1s">＄</span>
</div>
</section>
<p class="footnote">Pagamento processado com segurança pelo Mercado Pago. A entrega ocorre após a confirmação do pagamento.</p>
</main>
<script>
(function(){
 const tabs=document.querySelectorAll('.tab'),panels=document.querySelectorAll('.panel');
 const speech=document.getElementById('speechLine');
 tabs.forEach(tab=>tab.addEventListener('click',()=>{
  const selected=tab.dataset.category;
  tabs.forEach(item=>{const active=item===tab;item.classList.toggle('active',active);item.setAttribute('aria-selected',active?'true':'false')});
  panels.forEach(panel=>panel.hidden=panel.id!=='category-'+selected);
  if(selected==='dinheiro')animateMoney(Number(document.getElementById('cashRange').value),'dinheiro');else if(selected==='coins')animateMoney(Number(document.getElementById('coinRange').value),'coins');
  if(speech)speech.innerHTML=selected==='dinheiro'?'E aí, irmão? <em>Vai querer quanto no bolso?</em>':selected==='beneficios'?'Boa escolha. <em>Fortalece a cidade com a gente!</em>':'E aí, irmão? <em>Quanto vai querer?</em>';
 }));
 const formatBRL=value=>value.toLocaleString('pt-BR',{style:'currency',currency:'BRL'});
 const formatNumber=value=>Number(value).toLocaleString('pt-BR');
 function setupRange(config){
  const range=document.getElementById(config.id);if(!range)return;
  const amount=document.getElementById(config.amount),price=document.getElementById(config.price),old=document.getElementById(config.old),badge=document.getElementById(config.badge),info=document.getElementById(config.info),savings=document.getElementById(config.savings),hidden=document.getElementById(config.hidden),presets=document.querySelectorAll(config.presets);
  const update=()=>{
   const value=Number(range.value),original=value/config.divisor*config.rate;
   const start=Number(range.dataset.discountStart||50000),discount=Number(range.dataset.discountRate||.1);
   const discounted=config.discountMode==='gt'?value>start:value>=start;
   const finalPrice=discounted?original*(1-discount):original;
   amount.textContent=formatNumber(value);price.textContent=formatBRL(finalPrice);hidden.value=String(value);
   old.hidden=!discounted;badge.hidden=!discounted;info.classList.toggle('visible',discounted);
   if(discounted){old.textContent=formatBRL(original);savings.textContent=formatBRL(original-finalPrice)}
   presets.forEach(button=>{const active=Number(button.dataset[config.dataKey])===value;button.classList.toggle('active',active);button.setAttribute('aria-pressed',active?'true':'false')});
   animateMoney(value,config.id==='coinRange'?'coins':'dinheiro');
  };
  range.addEventListener('input',update);
  presets.forEach(button=>button.addEventListener('click',()=>{range.value=button.dataset[config.dataKey];update()}));
  update();
 }
 const rain=document.getElementById('rainLayer'),flash=document.getElementById('rainFlash');
 function animateMoney(value,category){
  const min=category==='coins'?5000:10000,max=category==='coins'?250000:5000000;
  const level=Math.max(0,Math.min(1,(value-min)/(max-min)));
  if(rain){rain.classList.toggle('active',level>.01);rain.style.setProperty('--speed',(3.2-level*1.8).toFixed(2)+'s')}
  if(flash){flash.classList.toggle('on',level>.35)}
  if(speech){
   if(category==='dinheiro'){
    speech.innerHTML=level<.2?'Vamos colocar uma grana no bolso? <em>Escolhe o valor!</em>':level<.55?'Aí sim! <em>O bolso tá ficando cheio.</em>':level<.85?'Tá ficando rico, patrão! <em>Olha essa chuva!</em>':'Agora é dinheiro de verdade! <em>Vai cair nota!</em>';
    return;
   }
   speech.innerHTML=level<.2?'Só isso, irmão? <em>Ou vai investir mais?</em>':level<.55?'Aí sim! <em>Tá começando a ficar bom.</em>':level<.85?'Agora você tá falando minha língua! <em>Olha essa grana.</em>':'Caramba, patrão! <em>Hoje você veio pesado!</em>';
  }
 }
 setupRange({id:'coinRange',amount:'coinAmount',price:'coinPrice',old:'coinOldPrice',badge:'coinDiscount',info:'discountInfo',savings:'coinSavings',hidden:'coinPackage',presets:'[data-coins]',dataKey:'coins',divisor:5000,rate:2,discountMode:'gte'});
 setupRange({id:'cashRange',amount:'cashAmount',price:'cashPrice',old:'cashOldPrice',badge:'cashDiscount',info:'cashDiscountInfo',savings:'cashSavings',hidden:'cashPackage',presets:'[data-cash]',dataKey:'cash',divisor:10000,rate:0.2,discountMode:'gt'});
 // Bloqueio apenas como dissuasão de atalhos comuns de inspeção.
 // Não substitui validação/autorização no servidor: o código do navegador continua acessível.
 document.addEventListener('contextmenu',event=>event.preventDefault());
 document.addEventListener('keydown',event=>{
  const key=(event.key||'').toLowerCase();
  const blocked=key==='f12'||(event.ctrlKey&&event.shiftKey&&['i','j','c'].includes(key))||(event.ctrlKey&&['u','s'].includes(key));
  if(blocked){event.preventDefault();event.stopPropagation();return false;}
 },true);
})();
</script>
</body>
</html>
