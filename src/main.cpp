#include "definitions.h"

static void IRAM_ATTR timerISR(void *arg);

extern "C" void app_main()
{
    esp_task_wdt_deinit();
    timer.setup(timerISR, "MainTimer");
    timer.startPeriodic(dt_us);
    // Step.setup(step_pin, pwm_channel, &stepper_timer);
    // Dir.setup(dir_pin, GPO);
    // xbox.setup(x_pin, y_pin, sw_pin);
    // xbox.calibrate(1000000); // 1 second
    Actuator.setup(Actuator_pin, Actuator_pwm_channels);
    Motor.setup(motor_pin, motor_pwm_channels);
    while (1)
    {
        if (timer.interruptAvailable())
        {
            // DC motor
            measurement = encoder.getSpeed();
            error = reference - measurement;
            u = control.calc(error);
            Motor.setSpeed(u);

            message_length = uart.available();
            if (message_length)
            {
                uart.read(buffer, message_length); // Echo back
                sscanf(buffer, "%f,%f,%f,%f\n", &gains[0], &gains[1], &gains[2], &reference);
            }
            printf("%.2f,%.2f,%.2f,%.2f\n",u, measurement, encoder.getSpeed(), encoder.getAngle());

            // Stepper motor
            // if (xbox.Right())
            //{
            //     Dir.set(1);
            //     Step.setDuty(90.0);
            // }
            // else if (xbox.Left())
            //{
            //     Dir.set(0);
            //     Step.setDuty(90.0);
            // }
            // else
            //{
            //     Step.setDuty(0);
            // }

            // Single stepper
            // Dir.set(1);
            // Step.setDuty(90.0);
        }
    }
}
static void IRAM_ATTR timerISR(void *arg)
{
    timer.setInterrupt();
}