import { renderDibu } from "./dibu-runner.js";
import { renderPlantUml } from "./plantuml-renderer.js";
import { buildZip } from "./zip-builder.js";

const state = {
  data: null,
  filter: "all",
  query: "",
  selectedId: null,
  theme: localStorage.getItem("theme") || "light",
  lastPlaygroundSvg: null,
};

const els = {
  search: document.getElementById("search-input"),
  chips: document.getElementById("filter-chips"),
  resultsCount: document.getElementById("results-count"),
  categoryList: document.getElementById("category-list"),
  welcomeView: document.getElementById("welcome-view"),
  exampleView: document.getElementById("example-view"),
  playgroundView: document.getElementById("playground-view"),
  statsRow: document.getElementById("stats-row"),
  btnHome: document.getElementById("btn-home"),
  btnPlayground: document.getElementById("btn-playground"),
  btnDownloadAll: document.getElementById("btn-download-all"),
  btnTheme: document.getElementById("btn-theme"),
  pgEngine: document.getElementById("pg-engine"),
  pgEditor: document.getElementById("pg-editor"),
  pgOutput: document.getElementById("pg-output"),
  pgRender: document.getElementById("pg-render"),
  pgDownloadSrc: document.getElementById("pg-download-src"),
  pgDownloadSvg: document.getElementById("pg-download-svg"),
};

const DEFAULT_DIBU = `- id: lista-ejemplo
  type: linked_list
  title: Lista enlazada en Heap
  variant: singly
  values: [10, 20, 30]
  pointers: "cabeza:0, cursor:1"`;

const DEFAULT_PUML = `@startuml
title Flujo de ejemplo en C
start
:Leer entrada;
if (¿Entrada válida?) then (sí)
  :Procesar datos;
  :Mostrar resultado;
else (no)
  :Informar error;
endif
stop
@enduml`;

function applyTheme(theme) {
  state.theme = theme;
  document.documentElement.setAttribute("data-theme", theme);
  localStorage.setItem("theme", theme);
  els.btnTheme.textContent = theme === "dark" ? "Tema claro" : "Tema oscuro";
}

function escapeHtml(str) {
  return String(str)
    .replaceAll("&", "&amp;")
    .replaceAll("<", "&lt;")
    .replaceAll(">", "&gt;")
    .replaceAll('"', "&quot;");
}

function formatBytes(bytes) {
  if (bytes < 1024) return `${bytes} B`;
  return `${(bytes / 1024).toFixed(1)} KB`;
}

function triggerDownload(blob, filename) {
  const url = URL.createObjectURL(blob);
  const a = document.createElement("a");
  a.href = url;
  a.download = filename;
  document.body.appendChild(a);
  a.click();
  a.remove();
  setTimeout(() => URL.revokeObjectURL(url), 1000);
}

async function fetchExampleText(relPath) {
  const res = await fetch(`ejemplos/${relPath}`);
  if (!res.ok) throw new Error(`No se pudo cargar ${relPath} (HTTP ${res.status})`);
  return res.text();
}

async function downloadSingleFile(relPath, filename) {
  const res = await fetch(`ejemplos/${relPath}`);
  const blob = await res.blob();
  triggerDownload(blob, filename);
}

async function downloadBundleZip(examples, zipName) {
  const entries = await Promise.all(
    examples.map(async (ex) => {
      const res = await fetch(`ejemplos/${ex.path}`);
      const buf = new Uint8Array(await res.arrayBuffer());
      return { name: ex.path, data: buf };
    })
  );
  const zipBlob = buildZip(entries);
  triggerDownload(zipBlob, zipName);
}

function hasEngine(ex, engine) {
  return (
    ex.diagrams.some((d) => d.engine === engine) ||
    (ex.tags && ex.tags.includes(engine))
  );
}

function matchesFilter(ex) {
  if (state.filter === "diagrams" && !hasEngine(ex, "dibu") && !hasEngine(ex, "plantuml")) {
    return false;
  }
  if (state.filter === "dibu" && !hasEngine(ex, "dibu")) return false;
  if (state.filter === "plantuml" && !hasEngine(ex, "plantuml")) return false;
  if (state.filter === "c" && !["c", "c-header"].includes(ex.language)) return false;

  if (!state.query) return true;
  const q = state.query.toLowerCase();
  const haystack = [
    ex.path,
    ex.title,
    ex.description,
    ex.section,
    ex.categoryTitle,
    ...ex.tags,
    ...ex.includes,
    ...ex.functions,
  ]
    .join(" ")
    .toLowerCase();
  return haystack.includes(q);
}

