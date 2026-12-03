#include "file_protect.h"

#include "nvs.h"

#define FILE_PROTECT_NVS_NAMESPACE "fileprot"

esp_err_t file_protect_clear_legacy_entries(void)
{
    // Do prázdné nebo nové NVS kvůli migraci nic nezapisujeme.
    nvs_iterator_t iterator = NULL;
    esp_err_t ret = nvs_entry_find(NVS_DEFAULT_PART_NAME, FILE_PROTECT_NVS_NAMESPACE,
                                   NVS_TYPE_ANY, &iterator);
    nvs_release_iterator(iterator);

    if (ret == ESP_ERR_NVS_NOT_FOUND) {
        return ESP_OK;
    }
    if (ret != ESP_OK) {
        return ret;
    }

    nvs_handle_t handle;
    ret = nvs_open(FILE_PROTECT_NVS_NAMESPACE, NVS_READWRITE, &handle);
    if (ret != ESP_OK) {
        return ret;
    }

    ret = nvs_erase_all(handle);
    if (ret == ESP_OK) {
        ret = nvs_commit(handle);
    }
    nvs_close(handle);
    return ret;
}
