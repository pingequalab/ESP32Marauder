#pragma once

// SCOUT-LITE Board Overlay
// Centralizes PINGEQUA Scout Lite compile-time overrides so upstream configs.h
// only needs a single #include line at the end of the file.

#ifdef MARAUDER_C5
  // Scout Lite uses ESP32-C5-WROOM-1U-N8R8 with 8 MB on-package PSRAM.
  #ifndef HAS_PSRAM
    #define HAS_PSRAM
  #endif

  // User-facing hardware identification (keeps HARDWARE_NAME intact for SD OTA).
  #undef SIGROAM_HARDWARE_DISPLAY
  #define SIGROAM_HARDWARE_DISPLAY "PINGEQUA Scout Lite (Dual-band Wardriver)"

  // Third-party carrier hardware: display "See hardware label" rather than
  // claiming JustCallMeKoko end-product/module FCC grant.
  #ifdef FCC_ID
    #undef FCC_ID
  #endif
  #define FCC_ID "See hardware label"
#endif
