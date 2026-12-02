/**
 * Codificador y renderizador de PlantUML en el navegador.
 * Usa CompressionStream('deflate-raw') nativo y el alfabeto de 6 bits de PlantUML.
 */

const PLANTUML_ALPHABET =
  "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz-_";

const DEFAULT_SERVER = "https://www.plantuml.com/plantuml";

function append3bytes(b1, b2, b3) {
  const c1 = b1 >> 2;
  const c2 = ((b1 & 0x3) << 4) | (b2 >> 4);
  const c3 = ((b2 & 0xf) << 2) | (b3 >> 6);
  const c4 = b3 & 0x3f;
  return (
    PLANTUML_ALPHABET[c1 & 0x3f] +
    PLANTUML_ALPHABET[c2 & 0x3f] +
    PLANTUML_ALPHABET[c3 & 0x3f] +
    PLANTUML_ALPHABET[c4 & 0x3f]
  );
}

function encode64(data) {
  let out = "";
  for (let i = 0; i < data.length; i += 3) {
    if (i + 2 === data.length) {
      out += append3bytes(data[i], data[i + 1], 0);
    } else if (i + 1 === data.length) {
      out += append3bytes(data[i], 0, 0);
    } else {
      out += append3bytes(data[i], data[i + 1], data[i + 2]);
    }
  }
  return out;
}

async function deflateRaw(bytes) {
  if (typeof CompressionStream === "undefined") {
    throw new Error("El navegador no soporta CompressionStream('deflate-raw').");
  }
  const cs = new CompressionStream("deflate-raw");
  const writer = cs.writable.getWriter();
  writer.write(bytes);
  writer.close();
  const compressed = await new Response(cs.readable).arrayBuffer();
  return new Uint8Array(compressed);
}

export async function encodePlantUml(source) {
  const utf8 = new TextEncoder().encode(source.trim());
  const deflated = await deflateRaw(utf8);
  return encode64(deflated);
}

export async function getPlantUmlUrls(source, server = DEFAULT_SERVER) {
  const encoded = await encodePlantUml(source);
  return {
    encoded,
    svgUrl: `${server}/svg/${encoded}`,
    pngUrl: `${server}/png/${encoded}`,
    editorUrl: `${server}/uml/${encoded}`,
  };
}

export async function renderPlantUml(source, server = DEFAULT_SERVER) {
  const urls = await getPlantUmlUrls(source, server);
  try {
    const res = await fetch(urls.svgUrl);
    if (!res.ok) {
      throw new Error(`HTTP ${res.status}`);
    }
    const svgText = await res.text();
    if (!svgText.includes("<svg")) {
      throw new Error("La respuesta no contiene un SVG válido.");
    }
    return { ...urls, svg: svgText, mode: "inline" };
  } catch {
    return { ...urls, svg: null, mode: "img" };
  }
}
