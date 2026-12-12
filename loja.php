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

/* Loja renovada: vídeo, partículas, cards e destaque do total */
body{background:transparent}
body:before{z-index:-1;background:linear-gradient(115deg,rgba(3,8,13,.88),rgba(3,10,16,.72) 48%,rgba(3,8,13,.86))}
body:after{z-index:1;opacity:.08}
.vb-video-bg{position:fixed;inset:0;z-index:0;overflow:hidden;pointer-events:none;background:#05090d}
.vb-video-bg video{width:100%;height:100%;object-fit:cover;opacity:.42;filter:saturate(.8) brightness(.62)}
.vb-video-shade{position:fixed;inset:0;z-index:1;pointer-events:none;background:linear-gradient(90deg,rgba(3,8,13,.9),rgba(3,8,13,.62) 52%,rgba(3,8,13,.48)),linear-gradient(0deg,rgba(3,8,13,.88),transparent 55%)}
.page{position:relative;z-index:2}
#vbParticles{position:fixed;inset:0;width:100%;height:100%;z-index:3;pointer-events:none}
.topbar,.stage,.footnote{position:relative;z-index:4}
.stage{background:rgba(3,10,15,.26);border:1px solid rgba(34,211,238,.13);backdrop-filter:blur(2px)}
.tabs{gap:10px;border:0;margin-bottom:19px}
.tab{flex:1;text-align:center;padding:12px 10px;border:1px solid rgba(34,211,238,.15);border-radius:9px;background:linear-gradient(145deg,rgba(17,42,54,.82),rgba(5,15,22,.82));box-shadow:0 8px 22px rgba(0,0,0,.2);font-size:15px}
.tab:after{display:none}
.tab.active,.tab:hover{color:#eaffff;border-color:rgba(34,211,238,.7);background:linear-gradient(145deg,rgba(12,111,132,.55),rgba(5,28,39,.92));box-shadow:0 0 0 1px rgba(34,211,238,.12),0 0 24px rgba(34,211,238,.14);transform:translateY(-2px)}
.presets{display:grid;grid-template-columns:repeat(3,minmax(0,1fr));gap:9px;margin:18px 0}
.preset{position:relative;min-height:54px;padding:11px 8px;border:1px solid rgba(34,211,238,.2);border-radius:9px;background:linear-gradient(145deg,rgba(16,42,54,.88),rgba(5,14,21,.92));color:#c8e5e9;font:800 12px 'Barlow Condensed';letter-spacing:.8px;box-shadow:0 8px 18px rgba(0,0,0,.2);transition:transform .22s,border-color .22s,box-shadow .22s,background .22s}
.preset:before{content:"";position:absolute;inset:0;border-radius:inherit;background:linear-gradient(120deg,transparent,rgba(34,211,238,.13),transparent);opacity:0;transition:opacity .22s}
.preset:hover,.preset.active{color:#efffff;border-color:rgba(34,211,238,.8);background:linear-gradient(145deg,rgba(11,105,127,.78),rgba(5,27,37,.96));box-shadow:0 0 0 1px rgba(34,211,238,.14),0 9px 24px rgba(0,0,0,.3),0 0 19px rgba(34,211,238,.16);transform:translateY(-3px)}
.preset:hover:before,.preset.active:before{opacity:1}
.price-row{position:relative;margin-top:17px;padding:17px 16px;border:1px solid rgba(34,211,238,.34);border-radius:11px;background:linear-gradient(110deg,rgba(9,43,54,.92),rgba(5,17,25,.94));box-shadow:0 0 0 1px rgba(34,211,238,.06),0 10px 30px rgba(0,0,0,.26),inset 0 0 25px rgba(34,211,238,.06);animation:totalPulse 3s ease-in-out infinite}
.price-label{color:#c0dce0;font-weight:800;letter-spacing:1.4px}
.new-price{display:inline-block;color:#a5f3fc;text-shadow:0 0 12px rgba(34,211,238,.42),0 0 26px rgba(34,211,238,.2);animation:priceGlow 2.4s ease-in-out infinite}
.amount-line strong{text-shadow:0 0 14px rgba(34,211,238,.2),0 0 30px rgba(34,211,238,.12)}
.buy-button{border-radius:9px;box-shadow:0 9px 26px rgba(34,211,238,.17),0 0 18px rgba(34,211,238,.1);font-size:11px}
.buy-button:focus-visible,.preset:focus-visible,.tab:focus-visible{outline:2px solid #a5f3fc;outline-offset:3px}
.benefit{padding:14px;border:1px solid rgba(34,211,238,.15);border-radius:10px;background:linear-gradient(145deg,rgba(13,39,51,.78),rgba(5,15,22,.82));transition:transform .22s,border-color .22s,box-shadow .22s}
.benefit:hover{transform:translateY(-3px);border-color:rgba(34,211,238,.55);box-shadow:0 10px 25px rgba(0,0,0,.24),0 0 18px rgba(34,211,238,.1)}
@keyframes totalPulse{0%,100%{box-shadow:0 0 0 1px rgba(34,211,238,.05),0 10px 28px rgba(0,0,0,.22),inset 0 0 20px rgba(34,211,238,.04)}50%{box-shadow:0 0 0 1px rgba(34,211,238,.16),0 12px 34px rgba(0,0,0,.28),inset 0 0 28px rgba(34,211,238,.1)}}
@keyframes priceGlow{0%,100%{filter:brightness(1)}50%{filter:brightness(1.28)}}
@media(max-width:600px){
 .vb-video-bg video{opacity:.28}
 .vb-video-shade{background:linear-gradient(180deg,rgba(3,8,13,.76),rgba(3,8,13,.66) 42%,rgba(3,8,13,.9))}
 .tabs{display:grid;grid-template-columns:repeat(3,minmax(0,1fr));gap:7px}
 .tab{padding:11px 5px;font-size:clamp(11px,3.4vw,14px);letter-spacing:.2px;min-width:0}
 .presets{grid-template-columns:repeat(2,minmax(0,1fr));gap:8px}
 .preset{min-height:48px;font-size:11px}
 .price-row{padding:14px 12px;gap:8px}
 .new-price{font-size:29px}
 .price-stack{gap:6px}
 .old-price{font-size:14px}
}
@media(prefers-reduced-motion:reduce){
 .price-row,.new-price{animation:none!important}
 .preset,.tab,.benefit{transition:none!important}
}


/* Nova identidade visual: personagem, maletas interativas e mesa de negócios */
.artwork-main{content:url('/site/artwork/loja-personagem.svg');width:67%;height:105%;right:-1%;bottom:-2%;object-fit:contain;filter:drop-shadow(0 12px 38px rgba(0,0,0,.62));}
.case-options{position:absolute;z-index:14;right:-710px;top:285px;display:flex;gap:18px;align-items:flex-end}
.case-choice{position:relative;display:flex;flex-direction:column;align-items:center;gap:7px;min-width:142px;padding:0;border:0;background:transparent;color:#eaffff;cursor:pointer;filter:drop-shadow(0 12px 18px rgba(0,0,0,.45));transition:transform .28s,filter .28s}
.case-shell{position:relative;width:126px;height:83px;border:2px solid #5c8790;border-radius:11px 11px 7px 7px;background:linear-gradient(145deg,#263e45,#07151d 68%);box-shadow:inset 0 0 0 5px rgba(255,255,255,.035),inset 0 -13px 22px rgba(0,0,0,.5),0 8px 18px rgba(0,0,0,.4);transform:skewY(-5deg);transition:all .28s}
.case-shell:before{content:"";position:absolute;left:31px;right:31px;top:-13px;height:14px;border:3px solid #91b6bd;border-bottom:0;border-radius:9px 9px 0 0}
.case-shell:after{content:"";position:absolute;left:50%;top:0;bottom:0;width:3px;background:rgba(180,240,248,.22)}
.case-choice strong{font:900 17px 'Barlow Condensed';letter-spacing:1.3px;text-shadow:0 2px 8px #000}
.case-choice small{font-size:8px;font-weight:800;letter-spacing:1.5px;color:#a9cbd0}
.case-choice[data-case="dinheiro"] .case-shell{border-color:#c5a45d;background:linear-gradient(145deg,#66512b,#17150e 70%);box-shadow:inset 0 0 0 5px rgba(255,255,255,.04),inset 0 -13px 22px rgba(0,0,0,.5),0 0 16px rgba(224,181,89,.12)}
.case-choice[data-case="dinheiro"] .case-shell:before{border-color:#e1c47b}
.case-choice:hover,.case-choice:focus-visible{transform:translateY(-12px) scale(1.06);filter:drop-shadow(0 0 19px rgba(34,211,238,.55))}
.case-choice:hover .case-shell,.case-choice:focus-visible .case-shell{border-color:#8cf4ff;box-shadow:inset 0 0 0 5px rgba(255,255,255,.07),0 0 28px rgba(34,211,238,.48),0 0 55px rgba(34,211,238,.2)}
.case-choice[data-case="dinheiro"]:hover .case-shell{border-color:#ffe09a;box-shadow:0 0 28px rgba(239,192,91,.55),0 0 55px rgba(239,192,91,.2)}
.case-choice:focus-visible{outline:2px solid #a5f3fc;outline-offset:8px;border-radius:10px}
.speech{cursor:pointer;transition:transform .25s,box-shadow .25s}
.speech:hover,.speech:focus-visible{transform:translateY(-4px) scale(1.025);box-shadow:0 0 0 3px rgba(34,211,238,.22),0 14px 28px rgba(0,0,0,.35);outline:none}
@media(max-width:900px){.case-options{right:-490px;top:300px;gap:10px}.case-choice{min-width:112px}.case-shell{width:100px;height:68px}}
@media(max-width:600px){
 .artwork-main{content:url('/site/artwork/loja-personagem.svg');top:150px;right:-9%;bottom:auto;width:95%;height:290px;opacity:.42;object-position:right top}
 .case-options{position:relative;top:auto;right:auto;margin:15px 0 4px;justify-content:center;gap:12px}
 .case-choice{min-width:0;width:46%;gap:5px}
 .case-shell{width:min(126px,100%);height:67px}
 .case-choice strong{font-size:15px}
 .case-choice small{font-size:7px}
}

</style>
</head>
<body>
<div class="vb-video-bg" aria-hidden="true"><video autoplay muted loop playsinline preload="metadata" poster="/img/back.png"><source src="/img/video.mp4" type="video/mp4"></video></div>
<div class="vb-video-shade" aria-hidden="true"></div>
<canvas id="vbParticles" aria-hidden="true"></canvas>
<main class="page">
<section class="stage" aria-label="Loja Virtual Boost">
<header class="topbar"><a href="/site/dashboard.php" aria-label="Voltar ao painel"><img class="brand-logo" src="/site/artwork/logo.png" alt="Virtual Boost"></a><a class="back" href="/site/dashboard.php">← VOLTAR AO PAINEL</a></header>
<img class="artwork-ghost" src="/site/artwork/loja2.png" alt="" aria-hidden="true" onerror="this.style.display='none'">
<img class="artwork-main" src="/site/artwork/loja-personagem.svg" alt="Personagem ilustrada da loja Virtual Boost" fetchpriority="high">
<div class="speech" role="button" tabindex="0" aria-label="Clique para ouvir a mensagem da loja" aria-live="polite"><small>Mensagem do parceiro · Virtual Boost</small><strong id="speechLine">E aí, irmão? <em>Quanto vai querer?</em></strong></div>
<div class="hero-copy">
<div class="eyebrow">Sua cidade. Suas escolhas.</div>
<h1 class="hero-title">FAÇA SEU <span>MOVIMENTO.</span></h1>
<p class="hero-sub">Escolha suas Moedas ou coloque mais dinheiro no bolso do seu personagem. Você decide o tamanho do corre.</p>
<div class="case-options" aria-label="Escolha uma maleta para abrir uma categoria da loja">
 <button class="case-choice" type="button" data-case="dinheiro" aria-label="Escolher maleta Dinheiro">
  <span class="case-shell" aria-hidden="true"></span><strong>DINHEIRO</strong><small>ABRIR MALETA</small>
 </button>
 <button class="case-choice" type="button" data-case="coins" aria-label="Escolher maleta Moeda VB">
  <span class="case-shell" aria-hidden="true"></span><strong>MOEDA VB</strong><small>ABRIR MALETA</small>
 </button>
</div>
<div class="shop-layout">
<nav class="tabs" aria-label="Categorias da loja">
<button class="tab active" type="button" data-category="coins" aria-selected="true">MOEDAS</button>
<button class="tab" type="button" data-category="dinheiro" aria-selected="false">DINHEIRO</button>
<button class="tab" type="button" data-category="beneficios" aria-selected="false">BENEFÍCIOS</button>
</nav>
<section class="panel" id="category-coins">
<div class="panel-heading"><div><h2>Quanto vai querer?</h2><p>Escolhe o pacote. O valor atualiza na hora.</p></div><span class="live-tag">● LOJA ONLINE</span></div>
<div class="amount-line"><div><strong id="coinAmount">5.000</strong><small>MOEDAS</small></div><img class="money-gif" src="/site/money.gif" alt="" aria-hidden="true" onerror="this.style.display='none'"></div>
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
<p class="helper">Preço base: R$ 2,00 a cada 5.000 Moedas. A partir de 50.000 Moedas, desconto automático de 10%.</p>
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
 document.querySelectorAll('.case-choice').forEach(choice=>choice.addEventListener('click',()=>{
  const tab=document.querySelector('.tab[data-category="'+choice.dataset.case+'"]');
  if(tab)tab.click();
  choice.classList.add('opened');
  window.setTimeout(()=>choice.classList.remove('opened'),650);
 }));
 const speechBubble=document.querySelector('.speech');
 if(speechBubble){
  const bubbleAction=()=>{if(speech)speech.innerHTML='Escolhe sua maleta! <em>Dinheiro ou Moeda VB?</em>';};
  speechBubble.addEventListener('click',bubbleAction);
  speechBubble.addEventListener('keydown',event=>{if(event.key==='Enter'||event.key===' '){event.preventDefault();bubbleAction();}});
 }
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

 // Partículas ascendentes em toda a tela (decorativas, sem interferir nos controles).
 (function(){
  const canvas=document.getElementById('vbParticles');
  if(!canvas || window.matchMedia('(prefers-reduced-motion: reduce)').matches)return;
  const ctx=canvas.getContext('2d'); if(!ctx)return;
  let w=0,h=0,dpr=1,particles=[];
  const resize=()=>{
   dpr=Math.min(window.devicePixelRatio||1,1.5);w=window.innerWidth;h=window.innerHeight;
   canvas.width=Math.round(w*dpr);canvas.height=Math.round(h*dpr);
   canvas.style.width=w+'px';canvas.style.height=h+'px';ctx.setTransform(dpr,0,0,dpr,0,0);
   const count=Math.min(72,Math.max(24,Math.floor(w*h/19000)));
   particles=Array.from({length:count},()=>({x:Math.random()*w,y:Math.random()*h,r:.7+Math.random()*2.1,v:.18+Math.random()*.55,a:.15+Math.random()*.42,dr:(Math.random()-.5)*.22}));
  };
  let last=0;
  const draw=(time)=>{
   if(time-last>28){last=time;ctx.clearRect(0,0,w,h);
    for(const p of particles){p.y-=p.v;p.x+=p.dr;
     if(p.y<-8){p.y=h+8;p.x=Math.random()*w}
     if(p.x<-8)p.x=w+8;if(p.x>w+8)p.x=-8;
     ctx.beginPath();ctx.arc(p.x,p.y,p.r,0,Math.PI*2);
     ctx.fillStyle='rgba(105,232,247,'+p.a+')';ctx.shadowBlur=9;ctx.shadowColor='rgba(34,211,238,.55)';ctx.fill();
    }
   }
   requestAnimationFrame(draw);
  };
  window.addEventListener('resize',resize,{passive:true});resize();requestAnimationFrame(draw);
 })();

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
