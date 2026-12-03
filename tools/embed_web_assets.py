#!/usr/bin/env python3
"""Erzeugt src/web_assets.h aus favicon.ico und logo-dark.jpg (PROGMEM)."""
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT / "src" / "web_assets.h"
FILES = [
    ("favicon.ico", "WEB_FAVICON"),
    ("logo-dark.jpg", "WEB_LOGO_JPG"),
]


def main() -> None:
    lines = [
        "#pragma once",
        "",
        "#include <Arduino.h>",
        "#include <stddef.h>",
        "#include <stdint.h>",
        "",
        "// Eingebettete Web-Assets (PROGMEM) — kein SPIFFS/LittleFS noetig",
        "// Regenerieren: python tools/embed_web_assets.py",
        "",
    ]
    for fname, arr in FILES:
        data = (ROOT / fname).read_bytes()
        lines.append(f"static const size_t {arr}_LEN = {len(data)};")
        lines.append(f"static const uint8_t {arr}[] PROGMEM = {{")
        for i in range(0, len(data), 16):
            chunk = data[i : i + 16]
            hexes = ", ".join(f"0x{b:02X}" for b in chunk)
            comma = "," if i + 16 < len(data) else ""
            lines.append(f"  {hexes}{comma}")
        lines.append("};")
        lines.append("")
        print(f"{fname}: {len(data)} bytes -> {arr}")
    OUT.write_text("\n".join(lines) + "\n", encoding="utf-8")
    print(f"Wrote {OUT} ({OUT.stat().st_size} bytes)")


if __name__ == "__main__":
    main()
