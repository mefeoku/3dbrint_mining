#ifndef _FARM_DASHBOARD_H_
#define _FARM_DASHBOARD_H_

#include <Arduino.h>

static const char FARM_WORKER_HTML[] PROGMEM = R"rawliteral(<!DOCTYPE html>
<html lang="tr">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<meta name="theme-color" content="#05060a">
<meta http-equiv="refresh" content="2;url=http://{{MASTER_IP}}/">
<title>3dbrint Farm Worker</title>
<link rel="icon" type="image/png" href="/logo.png">
<style>
*{box-sizing:border-box;margin:0;padding:0;}
body{background:#05060a;background-image:radial-gradient(circle at 50% 18%,rgba(247,147,26,0.14),transparent 55%);color:#f3f4f6;font-family:-apple-system,BlinkMacSystemFont,'Segoe UI',Roboto,sans-serif;min-height:100vh;display:flex;align-items:center;justify-content:center;padding:20px;}
.card{max-width:420px;width:100%;background:rgba(15,17,25,0.92);border:1px solid rgba(255,255,255,0.08);border-top:2px solid #f7931a;border-radius:20px;padding:28px 24px;text-align:center;box-shadow:0 20px 50px rgba(0,0,0,0.65);}
.logo-wrap{width:80px;height:80px;margin:0 auto 14px;border-radius:18px;background:#0a0b10;border:1px solid rgba(247,147,26,0.3);display:flex;align-items:center;justify-content:center;padding:8px;box-shadow:0 0 24px rgba(247,147,26,0.18);}
.logo-wrap img{width:100%;height:100%;object-fit:contain;}
.pill{display:inline-flex;align-items:center;gap:6px;font-size:11px;font-weight:700;letter-spacing:0.6px;color:#38bdf8;background:rgba(56,189,248,0.12);border:1px solid rgba(56,189,248,0.3);padding:4px 10px;border-radius:999px;margin-bottom:10px;}
h1{font-size:20px;font-weight:800;margin-bottom:8px;color:#fff;}
p{font-size:13px;color:#9ca3af;line-height:1.55;margin-bottom:18px;}
.prog{height:4px;background:#151822;border-radius:999px;overflow:hidden;margin-bottom:18px;}
.prog i{display:block;height:100%;width:100%;background:linear-gradient(90deg,#f7931a,#fbbf24);transform-origin:left;animation:fill 2s linear forwards;}
@keyframes fill{from{transform:scaleX(0);}to{transform:scaleX(1);}}
.btn{display:block;width:100%;background:linear-gradient(135deg,#f7931a,#e87a08);color:#000;text-decoration:none;font-weight:800;font-size:14px;padding:13px;border-radius:12px;margin-bottom:10px;box-shadow:0 6px 20px rgba(247,147,26,0.28);}
.btn2{display:block;width:100%;background:rgba(255,255,255,0.03);color:#e5e7eb;border:1px solid rgba(255,255,255,0.1);text-decoration:none;font-weight:600;font-size:13px;padding:11px;border-radius:12px;margin-top:8px;transition:border-color 0.2s;}
.btn2:hover{border-color:#f7931a;}
</style>
</head>
<body>
<div class="card">
  <div class="logo-wrap"><img src="/logo.png" alt="3d brint"></div>
  <div class="pill">WORKER DÜĞÜMÜ</div>
  <h1>Farm Worker Aktif</h1>
  <p>Bu cihaz (<strong>{{DEV_NAME}}</strong>) tek merkezli <strong>3dbrint Farm</strong> ağına bağlı. Tüm cihazları yönetmek için Master panele yönlendiriliyorsunuz...</p>
  <div class="prog"><i></i></div>
  <a class="btn" href="http://{{MASTER_IP}}/">Master Panele Git ({{MASTER_IP}})</a>
  <a class="btn2" href="http://3dbrint.local/">http://3dbrint.local Aç</a>
  <a class="btn2" style="border-color:rgba(247,147,26,0.3);color:#f7931a;" href="/update">Manuel Cihaz Güncelleme (Web OTA)</a>
</div>
</body>
</html>)rawliteral";

static const char FARM_DASHBOARD_HTML[] PROGMEM = R"rawliteral(<!DOCTYPE html>
<html lang="tr">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width,initial-scale=1,maximum-scale=1">
<meta name="theme-color" content="#05060a">
<link rel="icon" type="image/png" href="/logo.png">
<title>3dbrint Farm Kontrol</title>
<style>
:root{
  --bg:#05060a;
  --surf:rgba(15,17,26,0.88);
  --surf2:#0b0c13;
  --brd:rgba(255,255,255,0.08);
  --brd-hi:rgba(255,255,255,0.16);
  --pri:#f7931a;
  --pri2:#fbbf24;
  --ok:#22c55e;
  --warn:#f59e0b;
  --err:#ef4444;
  --info:#38bdf8;
  --txt:#f3f4f6;
  --mut:#9ca3af;
  --dim:#6b7280;
}
*{box-sizing:border-box;margin:0;padding:0;-webkit-tap-highlight-color:transparent;}
html,body{
  background:var(--bg);
  background-image:
    radial-gradient(circle at 12% 0%,rgba(247,147,26,0.12),transparent 38%),
    radial-gradient(circle at 88% 8%,rgba(56,189,248,0.07),transparent 34%);
  background-attachment:fixed;
  color:var(--txt);
  font-family:-apple-system,BlinkMacSystemFont,'Segoe UI',Roboto,sans-serif;
  min-height:100vh;
  padding:16px 14px 64px;
  font-variant-numeric:tabular-nums;
}
.wrap{max-width:1120px;margin:0 auto;}

/* Header */
.hdr{
  display:flex;align-items:center;justify-content:space-between;flex-wrap:wrap;gap:12px;
  background:var(--surf);border:1px solid var(--brd);border-radius:18px;
  padding:13px 16px;margin-bottom:14px;
  box-shadow:0 10px 30px rgba(0,0,0,0.45);
}
.brand{display:flex;align-items:center;gap:12px;}
.logo-box{
  width:46px;height:46px;border-radius:13px;background:#090a10;
  border:1px solid rgba(247,147,26,0.35);padding:4px;flex-shrink:0;
  display:flex;align-items:center;justify-content:center;
  box-shadow:0 0 18px rgba(247,147,26,0.16);
}
.logo-box img{width:100%;height:100%;object-fit:contain;}
.brand-txt h1{font-size:19px;font-weight:800;color:#fff;letter-spacing:-0.3px;}
.brand-txt span{display:block;font-size:12px;color:var(--mut);margin-top:2px;}
.hdr-right{display:flex;align-items:center;gap:8px;flex-wrap:wrap;}
.badge{font-size:11px;font-weight:700;color:var(--pri);background:rgba(247,147,26,0.12);border:1px solid rgba(247,147,26,0.32);padding:6px 11px;border-radius:999px;cursor:pointer;border-style:solid;transition:filter 0.15s;}
.badge:hover{filter:brightness(1.18);}
.ota-hdr-btn{
  display:inline-flex;align-items:center;gap:6px;font-size:11px;font-weight:700;
  color:#38bdf8;background:rgba(56,189,248,0.12);border:1px solid rgba(56,189,248,0.35);
  padding:6px 12px;border-radius:999px;cursor:pointer;transition:all 0.18s;
}
.ota-hdr-btn:hover{background:rgba(56,189,248,0.22);}
.ota-hdr-btn.has-upd{
  color:#000;background:linear-gradient(135deg,#f7931a,#fbbf24);border-color:#f7931a;
  box-shadow:0 0 16px rgba(247,147,26,0.38);animation:glow 2s infinite;
}
@keyframes glow{0%,100%{box-shadow:0 0 10px rgba(247,147,26,0.3);}50%{box-shadow:0 0 22px rgba(247,147,26,0.65);}}
.live-pill{display:inline-flex;align-items:center;gap:7px;font-size:11px;font-weight:700;color:#4ade80;background:rgba(34,197,94,0.12);border:1px solid rgba(34,197,94,0.3);padding:6px 11px;border-radius:999px;}
.live-pill.err{color:#f87171;background:rgba(239,68,68,0.12);border-color:rgba(239,68,68,0.3);}
.dot{width:7px;height:7px;border-radius:50%;background:currentColor;}
.pulse .dot{animation:pulse 1.6s infinite;}
@keyframes pulse{0%{box-shadow:0 0 0 0 currentColor;}70%{box-shadow:0 0 0 6px transparent;}100%{box-shadow:0 0 0 0 transparent;}}

/* Ana Menu (Navigation Bar) */
.nav-bar{
  display:flex;align-items:center;gap:6px;flex-wrap:wrap;
  background:var(--surf);border:1px solid var(--brd);border-radius:15px;
  padding:6px;margin-bottom:14px;
}
.nav-btn{
  flex:1;min-width:130px;display:inline-flex;align-items:center;justify-content:center;gap:8px;
  background:transparent;color:var(--mut);border:1px solid transparent;border-radius:11px;
  padding:10px 14px;font-size:13px;font-weight:700;cursor:pointer;transition:all 0.18s ease;
}
.nav-btn svg{width:16px;height:16px;flex-shrink:0;}
.nav-btn:hover{color:#fff;background:rgba(255,255,255,0.04);}
.nav-btn.act{
  background:linear-gradient(135deg,rgba(247,147,26,0.18),rgba(247,147,26,0.07));
  color:var(--pri);border-color:rgba(247,147,26,0.4);
  box-shadow:0 4px 14px rgba(247,147,26,0.12);
}
.nav-cnt{font-size:11px;font-weight:800;padding:2px 7px;border-radius:999px;background:rgba(255,255,255,0.08);color:#fff;}
.nav-btn.act .nav-cnt{background:var(--pri);color:#000;}
.tab-pane{display:none;animation:fadeIn 0.2s ease;}
.tab-pane.act{display:block;}
@keyframes fadeIn{from{opacity:0;transform:translateY(4px);}to{opacity:1;transform:translateY(0);}}

/* Update & Release Notes Banners */
.upd-banner{
  display:none;border-radius:16px;padding:15px 17px;margin-bottom:14px;
  border:1px solid rgba(247,147,26,0.4);
  background:linear-gradient(135deg,rgba(247,147,26,0.14),rgba(56,189,248,0.08));
  box-shadow:0 10px 28px rgba(0,0,0,0.4);
}
.upd-banner.ok{
  border-color:rgba(34,197,94,0.4);
  background:linear-gradient(135deg,rgba(34,197,94,0.13),rgba(15,17,26,0.92));
}
.upd-banner.show{display:block;animation:fadeIn 0.25s ease;}
.ub-top{display:flex;align-items:center;justify-content:space-between;flex-wrap:wrap;gap:10px;margin-bottom:10px;}
.ub-title{font-size:15px;font-weight:800;color:#fff;display:flex;align-items:center;gap:8px;}
.ub-notes{
  background:rgba(8,9,14,0.78);border:1px solid rgba(255,255,255,0.08);border-radius:11px;
  padding:10px 13px;font-size:12.5px;color:#e5e7eb;line-height:1.55;margin-bottom:11px;
}
.ub-notes b{color:var(--pri);display:block;font-size:11px;text-transform:uppercase;letter-spacing:0.5px;margin-bottom:3px;}
.upd-banner.ok .ub-notes b{color:#4ade80;}
.ub-acts{display:flex;flex-wrap:wrap;gap:8px;}

/* KPI Summary Cards */
.sum-grid{display:grid;grid-template-columns:repeat(auto-fit,minmax(190px,1fr));gap:12px;margin-bottom:14px;}
.sum-card{
  position:relative;overflow:hidden;
  background:var(--surf);border:1px solid var(--brd);border-radius:16px;
  padding:16px;transition:border-color 0.2s,transform 0.2s;
}
.sum-card::before{content:"";position:absolute;top:0;left:0;right:0;height:2px;background:var(--c-acc,var(--pri));opacity:0.85;}
.sum-card:hover{border-color:var(--brd-hi);transform:translateY(-1px);}
.sum-top{display:flex;align-items:center;justify-content:space-between;margin-bottom:8px;}
.sum-lbl{font-size:11px;font-weight:700;color:var(--mut);text-transform:uppercase;letter-spacing:0.5px;}
.sum-ico{width:30px;height:30px;border-radius:9px;display:flex;align-items:center;justify-content:center;background:rgba(255,255,255,0.05);color:var(--c-acc,var(--pri));}
.sum-ico svg{width:16px;height:16px;}
.sum-val{font-size:24px;font-weight:800;color:#fff;letter-spacing:-0.4px;}
.sum-val.acc{color:var(--pri);}
.sum-sub{font-size:11px;color:var(--dim);margin-top:5px;white-space:nowrap;overflow:hidden;text-overflow:ellipsis;}

/* Surface Cards & Controls */
.card{background:var(--surf);border:1px solid var(--brd);border-radius:16px;padding:16px;margin-bottom:14px;}
.card-title{font-size:15px;font-weight:800;color:#fff;display:flex;align-items:center;gap:8px;margin-bottom:4px;}
.card-sub{font-size:12px;color:var(--mut);margin-bottom:14px;line-height:1.5;}
.pool-bar{display:flex;align-items:center;justify-content:space-between;flex-wrap:wrap;gap:12px;padding-bottom:12px;border-bottom:1px solid var(--brd);}
.pool-chips{display:flex;flex-wrap:wrap;align-items:center;gap:8px;font-size:12px;}
.info-chip{display:inline-flex;align-items:center;gap:6px;background:var(--surf2);border:1px solid var(--brd);border-radius:10px;padding:6px 10px;color:#d1d5db;}
.info-chip strong{color:#fff;}
.info-chip a{color:var(--pri);text-decoration:none;font-weight:700;}
.info-chip a:hover{text-decoration:underline;}
.copy-btn{background:none;border:none;color:var(--mut);cursor:pointer;padding:2px 4px;font-size:11px;border-radius:5px;}
.copy-btn:hover{color:#fff;background:rgba(255,255,255,0.08);}

.actions-row{display:flex;flex-wrap:wrap;gap:8px;margin-top:12px;}
.btn{
  display:inline-flex;align-items:center;justify-content:center;gap:6px;
  background:#141622;color:var(--txt);border:1px solid rgba(255,255,255,0.1);
  border-radius:10px;padding:9px 13px;font-size:12px;font-weight:700;cursor:pointer;
  text-decoration:none;transition:all 0.15s ease;
}
.btn svg{width:14px;height:14px;flex-shrink:0;}
.btn:hover{border-color:var(--pri);background:#1b1e2e;}
.btn:active{transform:scale(0.98);}
.btn:disabled{opacity:0.5;cursor:not-allowed;}
.btn-pri{background:linear-gradient(135deg,#f7931a,#e87a08);color:#000;border-color:#f7931a;box-shadow:0 4px 14px rgba(247,147,26,0.22);}
.btn-pri:hover{filter:brightness(1.06);background:linear-gradient(135deg,#f7931a,#e87a08);}
.btn-ok{background:rgba(34,197,94,0.13);color:#4ade80;border-color:rgba(34,197,94,0.38);}
.btn-ok:hover{background:rgba(34,197,94,0.22);border-color:#4ade80;}
.btn-warn{background:rgba(245,158,11,0.13);color:#fbbf24;border-color:rgba(245,158,11,0.38);}
.btn-warn:hover{background:rgba(245,158,11,0.22);border-color:#fbbf24;}
.btn-red{background:rgba(239,68,68,0.13);color:#f87171;border-color:rgba(239,68,68,0.38);}
.btn-red:hover{background:rgba(239,68,68,0.22);border-color:#f87171;}
.btn-info{background:rgba(56,189,248,0.12);color:#38bdf8;border-color:rgba(56,189,248,0.38);}
.btn-info:hover{background:rgba(56,189,248,0.22);border-color:#38bdf8;}
.btn-sm{padding:6px 10px;font-size:11px;border-radius:8px;}

/* Filter & Search Bar */
.nodes-bar{display:flex;align-items:center;justify-content:space-between;flex-wrap:wrap;gap:10px;margin:4px 2px 12px;}
.nodes-title{display:flex;align-items:center;gap:10px;}
.nodes-title h2{font-size:16px;font-weight:800;color:#fff;}
.nodes-sub{font-size:12px;color:var(--mut);}
.filter-grp{display:flex;align-items:center;gap:8px;flex-wrap:wrap;}
.f-pills{display:flex;background:var(--surf);border:1px solid var(--brd);border-radius:10px;padding:3px;gap:2px;}
.fp{background:transparent;border:none;color:var(--mut);font-size:11px;font-weight:700;padding:6px 10px;border-radius:7px;cursor:pointer;}
.fp.act{background:rgba(247,147,26,0.18);color:var(--pri);}
.srch{background:var(--surf);color:#fff;border:1px solid var(--brd);border-radius:10px;padding:7px 12px;font-size:12px;outline:none;width:170px;}
.srch:focus{border-color:var(--pri);}

/* Nodes Grid */
.nodes-grid{display:grid;grid-template-columns:repeat(auto-fill,minmax(320px,1fr));gap:12px;}
.node{
  position:relative;overflow:hidden;
  background:var(--surf);border:1px solid var(--brd);border-radius:16px;
  padding:15px;display:flex;flex-direction:column;gap:11px;transition:border-color 0.2s;
}
.node::before{content:"";position:absolute;top:0;left:0;right:0;height:2px;background:var(--st-c,var(--info));opacity:0.8;}
.node.is-m{border-color:rgba(247,147,26,0.28);}
.node.off{opacity:0.62;border-color:rgba(239,68,68,0.25);}
.node.idflash{border-color:var(--pri);box-shadow:0 0 0 2px rgba(247,147,26,0.45),0 0 24px rgba(247,147,26,0.25);}
.node-top{display:flex;align-items:flex-start;justify-content:space-between;gap:8px;}
.node-name{font-size:15px;font-weight:800;color:#fff;word-break:break-word;letter-spacing:-0.2px;}
.badges{display:flex;gap:5px;flex-wrap:wrap;margin-top:5px;}
.tag{font-size:10px;font-weight:700;padding:2px 7px;border-radius:6px;background:#161824;color:#d1d5db;border:1px solid var(--brd);}
.tag.m{background:rgba(247,147,26,0.16);color:var(--pri);border-color:rgba(247,147,26,0.4);}
.tag.v{background:rgba(56,189,248,0.14);color:#38bdf8;border-color:rgba(56,189,248,0.34);}
.tag.old{background:rgba(245,158,11,0.16);color:#fbbf24;border-color:rgba(245,158,11,0.38);}
.st-pill{display:inline-flex;align-items:center;gap:6px;font-size:11px;font-weight:700;padding:4px 9px;border-radius:999px;flex-shrink:0;}
.st-mine{color:#4ade80;background:rgba(34,197,94,0.13);border:1px solid rgba(34,197,94,0.32);}
.st-pause{color:#fbbf24;background:rgba(245,158,11,0.13);border:1px solid rgba(245,158,11,0.35);}
.st-conn{color:#60a5fa;background:rgba(59,130,246,0.13);border:1px solid rgba(59,130,246,0.35);}
.st-off{color:#f87171;background:rgba(239,68,68,0.13);border:1px solid rgba(239,68,68,0.35);}

.metrics{display:grid;grid-template-columns:repeat(3,1fr);gap:8px;background:var(--surf2);border:1px solid rgba(255,255,255,0.05);border-radius:12px;padding:11px;}
.met-k{font-size:10px;color:var(--dim);margin-bottom:2px;font-weight:600;}
.met-v{font-size:13px;font-weight:700;color:#fff;}
.met-v.hi{color:var(--pri);}
.t-ok{color:#e5e7eb;}.t-warn{color:#fbbf24;}.t-hot{color:#f87171;}
.sig-ok{color:#4ade80;}.sig-mid{color:#fbbf24;}.sig-bad{color:#f87171;}
.meta-line{font-size:11px;color:var(--dim);display:flex;justify-content:space-between;flex-wrap:wrap;gap:6px;font-family:ui-monospace,SFMono-Regular,Consolas,monospace;}
.node-btns{display:flex;flex-wrap:wrap;gap:6px;}
.empty{grid-column:1/-1;text-align:center;padding:36px 16px;color:var(--mut);font-size:13px;background:var(--surf);border:1px dashed var(--brd);border-radius:16px;}

/* Settings Form */
.sec-lbl{font-size:12px;font-weight:800;color:var(--pri);text-transform:uppercase;letter-spacing:0.6px;margin:16px 0 8px;padding-bottom:6px;border-bottom:1px solid var(--brd);}
.sec-lbl:first-child{margin-top:0;}
.cfg-grid{display:grid;grid-template-columns:repeat(auto-fit,minmax(220px,1fr));gap:12px;}
.fld label{display:block;font-size:11px;font-weight:600;color:var(--mut);margin-bottom:5px;}
.fld input{width:100%;background:var(--surf2);color:#fff;border:1px solid var(--brd);border-radius:10px;padding:10px 12px;font-size:13px;outline:none;transition:border-color 0.15s;}
.fld input:focus{border-color:var(--pri);}
.chk-row{display:flex;align-items:center;gap:9px;margin-top:14px;cursor:pointer;font-size:13px;color:#d1d5db;background:var(--surf2);border:1px solid var(--brd);padding:11px 13px;border-radius:10px;}
.chk-row input{width:17px;height:17px;accent-color:var(--pri);}

/* OTA & Modals */
.ota-box{padding:14px;border-radius:12px;background:var(--surf2);border:1px solid var(--brd);font-size:13px;margin:12px 0;line-height:1.65;}
.modal-bg{display:none;position:fixed;inset:0;background:rgba(0,0,0,0.75);backdrop-filter:blur(6px);z-index:99;align-items:center;justify-content:center;padding:16px;}
.modal-bg.open{display:flex;}
.modal{max-width:480px;width:100%;background:#10121c;border:1px solid var(--brd-hi);border-radius:18px;padding:22px;box-shadow:0 24px 60px rgba(0,0,0,0.85);max-height:90vh;overflow-y:auto;}
.modal h3{font-size:17px;font-weight:800;color:#fff;margin-bottom:8px;display:flex;align-items:center;justify-content:space-between;gap:8px;}
.modal p{font-size:13px;color:var(--mut);line-height:1.55;margin-bottom:14px;}
.modal input{width:100%;background:var(--surf2);color:#fff;border:1px solid var(--brd-hi);border-radius:10px;padding:10px 12px;font-size:14px;outline:none;margin-bottom:14px;}
.modal input:focus{border-color:var(--pri);}
.modal-acts{display:flex;justify-content:flex-end;flex-wrap:wrap;gap:8px;margin-top:14px;}

.om-grid{display:grid;grid-template-columns:1fr 1fr;gap:8px;margin-bottom:12px;}
.om-kv{background:var(--surf2);border:1px solid var(--brd);border-radius:10px;padding:10px 12px;}
.om-k{font-size:10px;color:var(--dim);text-transform:uppercase;font-weight:700;margin-bottom:3px;}
.om-v{font-size:13px;color:#fff;font-weight:700;}
.om-bar{height:7px;background:#161926;border-radius:999px;overflow:hidden;margin:10px 0;}
.om-bar i{display:block;height:100%;width:100%;background:linear-gradient(90deg,#f7931a,#38bdf8,#4ade80);background-size:200% 100%;animation:slide 1.4s linear infinite;}
@keyframes slide{from{background-position:0 0;}to{background-position:200% 0;}}
.om-dev-list{max-height:220px;overflow-y:auto;display:flex;flex-direction:column;gap:6px;margin-top:10px;}
.om-dev{display:flex;align-items:center;justify-content:space-between;background:var(--surf2);border:1px solid var(--brd);border-radius:10px;padding:8px 11px;font-size:12px;}
.om-dev strong{color:#fff;}

.toast{
  position:fixed;bottom:18px;left:50%;transform:translateX(-50%) translateY(20px);
  opacity:0;pointer-events:none;z-index:110;
  padding:11px 18px;border-radius:12px;font-size:13px;font-weight:700;
  backdrop-filter:blur(10px);box-shadow:0 12px 32px rgba(0,0,0,0.6);
  transition:all 0.22s ease;white-space:nowrap;max-width:92vw;overflow:hidden;text-overflow:ellipsis;
}
.toast.ok{opacity:1;transform:translateX(-50%) translateY(0);background:rgba(16,42,24,0.94);border:1px solid #22c55e;color:#4ade80;}
.toast.err{opacity:1;transform:translateX(-50%) translateY(0);background:rgba(48,14,16,0.94);border:1px solid #ef4444;color:#f87171;}

@media(max-width:600px){
  .hdr{padding:11px 12px;}
  .nav-btn{padding:9px 8px;font-size:12px;min-width:100px;}
  .srch{width:100%;}
  .filter-grp{width:100%;justify-content:space-between;}
  .om-grid{grid-template-columns:1fr;}
}
</style>
</head>
<body>
<div class="wrap">
  <header class="hdr">
    <div class="brand">
      <div class="logo-box"><img src="/logo.png" alt="3d brint"></div>
      <div class="brand-txt">
        <h1>3dbrint Farm Kontrol</h1>
        <span>Merkezi Solo Bitcoin Madencilik Yönetimi</span>
      </div>
    </div>
    <div class="hdr-right">
      <button type="button" class="badge" id="fw-ver" title="Sürüm Yeniliklerini Gör" onclick="showReleaseNotesPopup()">3dbrint Farm v2.5.0</button>
      <button type="button" class="ota-hdr-btn" id="hdr-ota-btn" onclick="openOtaModal(true)">
        <svg width="13" height="13" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.4"><polyline points="23 4 23 10 17 10"/><path d="M20.49 15a9 9 0 1 1-2.12-9.36L23 10"/></svg>
        <span id="hdr-ota-txt">Güncellemeyi Denetle</span>
      </button>
      <span class="live-pill pulse" id="live-pill"><span class="dot"></span><span id="live-txt">Canlı</span></span>
    </div>
  </header>

  <!-- Ana Menu -->
  <nav class="nav-bar" aria-label="Ana Menü">
    <button type="button" class="nav-btn act" id="nav-overview" onclick="switchTab('overview')">
      <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.2"><rect x="3" y="3" width="7" height="7" rx="1.5"/><rect x="14" y="3" width="7" height="7" rx="1.5"/><rect x="3" y="14" width="7" height="7" rx="1.5"/><rect x="14" y="14" width="7" height="7" rx="1.5"/></svg>
      <span>Ana Menü</span>
      <span class="nav-cnt" id="nav-online">0</span>
    </button>
    <button type="button" class="nav-btn" id="nav-settings" onclick="switchTab('settings')">
      <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.2"><path d="M12 15a3 3 0 1 0 0-6 3 3 0 0 0 0 6Z"/><path d="M19.4 15a1.65 1.65 0 0 0 .33 1.82l.06.06a2 2 0 1 1-2.83 2.83l-.06-.06a1.65 1.65 0 0 0-1.82-.33 1.65 1.65 0 0 0-1 1.51V21a2 2 0 0 1-4 0v-.09A1.65 1.65 0 0 0 9 19.4a1.65 1.65 0 0 0-1.82.33l-.06.06a2 2 0 1 1-2.83-2.83l.06-.06a1.65 1.65 0 0 0 .33-1.82 1.65 1.65 0 0 0-1.51-1H3a2 2 0 0 1 0-4h.09A1.65 1.65 0 0 0 4.6 9a1.65 1.65 0 0 0-.33-1.82l-.06-.06a2 2 0 1 1 2.83-2.83l.06.06a1.65 1.65 0 0 0 1.82.33H9a1.65 1.65 0 0 0 1-1.51V3a2 2 0 0 1 4 0v.09a1.65 1.65 0 0 0 1 1.51 1.65 1.65 0 0 0 1.82-.33l.06-.06a2 2 0 1 1 2.83 2.83l-.06.06a1.65 1.65 0 0 0-.33 1.82V9a1.65 1.65 0 0 0 1.51 1H21a2 2 0 0 1 0 4h-.09a1.65 1.65 0 0 0-1.51 1Z"/></svg>
      <span>Farm &amp; WiFi Ayarları</span>
    </button>
    <button type="button" class="nav-btn" id="nav-ota" onclick="switchTab('ota')">
      <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.2"><path d="M21 15v4a2 2 0 0 1-2 2H5a2 2 0 0 1-2-2v-4"/><polyline points="7 10 12 15 17 10"/><line x1="12" y1="15" x2="12" y2="3"/></svg>
      <span>Güncelleme (OTA)</span>
    </button>
  </nav>

  <!-- YENI SURUM YUKLENDI BILDIRIMI (YAYINLANAN YENILIKLER) -->
  <div id="ota-whatsnew-banner" class="upd-banner ok">
    <div class="ub-top">
      <div class="ub-title">&#127881; <span id="wn-title">Yeni Sürüm Yüklendi!</span></div>
      <button type="button" class="btn btn-sm" onclick="dismissWhatsNew()">Tamam, Kapat</button>
    </div>
    <div class="ub-notes"><b>Yayınlanan Yenilikler &amp; Sürüm Notları</b><span id="wn-notes"></span></div>
  </div>

  <!-- YENI GUNCELLEME MEVCUT BILDIRIMI -->
  <div id="ota-new-banner" class="upd-banner">
    <div class="ub-top">
      <div class="ub-title">&#128640; <span id="nb-title">Yeni Güncelleme Yayınlandı!</span></div>
      <span class="badge" id="nb-ver-jump">v2.5.0 &rarr; v2.6.0</span>
    </div>
    <div class="ub-notes"><b>Yayınlanan Yenilikler</b><span id="nb-notes"></span></div>
    <div class="ub-acts">
      <button type="button" class="btn btn-ok" onclick="startMasterUpdateFlow()">Bu Cihazı Güncelle (Master)</button>
      <button type="button" class="btn btn-pri" onclick="startAllUpdateFlow()">Tümünü Güncelle (Tüm Farm)</button>
      <button type="button" class="btn btn-info" onclick="openOtaModal(false)">Güncelleme Ekranını Aç</button>
    </div>
  </div>

  <!-- TAB 1: ANA MENU & CIHAZLAR -->
  <section id="tab-overview" class="tab-pane act">
    <div class="sum-grid">
      <div class="sum-card" style="--c-acc:#f7931a;">
        <div class="sum-top">
          <div class="sum-lbl">Toplam Hashrate</div>
          <div class="sum-ico"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.2"><polygon points="13 2 3 14 12 14 11 22 21 10 12 10 13 2"/></svg></div>
        </div>
        <div class="sum-val acc" id="sum-hr">0.00 kH/s</div>
        <div class="sum-sub" id="sum-pool">Havuz: --</div>
      </div>

      <div class="sum-card" style="--c-acc:#22c55e;">
        <div class="sum-top">
          <div class="sum-lbl">Aktif Cihazlar</div>
          <div class="sum-ico"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.2"><rect x="2" y="3" width="20" height="7" rx="2"/><rect x="2" y="14" width="20" height="7" rx="2"/><line x1="6" y1="6.5" x2="6.01" y2="6.5"/><line x1="6" y1="17.5" x2="6.01" y2="17.5"/></svg></div>
        </div>
        <div class="sum-val" id="sum-cnt">0 / 0</div>
        <div class="sum-sub" id="sum-master">Master: 3dbrint.local</div>
      </div>

      <div class="sum-card" style="--c-acc:#38bdf8;">
        <div class="sum-top">
          <div class="sum-lbl">Shares / Valid</div>
          <div class="sum-ico"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.2"><path d="M22 11.08V12a10 10 0 1 1-5.93-9.14"/><polyline points="22 4 12 14.01 9 11.01"/></svg></div>
        </div>
        <div class="sum-val" id="sum-sh">0 / 0</div>
        <div class="sum-sub">Havuz kabul payları</div>
      </div>

      <div class="sum-card" style="--c-acc:#a855f7;">
        <div class="sum-top">
          <div class="sum-lbl">Farm Best Diff</div>
          <div class="sum-ico"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.2"><path d="M6 9H4.5a2.5 2.5 0 0 1 0-5H6"/><path d="M18 9h1.5a2.5 2.5 0 0 0 0-5H18"/><path d="M4 22h16"/><path d="M10 14.66V17c0 .55-.47.98-.97 1.21C7.85 18.75 7 20.24 7 22"/><path d="M14 14.66V17c0 .55.47.98.97 1.21C16.15 18.75 17 20.24 17 22"/><path d="M18 2H6v7a6 6 0 0 0 12 0V2Z"/></svg></div>
        </div>
        <div class="sum-val" id="sum-bd">0.0</div>
        <div class="sum-sub">En yüksek zorluk rekoru</div>
      </div>

      <div class="sum-card" style="--c-acc:#eab308;">
        <div class="sum-top">
          <div class="sum-lbl">Toplam Akım / Güç</div>
          <div class="sum-ico"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.2"><path d="M18 10h-1.26A8 8 0 1 0 9 20h9a5 5 0 0 0 0-10z"/></svg></div>
        </div>
        <div class="sum-val" id="sum-ma">0 mA</div>
        <div class="sum-sub" id="sum-mah">0.00 W &bull; 0.0 mAh</div>
      </div>
    </div>

    <div class="card">
      <div class="pool-bar">
        <div class="pool-chips">
          <div class="info-chip"><strong>Havuz:</strong> <span id="lbl-pool">--</span></div>
          <div class="info-chip">
            <strong>Cüzdan:</strong> <span id="lbl-wallet">--</span>
            <button type="button" class="copy-btn" title="Cüzdanı Kopyala" onclick="copyWallet()">Kopyala</button>
          </div>
          <div class="info-chip" id="chip-wifi" style="display:none;"><strong>WiFi:</strong> <span id="lbl-wifi">--</span></div>
          <div class="info-chip"><strong>Isı Limiti:</strong> <span id="lbl-temp">75 &deg;C</span></div>
        </div>
        <button type="button" id="btn-autojoin" class="btn btn-ok" onclick="toggleAutoJoin()">Oto-Katılım: AÇIK</button>
      </div>

      <div class="actions-row">
        <button type="button" class="btn btn-ok" onclick="sendCmd('ALL','resume')">
          <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.2"><polygon points="5 3 19 12 5 21 5 3"/></svg>
          Tümünü Başlat
        </button>
        <button type="button" class="btn btn-warn" onclick="sendCmd('ALL','pause')">
          <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.2"><rect x="6" y="4" width="4" height="16"/><rect x="14" y="4" width="4" height="16"/></svg>
          Tümünü Duraklat
        </button>
        <button type="button" class="btn" onclick="sendCmd('ALL','toggle_screen')">
          <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.2"><rect x="2" y="3" width="20" height="14" rx="2"/><line x1="8" y1="21" x2="16" y2="21"/><line x1="12" y1="17" x2="12" y2="21"/></svg>
          Ekran / LED (Tümü)
        </button>
        <button type="button" class="btn btn-info" onclick="openOtaModal(true)">
          <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.2"><path d="M21 15v4a2 2 0 0 1-2 2H5a2 2 0 0 1-2-2v-4"/><polyline points="7 10 12 15 17 10"/><line x1="12" y1="15" x2="12" y2="3"/></svg>
          Güncelleme Denetle / Güncelle
        </button>
        <button type="button" class="btn" onclick="pruneOffline()">
          <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.2"><polyline points="3 6 5 6 21 6"/><path d="M19 6l-1 14H6L5 6"/><path d="M10 11v6"/><path d="M14 11v6"/></svg>
          Çevrimdışıları Temizle
        </button>
        <button type="button" class="btn btn-red" onclick="askConfirm('Tüm Cihazları Yeniden Başlat','Farmdaki tüm cihazlar yeniden başlatılacak. Onaylıyor musunuz?',function(){sendCmd('ALL','restart');})">
          <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.2"><polyline points="23 4 23 10 17 10"/><path d="M20.49 15a9 9 0 1 1-2.12-9.36L23 10"/></svg>
          Tümünü Yeniden Başlat
        </button>
      </div>
    </div>

    <div class="nodes-bar">
      <div class="nodes-title">
        <h2>Bağlı Cihazlar</h2>
        <span class="nodes-sub" id="nodes-sub">Güncelleniyor...</span>
      </div>
      <div class="filter-grp">
        <div class="f-pills">
          <button type="button" class="fp act" onclick="setFilter('all',this)">Tümü</button>
          <button type="button" class="fp" onclick="setFilter('mine',this)">Kazıyor</button>
          <button type="button" class="fp" onclick="setFilter('pause',this)">Duraklatılmış</button>
          <button type="button" class="fp" onclick="setFilter('off',this)">Çevrimdışı</button>
        </div>
        <input type="search" class="srch" id="node-search" placeholder="Cihaz / IP ara..." oninput="renderCached()">
      </div>
    </div>

    <div id="nodes-grid" class="nodes-grid">
      <div class="empty">Cihaz verileri yükleniyor...</div>
    </div>
  </section>

  <!-- TAB 2: FARM & WIFI AYARLARI -->
  <section id="tab-settings" class="tab-pane">
    <div class="card">
      <div class="card-title">Farm &amp; Ağ Yapılandırması</div>
      <div class="card-sub">Buradan kaydettiğiniz tüm ayarlar Master cihaz üzerinden bağlı bütün Worker kartlara otomatik olarak dağıtılır.</div>
      <form onsubmit="return saveFarmConfig(event)">
        <div class="sec-lbl">1. WiFi &amp; Otomatik Yedek Ağ (Failover)</div>
        <div class="cfg-grid">
          <div class="fld">
            <label for="cfg-wifi">1. WiFi Ağ Adı (SSID)</label>
            <input id="cfg-wifi" type="text" maxlength="32" placeholder="Ev_WiFi" oninput="markDirty()">
          </div>
          <div class="fld">
            <label for="cfg-wifipass">1. WiFi Şifresi (Değiştirmek için yazın)</label>
            <input id="cfg-wifipass" type="password" maxlength="64" placeholder="••••••••" oninput="markDirty()">
          </div>
          <div class="fld">
            <label for="cfg-wifi2">2. Yedek WiFi Adı (1. Ağ Koparsa Geçer)</label>
            <input id="cfg-wifi2" type="text" maxlength="32" placeholder="Telefon_Hotspot" oninput="markDirty()">
          </div>
          <div class="fld">
            <label for="cfg-wifipass2">2. Yedek WiFi Şifresi</label>
            <input id="cfg-wifipass2" type="password" maxlength="64" placeholder="••••••••" oninput="markDirty()">
          </div>
        </div>

        <div class="sec-lbl">2. Madencilik Havuzu &amp; BTC Cüzdanı</div>
        <div class="cfg-grid">
          <div class="fld">
            <label for="cfg-pool">Havuz Adresi (Pool URL)</label>
            <input id="cfg-pool" type="text" maxlength="78" placeholder="pool.nerdminer.io" oninput="markDirty()">
          </div>
          <div class="fld">
            <label for="cfg-port">Havuz Portu</label>
            <input id="cfg-port" type="number" min="1" max="65535" placeholder="3333" oninput="markDirty()">
          </div>
          <div class="fld">
            <label for="cfg-pass">Havuz Şifresi</label>
            <input id="cfg-pass" type="text" maxlength="78" placeholder="x" oninput="markDirty()">
          </div>
          <div class="fld">
            <label for="cfg-wallet">BTC Cüzdan Adresi</label>
            <input id="cfg-wallet" type="text" maxlength="78" placeholder="bc1q..." oninput="markDirty()">
          </div>
        </div>

        <div class="sec-lbl">3. Termal Koruma &amp; Sistem</div>
        <div class="cfg-grid">
          <div class="fld">
            <label for="cfg-maxtemp">Aşırı Isınma Koruması (Max &deg;C)</label>
            <input id="cfg-maxtemp" type="number" min="45" max="90" placeholder="75" oninput="markDirty()">
          </div>
          <div class="fld">
            <label for="cfg-tz">Saat Dilimi (UTC Farkı)</label>
            <input id="cfg-tz" type="number" min="-12" max="12" placeholder="3" oninput="markDirty()">
          </div>
        </div>

        <label class="chk-row" for="cfg-stats">
          <input id="cfg-stats" type="checkbox" onchange="markDirty()">
          <span>Madencilik istatistiklerini flash hafızaya (NVS) kaydet</span>
        </label>

        <div class="actions-row" style="margin-top:16px;">
          <button type="submit" class="btn btn-pri">
            <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.2"><path d="M19 21H5a2 2 0 0 1-2-2V5a2 2 0 0 1 2-2h11l5 5v11a2 2 0 0 1-2 2z"/><polyline points="17 21 17 13 7 13 7 21"/><polyline points="7 3 7 8 15 8"/></svg>
            Ayarları Kaydet ve Tüm Farm'a Gönder
          </button>
        </div>
      </form>
    </div>
  </section>

  <!-- TAB 3: GITHUB OTA GUNCELLEME -->
  <section id="tab-ota" class="tab-pane">
    <div class="card">
      <div class="card-title">GitHub OTA &amp; Otomatik Firmware Güncelleme</div>
      <div class="card-sub">Cihazlar en son sürümü <strong>mefeoku/3dbrint_mining</strong> GitHub deposundan otomatik çeker veya kendi bilgisayarınızdan manuel <code>.bin</code> yükleyebilirsiniz.</div>
      <div class="pool-chips" style="margin-bottom:10px;">
        <div class="info-chip"><strong>Mevcut Sürüm:</strong> <span id="ota-tab-cur" style="color:var(--pri);font-weight:800;">v2.5.0</span></div>
        <div class="info-chip"><strong>Depo:</strong> <a href="https://github.com/mefeoku/3dbrint_mining" target="_blank">mefeoku/3dbrint_mining &#8599;</a></div>
      </div>

      <div class="ub-notes" style="margin-bottom:12px;">
        <b>Bu Sürümdeki Yenilikler</b>
        <span id="ota-tab-relnotes">Yükleniyor...</span>
      </div>

      <div id="ota-status-box" class="ota-box" style="display:none;"></div>

      <div class="actions-row">
        <button type="button" class="btn btn-info" onclick="checkOtaUpdate(false)">
          <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.2"><circle cx="11" cy="11" r="8"/><line x1="21" y1="21" x2="16.65" y2="16.65"/></svg>
          Güncellemeyi Denetle
        </button>
        <button type="button" class="btn btn-ok" id="btn-ota-this" style="display:none;" onclick="startMasterUpdateFlow()">Bu Cihazı Güncelle</button>
        <button type="button" class="btn btn-pri" onclick="startAllUpdateFlow()">
          <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.2"><path d="M21 15v4a2 2 0 0 1-2 2H5a2 2 0 0 1-2-2v-4"/><polyline points="7 10 12 15 17 10"/><line x1="12" y1="15" x2="12" y2="3"/></svg>
          Tümünü Güncelle (Tüm Farm)
        </button>
        <a class="btn" href="/update" target="_blank">
          <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.2"><path d="M21 15v4a2 2 0 0 1-2 2H5a2 2 0 0 1-2-2v-4"/><polyline points="17 8 12 3 7 8"/><line x1="12" y1="3" x2="12" y2="15"/></svg>
          Manuel .BIN Yükle
        </a>
      </div>
    </div>
  </section>
</div>

<!-- Genel Onay / Ad Degistir Modal -->
<div id="modal-bg" class="modal-bg" onclick="if(event.target===this)closeModal()">
  <div class="modal">
    <h3 id="m-title">Onay</h3>
    <p id="m-desc"></p>
    <input id="m-inp" type="text" maxlength="20" style="display:none;">
    <div class="modal-acts">
      <button type="button" class="btn" onclick="closeModal()">Vazgeç</button>
      <button type="button" id="m-ok" class="btn btn-pri">Onayla</button>
    </div>
  </div>
</div>

<!-- Ozel Guncelleme & Tumunu Guncelle Ekrani Modal -->
<div id="ota-modal-bg" class="modal-bg" onclick="if(event.target===this && !otaRunning)closeOtaModal()">
  <div class="modal">
    <h3>
      <span id="om-title">Güncelleme Merkezi</span>
      <span class="badge" id="om-badge">v2.5.0</span>
    </h3>

    <!-- Ekran 1: Denetleme ve Secim Ekrani -->
    <div id="om-check">
      <div class="om-grid">
        <div class="om-kv"><div class="om-k">Kurulu Sürüm</div><div class="om-v" id="om-cur">v2.5.0</div></div>
        <div class="om-kv"><div class="om-k">GitHub En Son</div><div class="om-v" id="om-lat">Denetleniyor...</div></div>
      </div>
      <div class="om-kv" style="margin-bottom:10px;"><div class="om-k">Donanım Modeli</div><div class="om-v" id="om-hw">--</div></div>
      <div class="ub-notes" id="om-notes-box">
        <b>Yayınlanan Yenilikler &amp; Sürüm Notları</b>
        <span id="om-notes">GitHub sürüm bilgileri kontrol ediliyor...</span>
      </div>
      <div class="modal-acts" style="justify-content:flex-start;">
        <button type="button" class="btn btn-info" onclick="checkOtaUpdate(true)">Tekrar Denetle</button>
        <button type="button" class="btn btn-ok" id="om-btn-one" onclick="startMasterUpdateFlow()">Güncelle (Master)</button>
        <button type="button" class="btn btn-pri" id="om-btn-all" onclick="startAllUpdateFlow()">Tümünü Güncelle</button>
        <a class="btn" href="/update" target="_blank">Manuel .BIN</a>
        <button type="button" class="btn" style="margin-left:auto;" onclick="closeOtaModal()">Kapat</button>
      </div>
    </div>

    <!-- Ekran 2: Canli Guncelleme / Tumunu Guncelle Ekrani -->
    <div id="om-progress" style="display:none;">
      <p id="om-prog-desc">Firmware GitHub üzerinden indiriliyor, flash belleğe yazılıyor ve cihazlar yeniden başlatılıyor...</p>
      <div class="om-bar" id="om-prog-bar"><i></i></div>
      <div id="om-prog-state" style="font-size:12px;font-weight:700;color:var(--pri);margin-bottom:8px;">İşlem başlatılıyor...</div>
      <div class="om-dev-list" id="om-dev-list"></div>
      <div class="modal-acts">
        <button type="button" class="btn" onclick="closeOtaModal()">Arka Planda Devam Et / Kapat</button>
      </div>
    </div>
  </div>
</div>

<div id="toast" class="toast"></div>

<script>
var cfgDirty = false;
var cfgLoaded = false;
var currentAutoJoin = true;
var inFlight = false;
var lastData = null;
var curFilter = 'all';
var curWallet = '';
var nodeByMac = {};
var otaState = { currentVer: '2.5.0', releaseNotes: '', latestVer: '', latestNotes: '', hasUpdate: false, hwTitle: '' };
var otaRunning = false;
var otaTrackMode = '';
var otaTrackTargets = [];
var otaStartTime = 0;

function switchTab(t) {
  var tabs = ['overview','settings','ota'];
  for (var i = 0; i < tabs.length; i++) {
    var k = tabs[i];
    document.getElementById('tab-' + k).className = 'tab-pane' + (k === t ? ' act' : '');
    document.getElementById('nav-' + k).className = 'nav-btn' + (k === t ? ' act' : '');
  }
}

function setFilter(f, btn) {
  curFilter = f;
  var bs = document.querySelectorAll('.fp');
  for (var i = 0; i < bs.length; i++) bs[i].className = 'fp';
  if (btn) btn.className = 'fp act';
  renderCached();
}

function markDirty() { cfgDirty = true; }

function esc(s) {
  if (s === null || s === undefined) return '';
  return String(s).replace(/&/g,'&amp;').replace(/</g,'&lt;').replace(/>/g,'&gt;').replace(/"/g,'&quot;').replace(/'/g,'&#39;');
}

function showToast(msg, ok) {
  var el = document.getElementById('toast');
  el.textContent = msg;
  el.className = 'toast ' + (ok ? 'ok' : 'err');
  clearTimeout(window._tt);
  window._tt = setTimeout(function(){ el.className = 'toast'; }, 3500);
}

var _modalCb = null;
function closeModal() {
  document.getElementById('modal-bg').className = 'modal-bg';
  _modalCb = null;
}
function askConfirm(title, desc, cb, danger) {
  document.getElementById('m-title').textContent = title;
  document.getElementById('m-desc').textContent = desc;
  document.getElementById('m-inp').style.display = 'none';
  var okb = document.getElementById('m-ok');
  okb.className = 'btn ' + (danger ? 'btn-red' : 'btn-pri');
  okb.textContent = 'Onayla';
  _modalCb = cb;
  okb.onclick = function() { var fn = _modalCb; closeModal(); if (fn) fn(); };
  document.getElementById('modal-bg').className = 'modal-bg open';
}
function renameNode(mac) {
  var oldName = (nodeByMac[mac] && nodeByMac[mac].name) ? nodeByMac[mac].name : '';
  document.getElementById('m-title').textContent = 'Cihaz Adını Değiştir';
  document.getElementById('m-desc').textContent = 'Yeni cihaz adını girin (boşluksuz, en fazla 20 karakter):';
  var inp = document.getElementById('m-inp');
  inp.value = oldName || '';
  inp.style.display = 'block';
  var okb = document.getElementById('m-ok');
  okb.className = 'btn btn-pri';
  okb.textContent = 'Kaydet';
  okb.onclick = function() {
    var nv = inp.value.trim();
    closeModal();
    if (nv) sendCmd(mac, 'rename', nv);
  };
  document.getElementById('modal-bg').className = 'modal-bg open';
  setTimeout(function(){ inp.focus(); inp.select(); }, 60);
}
function askNodeRestart(mac) {
  var nm = (nodeByMac[mac] && nodeByMac[mac].name) ? nodeByMac[mac].name : mac;
  askConfirm('Cihazı Yeniden Başlat', nm + ' yeniden başlatılsın mı?', function(){ sendCmd(mac, 'restart'); });
}
function askNodeReset(mac) {
  var nm = (nodeByMac[mac] && nodeByMac[mac].name) ? nodeByMac[mac].name : mac;
  askConfirm('Cihazı Sıfırla', nm + ' cihazının WiFi ve cüzdan ayarları silinecek! Emin misiniz?', function(){ sendCmd(mac, 'reset'); }, true);
}
document.addEventListener('keydown', function(e){ if (e.key === 'Escape') { closeModal(); if (!otaRunning) closeOtaModal(); } });

function copyWallet() {
  if (!curWallet) return showToast('Cüzdan adresi tanımlı değil', false);
  if (navigator.clipboard) {
    navigator.clipboard.writeText(curWallet).then(function(){ showToast('Cüzdan adresi kopyalandı!', true); });
  } else {
    showToast(curWallet, true);
  }
}

function fmtUp(sec) {
  sec = parseInt(sec || 0, 10);
  var d = Math.floor(sec / 86400);
  var h = Math.floor((sec % 86400) / 3600);
  var m = Math.floor((sec % 3600) / 60);
  var s = sec % 60;
  var pad = function(n){ return (n < 10 ? '0' : '') + n; };
  return (d > 0 ? d + 'g ' : '') + pad(h) + ':' + pad(m) + ':' + pad(s);
}

function fmtDiff(v) {
  var n = Number(v || 0);
  if (n <= 0) return '0.0';
  if (n >= 1e9) return (n / 1e9).toFixed(2) + 'G';
  if (n >= 1e6) return (n / 1e6).toFixed(2) + 'M';
  if (n >= 1e3) return (n / 1e3).toFixed(2) + 'K';
  if (n >= 1) return n.toFixed(2);
  return n.toFixed(4);
}

async function sendCmd(target, cmd, arg) {
  try {
    var r = await fetch('/api/farm/cmd', {
      method: 'POST',
      headers: {'Content-Type':'application/json'},
      body: JSON.stringify({target: target, cmd: cmd, arg: arg || ''})
    });
    var d = await r.json();
    if (d.ok) {
      showToast('Komut gönderildi: ' + cmd + (target === 'ALL' ? ' (Tümü)' : ''), true);
      setTimeout(fetchStatus, 350);
    } else {
      showToast('Hata: ' + (d.error || 'Bilinmeyen'), false);
    }
  } catch (e) {
    showToast('Bağlantı hatası!', false);
  }
}

async function toggleAutoJoin() {
  var targetState = !currentAutoJoin;
  await sendCmd('ALL', targetState ? 'autojoin_on' : 'autojoin_off');
}

async function pruneOffline() {
  try {
    var r = await fetch('/api/farm/prune', { method: 'POST' });
    var d = await r.json();
    if (d.ok) {
      showToast('Çevrimdışı cihazlar temizlendi (' + (d.removed || 0) + ').', true);
      fetchStatus();
    }
  } catch (e) {
    showToast('Temizleme hatası!', false);
  }
}

async function saveFarmConfig(ev) {
  ev.preventDefault();
  var body = {
    pool: document.getElementById('cfg-pool').value.trim(),
    port: parseInt(document.getElementById('cfg-port').value || '3333', 10),
    poolPass: document.getElementById('cfg-pass').value,
    wallet: document.getElementById('cfg-wallet').value.trim(),
    tz: parseInt(document.getElementById('cfg-tz').value || '3', 10),
    saveStats: document.getElementById('cfg-stats').checked,
    wifi: document.getElementById('cfg-wifi').value.trim(),
    wifiPass: document.getElementById('cfg-wifipass').value,
    wifi2: document.getElementById('cfg-wifi2').value.trim(),
    wifiPass2: document.getElementById('cfg-wifipass2').value,
    maxTemp: parseInt(document.getElementById('cfg-maxtemp').value || '75', 10)
  };
  try {
    var r = await fetch('/api/farm/config', {
      method: 'POST',
      headers: {'Content-Type':'application/json'},
      body: JSON.stringify(body)
    });
    var d = await r.json();
    if (d.ok) {
      cfgDirty = false;
      showToast('Ayarlar kaydedildi ve tüm cihazlara dağıtılıyor!', true);
      fetchStatus();
    } else {
      showToast('Kaydetme hatası!', false);
    }
  } catch (e) {
    showToast('Bağlantı hatası!', false);
  }
  return false;
}

function dismissWhatsNew() {
  try { localStorage.setItem('3dbrint_seen_ver', otaState.currentVer); } catch(e) {}
  document.getElementById('ota-whatsnew-banner').className = 'upd-banner ok';
}

function showReleaseNotesPopup() {
  try { localStorage.removeItem('3dbrint_seen_ver'); } catch(e) {}
  syncOtaUi();
  switchTab('overview');
  window.scrollTo({ top: 0, behavior: 'smooth' });
}

function syncOtaUi() {
  var cur = otaState.currentVer || '2.5.0';
  var lat = otaState.latestVer || '';
  var hasU = !!otaState.hasUpdate;
  var relN = otaState.releaseNotes || '';
  if (lat && lat === cur && otaState.latestNotes) relN = otaState.latestNotes;

  document.getElementById('ota-tab-cur').textContent = 'v' + cur;
  document.getElementById('ota-tab-relnotes').textContent = relN || '-';

  var hdrBtn = document.getElementById('hdr-ota-btn');
  var hdrTxt = document.getElementById('hdr-ota-txt');
  if (hasU && lat) {
    hdrBtn.className = 'ota-hdr-btn has-upd';
    hdrTxt.textContent = 'Güncelle • v' + lat;
  } else {
    hdrBtn.className = 'ota-hdr-btn';
    hdrTxt.textContent = 'Güncellemeyi Denetle';
  }

  // Yeni versiyon yuklendiyse yenilikler banner'ini goster
  var seen = '';
  try { seen = localStorage.getItem('3dbrint_seen_ver') || ''; } catch(e) {}
  var wn = document.getElementById('ota-whatsnew-banner');
  if (seen !== cur && relN) {
    document.getElementById('wn-title').textContent = 'Yeni Sürüm Yüklendi: v' + cur;
    document.getElementById('wn-notes').textContent = relN;
    wn.className = 'upd-banner ok show';
  } else {
    wn.className = 'upd-banner ok';
  }

  // GitHub'da yeni guncelleme varsa banner'i goster
  var nb = document.getElementById('ota-new-banner');
  if (hasU && lat) {
    document.getElementById('nb-title').textContent = 'Yeni Güncelleme Hazır: v' + lat;
    document.getElementById('nb-ver-jump').innerHTML = 'v' + esc(cur) + ' &rarr; v' + esc(lat);
    document.getElementById('nb-notes').textContent = otaState.latestNotes || 'Yeni iyileştirmeler ve hata düzeltmeleri.';
    nb.className = 'upd-banner show';
  } else {
    nb.className = 'upd-banner';
  }

  // Modal icindeki alanlari guncelle
  document.getElementById('om-cur').textContent = 'v' + cur;
  document.getElementById('om-badge').textContent = hasU ? ('Yeni: v' + lat) : ('v' + cur);
  document.getElementById('om-lat').textContent = lat ? ('v' + lat + (hasU ? ' (Yeni!)' : ' (Güncel)')) : 'Denetlenmedi';
  document.getElementById('om-lat').style.color = hasU ? '#4ade80' : '#fff';
  document.getElementById('om-hw').textContent = otaState.hwTitle || 'ESP32 / ESP32-C3';
  document.getElementById('om-notes').textContent = (hasU ? otaState.latestNotes : relN) || 'Sürüm notu bulunamadı.';
}

function openOtaModal(doCheck) {
  otaRunning = false;
  document.getElementById('om-title').textContent = 'Güncelleme Merkezi';
  document.getElementById('om-check').style.display = 'block';
  document.getElementById('om-progress').style.display = 'none';
  syncOtaUi();
  document.getElementById('ota-modal-bg').className = 'modal-bg open';
  if (doCheck) checkOtaUpdate(true);
}

function closeOtaModal() {
  otaRunning = false;
  document.getElementById('ota-modal-bg').className = 'modal-bg';
}

function renderOtaProgressList() {
  if (!otaRunning || !lastData) return;
  var list = document.getElementById('om-dev-list');
  var nodes = lastData.nodes || [];
  var targetVer = otaState.latestVer || otaState.currentVer;
  var elapsed = Math.floor((Date.now() - otaStartTime) / 1000);
  var html = '';
  var doneCnt = 0;

  for (var i = 0; i < otaTrackTargets.length; i++) {
    var t = otaTrackTargets[i];
    var cur = nodeByMac[t.mac];
    var st = '<span style="color:#fbbf24;">İndiriliyor / Yazılıyor...</span>';
    if (!cur || !cur.online) {
      st = '<span style="color:#38bdf8;">Yeniden Başlatılıyor...</span>';
    } else if (cur.fwVer && cur.fwVer === targetVer && elapsed > 8) {
      st = '<span style="color:#4ade80;">Güncel (v' + esc(cur.fwVer) + ') &#10004;</span>';
      doneCnt++;
    } else if (elapsed > 15 && cur.uptime && cur.uptime < 30) {
      st = '<span style="color:#4ade80;">Yeniden Başladı (v' + esc(cur.fwVer || targetVer) + ') &#10004;</span>';
      doneCnt++;
    }
    html += '<div class="om-dev"><div><strong>' + esc(t.name) + '</strong> <span style="color:#6b7280;">(' + (t.isMaster ? 'MASTER' : 'WORKER') + ')</span></div><div>' + st + '</div></div>';
  }
  list.innerHTML = html || '<div class="om-dev"><div>İşlem gönderildi, bekleniyor...</div></div>';
  if (otaTrackTargets.length > 0 && doneCnt >= otaTrackTargets.length) {
    document.getElementById('om-prog-state').style.color = '#4ade80';
    document.getElementById('om-prog-state').textContent = 'Tüm hedef cihazlar başarıyla güncellendi!';
    document.getElementById('om-prog-bar').style.display = 'none';
    otaRunning = false;
  }
}

function showOtaProgressScreen(title, targets) {
  otaTrackTargets = targets || [];
  otaStartTime = Date.now();
  otaRunning = true;
  document.getElementById('om-title').textContent = title;
  document.getElementById('om-check').style.display = 'none';
  document.getElementById('om-progress').style.display = 'block';
  document.getElementById('om-prog-bar').style.display = 'block';
  document.getElementById('om-prog-state').style.color = 'var(--pri)';
  document.getElementById('om-prog-state').textContent = 'GitHub üzerinden firmware indiriliyor ve flash belleğe yazılıyor...';
  document.getElementById('ota-modal-bg').className = 'modal-bg open';
  renderOtaProgressList();
}

function startMasterUpdateFlow() {
  var nodes = (lastData && lastData.nodes) ? lastData.nodes : [];
  var mList = [];
  for (var i = 0; i < nodes.length; i++) if (nodes[i].isMaster) mList.push(nodes[i]);
  askConfirm('Bu Cihazı Güncelle (Master)', 'Master cihaz GitHub üzerinden en güncel yazılıma yükseltilip yeniden başlatılacak. Onaylıyor musunuz?', async function() {
    showOtaProgressScreen('Cihaz Güncelleniyor (Master)', mList);
    try {
      var r = await fetch('/api/ota/start', { method: 'POST' });
      var res = await r.json();
      if (!res.ok) {
        document.getElementById('om-prog-state').style.color = '#f87171';
        document.getElementById('om-prog-state').textContent = res.msg || 'Güncelleme başlatılamadı!';
      }
    } catch (e) {
      document.getElementById('om-prog-state').style.color = '#f87171';
      document.getElementById('om-prog-state').textContent = 'Bağlantı hatası: ' + e.message;
    }
  });
}

function startNodeUpdateFlow(mac) {
  var n = nodeByMac[mac];
  if (!n) return;
  if (n.isMaster) return startMasterUpdateFlow();
  askConfirm('Cihazı Güncelle', n.name + ' cihazı GitHub üzerinden en son sürüme güncellenecek ve yeniden başlatılacak. Onaylıyor musunuz?', async function() {
    showOtaProgressScreen('Cihaz Güncelleniyor: ' + n.name, [n]);
    await sendCmd(mac, 'ota_update');
  });
}

function startAllUpdateFlow() {
  var nodes = (lastData && lastData.nodes) ? lastData.nodes : [];
  var onlineNodes = [];
  for (var i = 0; i < nodes.length; i++) if (nodes[i].online) onlineNodes.push(nodes[i]);
  askConfirm('Tümünü Güncelle (Tüm Farm)', 'Toplam ' + onlineNodes.length + ' çevrimiçi cihazın tamamı kendi donanım modeline uygun en güncel yazılımla güncellenecek. Onaylıyor musunuz?', async function() {
    showOtaProgressScreen('Tüm Farm Güncelleniyor (' + onlineNodes.length + ' Cihaz)', onlineNodes);
    await sendCmd('ALL', 'ota_update');
  });
}

function renderCached() { if (lastData) renderStatus(lastData); }

function renderStatus(data) {
  lastData = data;
  document.getElementById('fw-ver').textContent = data.fwVersion || '3dbrint Farm v2.5.0';
  var s = data.summary || {};
  document.getElementById('sum-hr').textContent = Number(s.totalHashrate || 0).toFixed(2) + ' kH/s';
  document.getElementById('sum-cnt').textContent = (s.onlineCount || 0) + ' / ' + (s.totalCount || 0);
  document.getElementById('nav-online').textContent = (s.onlineCount || 0);
  document.getElementById('sum-sh').textContent = (s.totalShares || 0) + ' / ' + (s.totalValids || 0);
  document.getElementById('sum-bd').textContent = fmtDiff(s.bestDiff || 0);
  var tMa = Number(s.totalMa || 0);
  var tMah = Number(s.totalMah || 0);
  document.getElementById('sum-ma').textContent = '~' + tMa + ' mA';
  document.getElementById('sum-mah').textContent = ((tMa * 5) / 1000).toFixed(2) + ' W • ' + tMah.toFixed(1) + ' mAh';

  if (data.ota) {
    otaState.currentVer = data.ota.currentVer || otaState.currentVer;
    if (data.ota.releaseNotes) otaState.releaseNotes = data.ota.releaseNotes;
    if (data.ota.latestVer) otaState.latestVer = data.ota.latestVer;
    if (data.ota.latestNotes) otaState.latestNotes = data.ota.latestNotes;
    if (data.ota.hasUpdate !== undefined) otaState.hasUpdate = !!data.ota.hasUpdate;
    syncOtaUi();
  }

  var c = data.farmConfig || {};
  document.getElementById('sum-pool').textContent = 'Havuz: ' + (c.pool || '--') + ':' + (c.port || 3333);
  document.getElementById('lbl-pool').textContent = (c.pool || '--') + ':' + (c.port || 3333);
  document.getElementById('lbl-temp').textContent = (c.maxTemp || 75) + ' \u00B0C';

  if (c.wifi) {
    document.getElementById('chip-wifi').style.display = 'inline-flex';
    document.getElementById('lbl-wifi').textContent = c.wifi + (c.wifi2 ? ' (+ ' + c.wifi2 + ')' : '');
  }

  curWallet = c.wallet || '';
  var wEl = document.getElementById('lbl-wallet');
  if (curWallet.length > 0) {
    var shortW = curWallet.length > 18 ? (curWallet.slice(0,9) + '...' + curWallet.slice(-6)) : curWallet;
    if ((c.pool || '').indexOf('pool.nerdminer.io') !== -1) {
      wEl.innerHTML = '<a target="_blank" href="https://pool.nerdminer.io/#' + encodeURIComponent(curWallet) + '">' + esc(shortW) + ' &#8599;</a>';
    } else {
      wEl.textContent = shortW;
    }
  } else {
    wEl.textContent = 'Tanımlanmadı';
  }

  currentAutoJoin = (c.autoJoin !== false);
  var ajBtn = document.getElementById('btn-autojoin');
  ajBtn.textContent = 'Oto-Katılım: ' + (currentAutoJoin ? 'AÇIK' : 'KAPALI');
  ajBtn.className = 'btn ' + (currentAutoJoin ? 'btn-ok' : 'btn-red');

  if (!cfgLoaded || !cfgDirty) {
    document.getElementById('cfg-pool').value = c.pool || 'pool.nerdminer.io';
    document.getElementById('cfg-port').value = c.port || 3333;
    document.getElementById('cfg-pass').value = c.poolPass || 'x';
    document.getElementById('cfg-wallet').value = c.wallet || '';
    document.getElementById('cfg-tz').value = (c.tz !== undefined) ? c.tz : 3;
    document.getElementById('cfg-stats').checked = !!c.saveStats;
    if (c.wifi) document.getElementById('cfg-wifi').value = c.wifi;
    if (c.wifi2) document.getElementById('cfg-wifi2').value = c.wifi2;
    document.getElementById('cfg-maxtemp').value = c.maxTemp || 75;
    cfgLoaded = true;
  }

  var nodes = data.nodes || [];
  nodes.sort(function(a, b) {
    if (a.online !== b.online) return a.online ? -1 : 1;
    var fa = (a.farmerNum > 0) ? a.farmerNum : 999;
    var fb = (b.farmerNum > 0) ? b.farmerNum : 999;
    return fa - fb;
  });
  nodeByMac = {};
  for (var i = 0; i < nodes.length; i++) {
    if (nodes[i] && nodes[i].mac) nodeByMac[nodes[i].mac] = nodes[i];
  }
  renderOtaProgressList();

  var q = (document.getElementById('node-search').value || '').trim().toLowerCase();
  var maxT = c.maxTemp || 75;
  var filtered = [];
  for (var i = 0; i < nodes.length; i++) {
    var n = nodes[i];
    var isMine = n.online && !n.paused && (n.state === 2 || (n.hashrate && n.hashrate > 0.1));
    if (curFilter === 'mine' && !isMine) continue;
    if (curFilter === 'pause' && !(n.online && n.paused)) continue;
    if (curFilter === 'off' && n.online) continue;
    if (q) {
      var hay = ((n.name||'') + ' ' + (n.ip||'') + ' ' + (n.mac||'') + ' ' + (n.variant||'')).toLowerCase();
      if (hay.indexOf(q) === -1) continue;
    }
    filtered.push(n);
  }

  document.getElementById('nodes-sub').textContent = (s.onlineCount || 0) + ' çevrimiçi • ' + nodes.length + ' kayıtlı';
  var grid = document.getElementById('nodes-grid');
  if (!filtered.length) {
    grid.innerHTML = '<div class="empty">Bu filtreye uygun cihaz bulunamadı.</div>';
    return;
  }

  var expectVer = otaState.latestVer || otaState.currentVer;
  var html = '';
  for (var i = 0; i < filtered.length; i++) {
    var n = filtered[i];
    var stCls = 'st-conn', stTxt = 'Bağlanıyor', stCol = '#60a5fa', pulseCls = '';
    if (!n.online) {
      stCls = 'st-off'; stTxt = 'Çevrimdışı'; stCol = '#ef4444';
    } else if (n.paused) {
      stCol = '#f59e0b';
      if (n.temp && maxT && n.temp >= maxT) {
        stCls = 'st-pause'; stTxt = 'Aşırı Isınma (' + n.temp + '\u00B0C)';
      } else {
        stCls = 'st-pause'; stTxt = 'Duraklatıldı';
      }
    } else if (n.state === 2 || (n.hashrate && n.hashrate > 0.1)) {
      stCls = 'st-mine'; stTxt = 'Kazıyor'; stCol = '#22c55e'; pulseCls = ' pulse';
    }

    var tVal = n.temp || 0;
    var tCls = tVal >= maxT ? 't-hot' : (tVal >= (maxT - 10) ? 't-warn' : 't-ok');
    var rssi = n.rssi || 0;
    var sigCls = rssi === 0 ? '' : (rssi >= -68 ? 'sig-ok' : (rssi >= -82 ? 'sig-mid' : 'sig-bad'));

    var roleTag = n.isMaster ? '<span class="tag m">MASTER</span>' : '<span class="tag">WORKER</span>';
    var fNumTag = (n.farmerNum && n.farmerNum > 0) ? '<span class="tag m">#' + esc(n.farmerNum) + '</span>' : '';
    var varTag = '<span class="tag v">' + esc(n.variant || 'ESP32-C3') + '</span>';
    var fwStr = n.fwVer ? ('v' + esc(n.fwVer)) : 'Eski';
    var needsUpd = n.online && (otaState.hasUpdate || !n.fwVer || n.fwVer !== expectVer);
    var fwTag = '<span class="tag' + (needsUpd ? ' old' : '') + '">' + fwStr + '</span>';
    var scrLbl = (n.variant === 'Ekransiz') ? (n.screenOn ? 'LED Açık' : 'LED Kapalı') : (n.screenOn ? 'Ekran Açık' : 'Ekran Kapalı');
    var nextBtn = (n.variant !== 'Ekransiz') ? '<button class="btn btn-sm" onclick="sendCmd(\'' + esc(n.mac) + '\',\'next_screen\')">Ekran Değiştir</button>' : '';
    var updBtn = needsUpd ? '<button class="btn btn-sm btn-info" onclick="startNodeUpdateFlow(\'' + esc(n.mac) + '\')">Güncelle</button>' : '';

    html += '<div class="node' + (n.isMaster ? ' is-m' : '') + (n.online ? '' : ' off') + (n.identifying ? ' idflash' : '') + '" style="--st-c:' + stCol + ';">' +
      '<div class="node-top">' +
        '<div>' +
          '<div class="node-name">' + esc(n.name) + '</div>' +
          '<div class="badges">' + fNumTag + roleTag + varTag + fwTag + '</div>' +
        '</div>' +
        '<span class="st-pill ' + stCls + pulseCls + '"><span class="dot"></span>' + stTxt + '</span>' +
      '</div>' +
      '<div class="metrics">' +
        '<div><div class="met-k">Hashrate</div><div class="met-v hi">' + Number(n.hashrate || 0).toFixed(2) + ' kH/s</div></div>' +
        '<div><div class="met-k">Shares / Valid</div><div class="met-v">' + (n.shares || 0) + ' / ' + (n.valids || 0) + '</div></div>' +
        '<div><div class="met-k">Best Diff</div><div class="met-v">' + fmtDiff(n.bestDiff) + '</div></div>' +
        '<div><div class="met-k">Sıcaklık</div><div class="met-v ' + tCls + '">' + tVal + ' &deg;C</div></div>' +
        '<div><div class="met-k">Ping / WiFi</div><div class="met-v ' + sigCls + '">' + (n.ping || 0) + 'ms / ' + rssi + '</div></div>' +
        '<div><div class="met-k">Uptime</div><div class="met-v">' + fmtUp(n.uptime) + '</div></div>' +
        '<div><div class="met-k">Anlık Akım</div><div class="met-v">~' + (n.curMa || 0) + ' mA</div></div>' +
        '<div><div class="met-k">Tüketim</div><div class="met-v">' + Number(n.mah || 0).toFixed(1) + ' mAh</div></div>' +
        '<div><div class="met-k">Güç (5V)</div><div class="met-v">' + ((Number(n.curMa || 0) * 5) / 1000).toFixed(2) + ' W</div></div>' +
      '</div>' +
      '<div class="meta-line"><span>IP: ' + esc(n.ip) + '</span><span>MAC: ' + esc(n.mac) + '</span></div>' +
      '<div class="node-btns">' +
        (n.paused
          ? '<button class="btn btn-sm btn-ok" onclick="sendCmd(\'' + esc(n.mac) + '\',\'resume\')">Devam Et</button>'
          : '<button class="btn btn-sm btn-warn" onclick="sendCmd(\'' + esc(n.mac) + '\',\'pause\')">Duraklat</button>') +
        '<button class="btn btn-sm" onclick="sendCmd(\'' + esc(n.mac) + '\',\'toggle_screen\')">' + scrLbl + '</button>' +
        nextBtn +
        updBtn +
        '<button class="btn btn-sm btn-pri" onclick="sendCmd(\'' + esc(n.mac) + '\',\'identify\')">Bul (5sn)</button>' +
        '<button class="btn btn-sm" onclick="renameNode(\'' + esc(n.mac) + '\')">Ad Değiştir</button>' +
        '<button class="btn btn-sm" onclick="askNodeRestart(\'' + esc(n.mac) + '\')">Yeniden Başlat</button>' +
        '<button class="btn btn-sm btn-red" onclick="askNodeReset(\'' + esc(n.mac) + '\')">Sıfırla</button>' +
      '</div>' +
    '</div>';
  }
  grid.innerHTML = html;
}

async function fetchStatus() {
  if (inFlight) return;
  inFlight = true;
  try {
    var r = await fetch('/api/farm/status', { cache: 'no-store' });
    if (!r.ok) throw new Error('HTTP ' + r.status);
    var data = await r.json();
    renderStatus(data);
    var p = document.getElementById('live-pill');
    p.className = 'live-pill pulse';
    document.getElementById('live-txt').textContent = 'Canlı';
  } catch (e) {
    var p = document.getElementById('live-pill');
    p.className = 'live-pill err';
    document.getElementById('live-txt').textContent = 'Bağlantı Bekleniyor';
  } finally {
    inFlight = false;
  }
}

async function checkOtaUpdate(silentOrModal) {
  var b = document.getElementById('ota-status-box');
  var btn = document.getElementById('btn-ota-this');
  if (!silentOrModal) {
    b.style.display = 'block';
    b.innerHTML = '<span style="color:#9ca3af;">GitHub sürümü denetleniyor...</span>';
  }
  document.getElementById('om-lat').textContent = 'Denetleniyor...';
  try {
    var r = await fetch('/api/ota/check', { method: 'POST' });
    var d = await r.json();
    if (d.currentVer) otaState.currentVer = d.currentVer;
    if (d.releaseNotes) otaState.releaseNotes = d.releaseNotes;
    if (d.latestVer) otaState.latestVer = d.latestVer;
    if (d.latestNotes) otaState.latestNotes = d.latestNotes;
    otaState.hasUpdate = !!d.hasUpdate;
    otaState.hwTitle = d.hwTitle || d.hwKey || '';
    syncOtaUi();

    if (d.hasUpdate) {
      b.style.display = 'block';
      b.innerHTML = '<span style="color:#4ade80;font-weight:bold;">&#9888; Yeni Sürüm Bulundu: v' + esc(d.latestVer) + '</span><br>' +
                    'Model: ' + esc(otaState.hwTitle) + '<br>' +
                    'Yenilikler: ' + esc(d.latestNotes || '-') + '<br>' +
                    'Dosya URL: <code style="color:#38bdf8;font-size:11px;">' + esc(d.binUrl) + '</code>';
      btn.style.display = 'inline-flex';
    } else if (d.ok) {
      b.style.display = 'block';
      b.innerHTML = '<span style="color:#4ade80;">&#10004; Yazılımınız güncel! (v' + esc(d.currentVer) + ' - ' + esc(otaState.hwTitle) + ')</span>';
      btn.style.display = 'none';
    } else {
      b.style.display = 'block';
      b.innerHTML = '<span style="color:#f87171;">&#9888; GitHub sürüm bilgisi alınamadı! İnternet/DNS bağlantısını kontrol edin.</span>';
      btn.style.display = 'none';
    }
  } catch(e) {
    if (!silentOrModal) {
      b.style.display = 'block';
      b.innerHTML = '<span style="color:#f87171;">GitHub kontrol hatası: ' + esc(e.message) + '</span>';
    }
  }
}

fetchStatus();
setInterval(fetchStatus, 3000);
setTimeout(function(){ checkOtaUpdate(true); }, 1400);
</script>
</body>
</html>)rawliteral";

#endif // _FARM_DASHBOARD_H_
