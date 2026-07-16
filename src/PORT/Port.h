/**********************************************************
 * @file    Port.h
 * @brief   Header file for Port Driver according to AUTOSAR standard
 * @details Provides all necessary data types and structures
 *          for the Port Driver module as per AUTOSAR SWS_Port.
 *
 * @version 1.0
 * @date    2026-07-14
 * @author  DuongVu
 **********************************************************/
#ifndef PORT_H
#define PORT_H

#include "Std_Types.h"
#include "stm32f10x_gpio.h"  /* GPIOSpeed_TypeDef */

/*==========================================================
 *  PORT ID - Physical port identifiers on the MCU
 *==========================================================*/
typedef enum
{
    PORT_ID_A = 0,
    PORT_ID_B,
    PORT_ID_C,
    PORT_ID_D
} Port_PortIdType;

/*==========================================================
 *  Data type for the symbolic name of a port pin.
 *  [SWS_Port_00229]
 *==========================================================*/
typedef uint16 Port_PinType;

/*==========================================================
 *  Possible directions of a port pin.
 *  [SWS_Port_00046]
 *==========================================================*/
typedef enum
{
    PORT_PIN_IN  = 0x01,    /* Input direction  */
    PORT_PIN_OUT = 0x02     /* Output direction */
} Port_PinDirectionType;

/*==========================================================
 *  Different port pin modes (DIO, ADC, PWM, ...)
 *  [SWS_Port_00124]
 *==========================================================*/
typedef enum
{
    PORT_PIN_MODE_DIO  = 0, /* General purpose digital I/O */
    PORT_PIN_MODE_ADC,      /* Analog-to-Digital Converter */
    PORT_PIN_MODE_PWM,      /* Pulse Width Modulation      */
    PORT_PIN_MODE_CAN,      /* Controller Area Network     */
    PORT_PIN_MODE_SPI,      /* Serial Peripheral Interface */
    PORT_PIN_MODE_UART,     /* Universal Asynchronous Receiver-Transmitter */
    PORT_PIN_MODE_LIN       /* Local Interconnect Network */
} Port_PinModeType;

/*==========================================================
 *  Initial output level of a port pin
 *==========================================================*/
typedef enum
{
    PORT_PIN_LEVEL_LOW  = 0, /* Logic LOW  */
    PORT_PIN_LEVEL_HIGH = 1  /* Logic HIGH */
} Port_PinLevelType;

/*==========================================================
 *  Internal pull resistor configuration
 *==========================================================*/
typedef enum
{
    PORT_PIN_PULL_NONE = 0, /* No internal pull resistor  */
    PORT_PIN_PULL_UP,       /* Internal pull-up resistor  */
    PORT_PIN_PULL_DOWN      /* Internal pull-down resistor */
} Port_PinPullType;

typedef enum
{
    PORT_OUTPUT_NONE = 0,  /* No output type specified (default) */
    PORT_OUTPUT_PUSH_PULL,      /* Output push-pull */
    PORT_OUTPUT_OPEN_DRAIN      /* Output open-drain */
} Port_OutputType;

/*==========================================================
 *  Port_PinConfigType
 *  Configuration structure for a single GPIO pin.
 *  An array of this struct is pointed to by Port_ConfigType.
 *==========================================================*/
typedef struct
{
    Port_PortIdType       PortNum;             /* Physical port: PORT_ID_A/B/C/D              */
    Port_PinType          PinNum;              /* Pin number within the port (0 - 15)         */
    Port_PinModeType      Mode;                /* Pin mode: DIO, ADC, PWM, etc.               */
    Port_PinDirectionType Direction;           /* Pin direction: IN or OUT                    */
    uint8                 DirectionChangeable; /* 1 = direction can be changed at runtime     */
    Port_PinLevelType     Level;               /* Initial output level after initialization   */
    Port_PinPullType      Pull;                /* Pull resistor: NONE, UP, or DOWN            */
    Port_OutputType       OutputType;          /* Output type: PUSH_PULL or OPEN_DRAIN        */
    GPIOSpeed_TypeDef     Speed;               /* Output slew rate: 2MHz / 10MHz / 50MHz      */
    uint8                 ModeChangeable;      /* 1 = pin mode can be changed at runtime      */
} Port_PinConfigType;

/*==========================================================
 *  Port_ConfigType
 *  External data structure containing all initialization
 *  data for the Port Driver. Passed into Port_Init().
 *  [SWS_Port_00228]
 *==========================================================*/
typedef struct
{
    const Port_PinConfigType *PinConfigs; /* Pointer to array of pin configurations */
    uint8                     PinCount;   /* Total number of pins to be configured  */
} Port_ConfigType;

/*==========================================================
 *  Function Prototypes
 *==========================================================*/

/**
 * @brief   Initialize the Port Driver module.
 * @details Configures all GPIO pins according to the settings
 *          provided in the ConfigPtr structure (direction, mode,
 *          pull resistor, speed, and initial output level).
 *          Must be called once before any other Port or DIO API.
 *          [SWS_Port_00140]
 *
 * @param[in]  ConfigPtr   Pointer to the Port driver configuration set.
 */
void Port_Init(const Port_ConfigType *ConfigPtr);

/**
 * @brief   Set the direction of a port pin at runtime.
 * @details Changes the direction (IN/OUT) of the specified pin.
 *          Only applicable if DirectionChangeable = 1 in the
 *          pin's configuration. Otherwise, the call is ignored.
 *          [SWS_Port_00141]
 *
 * @param[in]  Pin         ID of the port pin.
 * @param[in]  Direction   New direction: PORT_PIN_IN or PORT_PIN_OUT.
 */
void Port_SetPinDirection(Port_PinType Pin, Port_PinDirectionType Direction);

/**
 * @brief   Refresh the direction of all configured port pins.
 * @details Restores the direction of all pins whose
 *          DirectionChangeable = 0 back to the configured value.
 *          Pins with DirectionChangeable = 1 are not affected.
 *          [SWS_Port_00142]
 */
void Port_RefreshPortDirection(void);

/**
 * @brief   Set the mode of a port pin at runtime.
 * @details Changes the functional mode (DIO, PWM, ADC, etc.)
 *          of the specified pin. Only applicable if
 *          ModeChangeable = 1 in the pin's configuration.
 *          [SWS_Port_00145]
 *
 * @param[in]  Pin    ID of the port pin.
 * @param[in]  Mode   New mode: PORT_PIN_MODE_DIO, _ADC, _PWM, etc.
 */
void Port_SetPinMode(Port_PinType Pin, Port_PinModeType Mode);

#endif /* PORT_H */