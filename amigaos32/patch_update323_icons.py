#!/usr/bin/env python3

from pathlib import Path
import sys


OLD_TOOL = b"\x00\x00\x00\x0b/Installer\x00\x00\x00"
NEW_TOOL_TEXT = b"Update3.2.3:Installer"
NEW_TOOL = (
    len(NEW_TOOL_TEXT + b"\x00").to_bytes(4, "big")
    + NEW_TOOL_TEXT
    + b"\x00"
    + b"\x00" * ((4 - ((len(NEW_TOOL_TEXT) + 1) & 3)) & 3)
)


def patch_icon(path):
    data = path.read_bytes()
    if OLD_TOOL not in data:
        return False

    path.write_bytes(data.replace(OLD_TOOL, NEW_TOOL, 1))
    return True


def patch_mountadf(path):
    text = path.read_text(encoding="latin-1")

    start_marker = "(procedure MOUNTADF adf_image\n"
    end_marker = "\n\n;===\n; unmount ADF image"

    start = text.index(start_marker)
    end = text.index(end_marker, start)
    procedure = text[start:end]

    probe = '(exists (cat adf_image ":"))'
    if probe in procedure:
        return False

    if not procedure.endswith("\n))"):
        raise SystemExit(f"unexpected MOUNTADF procedure ending in {path}")

    procedure = procedure[:-3] + (
        "\n\t("
        "\n\t\t; In floppy-image mode, force a volume probe before askdisk."
        "\n\t\t; The autoswap Lock() hook sees this and selects the matching ADF."
        f"\n\t\t{probe}"
        "\n\t)"
        "\n))"
    )

    path.write_text(text[:start] + procedure + text[end:], encoding="latin-1")
    return True


def main():
    root = Path(sys.argv[1])
    patched = []

    for path in root.rglob("*.info"):
        if patch_icon(path):
            patched.append(path)

    for path in (root / "Install" / "Install", root / "IconUpdate" / "Install"):
        if patch_mountadf(path):
            patched.append(path)

    if not patched:
        raise SystemExit("no updater files patched")

    for path in patched:
        print(f"patched {path}")


if __name__ == "__main__":
    main()
