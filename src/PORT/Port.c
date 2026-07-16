/**********************************************************
 * @file    Port.c
 * @brief   Source file for Port Driver according to AUTOSAR standard
 * @details Implements the Port Driver initialization and control
 *          functions as per AUTOSAR SWS_Port. Configures GPIO pins
 *          (direction, mode, pull resistor, speed, initial level)
 *          based on the configuration provided via Port_ConfigType.
 *
 * @version 1.0
 * @date    2026-07-14
 * @author  DuongVu
 **********************************************************/

#include "Port.h"
#include "Port_cfg.h"
#include "stm32f10x_rcc.h"
#include <stddef.h>             /* NULL */

/**
 * Global pointer to the current Port configuration set.
 * Stored during Port_Init() for use by runtime APIs.
 */
static const Port_ConfigType *PortCfg = NULL;

/**
 * @brief   Get the GPIO_TypeDef base address for a given Port ID.
 * @details Returns the base address of the GPIO peripheral corresponding
 *          to the specified Port_PortIdType. Used internally to access
 *          the GPIO registers for configuration and control.
 *
 * @param[in]  PortNum   The physical port identifier (PORT_ID_A/B/C/D).
 * @return     Pointer to GPIO_TypeDef of the port, or NULL if invalid.
 */
static inline GPIO_TypeDef *Port_GetGPIOBase(Port_PortIdType PortNum)
{
    GPIO_TypeDef *GPIOx;

    switch (PortNum)
    {
        case PORT_ID_A: GPIOx = GPIOA; break;
        case PORT_ID_B: GPIOx = GPIOB; break;
        case PORT_ID_C: GPIOx = GPIOC; break;
        case PORT_ID_D: GPIOx = GPIOD; break;
        default:        GPIOx = NULL;  break;
    }

    return GPIOx;
}

/**
 * @brief   Apply the full configuration for a single GPIO pin.
 * @details Enables the GPIO clock, then configures the physical pin
 *          according to the settings in ConfigPtr: direction, mode,
 *          pull resistor, output type, speed, and initial output level.
 *
 * @param[in]  ConfigPtr   Pointer to the pin configuration structure.
 *                         Must not be NULL.
 * @return     None.
 */
static void Port_ApplyPinConfig(const Port_PinConfigType *ConfigPtr)
{
    /* Enable GPIO clock for the target port */
    switch (ConfigPtr->PortNum)
    {
        case PORT_ID_A: RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE); break;
        case PORT_ID_B: RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE); break;
        case PORT_ID_C: RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC, ENABLE); break;
        case PORT_ID_D: RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOD, ENABLE); break;
        default: return;
    }

    GPIO_TypeDef     *GPIOx = Port_GetGPIOBase(ConfigPtr->PortNum);
    GPIO_InitTypeDef  pinInit;

    pinInit.GPIO_Pin   = (uint16_t)(1U << ConfigPtr->PinNum);
    pinInit.GPIO_Speed = ConfigPtr->Speed;

    switch (ConfigPtr->Mode)
    {
        case PORT_PIN_MODE_DIO:
            if (ConfigPtr->Direction == PORT_PIN_IN)
            {
                pinInit.GPIO_Mode = (ConfigPtr->Pull == PORT_PIN_PULL_UP)   ? GPIO_Mode_IPU  :
                                    (ConfigPtr->Pull == PORT_PIN_PULL_DOWN) ? GPIO_Mode_IPD  :
                                                                              GPIO_Mode_IN_FLOATING;
            }
            else /* PORT_PIN_OUT */
            {
                pinInit.GPIO_Mode = (ConfigPtr->OutputType == PORT_OUTPUT_OPEN_DRAIN)
                                    ? GPIO_Mode_Out_OD : GPIO_Mode_Out_PP;

                /* Set initial output level before enabling pin */
                if (ConfigPtr->Level == PORT_PIN_LEVEL_HIGH)
                    GPIO_SetBits(GPIOx, pinInit.GPIO_Pin);
                else
                    GPIO_ResetBits(GPIOx, pinInit.GPIO_Pin);
            }
            break;

        case PORT_PIN_MODE_ADC:
            pinInit.GPIO_Mode = GPIO_Mode_AIN;
            break;

        case PORT_PIN_MODE_PWM:
            pinInit.GPIO_Mode = (ConfigPtr->OutputType == PORT_OUTPUT_OPEN_DRAIN)
                                ? GPIO_Mode_AF_OD : GPIO_Mode_AF_PP;
            break;

        case PORT_PIN_MODE_SPI:
        case PORT_PIN_MODE_CAN:
        case PORT_PIN_MODE_UART:
            if (ConfigPtr->Direction == PORT_PIN_OUT)
            {
                pinInit.GPIO_Mode = (ConfigPtr->OutputType == PORT_OUTPUT_OPEN_DRAIN)
                                    ? GPIO_Mode_AF_OD : GPIO_Mode_AF_PP;
            }
            else
            {
                pinInit.GPIO_Mode = (ConfigPtr->Pull == PORT_PIN_PULL_UP)   ? GPIO_Mode_IPU  :
                                    (ConfigPtr->Pull == PORT_PIN_PULL_DOWN) ? GPIO_Mode_IPD  :
                                                                              GPIO_Mode_IN_FLOATING;
            }
            break;

        default:
            pinInit.GPIO_Mode = GPIO_Mode_IN_FLOATING;
            break;
    }

    GPIO_Init(GPIOx, &pinInit);
}

