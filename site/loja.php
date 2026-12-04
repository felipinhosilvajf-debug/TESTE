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
.categories{position:relative;display:grid;grid-template-columns:repeat(4,1fr);gap:10px;margin-bottom:20px}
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
.coin-selector{max-width:560px;margin:8px auto 13px;padding:26px;border:1px solid rgba(104,204,235,.28);border-radius:13px;background:linear-gradient(155deg,rgba(16,36,58,.9),rgba(8,21,36,.96));box-shadow:0 15px 35px rgba(0,0,0,.26),inset 0 0 35px rgba(60,177,220,.06)}
.coin-total{text-align:center;margin-bottom:24px}.coin-total strong{display:block;font:900 clamp(42px,8vw,58px)/1 'Barlow Condensed';color:#8cefff;text-shadow:0 0 18px rgba(52,209,239,.3)}.coin-total span{display:block;margin-top:7px;color:#a9c1d0;font-size:10px;font-weight:800;letter-spacing:2px}
.range-label,.coin-price{display:flex;justify-content:space-between;align-items:center;gap:12px;color:#a9c1d0;font-size:11px}.range-label strong{color:#8cefff;font-size:10px;letter-spacing:.5px}
.coin-range{display:block;width:100%;margin:22px 0 8px;accent-color:#35cce8;cursor:pointer}
.range-limits{display:flex;justify-content:space-between;color:#819aaa;font-size:10px}
.coin-price{margin:20px 0 15px;padding:15px 0;border-top:1px solid rgba(125,153,190,.2);border-bottom:1px solid rgba(125,153,190,.2)}.coin-price strong{font:800 30px 'Barlow Condensed';color:#fff}.price-values{display:flex;align-items:flex-end;gap:10px;flex-wrap:wrap;justify-content:flex-end}.old-price{color:#8096a8;font:700 17px 'Barlow Condensed';text-decoration:line-through;text-decoration-color:#ff718c;text-decoration-thickness:2px;animation:priceStrike .45s ease both}.new-price{color:#8cefff!important;text-shadow:0 0 14px rgba(52,209,239,.25)}.discount-badge{display:inline-flex;align-items:center;padding:6px 9px;border:1px solid rgba(77,225,170,.35);border-radius:30px;background:rgba(35,190,135,.12);color:#71edbd;font-size:9px;font-weight:900;letter-spacing:.6px;animation:discountPop .35s ease both}.discount-info{display:none;margin:-5px 0 16px;padding:10px 12px;border:1px solid rgba(77,225,170,.2);border-radius:8px;background:rgba(35,190,135,.07);color:#a8c9c0;font-size:10px;line-height:1.6}.discount-info.visible{display:block;animation:panelIn .25s ease both}.coin-presets{display:grid;grid-template-columns:repeat(5,1fr);gap:7px;margin:15px 0 5px}.coin-preset{padding:9px 4px;border:1px solid rgba(125,153,190,.22);border-radius:7px;background:rgba(25,43,65,.7);color:#a9c1d0;font-size:10px;font-weight:800;cursor:pointer;transition:.2s}.coin-preset:hover,.coin-preset.active{border-color:#48d8ef;background:rgba(38,174,205,.15);color:#fff;transform:translateY(-2px)}.coin-benefit{display:flex;align-items:center;gap:9px;margin:17px 0 0;padding:11px 12px;border-radius:8px;background:rgba(72,216,239,.07);color:#9eb9c8;font-size:10px;line-height:1.5}.coin-benefit b{color:#8cefff}.coin-benefit-icon{font-size:18px}@keyframes priceStrike{from{opacity:0;transform:translateY(5px);clip-path:inset(0 100% 0 0)}to{opacity:1;transform:translateY(0);clip-path:inset(0 0 0 0)}}@keyframes discountPop{0%{opacity:0;transform:scale(.8)}70%{transform:scale(1.08)}100%{opacity:1;transform:scale(1)}}
.coin-selector form{margin:0}.coin-selector button{width:100%;padding:14px;border:1px solid rgba(180,159,255,.4);border-radius:7px;background:linear-gradient(105deg,#713bd0,#397de5 55%,#20c8df);color:#fff;font-weight:900;letter-spacing:.7px;cursor:pointer;box-shadow:0 5px 18px rgba(83,82,219,.25);transition:.25s}.coin-selector button:hover{filter:brightness(1.2);box-shadow:0 0 23px rgba(49,199,237,.42);transform:translateY(-2px)}
.coin-rate{text-align:center;margin:14px 0 0;color:#819aaa;font-size:10px}
@media(max-width:650px){.coin-selector{padding:21px 16px}}
.coming-soon{min-height:225px;display:grid;place-items:center;text-align:center;padding:30px;border:1px dashed rgba(126,164,206,.3);border-radius:12px;background:linear-gradient(145deg,rgba(26,38,64,.58),rgba(10,22,38,.7)),url('/img/back.png') center/cover}
.coming-soon .soon-icon{font-size:34px;filter:drop-shadow(0 0 14px rgba(67,206,239,.45))}.coming-soon h3{margin:9px 0 5px;font:800 25px 'Barlow Condensed';text-transform:uppercase}.coming-soon p{max-width:470px;margin:0;color:#91a9ba;font-size:11px;line-height:1.7}.soon-label{display:inline-block;margin-top:14px;padding:7px 12px;border:1px solid rgba(146,120,235,.4);border-radius:30px;color:#bba8ff;font-size:8px;font-weight:800;letter-spacing:1.5px}
@keyframes cardFloat{0%,100%{transform:translateY(0) rotateX(0)}50%{transform:translateY(-5px) rotateX(1deg)}}
@keyframes cardShine{0%,55%{left:-65%;opacity:0}68%{opacity:1}100%{left:130%;opacity:0}}
@keyframes panelIn{from{opacity:0;transform:translateY(9px)}to{opacity:1;transform:translateY(0)}}
@media(max-width:650px){.wrap{padding-top:25px}.head{margin:25px 0 20px}.shop-shell{padding:14px;border-radius:13px}.categories{grid-template-columns:repeat(2,1fr);gap:8px}.category-tab{min-height:61px}.grid{grid-template-columns:repeat(2,minmax(0,1fr));gap:10px}.pack{padding:19px 12px 14px}.pack strong{font-size:32px}.price{font-size:23px}}
@media(max-width:390px){.grid{grid-template-columns:1fr}.shop-intro{align-items:flex-start;flex-direction:column}}
@media(prefers-reduced-motion:reduce){.pack,.pack:after,.category-content{animation:none!important;transition:none!important}}
</style>
<link rel="stylesheet" href="visual.css?v=1">
</head>
<body>
<div class="vb-background" aria-hidden="true"><video autoplay muted loop playsinline preload="metadata" poster="/img/back.png"><source src="/img/video.mp4" type="video/mp4"></video></div>
<canvas id="vbParticles" aria-hidden="true"></canvas>
<main class="wrap">
<a class="back" href="dashboard.php">← VOLTAR AO PAINEL</a>
<header class="head"><div class="tag">VIRTUAL BOOST ROLEPLAY</div><h1>APOIE O PROJETO</h1><p>Escolha seu pacote de Coins. Após a confirmação do pagamento,<br>as moedas ficarão prontas para resgate dentro do servidor automaticamente.</p></header>
<section class="shop-shell" aria-label="Loja Virtual Boost">
<div class="shop-intro"><strong>Central de benefícios</strong><span>ESCOLHA SUA CATEGORIA</span></div>
<nav class="categories" aria-label="Categorias da loja">
<button class="category-tab active" type="button" data-category="coins" aria-selected="true"><b>✦ Coins</b><small>MOEDAS VIRTUAIS</small></button>
<button class="category-tab" type="button" data-category="organizacoes" aria-selected="false"><b>♜ Organizações</b><small>VAGAS NAS CORPORAÇÕES</small></button>
<button class="category-tab" type="button" data-category="socio" aria-selected="false"><b>◆ Sócio</b><small>PLANOS E VANTAGENS</small></button>
<button class="category-tab" type="button" data-category="extra" aria-selected="false"><b>✧ Extra</b><small>BENEFÍCIOS ADICIONAIS</small></button>
</nav>
<div class="category-content" id="category-coins">
<div class="category-title"><div><h2>Pacotes de Coins</h2><p>Escolha a quantidade ideal e apoie o desenvolvimento da cidade.</p></div></div>
<div class="coin-selector">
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
<div class="category-content" id="category-organizacoes" hidden>
<div class="category-title"><div><h2>Organizações</h2><p>Encontre sua próxima corporação e faça parte da estrutura da cidade.</p></div></div>
<div class="coming-soon"><div><div class="soon-icon">♜</div><h3>Vagas nas organizações</h3><p>Em breve, você poderá conferir as vagas disponíveis nas corporações e conhecer as oportunidades para ingressar em cada organização.</p><span class="soon-label">CATEGORIA EM PREPARAÇÃO</span></div></div>
</div>
<div class="category-content" id="category-socio" hidden>
<div class="category-title"><div><h2>Planos Sócio</h2><p>Benefícios especiais para quem fortalece o Virtual Boost.</p></div></div>
<div class="coming-soon"><div><div class="soon-icon">◆</div><h3>Clube de Sócios</h3><p>Os planos e vantagens exclusivas serão apresentados aqui em uma seleção especial de categorias.</p><span class="soon-label">CATEGORIA EM PREPARAÇÃO</span></div></div>
</div>
<div class="category-content" id="category-extra" hidden>
<div class="category-title"><div><h2>Extras</h2><p>Conteúdos e benefícios adicionais para sua experiência.</p></div></div>
<div class="coming-soon"><div><div class="soon-icon">✧</div><h3>Benefícios extras</h3><p>Esta área receberá novos itens e opções especiais nas próximas atualizações da loja.</p><span class="soon-label">CATEGORIA EM PREPARAÇÃO</span></div></div>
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
