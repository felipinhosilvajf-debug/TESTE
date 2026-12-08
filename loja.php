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
<meta charset="UTF-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<meta name="theme-color" content="#07131d">
<link rel="icon" type="image/x-icon" href="../img/ico.ico">
<title>Apoie o projeto · Virtual Boost RP</title>
<link href="https://fonts.googleapis.com/css2?family=Barlow+Condensed:wght@700;800;900&family=Inter:wght@400;600;700;800&display=swap" rel="stylesheet">
<style>
*{box-sizing:border-box}
body{margin:0;min-height:100vh;background:radial-gradient(ellipse at 12% 12%,rgba(92,54,190,.19),transparent 34%),radial-gradient(circle at 88% 28%,rgba(27,205,235,.13),transparent 32%),#07111d;color:#edf8fb;font-family:Inter,Arial,sans-serif}
.wrap{width:min(1120px,92%);margin:auto;padding:36px 0 76px;position:relative;z-index:1}
.back{color:#8af4ff;text-decoration:none;font-size:11px;font-weight:800;letter-spacing:.8px;transition:.25s}.back:hover{color:#fff;text-shadow:0 0 14px #28d9ef}
.head{text-align:center;margin:30px 0 27px}.tag{color:#8af4ff;font-size:10px;font-weight:800;letter-spacing:3px}.head h1{font:900 clamp(44px,8vw,72px)/.95 'Barlow Condensed';margin:10px 0;text-transform:uppercase;background:linear-gradient(90deg,#fff 15%,#a78bfa 48%,#48eaff 85%);-webkit-background-clip:text;background-clip:text;color:transparent;filter:drop-shadow(0 0 22px rgba(73,192,255,.18))}.head p{color:#a0b6c2;font-size:13px;line-height:1.8;margin:0}
.shop-shell{position:relative;padding:22px;border:1px solid rgba(115,151,221,.24);border-radius:18px;background:linear-gradient(145deg,rgba(13,26,46,.94),rgba(8,19,32,.96));box-shadow:0 25px 80px rgba(0,0,0,.36),inset 0 1px rgba(255,255,255,.05);overflow:hidden}
.shop-shell:before{content:"";position:absolute;inset:0;pointer-events:none;background:linear-gradient(120deg,rgba(119,75,220,.08),transparent 35%,rgba(31,207,235,.07));}
.shop-intro{position:relative;display:flex;justify-content:space-between;align-items:center;gap:12px;margin:0 0 17px}.shop-intro strong{font:800 22px 'Barlow Condensed';letter-spacing:.8px;text-transform:uppercase}.shop-intro span{font-size:9px;letter-spacing:1.5px;color:#8ca8b8}
.categories{position:relative;display:grid;grid-template-columns:repeat(3,minmax(0,1fr));gap:10px;margin-bottom:20px}
.category-tab{position:relative;overflow:hidden;min-height:68px;padding:13px 12px;border:1px solid rgba(125,153,190,.2);border-radius:10px;background:linear-gradient(140deg,rgba(31,42,67,.9),rgba(13,25,42,.95));color:#9db2c4;text-align:left;cursor:pointer;transition:transform .25s,border-color .25s,box-shadow .25s}
.category-tab:hover{transform:translateY(-3px);border-color:rgba(116,115,255,.6);color:#fff}
.category-tab.active{border-color:rgba(87,218,245,.75);background:linear-gradient(115deg,rgba(95,52,173,.48),rgba(13,112,145,.32));color:#fff;box-shadow:0 0 22px rgba(57,192,231,.12),inset 0 0 20px rgba(104,89,220,.12)}
.category-tab b{display:block;font:800 18px 'Barlow Condensed';letter-spacing:.5px}.category-tab small{display:block;margin-top:4px;font-size:8px;letter-spacing:1.2px;color:#8fa9bc}
.category-content{position:relative;animation:panelIn .45s ease both}.category-title{display:flex;align-items:center;gap:10px;margin:0 0 14px}.category-title h2{margin:0;font:800 25px 'Barlow Condensed';text-transform:uppercase}.category-title p{margin:3px 0 0;color:#8da8b8;font-size:10px}
.grid{display:grid;grid-template-columns:repeat(auto-fit,minmax(190px,1fr));gap:16px;padding:8px 3px 13px;perspective:1000px}
.pack{position:relative;isolation:isolate;overflow:hidden;padding:23px 19px 19px;border:1px solid rgba(104,204,235,.28);border-radius:13px;text-align:center;background:linear-gradient(155deg,rgba(16,36,58,.9),rgba(8,21,36,.96)),url('/img/back.png') center/cover;box-shadow:0 15px 35px rgba(0,0,0,.26),inset 0 0 35px rgba(60,177,220,.06);transform-style:preserve-3d;animation:cardFloat 5s ease-in-out infinite;transition:transform .35s,border-color .35s,box-shadow .35s}
.pack:before{content:"";position:absolute;inset:0;z-index:-1;background:linear-gradient(145deg,rgba(8,17,31,.68),rgba(10,31,49,.84)),radial-gradient(circle at 50% 0,rgba(63,205,239,.23),transparent 65%)}
.pack:after{content:"";position:absolute;top:-80%;left:-55%;width:55%;height:260%;transform:rotate(25deg);background:linear-gradient(90deg,transparent,rgba(255,255,255,.12),transparent);animation:cardShine 6s ease-in-out infinite;pointer-events:none}
.pack:nth-child(2){animation-delay:-1s}.pack:nth-child(3){animation-delay:-2s}.pack:nth-child(4){animation-delay:-3s}
.pack:hover{transform:translateY(-9px) rotateX(4deg) rotateY(-3deg) scale(1.025);border-color:rgba(83,224,255,.8);box-shadow:0 22px 45px rgba(0,0,0,.4),0 0 25px rgba(44,195,236,.16)}
.pack strong{position:relative;display:block;font:900 38px 'Barlow Condensed';color:#8cefff;text-shadow:0 0 18px rgba(52,209,239,.3)}
.pack small{position:relative;color:#a9c1d0;font-size:9px;font-weight:800;letter-spacing:2px}
.price{position:relative;font:800 27px 'Barlow Condensed';margin:13px 0 16px;color:#fff}
.pack button{position:relative;width:100%;padding:13px;border:1px solid rgba(180,159,255,.4);border-radius:7px;background:linear-gradient(105deg,#713bd0,#397de5 55%,#20c8df);color:#fff;font-weight:900;letter-spacing:.7px;cursor:pointer;box-shadow:0 5px 18px rgba(83,82,219,.25);transition:.25s}
.pack button:hover{filter:brightness(1.2);box-shadow:0 0 23px rgba(49,199,237,.42);transform:translateY(-2px)}
.note{text-align:center;color:#819aaa;font-size:10px;line-height:1.7;margin:20px 0 0}.pack form{margin:0}
/* Coins showcase */
.coin-showcase{position:relative;display:grid;grid-template-columns:minmax(0,1fr) 210px;align-items:center;gap:8px;min-height:205px;margin:-5px 0 22px;padding:15px 18px;overflow:hidden;border:1px solid rgba(96,213,239,.22);border-radius:12px;background:radial-gradient(ellipse at 78% 55%,rgba(28,177,204,.18),transparent 45%),linear-gradient(115deg,rgba(17,35,57,.9),rgba(8,20,35,.94))}
.coin-showcase-copy{position:relative;z-index:2;text-align:left}.coin-showcase-kicker{color:#70e5f5;font-size:8px;font-weight:900;letter-spacing:2.4px}.coin-showcase-copy strong{display:block;margin:7px 0 5px;font:900 clamp(23px,4vw,34px)/.98 'Barlow Condensed';color:#fff;text-transform:uppercase}.coin-showcase-copy p{max-width:260px;margin:0;color:#91adbf;font-size:10px;line-height:1.6}.coin-showcase-copy b{color:#8cefff}.coin-art{position:relative;z-index:1;width:100%;max-width:220px;height:170px;justify-self:end;overflow:visible}.coin-art svg{width:100%;height:100%;overflow:visible;filter:drop-shadow(0 10px 14px rgba(0,0,0,.28))}.coin-bill{position:absolute;z-index:3;top:-24px;left:var(--x);width:23px;height:12px;border:1px solid rgba(175,255,203,.85);border-radius:2px;background:linear-gradient(135deg,#a9f2b5,#4cbf80);color:#12653e;font:900 7px/10px Arial;text-align:center;opacity:0;transform:rotate(var(--r));pointer-events:none}.coin-showcase.is-active .coin-bill{animation:coinRain var(--duration,1.7s) linear var(--delay,0s) infinite}.coin-showcase[data-level="0"] .coin-bill{animation-play-state:paused}.coin-bag-glow{filter:drop-shadow(0 0 7px rgba(73,231,168,.3))}.coin-showcase-foot{position:absolute;right:15px;bottom:9px;color:rgba(138,244,255,.65);font-size:7px;font-weight:900;letter-spacing:1.4px}
@keyframes coinRain{0%{opacity:0;transform:translate3d(0,-8px,0) rotate(var(--r))}12%{opacity:.95}78%{opacity:.95}100%{opacity:0;transform:translate3d(-24px,190px,0) rotate(150deg)}}
@media(max-width:520px){.coin-showcase{grid-template-columns:1fr 135px;min-height:175px;padding:13px 12px}.coin-art{height:140px}.coin-showcase-copy strong{font-size:24px}.coin-showcase-copy p{font-size:9px}}
@media(prefers-reduced-motion:reduce){.coin-showcase .coin-bill{animation:none!important;opacity:.3}.coin-showcase svg{filter:none}}
.coin-selector{max-width:560px;margin:8px auto 13px;padding:26px;border:1px solid rgba(104,204,235,.28);border-radius:13px;background:linear-gradient(155deg,rgba(16,36,58,.9),rgba(8,21,36,.96));box-shadow:0 15px 35px rgba(0,0,0,.26),inset 0 0 35px rgba(60,177,220,.06)}
.coin-total{text-align:center;margin-bottom:24px}.coin-total strong{display:block;font:900 clamp(42px,8vw,58px)/1 'Barlow Condensed';color:#8cefff;text-shadow:0 0 18px rgba(52,209,239,.3)}.coin-total span{display:block;margin-top:7px;color:#a9c1d0;font-size:10px;font-weight:800;letter-spacing:2px}
.range-label,.coin-price{display:flex;justify-content:space-between;align-items:center;gap:12px;color:#a9c1d0;font-size:11px}.range-label strong{color:#8cefff;font-size:10px;letter-spacing:.5px}
.coin-range{display:block;width:100%;margin:22px 0 8px;accent-color:#35cce8;cursor:pointer}
.range-limits{display:flex;justify-content:space-between;color:#819aaa;font-size:10px}
.coin-price{margin:20px 0 15px;padding:15px 0;border-top:1px solid rgba(125,153,190,.2);border-bottom:1px solid rgba(125,153,190,.2)}.coin-price strong{font:800 30px 'Barlow Condensed';color:#fff}.price-values{display:flex;align-items:flex-end;gap:10px;flex-wrap:wrap;justify-content:flex-end}.old-price{color:#8096a8;font:700 17px 'Barlow Condensed';text-decoration:line-through;text-decoration-color:#ff718c;text-decoration-thickness:2px;animation:priceStrike .45s ease both}.new-price{color:#8cefff!important;text-shadow:0 0 14px rgba(52,209,239,.25)}.discount-badge{display:inline-flex;align-items:center;padding:6px 9px;border:1px solid rgba(77,225,170,.35);border-radius:30px;background:rgba(35,190,135,.12);color:#71edbd;font-size:9px;font-weight:900;letter-spacing:.6px;animation:discountPop .35s ease both}.discount-info{display:none;margin:-5px 0 16px;padding:10px 12px;border:1px solid rgba(77,225,170,.2);border-radius:8px;background:rgba(35,190,135,.07);color:#a8c9c0;font-size:10px;line-height:1.6}.discount-info.visible{display:block;animation:panelIn .25s ease both}.coin-presets{display:grid;grid-template-columns:repeat(5,1fr);gap:7px;margin:15px 0 5px}.coin-preset{padding:9px 4px;border:1px solid rgba(125,153,190,.22);border-radius:7px;background:rgba(25,43,65,.7);color:#a9c1d0;font-size:10px;font-weight:800;cursor:pointer;transition:.2s}.coin-preset:hover,.coin-preset.active{border-color:#48d8ef;background:rgba(38,174,205,.15);color:#fff;transform:translateY(-2px)}.coin-benefit{display:flex;align-items:center;gap:9px;margin:17px 0 0;padding:11px 12px;border-radius:8px;background:rgba(72,216,239,.07);color:#9eb9c8;font-size:10px;line-height:1.5}.coin-benefit b{color:#8cefff}.coin-benefit-icon{font-size:18px}@keyframes priceStrike{from{opacity:0;transform:translateY(5px);clip-path:inset(0 100% 0 0)}to{opacity:1;transform:translateY(0);clip-path:inset(0 0 0 0)}}@keyframes discountPop{0%{opacity:0;transform:scale(.8)}70%{transform:scale(1.08)}100%{opacity:1;transform:scale(1)}}
.coin-selector form{margin:0}.coin-selector button{width:100%;padding:14px;border:1px solid rgba(180,159,255,.4);border-radius:7px;background:linear-gradient(105deg,#713bd0,#397de5 55%,#20c8df);color:#fff;font-weight:900;letter-spacing:.7px;cursor:pointer;box-shadow:0 5px 18px rgba(83,82,219,.25);transition:.25s}.coin-selector button:hover{filter:brightness(1.2);box-shadow:0 0 23px rgba(49,199,237,.42);transform:translateY(-2px)}
.coin-rate{text-align:center;margin:14px 0 0;color:#819aaa;font-size:10px}
@media(max-width:650px){.coin-selector{padding:21px 16px}}
/* Card exclusivo de benefícios: reflexo, brilho e partículas ficam contidos nele. */
.support-card{position:relative;isolation:isolate;overflow:hidden;min-height:390px;border:1px solid rgba(87,220,245,.42);border-radius:16px;background:radial-gradient(ellipse at 50% -15%,rgba(43,194,231,.2),transparent 55%),linear-gradient(145deg,rgba(15,34,55,.98),rgba(7,17,31,.99));box-shadow:0 22px 55px rgba(0,0,0,.34),inset 0 1px rgba(255,255,255,.08);animation:supportEntrance .7s cubic-bezier(.2,.8,.2,1) both}
.support-card:before{content:"";position:absolute;inset:-40%;z-index:0;pointer-events:none;background:linear-gradient(112deg,transparent 38%,rgba(255,255,255,.025) 45%,rgba(112,238,255,.17) 49%,rgba(255,255,255,.06) 52%,transparent 60%);transform:translateX(-70%) rotate(8deg);animation:supportReflection 7s ease-in-out infinite}
.support-card-glow{position:absolute;inset:0;z-index:0;pointer-events:none;background:radial-gradient(circle at 50% 0,rgba(54,215,244,.13),transparent 55%),radial-gradient(circle at 0 100%,rgba(105,74,219,.12),transparent 42%)}
.support-particles{position:absolute;inset:0;width:100%;height:100%;z-index:1;pointer-events:none;opacity:.8}
.support-card-content{position:relative;z-index:2;max-width:760px;margin:auto;padding:34px 38px 25px;text-align:center}
.support-kicker{color:#7feaff;font-size:9px;font-weight:900;letter-spacing:3px}
.support-emblem{display:grid;place-items:center;width:58px;height:58px;margin:15px auto 13px;border:1px solid rgba(114,232,255,.5);border-radius:18px;background:linear-gradient(145deg,rgba(58,195,224,.18),rgba(107,77,211,.16));color:#a2f4ff;font-size:28px;text-shadow:0 0 20px rgba(85,225,255,.75);box-shadow:0 0 30px rgba(45,194,229,.16),inset 0 0 18px rgba(255,255,255,.06);transform:rotate(45deg);animation:emblemPulse 3.2s ease-in-out infinite}
.support-card h3{margin:0;color:#f4fcff;font:900 clamp(27px,5vw,39px)/1.05 'Barlow Condensed';text-transform:uppercase;letter-spacing:.4px;text-shadow:0 0 24px rgba(83,218,245,.16)}
.support-lead{max-width:620px;margin:13px auto 0;color:#a9c1d0;font-size:12px;line-height:1.85}.support-lead b{color:#8cefff}
.support-divider{height:1px;margin:25px 0;background:linear-gradient(90deg,transparent,rgba(103,219,243,.45),transparent)}
.support-benefits{display:grid;grid-template-columns:repeat(2,minmax(0,1fr));gap:11px;text-align:left}
.support-benefit{display:flex;align-items:flex-start;gap:12px;min-height:75px;padding:14px;border:1px solid rgba(125,190,212,.13);border-radius:10px;background:rgba(9,25,42,.66);transition:transform .25s,border-color .25s,background .25s}
.support-benefit:hover{transform:translateY(-3px);border-color:rgba(93,221,245,.42);background:rgba(15,45,64,.8)}
.support-benefit>span{display:grid;place-items:center;flex:0 0 30px;height:30px;border-radius:8px;background:rgba(65,203,231,.11);color:#8cefff;font-size:17px;text-shadow:0 0 12px rgba(72,220,245,.5)}
.support-benefit b{display:block;color:#eafaff;font-size:11px;font-weight:900}
.support-benefit small{display:block;margin-top:5px;color:#91aaba;font-size:9px;line-height:1.6}
.support-footer{display:flex;justify-content:space-between;align-items:center;gap:12px;margin-top:23px;padding-top:15px;border-top:1px solid rgba(125,190,212,.13);color:#7f9eae;font-size:8px;font-weight:900;letter-spacing:1.5px}
.support-status{display:inline-flex;align-items:center;gap:7px;color:#8cefff}.support-status i{width:6px;height:6px;border-radius:50%;background:#58e8bb;box-shadow:0 0 10px #58e8bb}
@keyframes supportEntrance{from{opacity:0;transform:translateY(12px) scale(.99)}to{opacity:1;transform:translateY(0) scale(1)}}
@keyframes supportReflection{0%,55%{transform:translateX(-75%) rotate(8deg);opacity:0}70%{opacity:1}100%{transform:translateX(75%) rotate(8deg);opacity:0}}
@keyframes emblemPulse{0%,100%{box-shadow:0 0 22px rgba(45,194,229,.12),inset 0 0 18px rgba(255,255,255,.06)}50%{box-shadow:0 0 35px rgba(45,194,229,.32),inset 0 0 22px rgba(255,255,255,.1)}}
@media(max-width:650px){.support-card-content{padding:27px 16px 20px}.support-benefits{grid-template-columns:1fr}.support-footer{align-items:flex-start;flex-direction:column;line-height:1.6}}
@media(prefers-reduced-motion:reduce){.support-card,.support-card:before,.support-emblem{animation:none!important}.support-benefit{transition:none!important}}
.coming-soon{min-height:225px;display:grid;place-items:center;text-align:center;padding:30px;border:1px dashed rgba(126,164,206,.3);border-radius:12px;background:linear-gradient(145deg,rgba(26,38,64,.58),rgba(10,22,38,.7)),url('/img/back.png') center/cover}
.coming-soon .soon-icon{font-size:34px;filter:drop-shadow(0 0 14px rgba(67,206,239,.45))}.coming-soon h3{margin:9px 0 5px;font:800 25px 'Barlow Condensed';text-transform:uppercase}.coming-soon p{max-width:470px;margin:0;color:#91a9ba;font-size:11px;line-height:1.7}.soon-label{display:inline-block;margin-top:14px;padding:7px 12px;border:1px solid rgba(146,120,235,.4);border-radius:30px;color:#bba8ff;font-size:8px;font-weight:800;letter-spacing:1.5px}
@keyframes cardFloat{0%,100%{transform:translateY(0) rotateX(0)}50%{transform:translateY(-5px) rotateX(1deg)}}
@keyframes cardShine{0%,55%{left:-65%;opacity:0}68%{opacity:1}100%{left:130%;opacity:0}}
@keyframes panelIn{from{opacity:0;transform:translateY(9px)}to{opacity:1;transform:translateY(0)}}
@media(max-width:650px){.wrap{padding-top:25px}.head{margin:25px 0 20px}.shop-shell{padding:14px;border-radius:13px}.categories{grid-template-columns:repeat(3,minmax(0,1fr));gap:7px}.category-tab{padding:11px 9px}.category-tab b{font-size:16px}.category-tab small{font-size:7px;letter-spacing:.7px}.category-tab{min-height:61px}.grid{grid-template-columns:repeat(2,minmax(0,1fr));gap:10px}.pack{padding:19px 12px 14px}.pack strong{font-size:32px}.price{font-size:23px}}
@media(max-width:390px){.grid{grid-template-columns:1fr}.shop-intro{align-items:flex-start;flex-direction:column}}
@media(prefers-reduced-motion:reduce){.pack,.pack:after,.category-content{animation:none!important;transition:none!important}}
</style>
<link rel="stylesheet" href="visual.css?v=1">
</head>
<body>
<div class="vb-background" aria-hidden="true"><video autoplay muted loop playsinline preload="metadata" poster="/img/back.png"><source src="/img/video.mp4" type="video/mp4"></video></div>
<main class="wrap">
<a class="back" href="dashboard.php">← VOLTAR AO PAINEL</a>
<header class="head"><div class="tag">VIRTUAL BOOST ROLEPLAY</div><h1>APOIE O PROJETO</h1><p>Escolha Coins ou dinheiro para sua conta. Após a confirmação do pagamento,<br>sua compra será entregue automaticamente dentro do servidor.</p></header>
<section class="shop-shell" aria-label="Loja Virtual Boost">
<div class="shop-intro"><strong>Central de benefícios</strong><span>ESCOLHA SUA CATEGORIA</span></div>
<nav class="categories" aria-label="Categorias da loja">
<button class="category-tab active" type="button" data-category="coins" aria-selected="true"><b>✦ Coins</b><small>MOEDAS VIRTUAIS</small></button>
<button class="category-tab" type="button" data-category="dinheiro" aria-selected="false"><b>＄ Dinheiro</b><small>CRÉDITO NO BANCO</small></button>
<button class="category-tab" type="button" data-category="beneficios" aria-selected="false"><b>✧ Benefícios ao Apoiar</b><small>VANTAGENS NO JOGO</small></button>
</nav>
<div class="category-content" id="category-coins">
<div class="category-title"><div><h2>Pacotes de Coins</h2><p>Escolha a quantidade ideal e apoie o desenvolvimento da cidade.</p></div></div>
<div class="coin-selector">
<div class="coin-showcase" id="coinShowcase" data-level="0" aria-label="Animação de dinheiro enchendo uma bolsa conforme a quantidade de Coins aumenta">
<div class="coin-showcase-copy"><span class="coin-showcase-kicker">VIRTUAL BOOST BANK</span><strong>Encha sua bolsa<br>de Coins!</strong><p>Aumente a quantidade e veja o dinheiro <b>voar direto para a bolsa.</b></p></div>
<div class="coin-art" aria-hidden="true">
<span class="coin-bill" style="--x:8%;--r:-18deg;--delay:-.2s">VB</span><span class="coin-bill" style="--x:28%;--r:16deg;--delay:-1.1s">＄</span><span class="coin-bill" style="--x:49%;--r:-9deg;--delay:-.7s">VB</span><span class="coin-bill" style="--x:70%;--r:22deg;--delay:-1.6s">＄</span><span class="coin-bill" style="--x:88%;--r:-24deg;--delay:-.4s">VB</span><span class="coin-bill" style="--x:38%;--r:8deg;--delay:-2s">＄</span>
<svg viewBox="0 0 230 180" role="img" aria-label="Personagem segurando uma bolsa de dinheiro">
<defs><linearGradient id="vbJacket" x2="1" y2="1"><stop stop-color="#4c5e87"/><stop offset="1" stop-color="#18283e"/></linearGradient><linearGradient id="vbBag" x2="0" y2="1"><stop stop-color="#d7a84d"/><stop offset="1" stop-color="#80501e"/></linearGradient><clipPath id="vbBagClip"><path d="M133 111 Q143 99 159 105 L191 108 Q204 112 205 127 L201 160 Q198 169 186 169 L145 165 Q132 162 132 149Z"/></clipPath></defs>
<ellipse cx="142" cy="169" rx="77" ry="7" fill="#020a12" opacity=".55"/>
<path d="M34 163 Q35 119 53 102 Q67 91 91 99 Q113 107 119 163Z" fill="url(#vbJacket)" stroke="#7085a7" stroke-width="2"/><path d="M55 105 L77 132 L94 104 L105 163 L45 163Z" fill="#263b57"/><path d="M68 107 L78 131 L89 107 L83 151 L74 151Z" fill="#d7e3eb"/>
<path d="M63 82 Q58 64 67 48 Q78 31 98 40 Q113 48 108 74 L101 96 Q86 108 72 94Z" fill="#b97850"/><path d="M62 66 Q54 38 78 28 Q104 20 115 47 L108 58 Q94 45 79 52 L68 70Z" fill="#20212a"/><path d="M70 75 Q78 69 85 75 M94 75 Q100 70 105 74" fill="none" stroke="#30221e" stroke-width="2.5" stroke-linecap="round"/><path d="M82 88 Q91 94 100 86" fill="none" stroke="#512c27" stroke-width="2.5" stroke-linecap="round"/>
<path d="M52 112 Q39 118 49 137 L80 148" fill="none" stroke="#b97850" stroke-width="12" stroke-linecap="round"/><path d="M106 111 Q127 103 143 119" fill="none" stroke="#b97850" stroke-width="12" stroke-linecap="round"/>
<g class="coin-bag-glow"><path d="M137 111 Q151 99 164 106 Q178 99 193 111 L202 126 L200 157 Q198 169 185 169 L146 165 Q132 162 132 148Z" fill="url(#vbBag)" stroke="#f2c66c" stroke-width="2.5"/><rect id="coinBagFill" x="128" y="158" width="80" height="0" fill="#48c982" clip-path="url(#vbBagClip)" opacity=".95"/><path d="M137 111 Q151 121 166 111 Q181 121 194 112" fill="none" stroke="#f7d98a" stroke-width="4" stroke-linecap="round"/><path d="M148 113 L151 105 L181 107 L184 115" fill="#9b672a" stroke="#f0c46c" stroke-width="2"/><path d="M165 130 Q178 122 187 134 Q179 146 165 130Z" fill="#f6d47c" opacity=".9"/><text x="176" y="146" text-anchor="middle" fill="#fff4c7" font-size="19" font-weight="900">$</text></g><path d="M128 121 Q119 128 130 139" fill="none" stroke="#b97850" stroke-width="10" stroke-linecap="round"/><path d="M125 136 Q132 142 141 137" fill="none" stroke="#d5966b" stroke-width="8" stroke-linecap="round"/>
</svg></div><span class="coin-showcase-foot" id="coinShowcaseStatus">BOLSA AGUARDANDO COINS</span></div>

<div class="coin-total"><strong id="coinAmount">5.000</strong><span>COINS</span></div>
<label class="range-label" for="coinRange"><span>Quantidade desejada</span><strong>5.000 a 250.000</strong></label>
<input id="coinRange" class="coin-range" type="range" min="<?= $coinsMin ?>" max="<?= $coinsMax ?>" step="<?= $coinsStep ?>" value="<?= $coinsMin ?>" data-discount-start="<?= $coinsDiscountStart ?>" data-discount-rate="<?= $coinsDiscount ?>">
<div class="range-limits"><span>5.000</span><span>250.000</span></div>
<div class="coin-presets" aria-label="Atalhos de quantidade"><button class="coin-preset" type="button" data-coins="50000">50 MIL</button><button class="coin-preset" type="button" data-coins="100000">100 MIL</button><button class="coin-preset" type="button" data-coins="150000">150 MIL</button><button class="coin-preset" type="button" data-coins="200000">200 MIL</button><button class="coin-preset" type="button" data-coins="250000">250 MIL</button></div>
<div class="coin-price"><span>Valor total</span><div class="price-values"><del class="old-price" id="coinOldPrice" hidden>R$ 2,00</del><strong class="new-price" id="coinPrice">R$ 2,00</strong><span class="discount-badge" id="coinDiscount" hidden>−10% OFF</span></div></div>
<div class="discount-info" id="discountInfo" aria-live="polite">🎉 Desconto de 10% aplicado! Você economiza <b id="coinSavings">R$ 0,00</b> neste pacote.</div>
<form method="post" action="criar_pagamento.php">
<input type="hidden" name="csrf" value="<?= hLoja($_SESSION['loja_csrf']) ?>">
<input type="hidden" name="pacote" id="coinPackage" value="<?= $coinsMin ?>">
<button type="submit">APOIAR AGORA ↗</button>
</form>
<div class="coin-benefit"><span class="coin-benefit-icon">✦</span><span><b>Vantagem progressiva:</b> a partir de 50.000 Coins, você recebe automaticamente 10% de desconto. Quanto maior o pacote, maior sua economia!</span></div>
<p class="coin-rate">Preço base: R$ 2,00 a cada 5.000 Coins · desconto aplicado automaticamente no pagamento.</p>
</div>
</div>
<div class="category-content" id="category-dinheiro" hidden>
<div class="category-title"><div><h2>Dinheiro para sua conta</h2><p>Escolha o valor e receba automaticamente no banco do seu personagem.</p></div></div>
<div class="coin-selector">
<div class="coin-total"><strong id="cashAmount">10.000</strong><span>DINHEIRO NO JOGO</span></div>
<label class="range-label" for="cashRange"><span>Quantidade desejada</span><strong>10.000 a 1.000.000</strong></label>
<input id="cashRange" class="coin-range" type="range" min="10000" max="1000000" step="10000" value="10000" data-discount-start="50000" data-discount-rate="0.10">
<div class="range-limits"><span>10.000</span><span>1.000.000</span></div>
<div class="coin-presets" aria-label="Atalhos de quantidade"><button class="coin-preset" type="button" data-cash="50000">50 MIL</button><button class="coin-preset" type="button" data-cash="100000">100 MIL</button><button class="coin-preset" type="button" data-cash="250000">250 MIL</button><button class="coin-preset" type="button" data-cash="500000">500 MIL</button><button class="coin-preset" type="button" data-cash="1000000">1 MILHÃO</button></div>
<div class="coin-price"><span>Valor total</span><div class="price-values"><del class="old-price" id="cashOldPrice" hidden>R$ 1,00</del><strong class="new-price" id="cashPrice">R$ 1,00</strong><span class="discount-badge" id="cashDiscount" hidden>−10% OFF</span></div></div>
<div class="discount-info" id="cashDiscountInfo" aria-live="polite">🎉 Desconto de 10% aplicado! Você economiza <b id="cashSavings">R$ 0,00</b> nesta compra.</div>
<form method="post" action="criar_pagamento.php">
<input type="hidden" name="csrf" value="<?= hLoja($_SESSION['loja_csrf']) ?>">
<input type="hidden" name="tipo" value="dinheiro">
<input type="hidden" name="dinheiro" id="cashPackage" value="10000">
<button type="submit">COMPRAR DINHEIRO ↗</button>
</form>
<div class="coin-benefit"><span class="coin-benefit-icon">＄</span><span><b>Entrega automática no banco:</b> após a aprovação do Mercado Pago, o valor será somado à chave <b>Dinheiro Banco</b> do seu personagem. Seu dinheiro em mãos não será alterado.</span></div>
<p class="coin-rate">Preço base: R$ 1,00 a cada 10.000 de dinheiro · acima de 50.000, desconto automático de 10%.</p>
</div>
</div>
<div class="category-content" id="category-beneficios" hidden>
<div class="category-title"><div><h2>Benefícios ao Apoiar</h2><p>Seu apoio fortalece o Virtual Boost e libera novas possibilidades dentro da cidade.</p></div></div>
<article class="support-card">
<canvas class="support-particles" aria-hidden="true"></canvas>
<div class="support-card-glow" aria-hidden="true"></div>
<div class="support-card-content">
<span class="support-kicker">VIRTUAL BOOST · APOIADOR</span>
<div class="support-emblem">✦</div>
<h3>Seu apoio abre novas possibilidades.</h3>
<p class="support-lead">Ao comprar Coins, você fortalece o desenvolvimento do servidor e desbloqueia acesso ao <b>Menu VIP</b> dentro do jogo.</p>
<div class="support-divider"></div>
<div class="support-benefits">
<div class="support-benefit"><span>✧</span><div><b>Itens e acessórios</b><small>Acesse opções especiais para personalizar seu personagem.</small></div></div>
<div class="support-benefit"><span>◈</span><div><b>Itens únicos</b><small>Conheça itens diferenciados disponíveis no Menu VIP.</small></div></div>
<div class="support-benefit"><span>⌁</span><div><b>Mais veículos</b><small>Amplie suas possibilidades de mobilidade pela cidade.</small></div></div>
<div class="support-benefit"><span>★</span><div><b>Respeito e salário</b><small>Tenha acesso a vantagens e benefícios especiais relacionados à progressão.</small></div></div>
</div>
<div class="support-footer"><span>APOIE O PROJETO. VIVA MAIS EXPERIÊNCIAS.</span><span class="support-status"><i></i> BENEFÍCIOS E NÃO VANTAGENS SOBRE A EXPERIÊNCIA DO ROLEPLAY</span></div>
</div>
</article>
</div>
</section>
<script>
(function(){
 const tabs=document.querySelectorAll('.category-tab');
 const panels=document.querySelectorAll('.category-content');
 tabs.forEach(function(tab){
  tab.addEventListener('click',function(){
   const selected=tab.getAttribute('data-category');
   tabs.forEach(function(item){const active=item===tab;item.classList.toggle('active',active);item.setAttribute('aria-selected',active?'true':'false');});
   panels.forEach(function(panel){panel.hidden=panel.id!=='category-'+selected;});
  });
 });
})();
 // Partículas limitadas à área do card de benefícios.
 (function(){
  const card=document.querySelector('.support-card'),canvas=card&&card.querySelector('.support-particles');
  if(!card||!canvas)return;
  const ctx=canvas.getContext('2d');if(!ctx)return;
  const reduced=window.matchMedia('(prefers-reduced-motion: reduce)').matches;
  let particles=[];
  function resize(){
   const rect=card.getBoundingClientRect(),dpr=Math.min(window.devicePixelRatio||1,2);
   canvas.width=Math.max(1,Math.floor(rect.width*dpr));canvas.height=Math.max(1,Math.floor(rect.height*dpr));
   ctx.setTransform(dpr,0,0,dpr,0,0);
   particles=Array.from({length:reduced?0:34},()=>({x:Math.random()*rect.width,y:Math.random()*rect.height,r:.7+Math.random()*1.6,v:.12+Math.random()*.32,a:.2+Math.random()*.55}));
   if(!reduced)requestAnimationFrame(()=>draw(rect.width,rect.height));
  }
  function draw(w,h){
   ctx.clearRect(0,0,w,h);
   particles.forEach(p=>{ctx.beginPath();ctx.arc(p.x,p.y,p.r,0,Math.PI*2);ctx.fillStyle='rgba(126,235,255,'+p.a+')';ctx.shadowBlur=9;ctx.shadowColor='rgba(71,218,248,.8)';ctx.fill();p.y-=p.v;if(p.y< -4){p.y=h+4;p.x=Math.random()*w;}});
   ctx.shadowBlur=0;requestAnimationFrame(()=>draw(w,h));
  }
  if('ResizeObserver'in window)new ResizeObserver(resize).observe(card);else window.addEventListener('resize',resize);
  resize();
 })();
 const cashRange=document.getElementById('cashRange');
 if(cashRange){
  const amount=document.getElementById('cashAmount');
  const price=document.getElementById('cashPrice');
  const oldPrice=document.getElementById('cashOldPrice');
  const discountBadge=document.getElementById('cashDiscount');
  const discountInfo=document.getElementById('cashDiscountInfo');
  const savings=document.getElementById('cashSavings');
  const hidden=document.getElementById('cashPackage');
  const presets=document.querySelectorAll('[data-cash]');
  const formatMoney=value=>Number(value).toLocaleString('pt-BR');
  const formatBRL=value=>value.toLocaleString('pt-BR',{style:'currency',currency:'BRL'});
  const updateCash=()=>{
   const cash=Number(cashRange.value);
   const original=cash/10000;
   const discounted=cash>Number(cashRange.dataset.discountStart||50000);
   const finalPrice=discounted?original*0.90:original;
   amount.textContent=formatMoney(cash);
   price.textContent=formatBRL(finalPrice);
   hidden.value=String(cash);
   oldPrice.hidden=!discounted;
   discountBadge.hidden=!discounted;
   discountInfo.classList.toggle('visible',discounted);
   if(discounted){oldPrice.textContent=formatBRL(original);savings.textContent=formatBRL(original-finalPrice);}
   presets.forEach(button=>{const active=Number(button.dataset.cash)===cash;button.classList.toggle('active',active);button.setAttribute('aria-pressed',active?'true':'false');});
  };
  cashRange.addEventListener('input',updateCash);
  presets.forEach(button=>button.addEventListener('click',()=>{cashRange.value=button.dataset.cash;updateCash();}));
  updateCash();
 }
 const range=document.getElementById('coinRange');
 if(range){
  const amount=document.getElementById('coinAmount');
  const price=document.getElementById('coinPrice');
  const oldPrice=document.getElementById('coinOldPrice');
  const discountBadge=document.getElementById('coinDiscount');
  const discountInfo=document.getElementById('discountInfo');
  const savings=document.getElementById('coinSavings');
  const hidden=document.getElementById('coinPackage');
  const presets=document.querySelectorAll('.coin-preset');
  const formatCoins=value=>Number(value).toLocaleString('pt-BR');
  const formatBRL=value=>value.toLocaleString('pt-BR',{style:'currency',currency:'BRL'});
  const updateCoins=()=>{
   const coins=Number(range.value);
   const original=(coins/5000)*2;
   const discountStart=Number(range.dataset.discountStart||50000);
   const discountRate=Number(range.dataset.discountRate||0.10);
   const discounted=coins>=discountStart;
   const finalPrice=discounted?original*(1-discountRate):original;
   const showcase=document.getElementById('coinShowcase');
   if(showcase){
    const level=Math.max(0,Math.min(1,(coins-Number(range.min))/(Number(range.max)-Number(range.min))));
    const fill=document.getElementById('coinBagFill'),fillHeight=Math.round(8+level*47);
    if(fill){fill.setAttribute('y',String(158-fillHeight));fill.setAttribute('height',String(fillHeight));}
    showcase.dataset.level=String(Math.round(level*100));
    showcase.style.setProperty('--duration',(2.5-level*1.45).toFixed(2)+'s');
    showcase.classList.toggle('is-active',level>0);
    const status=document.getElementById('coinShowcaseStatus');
    if(status)status.textContent=level===0?'BOLSA AGUARDANDO COINS':level<.35?'A BOLSA ESTÁ COMEÇANDO A ENCHER':level<.75?'OLHA O DINHEIRO CHEGANDO!':'BOLSA CHEIA · MUITO PODER!';
   }
   amount.textContent=formatCoins(coins);
   price.textContent=formatBRL(finalPrice);
   hidden.value=String(coins);
   oldPrice.hidden=!discounted;
   discountBadge.hidden=!discounted;
   discountInfo.classList.toggle('visible',discounted);
   if(discounted){oldPrice.textContent=formatBRL(original);savings.textContent=formatBRL(original-finalPrice);}
   presets.forEach(button=>{const active=Number(button.dataset.coins)===coins;button.classList.toggle('active',active);button.setAttribute('aria-pressed',active?'true':'false');});
  };
  range.addEventListener('input',updateCoins);
  presets.forEach(button=>button.addEventListener('click',()=>{range.value=button.dataset.coins;updateCoins();}));
  updateCoins();
 }
</script>
<p class="note">Pagamento processado em ambiente seguro do Mercado Pago. O resgate é feito no servidor.</p>
</main><script src="visual.js?v=1" defer></script>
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

</body></html>