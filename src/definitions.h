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
uint64_t dt_us = 10000; // 10 ms = 10000 us

HBridge motorDriver;
uint8_t step_pins[2] = {25, 26}; uint8_t pwm_channels[2] = {0, 1};
float duty = 0.0f;

//UART Stuff
SimpleUART uart(115200); //UART class
char buffer[30];int message_length;

//Quadrature Encoder Stuff
QuadratureEncoder encoder;
uint8_t EncIN[] = {35, 34}; const float degrees_per_edge = 0.36437;





#endif // __DEFINITIONS_H__