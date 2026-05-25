#pragma once

#ifdef __cplusplus
extern "C" {
#endif

/* Initialize NVS, the BLE controller and NimBLE host, register the LED
 * control GATT service and start advertising. */
void ble_server_start(void);

#ifdef __cplusplus
}
#endif
