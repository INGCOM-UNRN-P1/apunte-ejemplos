#!/usr/bin/env python3
"""Genera metadata estructurada para todos los ejemplos del repositorio."""

from __future__ import annotations

import json
import os
import re
from datetime import datetime, timezone
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
EJEMPLOS_DIR = ROOT / "ejemplos"
OUTPUT_PATH = ROOT / "site" / "data" / "ejemplos.json"

SKIP_FILES = {"README.md", "ejemplos.md", "metadata.json"}

CATEGORY_TITLES = {
    "1_base": "1. Base y conceptos iniciales",
    "2_gradual": "2. Gradual y herramientas de C",
    "3_funciones": "3. Funciones y alcances",
    "4_secuencias": "4. Secuencias, arreglos y cadenas",
    "5_compilacion": "5. Proceso de compilación",
    "6_matrices": "6. Matrices",
    "7_punteros": "7. Punteros y memoria",
    "8_archivos": "8. Manejo de archivos",
    "9_argumentos": "9. Argumentos de línea de comandos",
    "10_enums": "10. Enumeraciones",
    "11_memoria": "11. Memoria dinámica",
    "12_complejidad": "12. Complejidad algorítmica",
    "13_tad": "13. Tipos Abstractos de Datos (TAD)",
    "14_estructuras": "14. Estructuras de datos",
    "15_recursividad": "15. Recursividad",
    "diagramas": "Diagramas (Dibu y PlantUML)",
    "general": "General y varios",
}


def category_sort_key(cat: str) -> tuple[int, int, str]:
    m = re.match(r"^(\d+)_", cat)
    if m:
        return (0, int(m.group(1)), cat)
    if cat == "diagramas":
        return (1, 0, cat)
    return (2, 0, cat)


def detect_language(path: Path) -> str:
    name = path.name.lower()
    ext = path.suffix.lower()
    if name == "makefile" or ext == ".mk":
        return "makefile"
    mapping = {
        ".c": "c",
        ".h": "c-header",
        ".s": "asm",
        ".dibu": "dibu",
        ".yaml": "dibu",
        ".yml": "dibu",
        ".puml": "plantuml",
        ".plantuml": "plantuml",
        ".md": "markdown",
        ".txt": "text",
        ".json": "json",
    }
    return mapping.get(ext, "text")


def parse_ejemplos_md() -> dict[str, dict[str, str]]:
    """Extrae descripciones y secciones de ejemplos/ejemplos.md."""
    md_path = EJEMPLOS_DIR / "ejemplos.md"
    if not md_path.exists():
        return {}

    content = md_path.read_text(encoding="utf-8", errors="replace")
    info: dict[str, dict[str, str]] = {}
    current_section = ""
    current_files: list[str] = []
    buffer: list[str] = []

    def flush() -> None:
        nonlocal current_files, buffer
        desc = "\n".join(buffer).strip()
        if current_files and desc:
            for f in current_files:
                if f not in info:
                    info[f] = {"section": current_section, "description": desc}
                elif len(desc) > len(info[f]["description"]):
                    info[f]["description"] = desc
        current_files = []
        buffer = []

    for line in content.splitlines():
        if line.startswith("## "):
            flush()
            current_section = line[3:].strip()
        elif line.startswith("### "):
            flush()
            current_files = re.findall(r"\(([^)]+)\)", line)
        elif line.startswith("---"):
            continue
        else:
            if current_files:
                buffer.append(line)

    flush()
    return info


