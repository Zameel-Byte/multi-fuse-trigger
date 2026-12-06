
#ifndef USB_DEBUG_H
#define USB_DEBUG_H

#include <stdint.h>

uint8_t USB_DebugPrint(const char *message);

uint8_t USB_DebugPrintStatus(
    uint16_t trigger_us,
    uint16_t mode_us,
    uint8_t trigger_valid,
    uint8_t mode_valid,
    uint8_t trigger_frames,
    uint8_t mode_frames,
    uint32_t trigger_rising,
    uint32_t trigger_falling,
    uint32_t mode_rising,
    uint32_t mode_falling,
    uint8_t safety_state
);

#endif
