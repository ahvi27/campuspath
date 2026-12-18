#pragma once
const char* design=R"UI(<!doctype html><html lang="en"><meta charset=utf-8><meta name=viewport content="width=device-width,initial-scale=1">
<title>CampusPath • North Campus</title>
<style>
*{box-sizing:border-box}body{--bg:#f1f4f8;--card:white;--ink:#192942;--muted:#556780;--line:#dfe5ec;--soft:#edf2ff;--blue:#304fce;margin:0;font:15px/1.45 system-ui,sans-serif;background:var(--bg);color:var(--ink)}
body.dark{--bg:#111a2b;--card:#1b2940;--ink:#f1f6ff;--muted:#b7c6dd;--line:#354860;--soft:#273c65;--blue:#afc6ff}
header,nav,.row,.brand,.between,.stats{display:flex;align-items:center;gap:10px}
header,.between{justify-content:space-between}
header{padding:15px 4%;background:var(--card);border-bottom:1px solid var(--line)}
.brand{font-size:22px;letter-spacing:-1px;font-weight:800}.brand svg{width:37px}
nav{flex-wrap:wrap}button,select,input{border-radius:11px;font:inherit;color:inherit;background:var(--card);padding:10px 12px;border:1px solid var(--line);min-width:0;max-width:100%}
button,select{cursor:pointer}button{font-weight:600;font-size:14px}button:hover,.active{background:var(--soft);color:var(--blue);border-color:var(--blue)}
.primary,.primary:hover{background:#3659db;color:white;border-color:#3659db}.primary:hover{background:#2541ad}
form{max-width:1500px;width:94%;margin:24px auto;display:grid;grid-template-columns:310px minmax(0,1fr);gap:20px;align-items:start}
aside,section,dialog{background:var(--card);padding:20px;border-radius:20px;border:1px solid var(--line);box-shadow:0 6px 20px #14275006}
h1,h2,p{margin:0}h1{font-size:24px;letter-spacing:-.8px}h2{font-size:19px}p,small,label{color:var(--muted);font-size:13px}
aside input,aside select,aside .primary,label select{width:100%;margin-top:8px;font-size:14px}
aside .row>*{flex:1}aside .between{margin:16px 0 8px}
.hit{display:flex;align-items:center;text-align:left;width:100%;gap:10px;margin-top:4px;padding:9px 6px;border-color:transparent}.hit small{margin-left:auto;white-space:nowrap}.hit span{display:block;font-weight:400;color:var(--muted);font-size:12px}
.icon{border-radius:11px;width:36px;height:36px;padding:8px;flex:none}
main{display:grid;gap:16px;min-width:0}.row label,.stats button{flex:1;min-width:0}
.swap{margin-top:24px;font-size:18px;padding:7px 12px}
.stats{margin-top:14px}.stats button{text-align:left}.stats b{font-size:18px;display:block}.stats small{display:block;font-weight:400}
.map{padding:0;overflow:hidden}.map .between{padding:15px 20px}.map svg{display:block;width:100%;max-height:60vh;background:#e6efe5}
g[role]{cursor:pointer}g[role]:hover rect,g[role]:focus rect{stroke:#3456db;stroke-width:3}
.dash{animation:walk 2s linear infinite}@keyframes walk{to{stroke-dashoffset:-44}}
@media(prefers-reduced-motion:reduce){.dash{animation:none}}
.steps{padding:14px 20px;line-height:2}.steps span{color:var(--blue);font-size:13px}
dialog{width:min(820px,95%);color:var(--ink)}dialog::backdrop{background:#0d193577;backdrop-filter:blur(4px)}
dialog h2{margin:17px 0 6px}dialog svg{width:100%}dialog input{width:100%;accent-color:#3659db}
.trace{padding:15px;background:var(--soft);border-radius:12px;margin:10px 0}
@media(max-width:950px){form{grid-template-columns:260px minmax(0,1fr);gap:10px}aside,section{padding:12px}.stats{flex-wrap:wrap}.stats button{min-width:145px}}
@media(max-width:760px){form{display:flex;flex-direction:column}main,aside{width:100%}main{order:-1}header{flex-wrap:wrap}.row{flex-wrap:wrap}.row label{min-width:100px}.map .between{flex-wrap:wrap}.map svg{min-width:640px}.viewport{overflow:auto}nav button{padding:7px}.stats button{min-width:125px}}
</style><body>
<script>try{if(localStorage.getItem('night')==='1')document.body.classList.add('dark')}catch{}</script>
<header><div class=brand><svg viewBox="0 0 40 40"><rect width="40" height="40" rx="12" fill="#3659db"/><path d="M9 29L17 12L25 26L31 11" fill="none" stroke="white" stroke-width="4" stroke-linecap="round" stroke-linejoin="round"/><circle cx="31" cy="11" r="4" fill="#81f0bf"/></svg>CampusPath</div>
<nav><button onclick="document.getElementById('lab').showModal()" class=primary>Algorithm lab</button><button onclick="location.href='/'">Reset</button><button id=theme onclick="toggleTheme()">Dark mode</button></nav></header>
<form id=planner method=get><aside><h2>Facility finder</h2><p>Explore North Campus</p>)UI";
