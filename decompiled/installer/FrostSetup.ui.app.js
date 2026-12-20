(() => {
  const $ = (id) => document.getElementById(id);
  if (window.FROST_LOGO) document.querySelectorAll('img[data-logo]').forEach((el) => { el.src = window.FROST_LOGO; });
  const host = window.chrome && window.chrome.webview;
  const send = (m) => host && host.postMessage(typeof m === 'string' ? m : JSON.stringify(m));
  if (!host) document.body.classList.add('preview');
  if (host) {
    const stage = document.querySelector('.window');
    Object.assign(stage.style, { position: 'fixed', left: '50%', top: '50%' });
    const fit = () => { stage.style.transform = 'translate(-50%,-50%) scale(' + Math.min(innerWidth / 880, innerHeight / 520) + ')'; };
    addEventListener('resize', fit); fit();
  }

  const logs = [$('log-progress'), $('log-fail')];
  const entries = [];
  let lastError = '';
  let timers = [];

  const stamp = () => new Date().toTimeString().slice(0, 8);
  const mark = { info: '.', ok: 'ok', err: 'x' };

  function row(e) {
    const d = document.createElement('div');
    d.className = 'ln ' + e.kind;
    const mk = document.createElement('span'); mk.className = 'mk'; mk.textContent = mark[e.kind];
    const ts = document.createElement('span'); ts.className = 'ts'; ts.textContent = e.t;
    const msg = document.createElement('span'); msg.className = 'msg'; msg.textContent = e.msg;
    d.append(mk, ts, msg);
    return d;
  }
  function addLog(kind, msg) {
    const e = { kind: kind in mark ? kind : 'info', msg: String(msg), t: stamp() };
    entries.push(e);
    if (e.kind === 'err') lastError = e.msg;
    logs.forEach((box) => { box.appendChild(row(e)); box.scrollTop = box.scrollHeight; });
  }
  logs.forEach((b) => b.addEventListener('animationend', () => { b.scrollTop = b.scrollHeight; }));
  function clearLog() {
    entries.length = 0; lastError = '';
    logs.forEach((b) => (b.textContent = ''));
  }
  function setStage(s) {
    document.body.dataset.stage = s;
    requestAnimationFrame(() => logs.forEach((b) => { b.scrollTop = b.scrollHeight; }));
    document.querySelectorAll('[data-go]').forEach((b) => b.classList.toggle('on', b.dataset.go === s));
  }
  function progress(p, status) {
    const v = Math.max(0, Math.min(100, Math.round(p)));
    $('pct').textContent = v;
    $('fill').style.width = v + '%';
    $('fill').classList.toggle('full', v >= 100);
    document.documentElement.style.setProperty('--p', v);
    if (status != null) $('status').textContent = status;
    if (document.body.dataset.stage !== 'progress') setStage('progress');
  }

  const api = {
    progress,
    log: addLog,
    reset() { clearTimers(); clearLog(); progress(0, 'starting...'); },
    done() { progress(100, 'done'); setStage('done'); },
    fail(message) {
      if (message) { addLog('err', message); $('fail-msg').textContent = message; }
      setStage('fail');
    },
  };
  window.frost = api;

  function clearTimers() { timers.forEach(clearTimeout); timers = []; }

  function simulate() {
    api.reset(); setStage('progress');
    const steps = [
      [200, 4, 'checking for updates...', 'info', 'checking for the latest build'],
      [900, 10, 'latest build found', 'ok', 'latest build found'],
      [1400, 18, 'downloading... 9 MiB', 'info', 'downloading latest build'],
      [2300, 46, 'downloading... 23 MiB', 'info', 'received 23 MiB'],
      [3200, 74, 'downloading... 36 MiB', 'info', 'received 36 MiB'],
      [4000, 88, 'extracting...', 'ok', 'download complete'],
      [4700, 96, 'finishing up...', 'info', 'unpacking to %LOCALAPPDATA%\\Frost'],
      [5400, 100, 'done', 'ok', 'Frost installed'],
    ];
    steps.forEach(([ms, p, s, k, m]) => timers.push(setTimeout(() => { progress(p, s); addLog(k, m); }, ms)));
    timers.push(setTimeout(api.done, 6200));
  }

  function start(type) {
    if (host) { api.reset(); setStage('progress'); send({ type }); } else simulate();
  }

  $('btn-install').onclick = () => start('install');
  $('btn-path').onclick = () => { if (host) send({ type: 'pick-path' }); else $('path').textContent = 'D:\\Games\\Frost'; };
  $('btn-retry').onclick = () => start('retry-clean');
  $('btn-sim').onclick = simulate;
  $('btn-launch').onclick = () => send({ type: 'launch' });
  $('btn-fail-launch').onclick = () => send({ type: 'launch' });
  $('btn-done-close').onclick = () => (host ? send({ type: 'close' }) : setStage('ready'));
  $('btn-close').onclick = () => send({ type: 'close' });
  $('btn-min').onclick = () => send({ type: 'minimize' });
  $('btn-copy').onclick = async () => {
    const text = lastError || $('fail-msg').textContent;
    send({ type: 'copy', text });
    try { await navigator.clipboard.writeText(text); } catch {}
    const b = $('btn-copy'); b.textContent = 'Copied';
    setTimeout(() => (b.textContent = 'Copy error'), 1400);
  };
  $('drag').addEventListener('mousedown', (e) => {
    if (e.button === 0 && !e.target.closest('.winctl')) send({ type: 'drag' });
  });

  const seed = (n, err) => {
    clearLog();
    ['checking for the latest build', 'latest build found', 'downloading latest build', 'download complete', 'verifying package']
      .slice(0, n).forEach((m, i) => addLog(i === 1 || i === 3 ? 'ok' : 'info', m));
    if (err) { addLog('err', 'checksum mismatch: package corrupted'); $('fail-msg').textContent = "The download couldn't be verified. Check your connection and try again."; }
  };
  document.querySelectorAll('[data-go]').forEach((b) => (b.onclick = () => {
    clearTimers();
    const s = b.dataset.go;
    if (s === 'progress') { seed(3); progress(52, 'downloading... 32 MiB'); }
    if (s === 'done') { seed(5); addLog('ok', 'Frost installed'); progress(100, 'done'); }
    if (s === 'fail') seed(5, true);
    setStage(s);
  }));

  document.querySelector('[data-go="ready"]').classList.add('on');

  if (host) {
    host.addEventListener('message', (ev) => {
      let m; try { m = JSON.parse(ev.data); } catch { return; }
      const t = m && m.type;
      if (t === 'status')         { api.progress(m.pct ?? 0, m.text || ''); if (m.text) addLog('info', m.text); }
      else if (t === 'log')       { api.log(m.cls || 'info', m.text || ''); }
      else if (t === 'path')      { if (m.text) $('path').textContent = m.text; }
      else if (t === 'done')      { api.done(); }
      else if (t === 'fail')      { api.fail(m.text || 'Install failed'); $('btn-fail-launch').hidden = !m.canLaunch; }
      else if (t === 'roblox_running') {
        const msg = m.text || 'Roblox is running, close it to continue.';
        $('status').textContent = msg; addLog('err', msg);
      }
    });
  }

  send({ type: 'ready' });
})();