STATIC_DESCRIPTIONS = {
    "11_memoria/ulimit": "Salida de ejemplo del comando `ulimit -a` mostrando los límites de recursos del proceso (tamaño de stack, memoria virtual, descriptores de archivo, etc.).",
    "8_archivos/archivo": "Archivo de datos de texto de prueba utilizado por los ejemplos de lectura y escritura de archivos.",
    "8_archivos/entrada": "Archivo de entrada de texto para probar lectura secuencial y manejo de flujos en `8_archivos`.",
    "8_archivos/errores.txt": "Archivo de texto de ejemplo usado para demostrar mensajes y manejo de errores en operaciones con archivos.",
    "8_archivos/lectura": "Archivo de prueba destinado a los ejemplos de lectura de archivos en C.",
    "8_archivos/salida": "Archivo de salida generado como referencia para los ejemplos de escritura en disco.",
    "5_compilacion/expandido.s": "Código ensamblador generado tras la expansión de macros/preprocesamiento para analizar la salida del compilador.",
    "5_compilacion/hola.s": "Código ensamblador x86-64 generado por `gcc -S hola.c`.",
    "5_compilacion/normal.s": "Código ensamblador generado sin optimizaciones (`-O0`) para comparar contra versiones optimizadas.",
    "5_compilacion/optimiza.s": "Código ensamblador generado a partir de `optimiza.c` para observar la eliminación de código muerto.",
    "5_compilacion/optimiza_base.s": "Salida en ensamblador de `optimiza.c` compilado sin flags de optimización (`-O0`).",
    "5_compilacion/optimiza_optimo.s": "Salida en ensamblador de `optimiza.c` compilado con optimizaciones (`-O2` / `-O3`), donde el compilador elimina ramas inalcanzables.",
    "5_compilacion/preproc.s": "Código ensamblador correspondiente al archivo preprocesado `preproc.c`.",
    "5_compilacion/separado.s": "Código ensamblador generado al compilar `separado.c` de forma independiente antes del enlazado.",
}


def extract_leading_comment(text: str, lang: str) -> str:
    """Extrae el primer comentario descriptivo o @description."""
    m_meta = re.search(r"@description:\s*(.+)", text)
    if m_meta:
        return re.sub(r"\s*\*/\s*$", "", m_meta.group(1)).strip()

    if lang in {"c", "c-header"}:
        # Bloque /* ... */ inicial
        m_block = re.match(r"^\s*/\*\*?(.*?)\*/", text, re.DOTALL)
        if m_block:
            lines = [
                re.sub(r"^\s*\*\s?", "", ln).rstrip()
                for ln in m_block.group(1).splitlines()
            ]
            cleaned = "\n".join(
                ln for ln in lines if not ln.strip().startswith("@")
            ).strip()
            if cleaned:
                return cleaned
        # Comentarios // iniciales
        lines = []
        for ln in text.splitlines()[:15]:
            s = ln.strip()
            if s.startswith("//"):
                c = s[2:].strip()
                if c and not c.startswith("@"):
                    lines.append(c)
            elif s == "":
                continue
            else:
                break
        if lines:
            return " ".join(lines)
    elif lang in {"dibu", "makefile"}:
        lines = []
        for ln in text.splitlines()[:10]:
            s = ln.strip()
            if s.startswith("#"):
                lines.append(s[1:].strip())
            elif s == "":
                continue
            else:
                break
        if lines:
            return " ".join(lines)
    elif lang == "plantuml":
        m_title = re.search(r"^\s*title\s+(.+)$", text, re.MULTILINE)
        if m_title:
            return f"Diagrama PlantUML: {m_title.group(1).strip()}"

    return ""


def detect_description_diagram_engines(description: str) -> list[str]:
    """Detecta motores de diagramas usados dentro del texto de una descripción."""
    engines: list[str] = []
    if re.search(r"```(?:dibu|estructura)\b|@dibu\b", description):
        engines.append("dibu")
    if re.search(r"```plantuml\b|@startuml\b", description):
        engines.append("plantuml")
    return engines


