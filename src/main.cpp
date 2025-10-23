#include "definitions.h"

static void IRAM_ATTR timerISR(void *arg);

extern "C" void app_main()
{
    esp_task_wdt_deinit();
    motorDriver.setup(step_pins, pwm_channels);
    timer.setup(timerISR, "MainTimer");
    timer.startPeriodic(dt_us);
    encoder.setup(EncIN, degrees_per_edge);
    while (1)
    {
        if (timer.interruptAvailable())
        {
            motorDriver.setSpeed(duty);
            message_length = uart.available();
            if (message_length)
        {
            uart.read(buffer, message_length); // Echo back
            sscanf(buffer, "%f\n", &duty);
        }
        printf("%.2f\n", encoder.getSpeed());
        }
    }
}
static void IRAM_ATTR timerISR(void *arg)
{
    timer.setInterrupt();
}