function renderSidebar() {
  const filtered = state.data.examples.filter(matchesFilter);
  els.resultsCount.textContent = `${filtered.length} de ${state.data.totalExamples} ejemplos`;

  const byCat = new Map();
  for (const cat of state.data.categories) {
    byCat.set(cat.id, { ...cat, items: [] });
  }
  for (const ex of filtered) {
    if (!byCat.has(ex.category)) {
      byCat.set(ex.category, { id: ex.category, title: ex.categoryTitle, items: [] });
    }
    byCat.get(ex.category).items.push(ex);
  }

  els.categoryList.innerHTML = "";
  for (const cat of byCat.values()) {
    if (cat.items.length === 0) continue;
    const group = document.createElement("div");
    const isOpen =
      Boolean(state.query) ||
      state.filter !== "all" ||
      cat.items.some((i) => i.id === state.selectedId);
    group.className = `cat-group${isOpen ? " open" : ""}`;

    const header = document.createElement("button");
    header.className = "cat-header";
    header.innerHTML = `<span>${escapeHtml(cat.title)}</span><span class="badge">${cat.items.length}</span>`;
    header.addEventListener("click", () => group.classList.toggle("open"));

    const itemsDiv = document.createElement("div");
    itemsDiv.className = "cat-items";

    for (const ex of cat.items) {
      const btn = document.createElement("button");
      btn.className = `example-link${ex.id === state.selectedId ? " active" : ""}`;
      const engines = [];
      if (hasEngine(ex, "dibu")) engines.push("dibu");
      if (hasEngine(ex, "plantuml")) engines.push("plantuml");
      const badges = engines
        .map((eng) => `<span class="badge ${eng}">${eng}</span>`)
        .join("");
      btn.innerHTML = `<span style="overflow:hidden;text-overflow:ellipsis;white-space:nowrap;">${escapeHtml(
        ex.subfolder ? `${ex.subfolder}/${ex.name}` : ex.name
      )}</span><span class="mini-badges">${badges}</span>`;
      btn.addEventListener("click", () => selectExample(ex.id));
      itemsDiv.appendChild(btn);
    }

    group.appendChild(header);
    group.appendChild(itemsDiv);
    els.categoryList.appendChild(group);
  }
}

function renderWelcomeStats() {
  const dibuCount = state.data.examples.filter((e) => hasEngine(e, "dibu")).length;
  const pumlCount = state.data.examples.filter((e) => hasEngine(e, "plantuml")).length;

  els.statsRow.innerHTML = `
    <div class="stat-box"><div class="stat-num">${state.data.totalExamples}</div><div>Archivos totales</div></div>
    <div class="stat-box"><div class="stat-num">${state.data.categories.length}</div><div>Categorías</div></div>
    <div class="stat-box"><div class="stat-num">${dibuCount}</div><div>Con Dibu</div></div>
    <div class="stat-box"><div class="stat-num">${pumlCount}</div><div>Con PlantUML</div></div>
  `;
}

