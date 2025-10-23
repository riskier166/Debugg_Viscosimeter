#ifndef __DEFINITIONS_H__
#define __DEFINITIONS_H__

#include <stdio.h>
#include <SimpleADC.h>
#include <SimpleGPIO.h>
#include <SimplePWM.h>
#include <esp_timer.h>
#include <Joystick.h>
#include <esp_task_wdt.h>
#include <HBridge.h>
#include <SimpleUART.h>
#include <SimpleTimer.h>
#include <QuadratureEncoder.h>
#include "esp_task_wdt.h"

// while Timer Stuff
SimpleTimer timer;
bool flag = false;
uint64_t dt_us = 10000; // 10 ms

//Quadrature Encoder Stuff
QuadratureEncoder encoder;
uint8_t EncIN[] = {35, 34}; const float degrees_per_edge = 0.36437;

//Joystick Stuff
Joystick xbox;
const int sw_pin = 33, x_pin = 35, y_pin = 32;

//Stepper Stuff
SimplePWM Step;SimpleGPIO Dir;
const uint8_t step_pin = 26, dir_pin = 25; const uint8_t pwm_channel = 0;
TimerConfig stepper_timer{
    .timer = LEDC_TIMER_0, 
    .frequency = 32000, // 30kHz
    .bit_resolution = LEDC_TIMER_10_BIT, 
    .mode = LEDC_LOW_SPEED_MODE 
};

#endif // __DEFINITIONS_H__