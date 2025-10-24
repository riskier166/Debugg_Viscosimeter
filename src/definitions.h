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
#include <PID.h>

// while Timer Stuff
SimpleTimer timer;
bool flag = false;
uint64_t dt_us = 10000; // 10 ms

//Joystick Stuff
Joystick xbox;
const int sw_pin = 33, x_pin = 35, y_pin = 32;

//Stepper Stuff
SimplePWM Step;SimpleGPIO Dir;
const uint8_t step_pin = 26, dir_pin = 25; const uint8_t pwm_channel = 0;
TimerConfig stepper_timer{
    .timer = LEDC_TIMER_0, 
    .frequency = 30000, // 30kHz
    .bit_resolution = LEDC_TIMER_10_BIT, 
    .mode = LEDC_LOW_SPEED_MODE 
};


//Linear Actuator Stuff
HBridge Actuator;
uint8_t Actuator_pin[2] = {16, 17}, Actuator_pwm_channels[2] = {0, 1};

//DC Motor Stuff
HBridge Motor;
uint8_t motor_pin[2] = {32, 33}, motor_pwm_channels[2] = {2, 3};

//UART Stuff
SimpleUART uart(115200); //UART class
char buffer[30];int message_length;
int duty1;
int duty2;

//PID stuff
PID control;
float gains[3];
float reference;
int mode;
float measurement;float error; float u;

//Quadrature Encoder Stuff
QuadratureEncoder encoder;
uint8_t EncIN[] = {14, 12}; const float degrees_per_edge = 0.36437;

#endif // __DEFINITIONS_H__