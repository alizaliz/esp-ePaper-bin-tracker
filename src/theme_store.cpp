#include "theme_store.h"

#include <cstring>
#include <string>

#include "esp_log.h"
#include "esp_partition.h"
#include "psa/crypto.h"
#include "sdkconfig.h"

#include "https_client.h"
#include "ota_updater.h"
#include "theme_packs.h"
#include "ui/theme.h"
#include "ui/theme_pack.h"

// UPDATE_REPOSITORY comes from config.h, or the example's default without it.
#if __has_include("config.h")
#include "config.h"
#else
#include "config.example.h"
#endif

namespace theme_store {
namespace {

constexpr const char* TAG = "themes";
constexpr const char* LABEL = "themes";
constexpr auto SUBTYPE = static_cast<esp_partition_subtype_t>(0x40);

// Where partitions*.csv put the store. Keep them in step.
#if CONFIG_BIN_TRACKER_BOARD_XIAO_C6
constexpr size_t OFFSET = 0x3D2000, SIZE = 0x2E000;  // the rest of the 4MB flash
#else
constexpr size_t OFFSET = 0x820000, SIZE = 0x100000;
#endif

const esp_partition_t* partition = nullptr;
esp_partition_mmap_handle_t map_handle;
bool mapped = false;
int stored = -1;  // catalogue index of the theme in the store, once checked

bool hashMatches(const uint8_t* data, size_t size, const uint8_t* expected) {
  uint8_t digest[32];
  size_t length = 0;
  return psa_hash_compute(PSA_ALG_SHA_256, data, size, digest, sizeof(digest), &length) == PSA_SUCCESS &&
         length == sizeof(digest) && memcmp(digest, expected, sizeof(digest)) == 0;
}

void unmap() {
  if (stored >= 0) themes::forget(stored);
  stored = -1;
  if (mapped) esp_partition_munmap(map_handle);
  mapped = false;
}

// Maps the store into memory and hands its theme to themes::, if it's one
// this firmware lists and matches exactly. The theme is drawn straight from
// the mapping, so it stays mapped.
void open() {
  unmap();
  const void* data = nullptr;
  esp_err_t err = esp_partition_mmap(partition, 0, partition->size, ESP_PARTITION_MMAP_DATA, &data, &map_handle);
  if (err != ESP_OK) {
    ESP_LOGW(TAG, "can't map the theme store: %s", esp_err_to_name(err));
    return;
  }
  mapped = true;
  const auto* bytes = static_cast<const uint8_t*>(data);
  theme_pack::Info info;
  if (!theme_pack::readInfo(bytes, partition->size, info)) {
    ESP_LOGI(TAG, "no theme downloaded");
    return;
  }
  const int index = themes::find(info.key);
  if (index < 0 || themes::isBuiltIn(index)) return;
  const theme_catalog_entry_t& entry = theme_catalog[index];
  if (entry.size > partition->size || !hashMatches(bytes, entry.size, entry.sha256)) {
    ESP_LOGI(TAG, "the downloaded %s theme isn't this firmware's", entry.key);
    return;
  }
  themes::provide(index, bytes, entry.size);
  stored = index;
  ESP_LOGI(TAG, "using the downloaded %s theme", entry.key);
}

// The pack's address in this firmware's release. Development builds use
// the latest release's, which only match if the theme hasn't changed since.
std::string url(const char* key) {
#ifdef THEME_DOWNLOAD_URL
  return std::string(THEME_DOWNLOAD_URL) + key + ".theme";  // for testing, see config.example.h
#endif
  std::string release = std::string("https://github.com/") + UPDATE_REPOSITORY + "/releases/";
  release += ota::isRelease() ? std::string("download/") + ota::currentVersion() : std::string("latest/download");
  return release + "/" + key + ".theme";
}

}  // namespace

esp_err_t init() {
  psa_crypto_init();  // for SHA-256; does nothing if TLS already started it
  partition = esp_partition_find_first(ESP_PARTITION_TYPE_DATA, SUBTYPE, LABEL);
  if (partition == nullptr) {
    const esp_err_t err =
        esp_partition_register_external(nullptr, OFFSET, SIZE, LABEL, ESP_PARTITION_TYPE_DATA, SUBTYPE, &partition);
    if (err != ESP_OK) {
      ESP_LOGW(TAG, "no room for downloaded themes: %s", esp_err_to_name(err));
      partition = nullptr;
      return err;
    }
  }
  open();
  return ESP_OK;
}

esp_err_t ensure(const char* key) {
  const int index = themes::find(key);
  if (index < 0 || themes::isAvailable(index)) return ESP_OK;
  if (partition == nullptr) return ESP_ERR_NOT_SUPPORTED;
  const theme_catalog_entry_t& entry = theme_catalog[index];
  if (entry.size > partition->size) {
    ESP_LOGW(TAG, "the %s theme (%u bytes) doesn't fit", entry.key, static_cast<unsigned>(entry.size));
    return ESP_ERR_INVALID_SIZE;
  }

  // The stored theme isn't the one wanted, so it's replaced.
  unmap();
  const size_t sector = partition->erase_size;
  esp_err_t err = esp_partition_erase_range(partition, 0, (entry.size + sector - 1) / sector * sector);
  if (err != ESP_OK) {
    ESP_LOGW(TAG, "can't erase the theme store: %s", esp_err_to_name(err));
    return err;
  }

  const std::string address = url(key);
  ESP_LOGI(TAG, "downloading %s", address.c_str());
  psa_hash_operation_t sha = PSA_HASH_OPERATION_INIT;
  if (psa_hash_setup(&sha, PSA_ALG_SHA_256) != PSA_SUCCESS) return ESP_FAIL;
  size_t written = 0;
  esp_err_t write_err = ESP_OK;
  err = https::get(
      address.c_str(), entry.size + 1,
      [&](const char* data, size_t len) {
        if (written + len > entry.size) {
          write_err = ESP_ERR_INVALID_SIZE;
          return false;
        }
        write_err = esp_partition_write(partition, written, data, len);
        if (write_err != ESP_OK) return false;
        psa_hash_update(&sha, reinterpret_cast<const uint8_t*>(data), len);
        written += len;
        return true;
      },
      20000);
  uint8_t digest[32];
  size_t digest_length = 0;
  const bool hashed = psa_hash_finish(&sha, digest, sizeof(digest), &digest_length) == PSA_SUCCESS;
  psa_hash_abort(&sha);

  if (err == ESP_OK) err = write_err;
  if (err == ESP_OK && (!hashed || written != entry.size || memcmp(digest, entry.sha256, sizeof(digest)) != 0)) {
    ESP_LOGW(TAG, "the downloaded %s theme doesn't match this firmware's", entry.key);
    err = ESP_ERR_INVALID_CRC;
  }
  if (err != ESP_OK) {
    ESP_LOGW(TAG, "couldn't download the %s theme: %s", entry.key, esp_err_to_name(err));
    return err;
  }
  // Check it again as stored, and start drawing from it.
  open();
  return stored == index ? ESP_OK : ESP_FAIL;
}

}  // namespace theme_store
