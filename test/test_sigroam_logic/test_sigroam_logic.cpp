#include <unity.h>
#include "sigroam_logic.h"

void setUp(void) {}
void tearDown(void) {}

void test_sigroam_band_classification(void) {
  TEST_ASSERT_EQUAL_INT(0, sigroam_band(-1));
  TEST_ASSERT_EQUAL_INT(0, sigroam_band(0));
  TEST_ASSERT_EQUAL_INT(1, sigroam_band(1));
  TEST_ASSERT_EQUAL_INT(1, sigroam_band(6));
  TEST_ASSERT_EQUAL_INT(1, sigroam_band(14));
  TEST_ASSERT_EQUAL_INT(2, sigroam_band(36));
  TEST_ASSERT_EQUAL_INT(2, sigroam_band(100));
  TEST_ASSERT_EQUAL_INT(2, sigroam_band(165));
}

void test_sigroam_split_kb_validation(void) {
  long kb = -1;

  TEST_ASSERT_TRUE(sigroam_split_kb_ok("0", &kb));
  TEST_ASSERT_EQUAL_INT32(0, kb);

  TEST_ASSERT_TRUE(sigroam_split_kb_ok("4", &kb));
  TEST_ASSERT_EQUAL_INT32(4, kb);

  TEST_ASSERT_TRUE(sigroam_split_kb_ok("1024", &kb));
  TEST_ASSERT_EQUAL_INT32(1024, kb);

  TEST_ASSERT_TRUE(sigroam_split_kb_ok("102400", &kb));
  TEST_ASSERT_EQUAL_INT32(102400, kb);

  TEST_ASSERT_FALSE(sigroam_split_kb_ok(nullptr, &kb));
  TEST_ASSERT_FALSE(sigroam_split_kb_ok("1024", nullptr));
  TEST_ASSERT_FALSE(sigroam_split_kb_ok("", &kb));
  TEST_ASSERT_FALSE(sigroam_split_kb_ok("00", &kb));
  TEST_ASSERT_FALSE(sigroam_split_kb_ok("3", &kb));
  TEST_ASSERT_FALSE(sigroam_split_kb_ok("102401", &kb));
  TEST_ASSERT_FALSE(sigroam_split_kb_ok("12abc", &kb));
  TEST_ASSERT_FALSE(sigroam_split_kb_ok("-5", &kb));
}

void test_sigroam_sd_probe_due_and_wrap(void) {
  TEST_ASSERT_FALSE(sigroam_sd_probe_due(true, 50000u, 10000u));
  TEST_ASSERT_FALSE(sigroam_sd_probe_due(false, 9999u, 10000u));
  TEST_ASSERT_TRUE(sigroam_sd_probe_due(false, 10000u, 10000u));
  TEST_ASSERT_TRUE(sigroam_sd_probe_due(false, 10001u, 10000u));

  // Wrap-around across UINT32_MAX
  TEST_ASSERT_FALSE(sigroam_sd_probe_due(false, 0xFFFFFFF0u, 0x00000010u));
  TEST_ASSERT_TRUE(sigroam_sd_probe_due(false, 0x00000010u, 0xFFFFFFF0u));
}

void test_sigroam_psram_low_water(void) {
  uint32_t seen_min = 0xFFFFFFFFu;

  // IDF returns 0 when SPIRAM boot init is off; fall back to observed free_now
  TEST_ASSERT_EQUAL_UINT32(8333064u, sigroam_psram_low(8333064u, 0u, &seen_min));
  TEST_ASSERT_EQUAL_UINT32(8333064u, seen_min);

  // Lower free_now updates seen_min
  TEST_ASSERT_EQUAL_UINT32(8200000u, sigroam_psram_low(8200000u, 0u, &seen_min));
  TEST_ASSERT_EQUAL_UINT32(8200000u, seen_min);

  // Higher free_now preserves lower seen_min
  TEST_ASSERT_EQUAL_UINT32(8200000u, sigroam_psram_low(8300000u, 8300000u, &seen_min));
  TEST_ASSERT_EQUAL_UINT32(8200000u, seen_min);

  // Non-zero lower idf_min wins
  TEST_ASSERT_EQUAL_UINT32(8100000u, sigroam_psram_low(8300000u, 8100000u, &seen_min));
  TEST_ASSERT_EQUAL_UINT32(8100000u, seen_min);
}

void test_sigroam_format_pqid(void) {
  char buf[96];

  TEST_ASSERT_TRUE(sigroam_format_pqid(buf, sizeof(buf), "pingequa:scout-lite", "v1.21.0"));
  TEST_ASSERT_EQUAL_STRING("PQID project=pingequa:scout-lite version=v1.21.0", buf);

  TEST_ASSERT_TRUE(sigroam_format_pqid(buf, sizeof(buf), nullptr, ""));
  TEST_ASSERT_EQUAL_STRING("PQID project=unknown version=unknown", buf);

  // Bounded at 31 chars even if source lacks NUL terminator within 32 bytes (max 85 bytes incl. NUL)
  char non_terminated[32];
  for (int i = 0; i < 32; i++) non_terminated[i] = 'a';
  TEST_ASSERT_TRUE(sigroam_format_pqid(buf, sizeof(buf), non_terminated, non_terminated));
  TEST_ASSERT_EQUAL_STRING(
    "PQID project=aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa version=aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa", buf);

  // Exact 1-byte boundary: "PQID project=a version=b" is 24 chars -> needs 25 bytes incl. NUL
  char exact24[24];
  char exact25[25];
  TEST_ASSERT_FALSE(sigroam_format_pqid(exact24, sizeof(exact24), "a", "b"));
  TEST_ASSERT_TRUE(sigroam_format_pqid(exact25, sizeof(exact25), "a", "b"));
  TEST_ASSERT_EQUAL_STRING("PQID project=a version=b", exact25);

  // Small output buffer / null / zero size return false cleanly
  char tiny[10];
  TEST_ASSERT_FALSE(sigroam_format_pqid(tiny, sizeof(tiny), "pingequa:scout-lite", "v1.21.0"));
  TEST_ASSERT_FALSE(sigroam_format_pqid(nullptr, sizeof(buf), "a", "b"));
  TEST_ASSERT_FALSE(sigroam_format_pqid(buf, 0, "a", "b"));
}

int main(int argc, char** argv) {
  (void)argc;
  (void)argv;
  UNITY_BEGIN();
  RUN_TEST(test_sigroam_band_classification);
  RUN_TEST(test_sigroam_split_kb_validation);
  RUN_TEST(test_sigroam_sd_probe_due_and_wrap);
  RUN_TEST(test_sigroam_psram_low_water);
  RUN_TEST(test_sigroam_format_pqid);
  return UNITY_END();
}