async function renderDiagramBlock(diag, container) {
  const card = document.createElement("div");
  card.className = "card diagram-card";
  card.innerHTML = `
    <div class="diagram-header">
      <div>
        <span class="badge ${diag.engine}">${diag.engine.toUpperCase()}</span>
        <strong>${escapeHtml(diag.title || "Diagrama")}</strong>
      </div>
      <div class="actions">
        <button class="btn btn-open-pg">Abrir en Playground</button>
        <button class="btn btn-dl-svg hidden">Descargar SVG</button>
      </div>
    </div>
    <div class="diagram-canvas"><span>Renderizando diagrama...</span></div>
  `;
  container.appendChild(card);

  const canvas = card.querySelector(".diagram-canvas");
  const btnSvg = card.querySelector(".btn-dl-svg");
  const btnPg = card.querySelector(".btn-open-pg");

  try {
    const source =
      diag.sourceType === "inline" ? diag.code : await fetchExampleText(diag.path);

    btnPg.addEventListener("click", () => openPlayground(diag.engine, source));

    if (diag.engine === "dibu") {
      const themeName = state.theme === "dark" ? "dark" : null;
      if (state.theme === "dark") canvas.classList.add("dibu-dark");
      const res = await renderDibu(source, themeName);
      if (res.error) {
        canvas.innerHTML = `<span class="error-msg">${escapeHtml(res.error)}</span>`;
        return;
      }
      canvas.innerHTML = "";
      const svgs = [];
      for (const blk of res.blocks || []) {
        if (blk.error) {
          const err = document.createElement("div");
          err.className = "error-msg";
          err.textContent = `Bloque ${blk.id || ""}: ${blk.error}`;
          canvas.appendChild(err);
        } else if (blk.svg) {
          const wrap = document.createElement("div");
          wrap.innerHTML = blk.svg;
          canvas.appendChild(wrap);
          svgs.push(blk.svg);
        }
      }
      if (svgs.length > 0) {
        btnSvg.classList.remove("hidden");
        btnSvg.addEventListener("click", () => {
          triggerDownload(
            new Blob([svgs[0]], { type: "image/svg+xml" }),
            `${(diag.title || "diagrama").replace(/\s+/g, "_")}.svg`
          );
        });
      }
    } else if (diag.engine === "plantuml") {
      const res = await renderPlantUml(source);
      if (res.svg) {
        canvas.innerHTML = res.svg;
        btnSvg.classList.remove("hidden");
        btnSvg.addEventListener("click", () => {
          triggerDownload(
            new Blob([res.svg], { type: "image/svg+xml" }),
            `${(diag.title || "diagrama").replace(/\s+/g, "_")}.svg`
          );
        });
      } else {
        canvas.innerHTML = `<img src="${res.svgUrl}" alt="${escapeHtml(diag.title)}" />`;
      }
    }
  } catch (err) {
    canvas.innerHTML = `<span class="error-msg">Error al renderizar: ${escapeHtml(err.message)}</span>`;
  }
}

function formatInlineText(text) {
  return escapeHtml(text).replace(/`([^`]+)`/g, "<code>$1</code>");
}

async function renderDescription(description, container) {
  container.innerHTML = "";
  const pattern =
    /```(dibu|estructura|plantuml)\s*\n([\s\S]*?)```|(@startuml[\s\S]*?@enduml)|(@dibu\b[\s\S]*?@enddibu)/g;

  let lastIndex = 0;
  let diagIdx = 0;
  let match;

  const appendText = (chunk) => {
    const trimmed = chunk.trim();
    if (!trimmed) return;
    for (const para of trimmed.split(/\n{2,}/)) {
      const p = document.createElement("p");
      p.style.margin = "0.35rem 0";
      p.style.color = "var(--text-muted)";
      p.innerHTML = formatInlineText(para.replace(/\n/g, " "));
      container.appendChild(p);
    }
  };

  while ((match = pattern.exec(description)) !== null) {
    appendText(description.slice(lastIndex, match.index));
    lastIndex = pattern.lastIndex;
    diagIdx += 1;

    let engine = "dibu";
    let code = "";
    if (match[1]) {
      engine = match[1] === "plantuml" ? "plantuml" : "dibu";
      code = match[2].trim();
    } else if (match[3]) {
      engine = "plantuml";
      code = match[3].trim();
    } else if (match[4]) {
      engine = "dibu";
      code = match[4].replace(/^@dibu\b/, "").replace(/@enddibu$/, "").trim();
    }

    const wrap = document.createElement("div");
    wrap.style.margin = "0.65rem 0";
    container.appendChild(wrap);
    await renderDiagramBlock(
      {
        engine,
        sourceType: "inline",
        title: `Diagrama en descripción #${diagIdx}`,
        code,
      },
      wrap
    );
  }

  appendText(description.slice(lastIndex));
}

