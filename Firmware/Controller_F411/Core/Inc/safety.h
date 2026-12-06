
#ifndef SAFETY_H
#define SAFETY_H

#include <stdint.h>

typedef enum
{
    SAFETY_WAIT_RECEIVER = 0,
    SAFETY_VALIDATE_SIGNAL,
    SAFETY_ACTIVE
} Safety_State_t;

void Safety_Init(void);
void Safety_Update(void);
uint8_t Safety_IsActive(void);
Safety_State_t Safety_GetState(void);

#endif
