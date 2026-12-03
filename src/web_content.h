#pragma once

#include <Arduino.h>

// Kompaktes Single-Page Web UI (PROGMEM)
static const char WEB_INDEX_HTML[] PROGMEM = R"HTML(<!DOCTYPE html>
<html lang="de">
<head>
<meta charset="utf-8"/>
<meta name="viewport" content="width=device-width,initial-scale=1"/>
<title>ROTORCONTROL V2 WiFi 6 BRIDGE</title>
<link rel="icon" href="/favicon.ico" type="image/x-icon"/>
<style>
:root{
  color-scheme:dark;
  --bg:#09131a;
  --panel:#111d25;
  --panel2:#162833;
  --line:#2c3e4a;
  --text:#eaf2f8;
  --muted:#a9bac7;
  --blue:#55a9e6;
  --blue2:#8bc9f4;
  --blue-deep:#d9efff;
  --blue-light:#112b3d;
  --cyan:#58cbe1;
  --ok:#67d88b;
  --warn:#fbbf24;
  --err:#e07a72;
  --white:#ffffff;
  --gray:#a9bac7;
  --shadow:0 16px 38px rgba(0,0,0,.30);
}
*{box-sizing:border-box}
body{
  margin:0;min-height:100vh;color:var(--text);
  font:15px/1.45 "Segoe UI",system-ui,sans-serif;
  background:
    radial-gradient(circle at 80% 0%,rgba(56,184,211,.14),transparent 32%),
    radial-gradient(900px 480px at 0% -10%,rgba(18,101,168,.22),transparent 55%),
    var(--bg);
}
header{
  display:flex;align-items:center;justify-content:space-between;gap:1rem;
  padding:1.1rem 1.4rem;border-bottom:1px solid var(--line);
  background:rgb(28,36,49);backdrop-filter:blur(13px);
  position:sticky;top:0;z-index:5;
}
.brand{display:flex;align-items:center;gap:.85rem;min-width:0}
.brand img{
  height:42px;width:auto;max-width:160px;object-fit:contain;flex-shrink:0;border-radius:6px;
  background:rgb(28,36,49)
}
.brand-text{display:flex;flex-direction:column;gap:.15rem;min-width:0}
.brand b{font-size:1.05rem;letter-spacing:.02em;color:var(--white);line-height:1.2}
.brand span{color:var(--muted);font-size:.82rem}
@media(max-width:640px){.brand img{height:34px;max-width:110px}.brand b{font-size:.92rem}}
.pill{
  display:inline-flex;align-items:center;gap:.4rem;
  padding:.35rem .7rem;border-radius:999px;border:1px solid var(--line);
  background:var(--panel2);color:var(--gray);font-size:.8rem
}
.dot{width:.55rem;height:.55rem;border-radius:50%;background:var(--warn)}
.dot.on{background:var(--ok);box-shadow:0 0 0 4px rgba(103,216,139,.15)}
main{max-width:920px;margin:0 auto;padding:1.25rem}
nav{display:flex;gap:.5rem;margin-bottom:1rem;flex-wrap:wrap}
nav button{
  appearance:none;border:1px solid var(--line);background:var(--panel);
  color:var(--muted);padding:.55rem 1rem;border-radius:.7rem;cursor:pointer
}
nav button.active{
  color:var(--blue-deep);border-color:var(--blue);
  background:var(--blue-light);box-shadow:inset 0 -2px var(--blue)
}
.card{
  background:var(--panel);
  border:1px solid var(--line);border-radius:1rem;padding:1.1rem 1.2rem;margin-bottom:1rem;
  box-shadow:var(--shadow)
}
.card h2{margin:0 0 .85rem;font-size:1rem;color:var(--cyan);font-weight:600}
.grid{display:grid;grid-template-columns:repeat(auto-fit,minmax(180px,1fr));gap:.75rem}
.kv{background:var(--blue-light);border:1px solid var(--line);border-radius:.75rem;padding:.7rem .8rem}
.kv .k{color:var(--muted);font-size:.75rem;text-transform:uppercase;letter-spacing:.04em}
.kv .v{margin-top:.2rem;color:var(--white);word-break:break-all}
label{display:block;color:var(--muted);font-size:.8rem;margin:0 0 .35rem}
input,select{
  width:100%;padding:.65rem .75rem;border-radius:.65rem;border:1px solid var(--line);
  background:#0c1a22;color:var(--text);outline:none;margin-bottom:.85rem
}
input:focus,select:focus{border-color:var(--blue)}
.row{display:grid;grid-template-columns:1fr 1fr;gap:.75rem}
@media(max-width:640px){.row{grid-template-columns:1fr}}
.actions{display:flex;flex-wrap:wrap;gap:.55rem;margin-top:.4rem}
.btn{
  appearance:none;border:0;border-radius:.7rem;padding:.65rem 1rem;cursor:pointer;
  font-weight:600;color:var(--white);background:var(--blue);
  display:inline-flex;align-items:center;justify-content:center;
  font:inherit;font-size:.95rem;line-height:1.35;text-decoration:none;white-space:nowrap
}
.btn:hover{filter:brightness(1.06)}
.btn.sec{background:var(--panel2);color:var(--text);border:1px solid var(--line)}
.btn.sec:hover{border-color:var(--blue);background:var(--blue-light);filter:none}
.btn.danger{background:var(--err);color:var(--white)}
.btn.danger:hover{filter:brightness(1.08)}
button.btn:disabled{opacity:.5;cursor:wait}
.msg{min-height:1.2rem;color:var(--muted);font-size:.9rem;margin-top:.5rem}
.msg.ok{color:var(--ok)}.msg.err{color:var(--err)}
.scan{max-height:280px;overflow:auto;border:1px solid var(--line);border-radius:.75rem}
.scan table{width:100%;border-collapse:collapse;font-size:.88rem}
.scan th,.scan td{padding:.55rem .65rem;border-bottom:1px solid var(--line);text-align:left}
.scan th{color:var(--muted);position:sticky;top:0;background:var(--panel2)}
.scan tr{cursor:pointer}.scan tr:hover td{background:rgba(85,169,230,.10)}
.tag{display:inline-block;padding:.1rem .45rem;border-radius:.4rem;font-size:.72rem;background:var(--blue-light);color:var(--blue2)}
.tag.g5{background:#0f2a38;color:var(--cyan)}
.filepick{
  display:flex;align-items:stretch;gap:.65rem;flex-wrap:wrap;
  margin-top:1.1rem;margin-bottom:.85rem
}
.filepick input[type=file]{
  position:absolute;width:1px;height:1px;padding:0;margin:-1px;
  overflow:hidden;clip:rect(0,0,0,0);white-space:nowrap;border:0
}
.filepick-btn{min-width:10rem;flex-shrink:0}
.filepick-name{
  flex:1;min-width:12rem;display:flex;align-items:center;
  padding:.65rem .85rem;border:1px solid var(--line);border-radius:.65rem;
  background:#0c1a22;color:var(--muted);font-size:.9rem;word-break:break-all
}
.filepick-name.on{color:var(--text);border-color:var(--blue);background:rgba(17,43,61,.55)}
.foot{color:var(--muted);font-size:.8rem;text-align:center;padding:1rem 0 2rem}
.hdr-right{display:flex;align-items:center;gap:.55rem;flex-wrap:wrap;justify-content:flex-end}
.lang-btn{
  appearance:none;border:1px solid var(--line);background:var(--panel2);color:var(--text);
  border-radius:.55rem;padding:.35rem .55rem;cursor:pointer;font:inherit;font-size:.8rem;font-weight:700;
  letter-spacing:.04em;min-width:3.2rem
}
.lang-btn:hover{border-color:var(--blue);background:var(--blue-light)}
</style>
</head>
<body>
<header>
  <div class="brand">
    <img src="/logo.jpg" alt="ROTORCONTROL" width="160" height="42"/>
    <div class="brand-text">
      <b>ROTORCONTROL V2 WiFi 6 BRIDGE</b>
      <span id="sub">ESP32-C5 · Wi‑Fi 6 · 2.4 / 5 GHz</span>
    </div>
  </div>
  <div class="hdr-right">
    <button type="button" class="lang-btn" id="btnLang" title="Language / Sprache">EN</button>
    <div class="pill"><span class="dot" id="ldot"></span><span id="ltext">…</span></div>
  </div>
</header>
<main>
  <nav>
    <button class="active" data-tab="status" data-i18n="nav_status">Status</button>
    <button data-tab="wifi" data-i18n="nav_wifi">WLAN</button>
    <button data-tab="rs485" data-i18n="nav_rs485">RS485</button>
    <button data-tab="security" data-i18n="nav_security">Sicherheit</button>
    <button data-tab="update" data-i18n="nav_update">Update</button>
    <button data-tab="reset" data-i18n="nav_reset">Reset</button>
  </nav>

  <section id="tab-status">
    <div class="card">
      <h2 data-i18n="h_device">Gerät</h2>
      <div class="grid" id="statusGrid"></div>
    </div>
    <div class="card">
      <h2 data-i18n="h_net_bridge">Netzwerk & Bridge</h2>
      <div class="grid" id="netGrid"></div>
    </div>
  </section>

  <section id="tab-wifi" hidden>
    <div class="card">
      <h2 data-i18n="h_wifi_join">Mit Access Point verbinden</h2>
      <p style="margin:0 0 1rem;color:var(--muted);font-size:.9rem" data-i18n-html="p_wifi_intro"></p>
      <div class="actions" style="margin-bottom:.8rem">
        <button class="btn sec" id="btnScan" data-i18n="btn_scan">Netze scannen</button>
      </div>
      <div class="scan" id="scanBox"><table><thead><tr><th>SSID</th><th>RSSI</th><th data-i18n="th_band">Band</th><th>CH</th></tr></thead><tbody id="scanBody"><tr><td colspan="4" style="color:var(--muted)" data-i18n="scan_empty">Noch kein Scan</td></tr></tbody></table></div>
    </div>
    <div class="card">
      <h2 data-i18n="h_settings">Einstellungen</h2>
      <div class="row">
        <div>
          <label data-i18n="lbl_wifi_mode">WLAN‑Betrieb</label>
          <select id="wifi_mode">
            <option value="0" data-i18n="opt_softap">SoftAP (Modul‑AP)</option>
            <option value="1" data-i18n="opt_infra">Infrastruktur (Router)</option>
          </select>
        </div>
        <div>
          <label data-i18n="lbl_band">Band</label>
          <select id="wifi_band">
            <option value="1">2,4 GHz</option>
            <option value="2">5 GHz</option>
            <option value="0" data-i18n="opt_band_auto">Auto (nur Infrastruktur)</option>
          </select>
        </div>
      </div>
      <p style="margin:0 0 .85rem;color:var(--muted);font-size:.85rem" data-i18n="p_band_hint"></p>
      <h3 style="margin:0 0 .65rem;font-size:.95rem;color:var(--cyan);font-weight:600" data-i18n="h_softap">SoftAP (Modul‑AP)</h3>
      <p style="margin:0 0 .85rem;color:var(--muted);font-size:.85rem" data-i18n-html="p_softap_hint"></p>
      <label data-i18n="lbl_ap_ssid">SoftAP‑Name</label>
      <input id="ap_ssid" maxlength="32" data-i18n-ph="ph_ap_ssid"/>
      <label data-i18n="lbl_ap_pass">SoftAP‑Passwort</label>
      <input id="ap_pass" type="password" maxlength="64" data-i18n-ph="ph_ap_pass"/>
      <label style="margin-bottom:.85rem"><input type="checkbox" id="ap_open" style="width:auto;margin-right:.4rem"/><span data-i18n="lbl_ap_open">SoftAP offen (kein Passwort)</span></label>
      <h3 style="margin:0 0 .65rem;font-size:.95rem;color:var(--cyan);font-weight:600" data-i18n="h_infra">Infrastruktur (Router)</h3>
      <label data-i18n="lbl_ssid">SSID (Router)</label>
      <input id="ssid" maxlength="32" data-i18n-ph="ph_ssid"/>
      <label data-i18n="lbl_pass">Passwort</label>
      <input id="pass" type="password" maxlength="64" data-i18n-ph="ph_pass"/>
      <label><input type="checkbox" id="dhcp" checked style="width:auto;margin-right:.4rem"/><span data-i18n="lbl_dhcp">DHCP verwenden</span></label>
      <div id="staticBox" hidden>
        <div class="row">
          <div><label>IP</label><input id="ip"/></div>
          <div><label data-i18n="lbl_mask">Netzmaske</label><input id="mask"/></div>
        </div>
        <div class="row">
          <div><label data-i18n="lbl_gw">Gateway</label><input id="gw"/></div>
          <div><label>DNS</label><input id="dns"/></div>
        </div>
      </div>
      <div class="actions">
        <button class="btn" id="btnApply" data-i18n="btn_apply">Speichern / Verbinden</button>
      </div>
      <div class="msg" id="msg"></div>
    </div>
  </section>

  <section id="tab-rs485" hidden>
    <div class="card">
      <h2 data-i18n="h_net_proto">Netzwerkprotokoll (Nutzdatenkanal)</h2>
      <p style="margin:0 0 1rem;color:var(--muted);font-size:.9rem" data-i18n="p_net_proto"></p>
      <div class="row">
        <div>
          <label data-i18n="lbl_net_mode">Betriebsart</label>
          <select id="net_mode">
            <option value="0">TCP Server</option>
            <option value="1">TCP Client</option>
            <option value="3">UDP Server</option>
            <option value="4">UDP Client</option>
            <option value="2">Disabled</option>
          </select>
        </div>
        <div>
          <label data-i18n="lbl_lport">Lokaler Port</label>
          <input id="local_port" type="number" min="1" max="65535" value="8886"/>
        </div>
      </div>
      <div id="clientBox" hidden>
      <div class="row">
        <div>
          <label data-i18n="lbl_rip">Ziel‑IP für Client</label>
          <input id="remote_ip" placeholder="192.168.1.100"/>
        </div>
        <div>
          <label data-i18n="lbl_rport">Ziel‑Port für Client</label>
          <input id="remote_port" type="number" min="1" max="65535" value="8886"/>
        </div>
      </div>
      <label data-i18n="lbl_rhost">Ziel‑Hostname (optional, TCP Client)</label>
      <input id="remote_host" placeholder="rotorserver.local"/>
      <div class="row">
        <div>
          <label data-i18n="lbl_recon">Reconnect (ms, TCP Client)</label>
          <input id="reconnect_ms" type="number" min="500" step="100" value="5000"/>
        </div>
        <div style="display:flex;flex-direction:column;justify-content:flex-end;padding-bottom:.85rem">
          <label><input type="checkbox" id="tcp_keepalive" checked style="width:auto;margin-right:.4rem"/>TCP Keepalive</label>
        </div>
      </div>
      </div>
    </div>
    <div class="card">
      <h2 data-i18n="h_rs485">RS485 / Packetizer</h2>
      <div class="row">
        <div>
          <label data-i18n="lbl_baud">Baudrate</label>
          <input id="rs485_baud" value="115200" disabled/>
        </div>
        <div>
          <label data-i18n="lbl_bus">Busadresse (1–247)</label>
          <input id="bus_address" type="number" min="1" max="247" value="17"/>
        </div>
      </div>
      <div class="row">
        <div>
          <label data-i18n="lbl_pktto">Packet‑Timeout (ms, 1–100)</label>
          <input id="packet_timeout_ms" type="number" min="1" max="100" value="2"/>
        </div>
        <div>
          <label data-i18n="lbl_pktsz">Packet‑Größe (32–1460)</label>
          <input id="packet_size" type="number" min="32" max="1460" value="1024"/>
        </div>
      </div>
      <label><input type="checkbox" id="bridge_enabled" checked style="width:auto;margin-right:.4rem"/><span data-i18n="lbl_bridge">Bridge aktiv</span></label>
      <label><input type="checkbox" id="rs485_tx_allowed" checked style="width:auto;margin-right:.4rem"/><span data-i18n="lbl_txok">Netz → Serial (WLAN-Empfang auf UART ausgeben)</span></label>
      <label><input type="checkbox" id="rs485_rx_allowed" checked style="width:auto;margin-right:.4rem"/><span data-i18n="lbl_rxok">Serial → Netz (UART-Empfang per WLAN senden)</span></label>
      <div class="actions">
        <button class="btn" id="btnRs485Save" data-i18n="btn_rs485_save">Übernehmen &amp; speichern</button>
      </div>
      <div class="msg" id="msgRs485"></div>
    </div>
  </section>

  <section id="tab-security" hidden>
    <div class="card">
      <h2 data-i18n="h_web_access">Web‑Zugang</h2>
      <p style="margin:0 0 1rem;color:var(--muted);font-size:.9rem" data-i18n-html="p_web_access"></p>
      <label data-i18n="lbl_pass_cur">Aktuelles Passwort</label>
      <input id="web_pass_cur" type="password" maxlength="64" autocomplete="current-password"/>
      <label data-i18n="lbl_pass_new">Neues Passwort</label>
      <input id="web_pass_new" type="password" maxlength="64" autocomplete="new-password"/>
      <label data-i18n="lbl_pass_rep">Neues Passwort wiederholen</label>
      <input id="web_pass_rep" type="password" maxlength="64" autocomplete="new-password"/>
      <div class="actions">
        <button class="btn" id="btnWebPass" data-i18n="btn_pass_change">Passwort ändern</button>
      </div>
      <div class="msg" id="msgWebPass"></div>
    </div>
  </section>

  <section id="tab-update" hidden>
    <div class="card">
      <h2 data-i18n="h_ota">Firmware‑Update (OTA)</h2>
      <p style="margin:0 0 1rem;color:var(--muted);font-size:.9rem" data-i18n-html="p_ota"></p>
      <div class="grid" id="updateGrid"></div>
      <div class="filepick">
        <input id="fwFile" type="file" accept=".bin,application/octet-stream"/>
        <label for="fwFile" class="btn sec filepick-btn" data-i18n="btn_file">Datei auswählen</label>
        <span class="filepick-name" id="fwFileName" data-i18n="ph_fw_file">Wählen Sie eine Firmwaredatei (.bin) aus</span>
      </div>
      <div class="actions">
        <button class="btn" id="btnFwUpload" data-i18n="btn_fw_upload">Firmware hochladen</button>
      </div>
      <div class="msg" id="msgUpdate"></div>
    </div>
  </section>

  <section id="tab-reset" hidden>
    <div class="card">
      <h2 data-i18n="h_reset">Neustart &amp; Werkseinstellung</h2>
      <p style="margin:0 0 1rem;color:var(--muted);font-size:.9rem" data-i18n-html="p_reset"></p>
      <div class="actions">
        <button class="btn sec" id="btnReboot" data-i18n="btn_reboot">Modul neu starten</button>
        <button class="btn danger" id="btnFactoryReset" data-i18n="btn_factory">Werkseinstellung</button>
      </div>
      <div class="msg" id="msgReset"></div>
    </div>
  </section>

  <div class="foot" id="foot"></div>
</main>
<script>
const $=s=>document.querySelector(s);
const $$=s=>[...document.querySelectorAll(s)];
const I18N={
de:{
nav_status:'Status',nav_wifi:'WLAN',nav_rs485:'RS485',nav_security:'Sicherheit',nav_update:'Update',nav_reset:'Reset',
h_device:'Gerät',h_net_bridge:'Netzwerk & Bridge',
h_wifi_join:'Mit Access Point verbinden',
p_wifi_intro:'Es gibt immer nur <b>einen</b> WLAN-Weg: SoftAP <b>oder</b> Infrastruktur — nie beides. Nach dem Verbinden mit einem Router ist der Modul‑AP aus; TCP läuft nur über die STA‑IP. Auslieferung / Werksreset: SoftAP auf <b>2,4 GHz</b> (<code>192.168.4.1</code>). SoftAP kann auf <b>5 GHz</b> umgestellt werden.',
btn_scan:'Netze scannen',th_band:'Band',scan_empty:'Noch kein Scan',h_settings:'Einstellungen',
lbl_wifi_mode:'WLAN‑Betrieb',opt_softap:'SoftAP (Modul‑AP)',opt_infra:'Infrastruktur (Router)',lbl_band:'Band',
opt_band_auto:'Auto (nur Infrastruktur)',p_band_hint:'SoftAP: Band wählt 2,4 oder 5 GHz für den Modul‑AP. Infrastruktur: Band für den Router‑Scan/Join.',
h_softap:'SoftAP (Modul‑AP)',p_softap_hint:'Werk / Werksreset: Name <code>ROTOR-&lt;UID&gt;</code>, <b>ohne Passwort</b> (offen). Fallback ohne Router nutzt dieselben SoftAP‑Einstellungen.',
lbl_ap_ssid:'SoftAP‑Name',ph_ap_ssid:'leer = ROTOR-<UID>',lbl_ap_pass:'SoftAP‑Passwort',
ph_ap_pass:'leer = unverändert; mind. 8 Zeichen',lbl_ap_open:'SoftAP offen (kein Passwort)',
h_infra:'Infrastruktur (Router)',lbl_ssid:'SSID (Router)',ph_ssid:'Netzwerkname',lbl_pass:'Passwort',
ph_pass:'leer = unverändert / offen',lbl_dhcp:'DHCP verwenden',lbl_mask:'Netzmaske',lbl_gw:'Gateway',
btn_apply:'Speichern / Verbinden',
h_net_proto:'Netzwerkprotokoll (Nutzdatenkanal)',
p_net_proto:'Transparenter Bytestrom laut Spezifikation: WLAN ↔ UART0/RS485 unverändert. TCP Server/Client sowie UDP Server/Client (UDP als Erweiterung zur Spec v4).',
lbl_net_mode:'Betriebsart',lbl_lport:'Lokaler Port',lbl_rip:'Ziel‑IP für Client',lbl_rport:'Ziel‑Port für Client',
lbl_rhost:'Ziel‑Hostname (optional, TCP Client)',lbl_recon:'Reconnect (ms, TCP Client)',
h_rs485:'RS485 / Packetizer',lbl_baud:'Baudrate',lbl_bus:'Busadresse (1–247)',
lbl_pktto:'Packet‑Timeout (ms, 1–100)',lbl_pktsz:'Packet‑Größe (32–1460)',
lbl_bridge:'Bridge aktiv',lbl_txok:'Netz → Serial (WLAN-Empfang auf UART ausgeben)',
lbl_rxok:'Serial → Netz (UART-Empfang per WLAN senden)',btn_rs485_save:'Übernehmen & speichern',
h_web_access:'Web‑Zugang',p_web_access:'Die Konfigurationsseite ist mit HTTP‑Basic‑Auth geschützt. Benutzername: <b>admin</b> · Werkspasswort: <b>Rotorconfig</b>',
lbl_pass_cur:'Aktuelles Passwort',lbl_pass_new:'Neues Passwort',lbl_pass_rep:'Neues Passwort wiederholen',
btn_pass_change:'Passwort ändern',
h_ota:'Firmware‑Update (OTA)',p_ota:'Nur <code>firmware.bin</code> aus dem PlatformIO‑Build hochladen (App‑Partition, <b>nicht</b> <code>firmware.factory.bin</code>). Nach erfolgreichem Upload startet das Modul neu und bootet aus dem zweiten OTA‑Slot.',
btn_file:'Datei auswählen',ph_fw_file:'Wählen Sie eine Firmwaredatei (.bin) aus',btn_fw_upload:'Firmware hochladen',
h_reset:'Neustart & Werkseinstellung',
p_reset:'<b>Neu starten:</b> Firmware neu booten, gespeicherte Einstellungen bleiben erhalten.<br/><b>Werkseinstellung:</b> Alle Konfiguration löschen (WLAN, Netzwerk, Passwort auf Werk — Web-Login <b>admin</b> / <b>Rotorconfig</b>, SoftAP <b>2,4 GHz</b>).',
btn_reboot:'Modul neu starten',btn_factory:'Werkseinstellung',
k_name:'Gerätename',k_uid:'UID',k_mac:'MAC',k_bus:'Busadresse',k_fw:'Firmware',k_hw:'Hardware',
k_uptime:'Uptime',k_reset:'Reset',k_wmode:'WLAN‑Modus',k_band:'Band',k_sta_ssid:'SSID (STA)',k_rssi:'RSSI',
k_sta_ip:'STA‑IP',k_ap_ssid:'AP‑SSID',k_ap_ip:'AP‑IP',k_nmode:'Net‑Modus',k_link:'Link',
k_lport:'Port lokal',k_remote:'Remote',k_bridge:'Bridge',k_pkt:'Packetizer',k_rs485:'RS485 RX/TX',
k_net:'Net RX/TX',k_dir:'Richtung',k_disc:'Discovery UDP',k_at:'AT-Session',
v_on:'an',v_off:'aus',v_active:'aktiv',v_down:'getrennt',
foot:'Heap frei: {heap} · Drops net {tx}/{rx}',
err_auth:'Anmeldung erforderlich',err_scan:'Scan fehlgeschlagen',err_scan_to:'Scan-Timeout (45 s)',
scan_none:'Keine Netze gefunden',scan_found:'{n} Netze gefunden',scan_busy:'Scanne…',
hidden:'(versteckt)',
ph_ap_set:'gesetzt — leer lassen = unverändert (mind. 8 Zeichen)',
ph_ap_empty:'leer = unverändert; Werk = offen (mind. 8 Zeichen)',
ph_pass_set:'gespeichert — neu eingeben zum Ändern',ph_pass_empty:'Passwort',
err_ap_pass:'SoftAP-Passwort mind. 8 Zeichen (oder „offen“ ankreuzen)',
msg_ap_saving:'SoftAP wird gespeichert…',msg_ap_ok:'SoftAP aktiv ({band}{sec}) — http://192.168.4.1/',
msg_ap_ok2:'SoftAP aktiv — http://192.168.4.1/ (Seite ggf. neu öffnen)',
sec_open:', offen',sec_pw:', mit Passwort',
err_ssid:'SSID für Router-Verbindung erforderlich',err_static:'Bei fester IP: IP, Netzmaske und Gateway angeben',
msg_sta_static_busy:'Feste IP wird gespeichert — Verbindung kurz unterbrochen…',
msg_sta_busy:'Band/Konfiguration wird gespeichert — Verbindung kurz unterbrochen…',
msg_sta_static_join:'Verbinde mit Router (feste IP)…',msg_sta_join:'Verbinde mit Router — SoftAP wird ausgeschaltet…',
msg_saved_wait:'Gespeichert — warte auf erneute Verbindung…',
msg_static_ok:'Feste IP aktiv — {ip}',msg_reconn_ok:'Verbindung wiederhergestellt — IP: {ip}',
msg_saved_static:'Gespeichert — verbinde mit fester IP {ip}…',
msg_saved_sta:'Gespeichert — verbinde mit Router (SoftAP aus). STA-IP erscheint im Status.',
err_device:'Gerät nicht erreichbar — Router-IP prüfen oder Seite neu laden',
msg_saving:'Speichern…',msg_rs485_ok:'Gespeichert — Bridge übernimmt die neuen Einstellungen',
k_part:'Laufende Partition',k_ota_max:'OTA‑Ziel max.',k_ota_ready:'OTA bereit',v_yes:'ja',v_no:'nein',k_err:'Fehler',
err_fw_pick:'Bitte eine .bin‑Datei wählen',err_fw_bin:'Nur .bin‑Dateien erlaubt',
msg_upload:'Upload {name} ({size})…',msg_update_ok:'Update OK — Neustart…',
confirm_reboot:'Modul wirklich neu starten?',msg_reboot:'Neustart…',msg_reboot_wait:'Neustart — warte auf Modul…',
msg_online:'Modul wieder online.',
confirm_factory:'Werkseinstellung wirklich ausführen?\n\nAlle Einstellungen werden gelöscht (WLAN, TCP, Passwort). Danach SoftAP 2,4 GHz — http://192.168.4.1/',
msg_factory:'Werkseinstellung — Modul startet neu…',
msg_factory_ok:'Werkseinstellung — bitte mit SoftAP ROTOR-… verbinden: http://192.168.4.1/',
err_fields:'Bitte alle Felder ausfüllen',err_pass_mismatch:'Neues Passwort stimmt nicht überein',
err_pass_long:'Passwort zu lang (max. 64)',msg_pass_ok:'Passwort gespeichert — bei der nächsten Anmeldung neues Passwort nutzen',
link_err:'Fehler',
scan_24:'2,4-GHz-Scan…',scan_5:'5-GHz-Scan…',scan_auto:'Auto-Scan…',
scan_24_i:'2,4-GHz-Scan (Infrastruktur, kann bis 30 s dauern)…',
scan_5_i:'5-GHz-Scan (Infrastruktur, kann bis 30 s dauern)…',
scan_auto_i:'Auto-Scan (Infrastruktur)…'
},
en:{
nav_status:'Status',nav_wifi:'Wi‑Fi',nav_rs485:'RS485',nav_security:'Security',nav_update:'Update',nav_reset:'Reset',
h_device:'Device',h_net_bridge:'Network & Bridge',
h_wifi_join:'Connect to access point',
p_wifi_intro:'There is always only <b>one</b> Wi‑Fi path: SoftAP <b>or</b> infrastructure — never both. After joining a router the module AP is off; TCP uses the STA IP only. Factory / reset: SoftAP on <b>2.4 GHz</b> (<code>192.168.4.1</code>). SoftAP can be switched to <b>5 GHz</b>.',
btn_scan:'Scan networks',th_band:'Band',scan_empty:'No scan yet',h_settings:'Settings',
lbl_wifi_mode:'Wi‑Fi mode',opt_softap:'SoftAP (module AP)',opt_infra:'Infrastructure (router)',lbl_band:'Band',
opt_band_auto:'Auto (infrastructure only)',p_band_hint:'SoftAP: band selects 2.4 or 5 GHz for the module AP. Infrastructure: band for router scan/join.',
h_softap:'SoftAP (module AP)',p_softap_hint:'Factory / reset: name <code>ROTOR-&lt;UID&gt;</code>, <b>no password</b> (open). Fallback without router uses the same SoftAP settings.',
lbl_ap_ssid:'SoftAP name',ph_ap_ssid:'empty = ROTOR-<UID>',lbl_ap_pass:'SoftAP password',
ph_ap_pass:'empty = unchanged; min. 8 characters',lbl_ap_open:'Open SoftAP (no password)',
h_infra:'Infrastructure (router)',lbl_ssid:'SSID (router)',ph_ssid:'Network name',lbl_pass:'Password',
ph_pass:'empty = unchanged / open',lbl_dhcp:'Use DHCP',lbl_mask:'Netmask',lbl_gw:'Gateway',
btn_apply:'Save / Connect',
h_net_proto:'Network protocol (data channel)',
p_net_proto:'Transparent byte stream per specification: Wi‑Fi ↔ UART0/RS485 unchanged. TCP server/client and UDP server/client (UDP is an extension beyond Spec v4).',
lbl_net_mode:'Mode',lbl_lport:'Local port',lbl_rip:'Target IP for client',lbl_rport:'Target port for client',
lbl_rhost:'Target hostname (optional, TCP client)',lbl_recon:'Reconnect (ms, TCP client)',
h_rs485:'RS485 / Packetizer',lbl_baud:'Baud rate',lbl_bus:'Bus address (1–247)',
lbl_pktto:'Packet timeout (ms, 1–100)',lbl_pktsz:'Packet size (32–1460)',
lbl_bridge:'Bridge enabled',lbl_txok:'Net → Serial (forward Wi‑Fi RX to UART)',
lbl_rxok:'Serial → Net (send UART RX over Wi‑Fi)',btn_rs485_save:'Apply & save',
h_web_access:'Web access',p_web_access:'The configuration page is protected with HTTP Basic Auth. Username: <b>admin</b> · Factory password: <b>Rotorconfig</b>',
lbl_pass_cur:'Current password',lbl_pass_new:'New password',lbl_pass_rep:'Repeat new password',
btn_pass_change:'Change password',
h_ota:'Firmware update (OTA)',p_ota:'Upload only <code>firmware.bin</code> from the PlatformIO build (app partition, <b>not</b> <code>firmware.factory.bin</code>). After a successful upload the module reboots from the second OTA slot.',
btn_file:'Choose file',ph_fw_file:'Select a firmware file (.bin)',btn_fw_upload:'Upload firmware',
h_reset:'Reboot & factory reset',
p_reset:'<b>Reboot:</b> Restart firmware; saved settings are kept.<br/><b>Factory reset:</b> Clear all configuration (Wi‑Fi, network, password to factory — web login <b>admin</b> / <b>Rotorconfig</b>, SoftAP <b>2.4 GHz</b>).',
btn_reboot:'Reboot module',btn_factory:'Factory reset',
k_name:'Device name',k_uid:'UID',k_mac:'MAC',k_bus:'Bus address',k_fw:'Firmware',k_hw:'Hardware',
k_uptime:'Uptime',k_reset:'Reset',k_wmode:'Wi‑Fi mode',k_band:'Band',k_sta_ssid:'SSID (STA)',k_rssi:'RSSI',
k_sta_ip:'STA IP',k_ap_ssid:'AP SSID',k_ap_ip:'AP IP',k_nmode:'Net mode',k_link:'Link',
k_lport:'Local port',k_remote:'Remote',k_bridge:'Bridge',k_pkt:'Packetizer',k_rs485:'RS485 RX/TX',
k_net:'Net RX/TX',k_dir:'Direction',k_disc:'Discovery UDP',k_at:'AT session',
v_on:'on',v_off:'off',v_active:'up',v_down:'down',
foot:'Free heap: {heap} · Net drops {tx}/{rx}',
err_auth:'Login required',err_scan:'Scan failed',err_scan_to:'Scan timeout (45 s)',
scan_none:'No networks found',scan_found:'{n} networks found',scan_busy:'Scanning…',
hidden:'(hidden)',
ph_ap_set:'set — leave empty to keep (min. 8 chars)',
ph_ap_empty:'empty = unchanged; factory = open (min. 8 chars)',
ph_pass_set:'saved — enter again to change',ph_pass_empty:'Password',
err_ap_pass:'SoftAP password min. 8 characters (or tick “open”)',
msg_ap_saving:'Saving SoftAP…',msg_ap_ok:'SoftAP active ({band}{sec}) — http://192.168.4.1/',
msg_ap_ok2:'SoftAP active — http://192.168.4.1/ (reload page if needed)',
sec_open:', open',sec_pw:', with password',
err_ssid:'SSID required for router connection',err_static:'For static IP: enter IP, netmask and gateway',
msg_sta_static_busy:'Saving static IP — connection briefly interrupted…',
msg_sta_busy:'Saving band/config — connection briefly interrupted…',
msg_sta_static_join:'Connecting to router (static IP)…',msg_sta_join:'Connecting to router — SoftAP will be disabled…',
msg_saved_wait:'Saved — waiting for reconnect…',
msg_static_ok:'Static IP active — {ip}',msg_reconn_ok:'Reconnected — IP: {ip}',
msg_saved_static:'Saved — connecting with static IP {ip}…',
msg_saved_sta:'Saved — connecting to router (SoftAP off). STA IP appears under Status.',
err_device:'Device unreachable — check router IP or reload the page',
msg_saving:'Saving…',msg_rs485_ok:'Saved — bridge applies the new settings',
k_part:'Running partition',k_ota_max:'OTA target max.',k_ota_ready:'OTA ready',v_yes:'yes',v_no:'no',k_err:'Error',
err_fw_pick:'Please choose a .bin file',err_fw_bin:'Only .bin files allowed',
msg_upload:'Upload {name} ({size})…',msg_update_ok:'Update OK — rebooting…',
confirm_reboot:'Really reboot the module?',msg_reboot:'Rebooting…',msg_reboot_wait:'Reboot — waiting for module…',
msg_online:'Module online again.',
confirm_factory:'Really perform factory reset?\n\nAll settings will be cleared (Wi‑Fi, TCP, password). Then SoftAP 2.4 GHz — http://192.168.4.1/',
msg_factory:'Factory reset — module is rebooting…',
msg_factory_ok:'Factory reset — connect to SoftAP ROTOR-… : http://192.168.4.1/',
err_fields:'Please fill in all fields',err_pass_mismatch:'New passwords do not match',
err_pass_long:'Password too long (max. 64)',msg_pass_ok:'Password saved — use the new password on next login',
link_err:'Error',
scan_24:'2.4 GHz scan…',scan_5:'5 GHz scan…',scan_auto:'Auto scan…',
scan_24_i:'2.4 GHz scan (infrastructure, may take up to 30 s)…',
scan_5_i:'5 GHz scan (infrastructure, may take up to 30 s)…',
scan_auto_i:'Auto scan (infrastructure)…'
}
};
let lang=localStorage.getItem('rc_lang')||'de';
if(lang!=='en'&&lang!=='de') lang='de';
function t(k,vars){
  let s=(I18N[lang]&&I18N[lang][k])||(I18N.de[k])||k;
  if(vars) Object.keys(vars).forEach(x=>{s=s.replaceAll('{'+x+'}',vars[x]);});
  return s;
}
function applyLang(){
  document.documentElement.lang=lang;
  $$('[data-i18n]').forEach(el=>{el.textContent=t(el.getAttribute('data-i18n'));});
  $$('[data-i18n-html]').forEach(el=>{el.innerHTML=t(el.getAttribute('data-i18n-html'));});
  $$('[data-i18n-ph]').forEach(el=>{el.placeholder=t(el.getAttribute('data-i18n-ph'));});
  $('#btnLang').textContent=lang==='de'?'EN':'DE';
  $('#btnLang').title=lang==='de'?'Switch to English':'Auf Deutsch umschalten';
}
function setLang(next){
  lang=next==='en'?'en':'de';
  localStorage.setItem('rc_lang',lang);
  applyLang();
  loadStatus().then(loadConfig).catch(()=>{});
}
function kv(k,v){return `<div class="kv"><div class="k">${k}</div><div class="v">${v??'—'}</div></div>`}
async function api(path,opt){
  const r=await fetch(path,{credentials:'same-origin',...(opt||{})});
  if(r.status===401) throw new Error(t('err_auth'));
  if(!r.ok) throw new Error(await r.text());
  const ct=r.headers.get('content-type')||'';
  return ct.includes('json')?r.json():r.text();
}
function setLink(ok,text){
  $('#ldot').classList.toggle('on',!!ok);
  $('#ltext').textContent=text;
}
function fmtUptime(sec){
  sec=Math.max(0,Math.floor(Number(sec)||0));
  const h=Math.floor(sec/3600);
  const m=Math.floor((sec%3600)/60);
  const s=sec%60;
  const p=[];
  if(h>0) p.push(h+' h');
  p.push(m+' min');
  p.push(s+' s');
  return p.join(' ');
}
async function loadStatus(){
  const s=await api('/api/status');
  setLink(s.wifi_up,s.link_text);
  $('#sub').textContent=`${s.device_name} · ${s.uid} · FW ${s.fw}`;
  $('#statusGrid').innerHTML=[
    kv(t('k_name'),s.device_name),kv(t('k_uid'),s.uid),kv(t('k_mac'),s.mac),
    kv(t('k_bus'),s.bus_address),kv(t('k_fw'),s.fw),kv(t('k_hw'),s.hw),
    kv(t('k_uptime'),fmtUptime(s.uptime_s)),kv(t('k_reset'),s.reset_reason)
  ].join('');
  $('#netGrid').innerHTML=[
    kv(t('k_wmode'),s.wifi_mode_name),kv(t('k_band'),s.wifi_band_name),
    kv(t('k_sta_ssid'),s.sta_ssid||'—'),kv(t('k_rssi'),s.rssi?s.rssi+' dBm':'—'),
    kv(t('k_sta_ip'),s.sta_ip||'—'),kv(t('k_ap_ssid'),s.ap_ssid),kv(t('k_ap_ip'),s.ap_ip),
    kv(t('k_nmode'),s.net_mode_name),kv(t('k_link'),s.tcp_connected?t('v_active'):t('v_down')),
    kv(t('k_lport'),s.local_port),kv(t('k_remote'), (s.remote_ip||'')+':'+s.remote_port),
    kv(t('k_bridge'),s.bridge?t('v_on'):t('v_off')),
    kv(t('k_pkt'),s.packet_timeout_ms+' ms / '+s.packet_size+' B'),
    kv(t('k_rs485'),s.rs485_rx+' / '+s.rs485_tx),
    kv(t('k_net'), (s.net_rx||0)+' / '+(s.net_tx||0)),
    kv(t('k_dir'), 'N→S:'+(s.rs485_tx_allowed===false?t('v_off'):t('v_on'))+' · S→N:'+(s.rs485_rx_allowed===false?t('v_off'):t('v_on'))),
    kv(t('k_disc'), s.discovery_udp_port||8880),
    kv(t('k_at'), s.config_session?t('v_active'):t('v_off'))
  ].join('');
  $('#foot').innerHTML=t('foot',{heap:s.free_heap,tx:s.net_tx_drops,rx:s.net_rx_drops})+'<br>(C) ROTORCONTROL V2 BY DK8DE';
  return s;
}
async function loadConfig(){
  const c=await api('/api/config');
  $('#wifi_mode').value=String(c.wifi_mode===2?1:c.wifi_mode);
  $('#wifi_band').value=String(c.wifi_band);
  $('#ap_ssid').value=c.ap_ssid||'';
  $('#ap_pass').value='';
  $('#ap_open').checked=!c.has_ap_password;
  $('#ap_pass').placeholder=c.has_ap_password?t('ph_ap_set'):t('ph_ap_empty');
  $('#ssid').value=c.wifi_ssid||'';
  $('#pass').value='';
  $('#pass').placeholder=c.has_password?t('ph_pass_set'):t('ph_pass_empty');
  $('#dhcp').checked=!!c.wifi_dhcp;
  $('#ip').value=c.wifi_ip||'';$('#mask').value=c.wifi_mask||'';
  $('#gw').value=c.wifi_gw||'';$('#dns').value=c.wifi_dns||'';
  $('#staticBox').hidden=$('#dhcp').checked;
  $('#net_mode').value=String(c.net_mode);
  syncClientFields();
  $('#local_port').value=c.local_port;
  $('#remote_ip').value=c.remote_ip||'';
  $('#remote_host').value=c.remote_host||'';
  $('#remote_port').value=c.remote_port;
  $('#reconnect_ms').value=c.reconnect_ms;
  $('#tcp_keepalive').checked=!!c.tcp_keepalive;
  $('#bus_address').value=c.bus_address;
  $('#packet_timeout_ms').value=c.packet_timeout_ms;
  $('#packet_size').value=c.packet_size;
  $('#bridge_enabled').checked=!!c.bridge_enabled;
  $('#rs485_tx_allowed').checked=!!c.rs485_tx_allowed;
  $('#rs485_rx_allowed').checked=!!c.rs485_rx_allowed;
}
async function pollWifiScan(deadlineMs){
  while(Date.now()<deadlineMs){
    await new Promise(r=>setTimeout(r,700));
    try{
      const j=await api('/api/wifi/scan/status');
      if(j.status==='scanning'||j.status==='idle') continue;
      if(j.status==='error') throw new Error(j.error||t('err_scan'));
      if(j.status==='done') return j;
    }catch(e){
      const msg=String(e);
      if(msg.includes('Failed to fetch')||msg.includes('NetworkError')||msg.includes('Load failed')){
        continue;
      }
      throw e;
    }
  }
  throw new Error(t('err_scan_to'));
}
async function doScan(){
  const band=Number($('#wifi_band').value);
  const btn=$('#btnScan');btn.disabled=true;btn.textContent=t('scan_busy');
  const infra=$('#wifi_mode').value==='1';
  $('#msg').textContent=infra
    ? (band===1?t('scan_24_i'):(band===2?t('scan_5_i'):t('scan_auto_i')))
    : (band===1?t('scan_24'):(band===2?t('scan_5'):t('scan_auto')));
  $('#msg').className='msg';
  try{
    await api('/api/wifi/scan/start?band='+band);
    const j=await pollWifiScan(Date.now()+45000);
    const rows=j.networks||[];
    if(!rows.length){
      $('#scanBody').innerHTML='<tr><td colspan="4" style="color:var(--muted)">'+t('scan_none')+'</td></tr>';
    }else{
      $('#scanBody').innerHTML=rows.map(n=>{
        const bandTag=n.band==='5G'?'<span class="tag g5">5 GHz</span>':'<span class="tag">2.4 GHz</span>';
        const ssid=n.ssid||t('hidden');
        return `<tr data-ssid="${ssid.replace(/"/g,'&quot;')}" data-band="${n.band_code}"><td>${ssid}</td><td>${n.rssi}</td><td>${bandTag}</td><td>${n.channel}</td></tr>`;
      }).join('');
      $$('#scanBody tr').forEach(tr=>tr.onclick=()=>{
        const ssid=tr.getAttribute('data-ssid');
        if(ssid&&ssid!==t('hidden')) $('#ssid').value=ssid;
        const bc=tr.getAttribute('data-band');
        if(bc==='2') $('#wifi_band').value='2';
        else if(bc==='1') $('#wifi_band').value='1';
        $('#wifi_mode').value='1';
      });
    }
    $('#msg').textContent=t('scan_found',{n:rows.length});$('#msg').className='msg ok';
  }catch(e){
    $('#msg').textContent=String(e);
    $('#msg').className='msg err';
  }
  finally{btn.disabled=false;btn.textContent=t('btn_scan')}
}
function wifiBody(extra){
  const o=Object.assign({
    wifi_mode:Number($('#wifi_mode').value),
    wifi_band:Number($('#wifi_band').value),
    wifi_ssid:$('#ssid').value,
    wifi_pass:$('#pass').value,
    ap_ssid:$('#ap_ssid').value.trim(),
    ap_pass:$('#ap_pass').value,
    ap_open:!!$('#ap_open').checked,
    wifi_dhcp:$('#dhcp').checked,
    wifi_ip:$('#ip').value,wifi_mask:$('#mask').value,
    wifi_gw:$('#gw').value,wifi_dns:$('#dns').value
  },extra||{});
  return o;
}
function isTransientNetErr(e){
  const msg=String(e);
  return msg.includes('Failed to fetch')||msg.includes('NetworkError')||msg.includes('Load failed');
}
async function waitForDevice(deadlineMs){
  while(Date.now()<deadlineMs){
    await new Promise(r=>setTimeout(r,1200));
    try{
      return await api('/api/status');
    }catch(e){
      if(!isTransientNetErr(e)) throw e;
    }
  }
  throw new Error(t('err_device'));
}
async function applyWifiSave(){
  const mode=Number($('#wifi_mode').value);
  const btn=$('#btnApply');btn.disabled=true;
  $('#msg').className='msg';

  if(mode===0){
    let band=Number($('#wifi_band').value);
    if(band===0) band=1;
    $('#wifi_band').value=String(band);
    if(!$('#ap_open').checked){
      const p=$('#ap_pass').value;
      if(p && p.length<8){
        $('#msg').textContent=t('err_ap_pass');
        $('#msg').className='msg err';btn.disabled=false;return;
      }
    }
    $('#msg').textContent=t('msg_ap_saving');
    try{
      await api('/api/config/wifi',{method:'POST',headers:{'Content-Type':'application/json'},
        body:JSON.stringify(wifiBody({wifi_mode:0,wifi_band:band,connect_sta:false}))});
      const open=$('#ap_open').checked;
      $('#msg').textContent=t('msg_ap_ok',{band:band===2?'5 GHz':'2,4 GHz',sec:open?t('sec_open'):t('sec_pw')});
      $('#msg').className='msg ok';
      loadStatus().then(loadConfig).catch(()=>{});
    }catch(e){
      if(isTransientNetErr(e)){
        $('#msg').textContent=t('msg_ap_ok2');
        $('#msg').className='msg ok';
      }else{
        $('#msg').textContent=String(e);$('#msg').className='msg err';
      }
    }finally{btn.disabled=false}
    return;
  }

  if(!$('#ssid').value.trim()){
    $('#msg').textContent=t('err_ssid');
    $('#msg').className='msg err';
    btn.disabled=false;
    return;
  }
  if(!$('#dhcp').checked){
    if(!$('#ip').value.trim()||!$('#mask').value.trim()||!$('#gw').value.trim()){
      $('#msg').textContent=t('err_static');
      $('#msg').className='msg err';
      btn.disabled=false;
      return;
    }
  }
  let prior=null;
  try{ prior=await api('/api/status'); }catch(_){}
  const alreadySta=!!(prior&&prior.sta_ip);
  const useStatic=!$('#dhcp').checked;
  $('#msg').textContent=alreadySta
    ? (useStatic?t('msg_sta_static_busy'):t('msg_sta_busy'))
    : (useStatic?t('msg_sta_static_join'):t('msg_sta_join'));
  const body=wifiBody({connect_sta:true,wifi_mode:1});
  const finishOk=async()=>{
    if(alreadySta){
      $('#msg').textContent=t('msg_saved_wait');
      const st=await waitForDevice(Date.now()+45000);
      if(useStatic){
        $('#msg').textContent=t('msg_static_ok',{ip:$('#ip').value||st.sta_ip||'?'});
      }else{
        $('#msg').textContent=t('msg_reconn_ok',{ip:st.sta_ip||'?'});
      }
    }else{
      $('#msg').textContent=useStatic
        ? t('msg_saved_static',{ip:$('#ip').value})
        : t('msg_saved_sta');
      setTimeout(loadStatus,1500);setTimeout(loadStatus,4000);setTimeout(loadStatus,12000);
    }
    $('#msg').className='msg ok';
    loadStatus().then(loadConfig).catch(()=>{});
  };
  try{
    await api('/api/config/wifi',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify(body)});
    await finishOk();
  }catch(e){
    if(alreadySta&&isTransientNetErr(e)){
      try{
        await finishOk();
      }catch(e2){
        $('#msg').textContent=String(e2);$('#msg').className='msg err';
      }
    }else{
      $('#msg').textContent=String(e);$('#msg').className='msg err';
    }
  }
  finally{btn.disabled=false}
}
async function applyRs485(){
  const btn=$('#btnRs485Save');btn.disabled=true;
  $('#msgRs485').textContent=t('msg_saving');$('#msgRs485').className='msg';
  const body={
    net_mode:Number($('#net_mode').value),
    local_port:Number($('#local_port').value),
    remote_ip:$('#remote_ip').value,
    remote_host:$('#remote_host').value,
    remote_port:Number($('#remote_port').value),
    reconnect_ms:Number($('#reconnect_ms').value),
    tcp_nodelay:true,
    tcp_keepalive:$('#tcp_keepalive').checked,
    packet_timeout_ms:Number($('#packet_timeout_ms').value),
    packet_size:Number($('#packet_size').value),
    delimiter:0,
    delimiter_custom:0,
    echo_suppress:false,
    bridge_enabled:$('#bridge_enabled').checked,
    rs485_tx_allowed:$('#rs485_tx_allowed').checked,
    rs485_rx_allowed:$('#rs485_rx_allowed').checked,
    bus_address:Number($('#bus_address').value)
  };
  try{
    await api('/api/config/rs485',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify(body)});
    await api('/api/save',{method:'POST'});
    $('#msgRs485').textContent=t('msg_rs485_ok');
    $('#msgRs485').className='msg ok';
    setTimeout(loadStatus,800);
  }catch(e){$('#msgRs485').textContent=String(e);$('#msgRs485').className='msg err'}
  finally{btn.disabled=false}
}
function fmtBytes(n){
  if(n>=1048576) return (n/1048576).toFixed(2)+' MB';
  if(n>=1024) return (n/1024).toFixed(1)+' kB';
  return n+' B';
}
async function loadUpdateInfo(){
  try{
    const j=await api('/api/update/info');
    $('#updateGrid').innerHTML=
      kv(t('k_fw'),j.fw)+kv(t('k_hw'),j.hw)+
      kv(t('k_part'),j.running)+
      kv(t('k_ota_max'),fmtBytes(j.max_bytes))+
      kv(t('k_ota_ready'),j.ota_ready?t('v_yes'):t('v_no'));
  }catch(e){
    $('#updateGrid').innerHTML=kv(t('k_err'),String(e));
  }
}
async function doFirmwareUpload(){
  const file=$('#fwFile').files[0];
  if(!file){
    $('#msgUpdate').textContent=t('err_fw_pick');
    $('#msgUpdate').className='msg err';
    return;
  }
  if(!file.name.toLowerCase().endsWith('.bin')){
    $('#msgUpdate').textContent=t('err_fw_bin');
    $('#msgUpdate').className='msg err';
    return;
  }
  const btn=$('#btnFwUpload');btn.disabled=true;
  $('#msgUpdate').textContent=t('msg_upload',{name:file.name,size:fmtBytes(file.size)});
  $('#msgUpdate').className='msg';
  try{
    const fd=new FormData();
    fd.append('firmware',file);
    const r=await fetch('/api/update',{method:'POST',credentials:'same-origin',body:fd});
    const txt=await r.text();
    if(!r.ok) throw new Error(txt||('HTTP '+r.status));
    $('#msgUpdate').textContent=t('msg_update_ok');
    $('#msgUpdate').className='msg ok';
    setTimeout(()=>location.reload(),8000);
  }catch(e){
    $('#msgUpdate').textContent=String(e);
    $('#msgUpdate').className='msg err';
  }finally{btn.disabled=false}
}
$$('nav button').forEach(b=>b.onclick=()=>{
  $$('nav button').forEach(x=>x.classList.remove('active'));b.classList.add('active');
  const tab=b.dataset.tab;
  $('#tab-status').hidden=tab!=='status';
  $('#tab-wifi').hidden=tab!=='wifi';
  $('#tab-rs485').hidden=tab!=='rs485';
  $('#tab-security').hidden=tab!=='security';
  $('#tab-update').hidden=tab!=='update';
  $('#tab-reset').hidden=tab!=='reset';
  if(tab==='update') loadUpdateInfo();
});
async function doReboot(){
  if(!confirm(t('confirm_reboot'))) return;
  const btn=$('#btnReboot');btn.disabled=true;
  $('#msgReset').textContent=t('msg_reboot');$('#msgReset').className='msg';
  try{
    await api('/api/reboot',{method:'POST'});
    $('#msgReset').textContent=t('msg_reboot_wait');
    await waitForDevice(Date.now()+45000);
    $('#msgReset').textContent=t('msg_online');$('#msgReset').className='msg ok';
    location.reload();
  }catch(e){
    if(isTransientNetErr(e)){
      try{
        await waitForDevice(Date.now()+45000);
        $('#msgReset').textContent=t('msg_online');$('#msgReset').className='msg ok';
        location.reload();
        return;
      }catch(e2){e=e2}
    }
    $('#msgReset').textContent=String(e);$('#msgReset').className='msg err';
  }finally{btn.disabled=false}
}
async function doFactoryReset(){
  if(!confirm(t('confirm_factory'))) return;
  const btn=$('#btnFactoryReset');btn.disabled=true;
  $('#msgReset').textContent=t('msg_factory');$('#msgReset').className='msg';
  try{
    await api('/api/factory-reset',{method:'POST'});
  }catch(e){
    if(!isTransientNetErr(e)){
      $('#msgReset').textContent=String(e);$('#msgReset').className='msg err';
      btn.disabled=false;
      return;
    }
  }
  $('#msgReset').textContent=t('msg_factory_ok');
  $('#msgReset').className='msg ok';
  try{
    await waitForDevice(Date.now()+30000);
    location.reload();
  }catch(_){}
  finally{btn.disabled=false}
}
function syncClientFields(){
  const m=Number($('#net_mode').value);
  $('#clientBox').hidden=!(m===1||m===4);
}
$('#btnLang').onclick=()=>setLang(lang==='de'?'en':'de');
$('#net_mode').onchange=syncClientFields;
$('#dhcp').onchange=()=>{$('#staticBox').hidden=$('#dhcp').checked};
$('#ap_open').onchange=()=>{if($('#ap_open').checked)$('#ap_pass').value='';};
$('#ap_pass').oninput=()=>{if($('#ap_pass').value)$('#ap_open').checked=false;};
$('#btnScan').onclick=doScan;
$('#btnApply').onclick=applyWifiSave;
$('#btnRs485Save').onclick=applyRs485;
$('#btnWebPass').onclick=async()=>{
  const btn=$('#btnWebPass');btn.disabled=true;
  $('#msgWebPass').textContent='';$('#msgWebPass').className='msg';
  const cur=$('#web_pass_cur').value;
  const nw=$('#web_pass_new').value;
  const rep=$('#web_pass_rep').value;
  try{
    if(!cur||!nw) throw new Error(t('err_fields'));
    if(nw!==rep) throw new Error(t('err_pass_mismatch'));
    if(nw.length>64) throw new Error(t('err_pass_long'));
    await api('/api/config/webpass',{method:'POST',headers:{'Content-Type':'application/json'},
      body:JSON.stringify({current:cur,next:nw})});
    $('#msgWebPass').textContent=t('msg_pass_ok');
    $('#msgWebPass').className='msg ok';
    $('#web_pass_cur').value='';$('#web_pass_new').value='';$('#web_pass_rep').value='';
  }catch(e){$('#msgWebPass').textContent=String(e);$('#msgWebPass').className='msg err'}
  finally{btn.disabled=false}
};
$('#btnFwUpload').onclick=doFirmwareUpload;
$('#fwFile').onchange=()=>{
  const f=$('#fwFile').files[0];
  const el=$('#fwFileName');
  if(f){
    el.textContent=f.name+' ('+fmtBytes(f.size)+')';
    el.classList.add('on');
  }else{
    el.textContent=t('ph_fw_file');
    el.classList.remove('on');
  }
};
$('#btnReboot').onclick=doReboot;
$('#btnFactoryReset').onclick=doFactoryReset;
applyLang();
loadStatus().then(loadConfig).catch(e=>{setLink(false,t('link_err'));$('#msg').textContent=String(e)});
setInterval(()=>{if(!$('#tab-status').hidden) loadStatus().catch(()=>{});},5000);
</script>
</body>
</html>)HTML";