def extract_c_metadata(text: str) -> dict[str, list[str]]:
    includes = re.findall(r'^\s*#include\s+([<"][^>"]+[>"])', text, re.MULTILINE)
    # Funciones simples definidas en el archivo
    func_matches = re.findall(
        r"^(?:static\s+|inline\s+)?(?:const\s+)?(?:unsigned\s+|signed\s+)?"
        r"[a-zA-Z_][a-zA-Z0-9_\s\*]*?\s+([a-zA-Z_][a-zA-Z0-9_]*)\s*\([^;{}]*\)\s*\{",
        text,
        re.MULTILINE,
    )
    reserved = {"if", "for", "while", "switch", "return", "sizeof"}
    functions = []
    for fn in func_matches:
        if fn not in reserved and fn not in functions:
            functions.append(fn)
    return {"includes": includes, "functions": functions}


def extract_embedded_diagrams(text: str, lang: str, rel_path: str) -> list[dict[str, str]]:
    """Detecta bloques embebidos de dibu o plantuml dentro de un archivo."""
    diagrams: list[dict[str, str]] = []
    if lang == "dibu":
        diagrams.append({"engine": "dibu", "sourceType": "file", "path": rel_path, "title": Path(rel_path).stem})
        return diagrams
    if lang == "plantuml":
        diagrams.append({"engine": "plantuml", "sourceType": "file", "path": rel_path, "title": Path(rel_path).stem})
        return diagrams

    # Bloques @startuml ... @enduml en comentarios
    for idx, m in enumerate(re.finditer(r"@startuml.*?@enduml", text, re.DOTALL), start=1):
        code = "\n".join(
            re.sub(r"^\s*(?://|\*)\s?", "", ln) for ln in m.group(0).splitlines()
        )
        diagrams.append({
            "engine": "plantuml",
            "sourceType": "inline",
            "title": f"Diagrama PlantUML #{idx}",
            "code": code.strip(),
        })

    # Bloques /* @dibu ... @enddibu */
    for idx, m in enumerate(re.finditer(r"@dibu\b(.*?)@enddibu", text, re.DOTALL), start=1):
        code = "\n".join(
            re.sub(r"^\s*(?://|\*)\s?", "", ln) for ln in m.group(1).splitlines()
        )
        diagrams.append({
            "engine": "dibu",
            "sourceType": "inline",
            "title": f"Diagrama Dibu #{idx}",
            "code": code.strip(),
        })

    return diagrams


def humanize_title(path: Path, text: str) -> str:
    m_title = re.search(r"@title:\s*(.+)", text)
    if m_title:
        return m_title.group(1).strip()
    stem = path.stem if path.suffix else path.name
    return stem.replace("_", " ").replace("-", " ").capitalize()


def build_compile_cmd(path: Path, rel_path: str, lang: str) -> str | None:
    if lang != "c":
        return None
    parent = path.parent
    if (parent / "Makefile").exists() or (parent / "makefile").exists():
        rel_dir = Path(rel_path).parent.as_posix()
        return f"cd {rel_dir} && make"
    out_name = path.stem
    return f"gcc -Wall -Wextra -std=c11 -pedantic {path.name} -o {out_name}"


