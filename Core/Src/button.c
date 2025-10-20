#include "main.h"
#include "FreeRTOS.h"
#include "cmsis_os.h"

extern osThreadId_t buttonThreadHandle;

/**
  * @brief  EXTI line detection callbacks.
  * @param  GPIO_Pin Specifies the pins connected EXTI line
  * @retval None
  */
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
  BaseType_t xHigherPriorityTaskWoken = pdFALSE;
  if(GPIO_Pin == GPIO_PIN_0)
  {
    xTaskNotifyFromISR( buttonThreadHandle, 1, eNoAction, &xHigherPriorityTaskWoken );
  }
}

// Task is being notified from EXTI0 through the GPIO A Pin0 (USER button)
void btnSuspendUntilNotify(void)
{
    xTaskNotifyWait(0x0, 0xffffffff, 0, portMAX_DELAY);
}

void btnBlink(void)
{
    // Blink LED 50ms for 0.5s (10 times)
    for(int i=0; i<10; i++) {
    HAL_GPIO_TogglePin(GPIOD, GPIO_PIN_13);
    vTaskDelay(pdMS_TO_TICKS(50)); // non-blocking sleep
    }
}