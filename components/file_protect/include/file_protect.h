#pragma once

#include "esp_err.h"

#ifdef __cplusplus
extern "C" {
#endif

// Odstraní nepoužívané příznaky ochrany EDL uložené staršími verzemi.
esp_err_t file_protect_clear_legacy_entries(void);

#ifdef __cplusplus
}
#endif
