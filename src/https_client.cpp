#include "https_client.h"

#include <cstdlib>
#include <ctime>
#include <string>

#include <strings.h>

#include "board_pins.h"
#include "esp_app_desc.h"
#include "esp_check.h"
#include "esp_crt_bundle.h"
#include "esp_http_client.h"

namespace https {
namespace {

constexpr const char* TAG = "https";

// UPDATE_REPOSITORY comes from config.h, or the example's default without it.
#if __has_include("config.h")
#include "config.h"
#else
#include "config.example.h"
#endif

// Names the device, its firmware and where to find out about it, so a
// server's operators can tell what's calling and who to contact, e.g.
// "esp-ePaper-bin-tracker/v1.5.0 (xiao-esp32c6; +https://github.com/...)".
const std::string& userAgent() {
  static const std::string agent = std::string("esp-ePaper-bin-tracker/") +
                                   esp_app_get_description()->version + " (" + BOARD_NAME +
                                   "; +https://github.com/" + UPDATE_REPOSITORY + ")";
  return agent;
}

// Retry-After is either seconds ("3600") or an HTTP date
// ("Wed, 21 Oct 2026 07:28:00 GMT"). Returns seconds from now, or 0.
int parseRetryAfter(const char* value) {
  char* end = nullptr;
  const long seconds = strtol(value, &end, 10);
  if (end != value && *end == '\0') return seconds > 0 ? (int)seconds : 0;
  struct tm when = {};
  if (strptime(value, "%a, %d %b %Y %H:%M:%S GMT", &when) == nullptr) return 0;
  // The date is UTC, and mktime would read it as local time: count the
  // seconds since 1970 directly (days from civil, after Howard Hinnant).
  const int y = when.tm_year + 1900 - (when.tm_mon < 2);
  const int era = (y >= 0 ? y : y - 399) / 400;
  const int yoe = y - era * 400;
  const int m = when.tm_mon + 1;
  const int doy = (153 * (m + (m > 2 ? -3 : 9)) + 2) / 5 + when.tm_mday - 1;
  const int doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
  const int64_t days = (int64_t)era * 146097 + doe - 719468;
  const time_t at = (time_t)(days * 86400 + when.tm_hour * 3600 + when.tm_min * 60 + when.tm_sec);
  const time_t now = time(nullptr);
  return at > now ? (int)(at - now) : 0;
}

esp_err_t onEvent(esp_http_client_event_t* event) {
  if (event->event_id == HTTP_EVENT_ON_HEADER && event->user_data != nullptr &&
      strcasecmp(event->header_key, "Retry-After") == 0) {
    static_cast<Response*>(event->user_data)->retryAfterS = parseRetryAfter(event->header_value);
  }
  return ESP_OK;
}

constexpr int MAX_REDIRECTS = 5;

}  // namespace

esp_err_t get(const char* url, size_t max_bytes, const ChunkHandler& on_chunk, int timeout_ms,
              Response* response) {
  Response seen;
  esp_http_client_config_t config = {};
  config.url = url;
  config.timeout_ms = timeout_ms;
  config.crt_bundle_attach = esp_crt_bundle_attach;
  config.buffer_size = 4096;  // response headers must fit (GitHub's API sends ~2KB)
  config.buffer_size_tx = 2048;  // and the request, after a redirect to a long CDN address
  config.user_agent = userAgent().c_str();
  config.event_handler = onEvent;
  config.user_data = &seen;

  esp_http_client_handle_t client = esp_http_client_init(&config);
  ESP_RETURN_ON_FALSE(client != nullptr, ESP_FAIL, TAG, "client init failed");

  // Follows redirects, which GitHub uses for release downloads.
  esp_err_t err = ESP_OK;
  for (int redirects = 0;; ++redirects) {
    err = esp_http_client_open(client, 0);
    if (err != ESP_OK) break;
    esp_http_client_fetch_headers(client);
    seen.status = esp_http_client_get_status_code(client);
    const int status = seen.status;
    const bool redirect = status == 301 || status == 302 || status == 303 || status == 307 || status == 308;
    if (!redirect || redirects >= MAX_REDIRECTS) break;
    esp_http_client_flush_response(client, nullptr);
    err = esp_http_client_set_redirection(client);
    esp_http_client_close(client);
    if (err != ESP_OK) break;
  }
  if (err == ESP_OK && seen.status != 200) {
    ESP_LOGW(TAG, "HTTP %d from %s", seen.status, url);
    err = ESP_FAIL;
  }

  char buf[1024];
  size_t total = 0;
  while (err == ESP_OK && total < max_bytes) {
    const int n = esp_http_client_read(client, buf, sizeof(buf));
    if (n < 0) {
      err = ESP_FAIL;
    } else if (n == 0 || !on_chunk(buf, n)) {
      break;  // end of body, or the handler has what it needs
    } else {
      total += n;
    }
  }

  esp_http_client_close(client);
  esp_http_client_cleanup(client);
  if (response) *response = seen;
  return err;
}

}  // namespace https
