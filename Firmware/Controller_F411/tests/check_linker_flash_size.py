import re
import sys
from pathlib import Path


EXPECTED_FLASH_BYTES = {
    "CCU6": 256 * 1024,
    "CEU6": 512 * 1024,
}


def main():
    if len(sys.argv) != 3 or sys.argv[1] not in EXPECTED_FLASH_BYTES:
        raise SystemExit("usage: check_linker_flash_size.py CCU6|CEU6 <linker-map>")

    variant = sys.argv[1]
    map_path = Path(sys.argv[2])
    map_text = map_path.read_text(encoding="utf-8", errors="replace")
    match = re.search(
        r"^FLASH\s+0x[0-9a-fA-F]+\s+0x([0-9a-fA-F]+)\s+",
        map_text,
        re.MULTILINE,
    )
    if match is None:
        raise SystemExit("FLASH region not found in linker map: " + str(map_path))

    actual_flash_bytes = int(match.group(1), 16)
    expected_flash_bytes = EXPECTED_FLASH_BYTES[variant]
    if actual_flash_bytes != expected_flash_bytes:
        raise SystemExit(
            "{} linker map has {} bytes of Flash; expected {}".format(
                variant, actual_flash_bytes, expected_flash_bytes
            )
        )

    print("{} linker Flash region: {} bytes".format(variant, actual_flash_bytes))


if __name__ == "__main__":
    main()
