/* AUDITOR: executes the real C++/GMP functions (auditor_call). No mathematics lives here. */
let ready;
self.onmessage = async ({ data: d }) => {
  try {
    if (!ready) {
      importScripts('auditor_wasm.js');
      ready = createAuditor({ locateFile: name => new URL(name, self.location.href).href });
    }
    const m = await ready;
    const call = m.cwrap('auditor_call', 'string', ['string', 'string']);
    self.postMessage({ id: d.id, output: call(d.method, d.input) });
  } catch (e) {
    self.postMessage({ id: d.id, output: JSON.stringify({ estado: 'ERROR_EJECUCION', error: String(e) }) });
  }
};
