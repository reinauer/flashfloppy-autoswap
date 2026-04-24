#!/usr/bin/env python3

from pathlib import Path
import sys


def main():
    path = Path(sys.argv[1])
    text = path.read_text(encoding="latin-1")

    start_marker = "(procedure MOUNTADF adf_image\n"
    end_marker = "\n\n;===\n; unmount ADF image"

    start = text.index(start_marker)
    end = text.index(end_marker, start)
    procedure = text[start:end]

    probe = '(exists (cat adf_image ":"))'
    if probe in procedure:
        return

    if not procedure.endswith("\n))"):
        raise SystemExit("unexpected MOUNTADF procedure ending")

    procedure = procedure[:-3] + (
        "\n\t("
        "\n\t\t; In floppy-image mode, force a volume probe before askdisk."
        "\n\t\t; The autoswap Lock() hook sees this and selects the matching ADF."
        f"\n\t\t{probe}"
        "\n\t)"
        "\n))"
    )

    path.write_text(text[:start] + procedure + text[end:], encoding="latin-1")


if __name__ == "__main__":
    main()
