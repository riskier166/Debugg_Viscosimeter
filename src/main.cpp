#include "definitions.h"

static void IRAM_ATTR timerISR(void *arg);

extern "C" void app_main()
{
    esp_task_wdt_deinit();
    timer.setup(timerISR, "MainTimer");
    timer.startPeriodic(dt_us);
    Step.setup(step_pin, pwm_channel, &stepper_timer); 
    Dir.setup(dir_pin, GPO);
    xbox.setup(x_pin, y_pin, sw_pin);
    xbox.calibrate(1000000); // 1 second
    while (1)
    {
        if (timer.interruptAvailable())
        {
            if (xbox.Right())
            {
                Dir.set(1);
                Step.setDuty(90.0);
            }
            else if (xbox.Left())
            {
                Dir.set(0);
                Step.setDuty(90.0);
            }
            else
            {
                Step.setDuty(0);
            }
        }
    }
}
static void IRAM_ATTR timerISR(void *arg)
{
    timer.setInterrupt();
}