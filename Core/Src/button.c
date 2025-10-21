#include "FreeRTOS.h"
#include "cmsis_os.h"
#include "main.h"
#include "stm32f407xx.h"
#include "stm32f4xx_hal_cortex.h"
#include "stm32f4xx_hal_gpio.h"
#include "timers.h"

extern osThreadId_t buttonThreadHandle;
#define DEBOUNCE_TIME_MS 20
TimerHandle_t debounceTimer;
// pxHigherPriorityTaskWoken;

void DebounceTimerCallback(TimerHandle_t xTimer);
void btnInitDebounceTimer(void);
void btnSuspendUntilNotify(void);
void btnBlink(void);

/**
 * @brief  EXTI line detection callbacks.
 * @param  GPIO_Pin Specifies the pins connected EXTI line
 * @retval None
 */
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin) {
  if (GPIO_Pin == GPIO_PIN_0) {
    HAL_NVIC_DisableIRQ(EXTI15_10_IRQn);
    xTimerStartFromISR(debounceTimer, NULL);
  }
}

void btnInitDebounceTimer(void) {
  debounceTimer = xTimerCreate("btnDebounce", pdMS_TO_TICKS(DEBOUNCE_TIME_MS),
                               pdFALSE, 0, DebounceTimerCallback);
}

void DebounceTimerCallback(TimerHandle_t xTimer) {
    (void)xTimer;
    // Check if the button is still pressed
    GPIO_PinState state = HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_0);
    if (state == GPIO_PIN_RESET) // active low button
    {
        // Valid press detected
        xTaskNotify(buttonThreadHandle, 1, eSetValueWithOverwrite);
    }

    // Re-enable EXTI interrupt
    //__HAL_GPIO_EXTI_CLEAR_IT(GPIO_PIN_0);
    HAL_NVIC_EnableIRQ(EXTI15_10_IRQn);
    }

// Task is being notified from EXTI0 through the GPIO A Pin0 (USER button)
void btnSuspendUntilNotify(void) {
  xTaskNotifyWait(0x0, 0xffffffff, 0, portMAX_DELAY);
}

void btnBlink(void) {
  // Blink LED 50ms for 0.5s (10 times)
  for (int i = 0; i < 10; i++) {
    HAL_GPIO_TogglePin(GPIOD, GPIO_PIN_13);
    vTaskDelay(pdMS_TO_TICKS(50)); // non-blocking sleep
  }
}