/**
 * @brief   Apply a new direction to a single GPIO pin.
 * @details Reconfigures only the direction of the pin (IN/OUT),
 *          preserving the pull resistor and output type settings
 *          from the original configuration. Writes directly to
 *          the CRL/CRH register via GPIO_Init().
 *
 * @param[in]  ConfigPtr   Pointer to the original pin configuration.
 *                         Used to read Pull, OutputType, Speed. Must not be NULL.
 * @param[in]  Direction   New direction: PORT_PIN_IN or PORT_PIN_OUT.
 * @return     None.
 */
static void Port_ApplyPinDirection(const Port_PinConfigType *ConfigPtr,
                                   Port_PinDirectionType     Direction)
{
    GPIO_TypeDef     *GPIOx = Port_GetGPIOBase(ConfigPtr->PortNum);
    GPIO_InitTypeDef  pinInit;

    pinInit.GPIO_Pin   = (uint16_t)(1U << ConfigPtr->PinNum);
    pinInit.GPIO_Speed = ConfigPtr->Speed;

    if (Direction == PORT_PIN_IN)
    {
        pinInit.GPIO_Mode = (ConfigPtr->Pull == PORT_PIN_PULL_UP)   ? GPIO_Mode_IPU  :
                            (ConfigPtr->Pull == PORT_PIN_PULL_DOWN) ? GPIO_Mode_IPD  :
                                                                      GPIO_Mode_IN_FLOATING;
    }
    else /* PORT_PIN_OUT */
    {
        pinInit.GPIO_Mode = (ConfigPtr->OutputType == PORT_OUTPUT_OPEN_DRAIN)
                            ? GPIO_Mode_Out_OD : GPIO_Mode_Out_PP;
    }

    GPIO_Init(GPIOx, &pinInit);
}

/**
 * @brief   Find a pin configuration entry by its physical pin number.
 * @details Searches the PinConfigs array for a entry whose PinNum
 *          matches the requested Pin ID. Returns a pointer to the
 *          matching entry, or NULL if not found.
 *
 * @param[in]  Pin   Physical pin number to search for (Port_PinType).
 * @return     Pointer to the matching Port_PinConfigType, or NULL.
 */
static const Port_PinConfigType *Port_FindPinConfig(Port_PinType Pin)
{
    for (uint8 i = 0; i < PortCfg->PinCount; i++)
    {
        if (PortCfg->PinConfigs[i].PinNum == Pin)
        {
            return &PortCfg->PinConfigs[i];
        }
    }
    return NULL; /* Pin not found in configuration */
}

/*==========================================================
 *  Public API Implementations
 *==========================================================*/

/**
 * @brief   Initialize the Port Driver module.
 *
 * @details Iterates through all pin configurations provided in
 *          ConfigPtr and applies each setting to the corresponding
 *          physical GPIO pin. This includes configuring the pin
 *          direction (IN/OUT), functional mode (DIO/ADC/PWM/...),
 *          internal pull resistor (NONE/UP/DOWN), output slew rate
 *          (Speed), and initial output level. This function must
 *          be called once at startup before any DIO, ADC, or PWM
 *          driver APIs are used.
 *          [SWS_Port_00140]
 *
 * @param[in]  ConfigPtr   Pointer to the Port driver configuration
 *                         set of type Port_ConfigType. Contains a
 *                         pointer to the pin configuration array
 *                         and the total pin count. Must not be NULL.
 *
 * @return     None.
 */
