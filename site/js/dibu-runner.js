/**
 * Wrapper JS para dibu_wasm.wasm (puente C-ABI).
 * Carga el módulo una sola vez y expone renderizado de bloques YAML/JSON a SVG.
 */

const encoder = new TextEncoder();
const decoder = new TextDecoder();

let instancePromise = null;

async function getInstance() {
  if (!instancePromise) {
    instancePromise = (async () => {
      const wasmUrl = new URL("../vendor/dibu_wasm.wasm", import.meta.url);
      let result;
      if (WebAssembly.instantiateStreaming) {
        try {
          result = await WebAssembly.instantiateStreaming(fetch(wasmUrl), {});
        } catch {
          const buf = await (await fetch(wasmUrl)).arrayBuffer();
          result = await WebAssembly.instantiate(buf, {});
        }
      } else {
        const buf = await (await fetch(wasmUrl)).arrayBuffer();
        result = await WebAssembly.instantiate(buf, {});
      }
      return result.instance.exports;
    })();
  }
  return instancePromise;
}

function callWithText(exports, fnName, text, ...extraArgs) {
  const bytes = encoder.encode(text);
  const ptr = exports.dibu_alloc(bytes.length);
  if (bytes.length > 0) {
    new Uint8Array(exports.memory.buffer, ptr, bytes.length).set(bytes);
  }
  const outLen = exports[fnName](ptr, bytes.length, ...extraArgs);
  const outPtr = exports.dibu_out_ptr();
  const outBytes = new Uint8Array(exports.memory.buffer, outPtr, outLen);
  return JSON.parse(decoder.decode(outBytes));
}

function callNoArgs(exports, fnName) {
  const outLen = exports[fnName]();
  const outPtr = exports.dibu_out_ptr();
  const outBytes = new Uint8Array(exports.memory.buffer, outPtr, outLen);
  return JSON.parse(decoder.decode(outBytes));
}

export async function renderDibu(text, theme = null) {
  const exports = await getInstance();
  const envelope = JSON.stringify({ text, theme });
  return callWithText(exports, "dibu_render_theme", envelope);
}

export async function getDibuThemes() {
  const exports = await getInstance();
  return callNoArgs(exports, "dibu_themes");
}

export async function getDibuTypes() {
  const exports = await getInstance();
  return callNoArgs(exports, "dibu_types");
}
