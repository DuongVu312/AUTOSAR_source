/**********************************************************
 * @file    Port_cfg.c
 * @brief   Port Driver Configuration Source File
 * @details Contains the concrete initialization values for each
 *          GPIO pin configured by the Port Driver as per AUTOSAR
 *          standard, targeting STM32F103.
 *
 * @version 1.0
 * @date    2024-06-19
 * @author  HALA Academy
 **********************************************************/

#include "Port_cfg.h"

/**********************************************************
 * Detailed configuration for each GPIO pin.
 *
 * Field descriptions:
 *   PortNum            : Physical port (PORT_ID_A, PORT_ID_B, ...)
 *   PinNum             : Pin index within the port (0 - 15)
 *   Mode               : Functional mode (PORT_PIN_MODE_DIO, _ADC, _PWM, ...)
 *   Direction          : Pin direction (PORT_PIN_OUT / PORT_PIN_IN)
 *   DirectionChangeable: 1 = direction may be changed at runtime
 *   Level              : Initial output level (PORT_PIN_LEVEL_HIGH / _LOW)
 *   Pull               : Pull resistor (PORT_PIN_PULL_NONE / _UP / _DOWN)
 *   OutputType         : Output driver type (PORT_OUTPUT_PUSH_PULL / _OPEN_DRAIN)
 *   Speed              : GPIO output slew rate (GPIO_Speed_2MHz / 10MHz / 50MHz)
 *   ModeChangeable     : 1 = functional mode may be changed at runtime
 **********************************************************/

const Port_PinConfigType PortCfg_Pins[PortCfg_PinsCount] = {

    /* PA0: DIO Output, direction & mode changeable at runtime, default HIGH, no pull */
    {
        .PortNum             = PORT_ID_A,
        .PinNum              = 0,
        .Mode                = PORT_PIN_MODE_DIO,
        .Direction           = PORT_PIN_OUT,
        .DirectionChangeable = 1,
        .Level               = PORT_PIN_LEVEL_HIGH,
        .Pull                = PORT_PIN_PULL_NONE,
        .OutputType          = PORT_OUTPUT_PUSH_PULL,
        .Speed               = GPIO_Speed_2MHz,
        .ModeChangeable      = 1
    },

    /* PB0: DIO Output, fixed direction, default LOW, no pull */
    {
        .PortNum             = PORT_ID_B,
        .PinNum              = 0,
        .Mode                = PORT_PIN_MODE_DIO,
        .Direction           = PORT_PIN_OUT,
        .DirectionChangeable = 0,
        .Level               = PORT_PIN_LEVEL_LOW,
        .Pull                = PORT_PIN_PULL_NONE,
        .OutputType          = PORT_OUTPUT_PUSH_PULL,
        .ModeChangeable      = 0
    },

    /* PA1: ADC Input, fixed direction, pull-up enabled */
    {
        .PortNum             = PORT_ID_A,
        .PinNum              = 1,
        .Mode                = PORT_PIN_MODE_ADC,
        .Direction           = PORT_PIN_IN,
        .DirectionChangeable = 0,
        .Level               = PORT_PIN_LEVEL_LOW,  /* Level has no effect on input pins */
        .Pull                = PORT_PIN_PULL_UP,
        .OutputType          = PORT_OUTPUT_NONE,
        .ModeChangeable      = 0
    },

    /* PC13: PWM Input, direction & mode changeable at runtime, pull-down enabled */
    {
        .PortNum             = PORT_ID_C,
        .PinNum              = 13,
        .Mode                = PORT_PIN_MODE_PWM,
        .Direction           = PORT_PIN_IN,
        .DirectionChangeable = 1,
        .Level               = PORT_PIN_LEVEL_LOW,
        .Pull                = PORT_PIN_PULL_DOWN,
        .OutputType          = PORT_OUTPUT_NONE,
        .ModeChangeable      = 1
    }

    /* ... Add configuration for additional pins here ... */
};
