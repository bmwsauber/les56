#ifndef __MAIN_H
#define __MAIN_H
#include <stdint.h>
#include "stm32c0xx.h"

typedef enum {
    GPIO_MODE_INPUT  = 0b00,
    GPIO_MODE_OUTPUT = 0b01,
    GPIO_MODE_AF     = 0b10,
    GPIO_MODE_ANALOG = 0b11
} GPIO_Mode_t;

typedef enum {
    GPIO_OTYPE_PP = 0,
    GPIO_OTYPE_OD = 1
} GPIO_OType_t;

typedef enum {
    GPIO_NOPULL = (0x00000000u), /*!< No Pull-up or Pull-down activation  */
    GPIO_PULLUP = (0x00000001u), /*!< Pull-up activation                  */
    GPIO_PULLDOWN = (0x00000002u), /*!< Pull-down activation              */
} GPIO_Pull_t;

typedef enum {
    GPIO_SPD_VERY_LOW = (0x00000000u),
    GPIO_SPD_LOW = (0x00000001u),
    GPIO_SPD_HIGH_LOW = (0x00000002u),
    GPIO_SPD_VERY_HIGH_LOW = (0x00000003u),
} GPIO_Speed_t;

typedef struct {
    GPIO_TypeDef *Port;
    uint32_t Pins;
    GPIO_Mode_t Mode;
    GPIO_Pull_t Pull;
    GPIO_Speed_t Speed;
} GPIO_InitParams_t;

void SisTick_Init(void);
void ToggleLed(void);
void GPIOPort_Init(const GPIO_InitParams_t *GPIO);
void GPIOPin_Init(const GPIO_InitParams_t *GPIO, uint8_t pin);


#endif /* __MAIN_H */