async function selectExample(id) {
  const ex = state.data.examples.find((e) => e.id === id);
  if (!ex) return;

  state.selectedId = id;
  window.location.hash = `ejemplo=${encodeURIComponent(id)}`;
  els.welcomeView.classList.add("hidden");
  els.playgroundView.classList.add("hidden");
  els.exampleView.classList.remove("hidden");
  renderSidebar();

  const hlLang =
    ex.language === "c-header"
      ? "c"
      : ex.language === "dibu"
      ? "yaml"
      : ex.language;

  els.exampleView.innerHTML = `
    <div class="card">
      <div class="example-header">
        <div style="flex:1;min-width:260px;">
          <div class="breadcrumb">${escapeHtml(ex.path)}</div>
          <h2>${escapeHtml(ex.title)}</h2>
          <div id="example-description"></div>
        </div>
        <div class="actions">
          <button id="btn-copy-code" class="btn">Copiar</button>
          <button id="btn-dl-file" class="btn btn-primary">Descargar archivo</button>
          <button id="btn-dl-cat" class="btn">Descargar categoría (.zip)</button>
        </div>
      </div>

      <div class="meta-grid">
        <div class="meta-item"><div class="meta-label">Categoría</div><div class="meta-value">${escapeHtml(ex.categoryTitle)}</div></div>
        <div class="meta-item"><div class="meta-label">Lenguaje</div><div class="meta-value">${escapeHtml(ex.language.toUpperCase())}</div></div>
        <div class="meta-item"><div class="meta-label">Tamaño / Líneas</div><div class="meta-value">${formatBytes(ex.sizeBytes)} · ${ex.lines} líneas</div></div>
        ${ex.section ? `<div class="meta-item"><div class="meta-label">Sección</div><div class="meta-value">${escapeHtml(ex.section)}</div></div>` : ""}
      </div>

      ${
        ex.compileCmd
          ? `<div class="compile-box"><span>$ ${escapeHtml(ex.compileCmd)}</span><button id="btn-copy-cmd" class="btn">Copiar</button></div>`
          : ""
      }

      ${
        ex.includes.length > 0
          ? `<div class="tag-row"><span class="meta-label" style="align-self:center;margin-right:0.3rem;">Includes:</span>${ex.includes
              .map((inc) => `<span class="badge">${escapeHtml(inc)}</span>`)
              .join("")}</div>`
          : ""
      }

      ${
        ex.functions.length > 0
          ? `<div class="tag-row"><span class="meta-label" style="align-self:center;margin-right:0.3rem;">Funciones:</span>${ex.functions
              .map((fn) => `<span class="badge">${escapeHtml(fn)}()</span>`)
              .join("")}</div>`
          : ""
      }

      <div class="tag-row">
        ${ex.tags
          .map(
            (t) =>
              `<button class="chip tag-filter" data-tag="${escapeHtml(t)}">#${escapeHtml(t)}</button>`
          )
          .join("")}
      </div>
    </div>

    <div id="diagrams-container" style="display:flex;flex-direction:column;gap:1rem;"></div>

    <div class="card">
      <div class="diagram-header" style="margin-bottom:0.65rem;">
        <strong>Código fuente</strong>
        <span class="breadcrumb">${escapeHtml(ex.name)}</span>
      </div>
      <pre class="code-block"><code id="code-content" class="language-${escapeHtml(hlLang)}">Cargando...</code></pre>
    </div>
  `;

  document.getElementById("btn-dl-file").addEventListener("click", () => {
    downloadSingleFile(ex.path, ex.name);
  });

  document.getElementById("btn-dl-cat").addEventListener("click", () => {
    const catItems = state.data.examples.filter((item) => item.category === ex.category);
    downloadBundleZip(catItems, `${ex.category}.zip`);
  });

  const btnCopyCmd = document.getElementById("btn-copy-cmd");
  if (btnCopyCmd) {
    btnCopyCmd.addEventListener("click", async () => {
      await navigator.clipboard.writeText(ex.compileCmd);
      btnCopyCmd.textContent = "Copiado";
      setTimeout(() => (btnCopyCmd.textContent = "Copiar"), 1200);
    });
  }

  els.exampleView.querySelectorAll(".tag-filter").forEach((btn) => {
    btn.addEventListener("click", () => {
      state.query = btn.dataset.tag;
      els.search.value = state.query;
      renderSidebar();
    });
  });

  const codeEl = document.getElementById("code-content");
  try {
    const codeText = await fetchExampleText(ex.path);
    codeEl.textContent = codeText;
    if (window.hljs) {
      window.hljs.highlightElement(codeEl);
    }
    document.getElementById("btn-copy-code").addEventListener("click", async () => {
      await navigator.clipboard.writeText(codeText);
      const b = document.getElementById("btn-copy-code");
      b.textContent = "Copiado";
      setTimeout(() => (b.textContent = "Copiar"), 1200);
    });
  } catch (err) {
    codeEl.textContent = `Error al cargar el archivo: ${err.message}`;
  }

  const descEl = document.getElementById("example-description");
  renderDescription(ex.description, descEl);

  const diagramsContainer = document.getElementById("diagrams-container");
  for (const diag of ex.diagrams) {
    await renderDiagramBlock(diag, diagramsContainer);
  }
}

function openPlayground(engine = "dibu", code = null) {
  state.selectedId = null;
  els.welcomeView.classList.add("hidden");
  els.exampleView.classList.add("hidden");
  els.playgroundView.classList.remove("hidden");
  els.pgEngine.value = engine;
  els.pgEditor.value = code ?? (engine === "dibu" ? DEFAULT_DIBU : DEFAULT_PUML);
  renderSidebar();
  runPlaygroundRender();
}

async function runPlaygroundRender() {
  const engine = els.pgEngine.value;
  const source = els.pgEditor.value;
  els.pgOutput.innerHTML = "<span>Renderizando...</span>";
  state.lastPlaygroundSvg = null;

  try {
    if (engine === "dibu") {
      const res = await renderDibu(source, state.theme === "dark" ? "dark" : null);
      if (res.error) {
        els.pgOutput.innerHTML = `<span class="error-msg">${escapeHtml(res.error)}</span>`;
        return;
      }
      els.pgOutput.innerHTML = "";
      for (const blk of res.blocks || []) {
        if (blk.error) {
          const err = document.createElement("div");
          err.className = "error-msg";
          err.textContent = blk.error;
          els.pgOutput.appendChild(err);
        } else if (blk.svg) {
          const wrap = document.createElement("div");
          wrap.innerHTML = blk.svg;
          els.pgOutput.appendChild(wrap);
          if (!state.lastPlaygroundSvg) state.lastPlaygroundSvg = blk.svg;
        }
      }
    } else {
      const res = await renderPlantUml(source);
      if (res.svg) {
        els.pgOutput.innerHTML = res.svg;
        state.lastPlaygroundSvg = res.svg;
      } else {
        els.pgOutput.innerHTML = `<img src="${res.svgUrl}" alt="PlantUML" />`;
      }
    }
  } catch (err) {
    els.pgOutput.innerHTML = `<span class="error-msg">${escapeHtml(err.message)}</span>`;
  }
}

async function init() {
  applyTheme(state.theme);

  const res = await fetch("data/ejemplos.json");
  state.data = await res.json();
  renderWelcomeStats();
  renderSidebar();

  els.search.addEventListener("input", (e) => {
    state.query = e.target.value.trim();
    renderSidebar();
  });

  els.chips.addEventListener("click", (e) => {
    const chip = e.target.closest(".chip");
    if (!chip) return;
    els.chips.querySelectorAll(".chip").forEach((c) => c.classList.remove("active"));
    chip.classList.add("active");
    state.filter = chip.dataset.filter;
    renderSidebar();
  });

  els.btnHome.addEventListener("click", () => {
    state.selectedId = null;
    window.location.hash = "";
    els.exampleView.classList.add("hidden");
    els.playgroundView.classList.add("hidden");
    els.welcomeView.classList.remove("hidden");
    renderSidebar();
  });

  els.btnPlayground.addEventListener("click", () => openPlayground(els.pgEngine.value));
  els.btnTheme.addEventListener("click", () => {
    applyTheme(state.theme === "dark" ? "light" : "dark");
    if (state.selectedId) selectExample(state.selectedId);
  });

  els.btnDownloadAll.addEventListener("click", () => {
    downloadBundleZip(state.data.examples, "apunte-ejemplos.zip");
  });

  els.pgEngine.addEventListener("change", () => {
    els.pgEditor.value = els.pgEngine.value === "dibu" ? DEFAULT_DIBU : DEFAULT_PUML;
    runPlaygroundRender();
  });
  els.pgRender.addEventListener("click", runPlaygroundRender);
  els.pgDownloadSrc.addEventListener("click", () => {
    const ext = els.pgEngine.value === "dibu" ? "dibu" : "puml";
    triggerDownload(new Blob([els.pgEditor.value], { type: "text/plain" }), `diagrama.${ext}`);
  });
  els.pgDownloadSvg.addEventListener("click", () => {
    if (!state.lastPlaygroundSvg) return;
    triggerDownload(
      new Blob([state.lastPlaygroundSvg], { type: "image/svg+xml" }),
      "diagrama.svg"
    );
  });

  const hashMatch = window.location.hash.match(/ejemplo=([^&]+)/);
  if (hashMatch) {
    selectExample(decodeURIComponent(hashMatch[1]));
  }
}

init();
