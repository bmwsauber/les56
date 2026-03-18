#include "main.h"

#define USER_GREEN_LED_PIN (1U << 5U)
#define RED_LED_PIN        (1U << 4U)
#define BLUE_LED_PIN       (1U << 0U)
#define GREEN_LED_PIN      (1U << 1U)

#define SYS_CLOCK_HZ (48000000U)

int main(void) {
    ATOMIC_SET_BIT(RCC->IOPENR, RCC_IOPENR_GPIOAEN); // Enable GPIOA clock

    GPIO_InitParams_t GPIO_InitParams;
    GPIO_InitParams.Port = GPIOA;
    GPIO_InitParams.Pins = RED_LED_PIN | USER_GREEN_LED_PIN | BLUE_LED_PIN | GREEN_LED_PIN;
    GPIO_InitParams.Mode = GPIO_MODE_OUTPUT;
    GPIO_InitParams.Pull = GPIO_PULLDOWN;
    GPIO_InitParams.Speed = GPIO_SPD_VERY_LOW;
    GPIOPort_Init(&GPIO_InitParams);

    SisTick_Init();

    while (1) {
        __WFI(); //Sleep and wait for Interrupt
    }

    return 0;
}

void SisTick_Init(void) {
    SysTick->LOAD = SYS_CLOCK_HZ - 1; // 1 sec (-1 means the counter count to 0 inc)
    SysTick->VAL = 0; // reset counter

    SysTick->CTRL =
            (1 << 2) | // CLKSOURCE = CPU clock
            (1 << 1) | // TICKINT = enable interrupt
            (1 << 0); // ENABLE
}

void GPIOPort_Init(const GPIO_InitParams_t *GPIO) {
    for (uint8_t pin = 0; pin < 16; pin++) {
        if (GPIO->Pins & (1U << pin)) {
            GPIOPin_Init(GPIO, pin);
        }
    }
}

void GPIOPin_Init(const GPIO_InitParams_t *GPIO, const uint8_t pin) {
    const uint32_t bit = pin * 2U;

    ATOMIC_MODIFY_REG(
        GPIO->Port->MODER,
        3U << bit,
        GPIO->Mode << bit
    );

    ATOMIC_MODIFY_REG(
        GPIO->Port->PUPDR,
        3U << bit,
        GPIO->Pull << bit
    );

    ATOMIC_MODIFY_REG(
        GPIO->Port->OSPEEDR,
        3U << bit,
        GPIO->Speed << bit
    );
}


void ToggleLed(void) {
    GPIOA->ODR ^= BLUE_LED_PIN;
}

void SysTick_Handler(void) {
    ToggleLed();
}
