// GCOVR_EXCL_START -- ESP-IDF binary header descriptor linked only on target MCU.
#include "configs.h"

#if defined(ESP_PLATFORM) && !defined(PIO_UNIT_TESTING) && defined(PINGEQUA_APP_PROJECT_NAME)

#include <esp_idf_version.h>
#if ESP_IDF_VERSION_MAJOR < 5
  #error "ScoutLiteAppDesc.cpp requires ESP-IDF >= 5.0 (esp_app_desc_t v5 layout)"
#endif
#include <sdkconfig.h>
#include <esp_app_desc.h>

#ifndef PINGEQUA_APP_VERSION
  #define PINGEQUA_APP_VERSION MARAUDER_VERSION
#endif

#ifdef CONFIG_BOOTLOADER_APP_SECURE_VERSION
  #define PINGEQUA_APP_SECURE_VERSION CONFIG_BOOTLOADER_APP_SECURE_VERSION
#else
  #define PINGEQUA_APP_SECURE_VERSION 0u
#endif

#ifndef CONFIG_ESP_EFUSE_BLOCK_REV_MIN_FULL
  #error "CONFIG_ESP_EFUSE_BLOCK_REV_MIN_FULL must be defined by ESP-IDF sdkconfig.h"
#endif

#ifndef CONFIG_ESP_EFUSE_BLOCK_REV_MAX_FULL
  #error "CONFIG_ESP_EFUSE_BLOCK_REV_MAX_FULL must be defined by ESP-IDF sdkconfig.h"
#endif

#ifndef CONFIG_MMU_PAGE_SIZE
  #error "CONFIG_MMU_PAGE_SIZE must be defined by ESP-IDF sdkconfig.h"
#endif

#ifndef IDF_VER
  #error "IDF_VER must be defined by ESP-IDF build flags"
#endif

static_assert(sizeof(esp_app_desc_t) == 256, "esp_app_desc_t must be 256 bytes");
static_assert(sizeof(PINGEQUA_APP_PROJECT_NAME) > 1 && sizeof(PINGEQUA_APP_PROJECT_NAME) <= 32,
              "PINGEQUA_APP_PROJECT_NAME must be 1..31 ASCII chars plus NUL");
static_assert(sizeof(PINGEQUA_APP_VERSION) > 1 && sizeof(PINGEQUA_APP_VERSION) <= 32,
              "PINGEQUA_APP_VERSION must be 1..31 ASCII chars plus NUL");
static_assert(sizeof(IDF_VER) <= 32, "IDF_VER exceeds esp_app_desc_t::idf_ver[32]");
static_assert(CONFIG_MMU_PAGE_SIZE > 0 && (CONFIG_MMU_PAGE_SIZE & (CONFIG_MMU_PAGE_SIZE - 1)) == 0,
              "CONFIG_MMU_PAGE_SIZE must be a power of two");

// Strong C-linkage symbol overriding the weak `esp_app_desc` in libesp_app_format.a.
// Kept in a .cpp translation unit with `extern "C"` so existing CI/local builds passing
// `compiler.cpp.extra_flags=-DMARAUDER_C5` activate it without C++ name mangling.
extern "C" const __attribute__((section(".rodata_desc"), used)) esp_app_desc_t esp_app_desc = {
  .magic_word = ESP_APP_DESC_MAGIC_WORD,
  .secure_version = PINGEQUA_APP_SECURE_VERSION,
  .reserv1 = {0, 0},
  .version = PINGEQUA_APP_VERSION,
  .project_name = PINGEQUA_APP_PROJECT_NAME,
  .time = __TIME__,
  .date = __DATE__,
  .idf_ver = IDF_VER,
  .app_elf_sha256 = {0},
  .min_efuse_blk_rev_full = CONFIG_ESP_EFUSE_BLOCK_REV_MIN_FULL,
  .max_efuse_blk_rev_full = CONFIG_ESP_EFUSE_BLOCK_REV_MAX_FULL,
  .mmu_page_size = (uint8_t)__builtin_ctz((unsigned int)CONFIG_MMU_PAGE_SIZE),
  .reserv3 = {0, 0, 0},
  .reserv2 = {0},
};

#endif
// GCOVR_EXCL_STOP