void Port_Init(const Port_ConfigType *ConfigPtr)
{
    if (ConfigPtr == NULL)
    {
        return;
    }

    PortCfg = ConfigPtr;

    for (uint8 i = 0; i < PortCfg->PinCount; i++)
    {
        Port_ApplyPinConfig(&PortCfg->PinConfigs[i]);
    }
}

/**
 * @brief   Set the direction of a port pin at runtime.
 *
 * @details Changes the I/O direction of the specified pin to either
 *          PORT_PIN_IN or PORT_PIN_OUT during program execution.
 *          This function is only effective if the pin's
 *          DirectionChangeable field was set to 1 in its
 *          Port_PinConfigType configuration. If DirectionChangeable
 *          is 0, this call is silently ignored for that pin.
 *          [SWS_Port_00141]
 *
 * @param[in]  Pin         Physical pin number (Port_PinType).
 *                         Must match a PinNum defined in PinConfigs[].
 * @param[in]  Direction   The new direction to apply to the pin.
 *                         - PORT_PIN_IN  (0x01) : Configure as input.
 *                         - PORT_PIN_OUT (0x02) : Configure as output.
 *
 * @return     None.
 */
void Port_SetPinDirection(Port_PinType Pin, Port_PinDirectionType Direction)
{
    if (PortCfg == NULL)
    {
        return;
    }

    const Port_PinConfigType *pinCfg = Port_FindPinConfig(Pin);

    if (pinCfg == NULL)
    {
        return; /* Pin not found in configuration */
    }

    if (pinCfg->DirectionChangeable)
    {
        Port_ApplyPinDirection(pinCfg, Direction);
    }
    /* else: direction is fixed, silently ignore */
}

/**
 * @brief   Refresh the direction of all configured port pins.
 *
 * @details Restores the configured direction of all pins whose
 *          DirectionChangeable field is set to 0, overwriting any
 *          runtime changes that may have been made. Pins whose
 *          DirectionChangeable field is set to 1 are excluded and
 *          left in their current runtime direction. This function
 *          is typically called periodically or after a fault to
 *          ensure pin directions remain consistent.
 *          [SWS_Port_00142]
 *
 * @return     None.
 */
void Port_RefreshPortDirection(void)
{
    if (PortCfg == NULL)
    {
        return;
    }

    for (uint8 i = 0; i < PortCfg->PinCount; i++)
    {
        /* Only refresh pins that are NOT allowed to change direction */
        if (!PortCfg->PinConfigs[i].DirectionChangeable)
        {
            Port_ApplyPinDirection(&PortCfg->PinConfigs[i],
                                   PortCfg->PinConfigs[i].Direction);
        }
    }
}

/**
 * @brief   Set the functional mode of a port pin at runtime.
 *
 * @details Switches the specified pin to the given functional mode
 *          (e.g., DIO, ADC, PWM, UART) during program execution.
 *          This function is only effective if the pin's
 *          ModeChangeable field was set to 1 in its
 *          Port_PinConfigType configuration. If ModeChangeable
 *          is 0, this call is silently ignored for that pin.
 *          [SWS_Port_00145]
 *
 * @param[in]  Pin    Physical pin number (Port_PinType).
 *                    Must match a PinNum defined in PinConfigs[].
 * @param[in]  Mode   The new functional mode to apply to the pin.
 *                    - PORT_PIN_MODE_DIO  : General purpose digital I/O.
 *                    - PORT_PIN_MODE_ADC  : Analog input for ADC.
 *                    - PORT_PIN_MODE_PWM  : PWM output.
 *                    - PORT_PIN_MODE_CAN  : CAN bus alternate function.
 *                    - PORT_PIN_MODE_SPI  : SPI alternate function.
 *                    - PORT_PIN_MODE_UART : UART alternate function.
 *
 * @return     None.
 */
void Port_SetPinMode(Port_PinType Pin, Port_PinModeType Mode)
{
    if (PortCfg == NULL)
    {
        return;
    }

    const Port_PinConfigType *pinCfg = Port_FindPinConfig(Pin);

    if (pinCfg == NULL)
    {
        return; /* Pin not found in configuration */
    }

    if (pinCfg->ModeChangeable)
    {
        /* Build a temporary config with the new mode, reuse other settings */
        Port_PinConfigType tempCfg = *pinCfg;
        tempCfg.Mode = Mode;
        Port_ApplyPinConfig(&tempCfg);
    }
    /* else: mode is fixed, silently ignore */
}
