#include "sigroam_logic.h"

#include <stdio.h>
#include <string.h>

static int g_fail = 0;

static void check(bool ok, const char* what) {
  if (ok)
    return;
  fprintf(stderr, "FAIL %s\n", what);
  g_fail++;
}

int main() {
  check(sigroam_band(0) == 0, "ch 0");
  check(sigroam_band(-1) == 0, "ch -1");
  check(sigroam_band(1) == 1, "ch 1");
  check(sigroam_band(14) == 1, "ch 14");
  check(sigroam_band(15) == 2, "ch 15");
  check(sigroam_band(36) == 2, "ch 36");
  check(sigroam_band(165) == 2, "ch 165");

  long kb = -1;
  check(!sigroam_split_kb_ok(0, &kb), "null arg");
  check(!sigroam_split_kb_ok("0", 0), "null out");
  check(!sigroam_split_kb_ok("", &kb), "empty");
  check(sigroam_split_kb_ok("0", &kb) && kb == 0, "off");
  check(!sigroam_split_kb_ok("00", &kb), "00");
  check(!sigroam_split_kb_ok("3", &kb), "3");
  check(sigroam_split_kb_ok("4", &kb) && kb == 4, "4");
  check(sigroam_split_kb_ok("1024", &kb) && kb == 1024, "1024");
  check(sigroam_split_kb_ok("01024", &kb) && kb == 1024, "01024");
  check(sigroam_split_kb_ok("102400", &kb) && kb == 102400, "max");
  check(!sigroam_split_kb_ok("102401", &kb), "over");
  check(!sigroam_split_kb_ok("12abc", &kb), "trail");
  check(!sigroam_split_kb_ok("0x10", &kb), "hex");

  check(!sigroam_sd_probe_due(true, 100, 0), "scanning");
  check(!sigroam_sd_probe_due(false, 5, 100), "early");
  check(sigroam_sd_probe_due(false, 100, 100), "exact");
  check(sigroam_sd_probe_due(false, 10, 0xFFFFFFF0u), "wrap due");

  uint32_t seen = 0xFFFFFFFFu;
  check(sigroam_psram_low(8333064, 0, &seen) == 8333064 && seen == 8333064, "psram idf 0");
  check(sigroam_psram_low(8000000, 0, &seen) == 8000000 && seen == 8000000, "psram drop");
  check(sigroam_psram_low(8200000, 0, &seen) == 8000000 && seen == 8000000, "psram hold");
  check(sigroam_psram_low(8200000, 7000000, &seen) == 7000000 && seen == 7000000, "psram idf lower");
  seen = 0xFFFFFFFFu;
  check(sigroam_psram_low(100, 50, &seen) == 50 && seen == 50, "psram idf first");
  check(sigroam_psram_low(0, 0, &seen) == 0 && seen == 0, "psram real zero");

  char pqid_buf[96];
  check(sigroam_format_pqid(pqid_buf, sizeof(pqid_buf), "pingequa:scout-lite", "v1.21.0") &&
        strcmp(pqid_buf, "PQID project=pingequa:scout-lite version=v1.21.0") == 0,
        "pqid standard");
  check(sigroam_format_pqid(pqid_buf, sizeof(pqid_buf), 0, "") &&
        strcmp(pqid_buf, "PQID project=unknown version=unknown") == 0,
        "pqid fallback");
  char non_term[32];
  memset(non_term, 'x', sizeof(non_term));
  check(sigroam_format_pqid(pqid_buf, sizeof(pqid_buf), non_term, non_term) &&
        strcmp(pqid_buf, "PQID project=xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx version=xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx") == 0,
        "pqid 31-char cap max 85B");
  char exact24[24];
  char exact25[25];
  check(!sigroam_format_pqid(exact24, sizeof(exact24), "a", "b"), "pqid exact24 trunc");
  check(sigroam_format_pqid(exact25, sizeof(exact25), "a", "b") &&
        strcmp(exact25, "PQID project=a version=b") == 0, "pqid exact25 fit");
  char tiny[8];
  check(!sigroam_format_pqid(tiny, sizeof(tiny), "pingequa:scout-lite", "v1.21.0"),
        "pqid small buf");
  check(!sigroam_format_pqid(0, sizeof(pqid_buf), "a", "b"), "pqid null out");
  check(!sigroam_format_pqid(pqid_buf, 0, "a", "b"), "pqid zero size");

  if (g_fail) {
    fprintf(stderr, "%d failed\n", g_fail);
    return 1;
  }
  puts("ALL TESTS PASSED");
  return 0;
}