def main() -> None:
    md_info = parse_ejemplos_md()

    all_files: list[Path] = []
    for dirpath, _, filenames in os.walk(EJEMPLOS_DIR):
        for fname in sorted(filenames):
            fpath = Path(dirpath) / fname
            rel = fpath.relative_to(EJEMPLOS_DIR).as_posix()
            if rel in SKIP_FILES or fname.startswith("."):
                continue
            all_files.append(fpath)

    # Indexar diagramas sidecar (ej: foo.dibu o foo.puml junto a foo.c)
    sidecar_map: dict[str, list[dict[str, str]]] = {}
    for fpath in all_files:
        lang = detect_language(fpath)
        if lang in {"dibu", "plantuml"}:
            rel = fpath.relative_to(EJEMPLOS_DIR).as_posix()
            stem_key = (fpath.parent / fpath.stem).relative_to(EJEMPLOS_DIR).as_posix()
            sidecar_map.setdefault(stem_key, []).append({
                "engine": lang,
                "sourceType": "file",
                "path": rel,
                "title": f"{fpath.name} ({lang})",
            })

    examples = []
    categories_set: set[str] = set()

    for fpath in sorted(all_files, key=lambda p: p.relative_to(EJEMPLOS_DIR).as_posix()):
        rel = fpath.relative_to(EJEMPLOS_DIR).as_posix()
        parts = Path(rel).parts
        category = parts[0] if len(parts) > 1 else "general"
        subfolder = "/".join(parts[1:-1]) if len(parts) > 2 else ""
        categories_set.add(category)

        lang = detect_language(fpath)
        raw_bytes = fpath.read_bytes()
        text = raw_bytes.decode("utf-8", errors="replace")
        lines = len(text.splitlines())
        size_bytes = len(raw_bytes)

        md_entry = md_info.get(rel, {})
        comment_desc = extract_leading_comment(text, lang)
        md_desc = md_entry.get("description", "")
        if md_desc and ("```" in md_desc or not comment_desc):
            description = md_desc
        else:
            description = comment_desc or md_desc or STATIC_DESCRIPTIONS.get(rel, "")
        if not description:
            description = f"Archivo {lang.upper()} en {category}."

        c_meta = extract_c_metadata(text) if lang in {"c", "c-header"} else {"includes": [], "functions": []}
        diagrams = extract_embedded_diagrams(text, lang, rel)

        # Asociar diagramas sidecar si el archivo actual no es un diagrama
        if lang not in {"dibu", "plantuml"}:
            stem_key = (fpath.parent / fpath.stem).relative_to(EJEMPLOS_DIR).as_posix()
            for sc in sidecar_map.get(stem_key, []):
                diagrams.append(sc)

        desc_engines = detect_description_diagram_engines(description)

        tags: list[str] = [category, lang]
        if md_entry.get("section"):
            tags.append(md_entry["section"])
        for d in diagrams:
            if d["engine"] not in tags:
                tags.append(d["engine"])
        for eng in desc_engines:
            if eng not in tags:
                tags.append(eng)
        m_tags = re.search(r"@tags:\s*(.+)", text)
        if m_tags:
            for t in m_tags.group(1).split(","):
                t = t.strip()
                if t and t not in tags:
                    tags.append(t)

        examples.append({
            "id": rel,
            "path": rel,
            "name": fpath.name,
            "title": humanize_title(fpath, text),
            "category": category,
            "categoryTitle": CATEGORY_TITLES.get(category, category),
            "subfolder": subfolder,
            "section": md_entry.get("section", ""),
            "language": lang,
            "extension": fpath.suffix.lstrip(".") or "sin-ext",
            "description": description,
            "lines": lines,
            "sizeBytes": size_bytes,
            "includes": c_meta["includes"],
            "functions": c_meta["functions"],
            "compileCmd": build_compile_cmd(fpath, rel, lang),
            "diagrams": diagrams,
            "tags": tags,
            "hasTodo": "TODO" in text or "TODO" in description,
        })

    categories = [
        {
            "id": cat,
            "title": CATEGORY_TITLES.get(cat, cat),
            "count": sum(1 for e in examples if e["category"] == cat),
        }
        for cat in sorted(categories_set, key=category_sort_key)
    ]

    payload = {
        "generatedAt": datetime.now(timezone.utc).isoformat(),
        "totalExamples": len(examples),
        "categories": categories,
        "examples": examples,
    }

    OUTPUT_PATH.parent.mkdir(parents=True, exist_ok=True)
    OUTPUT_PATH.write_text(json.dumps(payload, ensure_ascii=False, indent=2) + "\n", encoding="utf-8")
    print(f"Metadata generada en {OUTPUT_PATH.relative_to(ROOT)}: {len(examples)} ejemplos, {len(categories)} categorías.")


if __name__ == "__main__":
    main()
