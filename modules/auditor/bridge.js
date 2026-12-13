/* AUDITOR bridge: window.auditorBridge(method, arg) -> Promise of the auditor's JSON answer.
   It transports the request to the C++ auditor and the answer back; it decides nothing. */
(() => {
  'use strict';
  let worker = null, seq = 0;
  const pending = new Map();
  function getWorker() {
    if (worker) return worker;
    const w = new Worker('modules/auditor/worker.js');
    worker = w;
    w.addEventListener('message', ({ data: d }) => {
      const p = pending.get(d.id);
      if (!p) return;
      pending.delete(d.id);
      try { p.resolve(JSON.parse(d.output)); } catch (e) { p.reject(new Error('Respuesta ilegible del auditor C++')); }
    });
    const lost = e => {
      if (worker === w) worker = null;
      const why = new Error((e && e.message) || 'El auditor C++ se detuvo');
      for (const p of pending.values()) p.reject(why);
      pending.clear();
    };
    w.addEventListener('error', lost);
    w.addEventListener('messageerror', lost);
    return w;
  }
  window.auditorBridge = (method, arg) => new Promise((resolve, reject) => {
    const id = ++seq;
    pending.set(id, { resolve, reject });
    try {
      getWorker().postMessage({ id, method, input: typeof arg === 'string' ? arg : JSON.stringify(arg) });
    } catch (e) { pending.delete(id); reject(e); }
  });
})();
