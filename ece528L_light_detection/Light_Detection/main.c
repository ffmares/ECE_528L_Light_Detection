/**
 * @file main.c
 *
 * @brief Main source code for the Light_Detection (I2C) program.
 *
 * This file contains the main entry point for the Light_Detection (I2C) program.
 *
 * It establishes communication with the following peripheral using I2C to demonstrate light detection:
 *  - OPT3001 Ambient Light Sensor (TI BP-BASSENSORSMKII BoosterPack)
 *
 * The following Timer_A modules are used in this lab:
 *  - Timer_A0: Used to generate PWM signals that will be used to drive the DC motors
 *  - Timer_A1: Used to generate periodic interrupts at a specified rate (1 kHz)
 *
 * @authors: Feranmi F., Brendan T.
 */

#include <stdint.h>
#include <stdio.h>
#include <math.h>
#include "msp.h"
#include "inc/Clock.h"
#include "inc/CortexM.h"
#include "inc/GPIO.h"
#include "inc/EUSCI_A0_UART.h"
#include "inc/Motor.h"
#include "inc/Timer_A1_Interrupt.h"
#include "inc/OPT3001.h"

#define DEBUG_ACTIVE 1
#define LUX_THRESHOLD 100
// Calibrate these thresholds using the actual room and flashlight readings.
#define LUX_UPPER_LIMIT 500
#define MAX_DUTY_CYCLE ((TIMER_A0_PERIOD_CONSTANT * 70U) / 100U)

// LUX_THRESHOLD
// LUX_UPPER_LIMIT
OPT3001_Result Light;
// Shared with Timer A1: publish the double atomically in Sample_Light_Sensor.
static volatile double lux = 0;
static volatile uint32_t controller_ticks = 0;
static uint16_t Duty_Cycle_Left = 0;
static uint16_t Duty_Cycle_Right = 0;

/**
 * @brief Sample the OPT3001 and calculate lux = 0.01 * 2^Exponent * Result.
 * Publish the result with interrupts briefly masked to prevent a torn double.
 * @param None
 * @return None
 */
void Sample_Light_Sensor(void);

/**
 * @brief Stop at or below LUX_THRESHOLD; increase forward PWM linearly above it.
 * Reach 70% at LUX_UPPER_LIMIT and clamp brighter readings to that same limit.
 * Both wheels receive equal duty. Thresholds must be checked on the actual robot.
 * @param None
 * @return None
 */
void Controller_1(void);

/**
 * @brief Run the light-based motor controller at the Timer A1 rate of 1 kHz.
 * @param None
 * @return None
 */
void Timer_A1_Periodic_Task(void);

/** @brief Initialize the lab peripherals, then sample and print every 100 ms delay. */
int main(void)
{
    Clock_Init48MHz();
    DisableInterrupts();
    LED1_Init();
    LED2_Init();
    Chassis_Board_LEDs_Init();
    EUSCI_A0_UART_Init_Printf();
    Timer_A1_Interrupt_Init(&Timer_A1_Periodic_Task, TIMER_A1_INT_CCR0_VALUE);
    Motor_Init();
    EUSCI_B1_I2C_Init();

    // Procedure step 21: oscilloscope trigger spans sensor initialization.
    P8->OUT |= 0x01;
    OPT3001_Init();
    P8->OUT &= ~0x01;
    EnableInterrupts();
#if DEBUG_ACTIVE
    printf("\n");
#endif

    while (1)
    {
        Sample_Light_Sensor();
//#if DEBUG_ACTIVE
//        void Controller_1(void);
//        printf("\nLight Sensor Exponent: %d\n", (int)Light.Exponent);
//        printf("Light Sensor Mantissa: %d\n", (int)Light.Result);
//        printf("Light Sensor Lux: %f\n", lux);
//        // Snapshot related registers together; never print from the timer ISR.
//        {
//            uint32_t interrupt_state = __get_PRIMASK();
//            uint32_t ticks;
//            uint16_t left_pwm, right_pwm, period;
//            uint8_t enables;
//            DisableInterrupts();
//            ticks = controller_ticks;
//            left_pwm = TIMER_A0->CCR[4];
//            right_pwm = TIMER_A0->CCR[3];
//            period = TIMER_A0->CCR[0];
//            enables = P3->OUT & 0xC0;
//            __set_PRIMASK(interrupt_state);
//            printf("Motor: ticks=%lu PWM L=%u R=%u period=%u enable=0x%02X\n\n",
//                   (unsigned long)ticks, (unsigned int)left_pwm,
//                   (unsigned int)right_pwm, (unsigned int)period,
//                   (unsigned int)enables);
//        }
//#endif
        // Keep the procedure's sampling delay even with debug printing disabled.
        Clock_Delay1ms(100);
    }
}

void Controller_1(void)
{
    double measured_lux = lux;
    double scaled_duty;

    // Also stop if thresholds are misconfigured or the reading is not positive.
    if (!(measured_lux > LUX_THRESHOLD) || LUX_UPPER_LIMIT <= LUX_THRESHOLD)
    {
        Duty_Cycle_Left = 0;
        Duty_Cycle_Right = 0;
        Motor_Stop();
        return;
    }

    if (measured_lux >= LUX_UPPER_LIMIT)
    {
        Duty_Cycle_Left = MAX_DUTY_CYCLE;
    }
    else
    {
        scaled_duty = (measured_lux - LUX_THRESHOLD) * MAX_DUTY_CYCLE
                      / (LUX_UPPER_LIMIT - LUX_THRESHOLD);
        Duty_Cycle_Left = (uint16_t)scaled_duty;
    }
    Duty_Cycle_Right = Duty_Cycle_Left;
    Motor_Forward(Duty_Cycle_Left, Duty_Cycle_Right);
}

void Timer_A1_Periodic_Task(void)
{
    controller_ticks++;
    Controller_1();
}

void Sample_Light_Sensor(void)
{
    double measured_lux;
    uint32_t interrupt_state;
    Light = OPT3001_Read_Light();
    measured_lux = 0.01 * pow(2, Light.Exponent) * Light.Result;
    interrupt_state = __get_PRIMASK();
    DisableInterrupts();
    lux = measured_lux;
    __set_PRIMASK(interrupt_state);
}
