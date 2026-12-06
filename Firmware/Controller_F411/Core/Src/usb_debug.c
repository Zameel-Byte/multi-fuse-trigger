
#include "usb_debug.h"
#include "usbd_cdc_if.h"

#include <string.h>
#include <stdio.h>
#include <stddef.h>

#define USB_DEBUG_BUFFER_SIZE 160U

/* Static buffer: remains valid while USB transfer is in progress */
static char tx_buffer[USB_DEBUG_BUFFER_SIZE];

uint8_t USB_DebugPrint(const char *message)
{
    if (message == NULL)
        return 1U;

    uint16_t length = (uint16_t)strlen(message);

    return CDC_Transmit_FS((uint8_t *)message, length);
}

uint8_t USB_DebugPrintStatus(
    uint16_t trigger_us,
    uint16_t mode_us,
    uint8_t trigger_valid,
    uint8_t mode_valid,
    uint8_t trigger_frames,
    uint8_t mode_frames,
    uint8_t safety_state)
{
    int length = snprintf(
        tx_buffer,
        sizeof(tx_buffer),
        "TRI:%u us V:%u F:%u | MOD:%u us V:%u F:%u | SAFETY:%u\r\n",
        trigger_us,
        trigger_valid,
        trigger_frames,
        mode_us,
        mode_valid,
        mode_frames,
        safety_state
    );

    if (length <= 0 || length >= (int)sizeof(tx_buffer))
        return 1U;

    return CDC_Transmit_FS(
        (uint8_t *)tx_buffer,
        (uint16_t)length
    );
}
