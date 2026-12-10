#!/usr/bin/env python3
"""Verify that all PINGEQUA Scout Lite hooks and invariants remain intact after upstream merges."""

from pathlib import Path
import sys

REPO_ROOT = Path(__file__).resolve().parent.parent

REQUIRED_PATTERNS = {
    "esp32_marauder/ScoutLiteConfig.h": [
        "#define HAS_PSRAM",
        'PINGEQUA Scout Lite (Dual-band Wardriver)',
        '#define PINGEQUA_APP_PROJECT_NAME "pingequa:scout-lite"',
        "#define PINGEQUA_APP_VERSION MARAUDER_VERSION",
        '#define FCC_ID "See hardware label"',
    ],
    "esp32_marauder/ScoutLiteAppDesc.cpp": [
        'extern "C"',
        'section(".rodata_desc")',
        "esp_app_desc_t esp_app_desc",
        "ESP_APP_DESC_MAGIC_WORD",
        "PINGEQUA_APP_PROJECT_NAME",
        "PINGEQUA_APP_VERSION",
        "CONFIG_ESP_EFUSE_BLOCK_REV_MIN_FULL",
        "CONFIG_ESP_EFUSE_BLOCK_REV_MAX_FULL",
        "CONFIG_MMU_PAGE_SIZE",
    ],
    "esp32_marauder/configs.h": [
        '#include "ScoutLiteConfig.h"',
    ],
    "esp32_marauder/esp32_marauder.ino": [
        '#include "SigRoam.h"',
        "ESP.getPsramSize()",
        "sigroamNoteSdBoot()",
        "sigroamLoadPersisted()",
    ],
    "esp32_marauder/CommandLine.cpp": [
        '#include "SigRoam.h"',
        "sigroamPrintBootBanner()",
        "if (cmd_args.get(0) == SIGROAM_CMD)",
        "sigroamRunCommand(cmd_args);",
        "if (cmd_args.get(0).equalsIgnoreCase(PQID_CMD))",
        "sigroamPrintPqid();",
        "uploadWardriveLogs(upload_dest)",
        "gps_obj.main(); // SCOUT-LITE",
    ],
    "esp32_marauder/WiFiScan.cpp": [
        '#include "SigRoam.h"',
        "sigroamOnStartScan(scan_mode);",
        "SIGROAM_HARDWARE_DISPLAY",
        "sigroamNoteWifiChannel(",
        "settings_obj.isSsidIgnored(ssid)",
        "sigroamArmWardriveRotate(this->header_line);",
        "WiFiScan::uploadWardriveLogs(",
        "uploadReadHttp(",
    ],
    "esp32_marauder/Buffer.cpp": [
        '#include "SigRoam.h"',
        "Buffer::setRotate(",
        "sigroamNoteSdDrop()",
        "rotate_bytes > 0 && rotate_name && written >= rotate_bytes",
    ],
    "esp32_marauder/GpsInterface.cpp": [
        "this->gps_enabled = true;",
        "this->gga_count++",
        "this->gga_fix_count++",
    ],
    "esp32_marauder/SDInterface.cpp": [
        "bool SDInterface::pollIdle()",
    ],
    "esp32_marauder/settings.cpp": [
        "IGNORE_SSIDS_KEY_NAME",
        "WARDRIVE_SPLIT_KEY_NAME",
        "Settings::addIgnoreSsid(",
        "Settings::saveWardriveSplitKb(",
        "ensureCensorSetting(",
    ],
    "esp32_marauder/SigRoam.cpp": [
        "void sigroamRunCommand(",
        "void sigroamPrintPqid(",
        "esp_app_get_description()",
        "void printSigRoamStatus()",
        "void printSigRoamMem()",
        "bool collectWardriveLogs()",
    ],
}

FORBIDDEN_MARKERS = [
    "<<<<<<< ",
    "=======\n",
    ">>>>>>> ",
]


def main() -> int:
    failures: list[str] = []

    for rel_path, patterns in REQUIRED_PATTERNS.items():
        path = REPO_ROOT / rel_path
        if not path.is_file():
            failures.append(f"MISSING FILE: {rel_path}")
            continue
        text = path.read_text(encoding="utf-8", errors="replace")
        for marker in FORBIDDEN_MARKERS:
            if marker in text:
                failures.append(f"UNRESOLVED MERGE MARKER in {rel_path}: {marker.strip()}")
        for pat in patterns:
            if pat not in text:
                failures.append(f"MISSING HOOK in {rel_path}: {pat}")

    if failures:
        print("Scout Lite hook verification FAILED:", file=sys.stderr)
        for item in failures:
            print(f"  - {item}", file=sys.stderr)
        return 1

    total = sum(len(v) for v in REQUIRED_PATTERNS.values())
    print(f"Scout Lite hook verification PASSED ({total} invariants across {len(REQUIRED_PATTERNS)} files).")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
