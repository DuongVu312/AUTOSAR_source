/**********************************************************
 * @file    Dio.c
 * @brief   Source file for DIO Driver according to AUTOSAR standard
 * @details Implements the DIO Driver service functions for reading
 *          and writing digital I/O channels, ports, and channel
 *          groups as per AUTOSAR SWS_Dio. Does not perform
 *          pin initialization; that is handled by the Port Driver.
 *
 * @version 1.0
 * @date    2026-07-14
 * @author  DuongVu
 **********************************************************/

#include "Dio.h"
#include "stm32f10x_gpio.h"
#include <stddef.h>             /* NULL */

/**
 * @brief   Get the GPIO port base address for a given DIO channel.
 *
 * @details Maps the numeric channel ID to the corresponding GPIO
 *          peripheral (GPIOA, GPIOB, GPIOC, etc.) based on the
 *          channel's port assignment. Returns NULL for invalid IDs.
 *
 * @param[in]  ChannelId   Numeric ID of the DIO channel.
 * @return     Pointer to GPIO_TypeDef of the port, or NULL if invalid.
 */
static GPIO_TypeDef *Dio_GetGPIOPort(Dio_ChannelType ChannelId)
{
    GPIO_TypeDef *port;

    /* Map the channel ID to the corresponding GPIO port */
    if      (ChannelId < 16U) { port = GPIOA; } /* Channels  0-15 → Port A */
    else if (ChannelId < 32U) { port = GPIOB; } /* Channels 16-31 → Port B */
    else if (ChannelId < 48U) { port = GPIOC; } /* Channels 32-47 → Port C */
    else                      { port = NULL;  } /* Invalid channel ID       */

    return port;
}

/**
 * @brief   Get the GPIO pin mask for a given DIO channel.
 *
 * @details Returns a bit mask corresponding to the physical
 *          pin associated with the specified DIO channel ID.
 *          For example, ChannelId 0 returns 0x0001 (PA0),
 *          ChannelId 1 returns 0x0002 (PA1), etc.
 *
 * @param[in]  ChannelId   Numeric ID of the DIO channel.
 * @return     uint16      Bit mask for the corresponding GPIO pin.
 */
static uint16 Dio_GetGPIOPin(Dio_ChannelType ChannelId)
{
    /* Map the channel ID to the corresponding GPIO pin */
    if (ChannelId < 16U)
        return (uint16)(1U << ChannelId);
    else if (ChannelId < 32U)
        return (uint16)(1U << (ChannelId - 16U));
    else if (ChannelId < 48U)
        return (uint16)(1U << (ChannelId - 32U));
    else
        return 0U; /* Invalid channel ID */
}

/**
 * @brief   Read the level of a single DIO channel.
 *
 * @details Returns the current logic level of the specified
 *          DIO channel (GPIO pin). The pin must have been
 *          previously initialized by the Port Driver via Port_Init().
 *          This function is non-blocking and has no side effects.
 *          [SWS_Dio_00133]
 *
 * @param[in]  ChannelId   Numeric ID of the DIO channel to read.
 *                         Use the symbolic names defined in Dio.h
 *                         (e.g., DIO_CHANNEL_PA0, DIO_CHANNEL_PC13).
 *
 * @return     Dio_LevelType
 *             - STD_HIGH (1U) : Pin is at logic HIGH level.
 *             - STD_LOW  (0U) : Pin is at logic LOW level.
 */
Dio_LevelType Dio_ReadChannel(Dio_ChannelType ChannelId)
{
    GPIO_TypeDef *GPIO_Port;
    uint16        GPIO_Pin;
    Dio_LevelType level;

    GPIO_Port = Dio_GetGPIOPort(ChannelId);
    GPIO_Pin  = Dio_GetGPIOPin(ChannelId);

    if (GPIO_Port == NULL || GPIO_Pin == 0U)
    {
        level = STD_LOW; /* Invalid channel ID, return LOW as default */
    }
    else if (GPIO_ReadInputDataBit(GPIO_Port, GPIO_Pin) == Bit_SET)
    {
        level = STD_HIGH;
    }
    else
    {
        level = STD_LOW;
    }

    return level;
}

/**
 * @brief   Write a logic level to a single DIO channel.
 *
 * @details Sets the output level of the specified DIO channel
 *          to STD_HIGH or STD_LOW. If the channel is configured
 *          as input, this call has no effect on the physical pin.
 *          [SWS_Dio_00134]
 *
 * @param[in]  ChannelId   Numeric ID of the DIO channel to write.
 *                         Use the symbolic names defined in Dio.h
 *                         (e.g., DIO_CHANNEL_PA0, DIO_CHANNEL_PC13).
 * @param[in]  Level       The logic level to set on the channel.
 *                         - STD_HIGH (1U) : Drive pin HIGH.
 *                         - STD_LOW  (0U) : Drive pin LOW.
 *
 * @return     None.
 */
void Dio_WriteChannel(Dio_ChannelType ChannelId, Dio_LevelType Level)
{
    GPIO_TypeDef *GPIO_Port;
    uint16 GPIO_Pin;

    GPIO_Port = Dio_GetGPIOPort(ChannelId);
    GPIO_Pin = Dio_GetGPIOPin(ChannelId);

    if (GPIO_Port == NULL || GPIO_Pin == 0U)
    {
        return; /* Invalid channel ID, do nothing */
    }

    if (Level == STD_HIGH)
    {
        GPIO_SetBits(GPIO_Port, GPIO_Pin);
    }
    else
    {
        GPIO_ResetBits(GPIO_Port, GPIO_Pin);
    }
}

/**
 * @brief   Read the level of all channels of a DIO port.
 *
 * @details Returns a bit-mapped value where each bit corresponds
 *          to one channel of the port. Bit 0 = channel 0 of the
 *          port, bit 1 = channel 1, and so on. Input and output
 *          channels are both reflected in the returned value.
 *          [SWS_Dio_00135]
 *
 * @param[in]  PortId      Numeric ID of the DIO port to read.
 *                         Use symbolic names (e.g., DIO_PORT_A).
 *
 * @return     Dio_PortLevelType
 *             Bit-mapped level of all channels in the port.
 *             Bit n = level of channel n within the port.
 */
Dio_PortLevelType Dio_ReadPort(Dio_PortType PortId)
{
    GPIO_TypeDef *GPIO_Port;
    GPIO_Port = Dio_GetGPIOPort((Dio_ChannelType)(PortId * 16U)); /* Map port ID to first channel of the port */

    if (GPIO_Port == NULL)
    {
        return 0U; /* Invalid port ID, return 0 */
    }
    else
    {
        return (Dio_PortLevelType)GPIO_ReadInputData(GPIO_Port);
    }
}

/**
 * @brief   Write a level to all channels of a DIO port.
 *
 * @details Sets the output level of each channel in the port
 *          according to the corresponding bit in Level.
 *          Channels configured as input are not physically driven
 *          but their output latch is still updated.
 *          [SWS_Dio_00136]
 *
 * @param[in]  PortId      Numeric ID of the DIO port to write.
 *                         Use symbolic names (e.g., DIO_PORT_A).
 * @param[in]  Level       Bit-mapped value to write to the port.
 *                         Bit n = desired level for channel n.
 *
 * @return     None.
 */
void Dio_WritePort(Dio_PortType PortId, Dio_PortLevelType Level)
{
    GPIO_TypeDef *GPIO_Port;
    GPIO_Port = Dio_GetGPIOPort((Dio_ChannelType)(PortId * 16U)); /* Map port ID to first channel of the port */

    if (GPIO_Port == NULL)
    {
        return; /* Invalid port ID, do nothing */
    }
    else
    {
        GPIO_Write(GPIO_Port, (uint16)Level);
    }
}

/**
 * @brief   Read the level of a subset of channels within a port.
 *
 * @details Reads only the channels defined by the channel group's
 *          mask. The raw port value is AND-masked and then
 *          right-shifted by the group's offset before returning,
 *          so the result is always right-aligned.
 *          [SWS_Dio_00137]
 *
 * @param[in]  ChannelGroupIdPtr   Pointer to the channel group
 *                                 definition (port, mask, offset).
 *                                 Must not be NULL.
 *
 * @return     Dio_PortLevelType
 *             Right-aligned level of the channels in the group.
 */
Dio_PortLevelType Dio_ReadChannelGroup(const Dio_ChannelGroupType *ChannelGroupIdPtr)
{
    GPIO_TypeDef     *GPIO_Port = Dio_GetGPIOPort((Dio_ChannelType)(ChannelGroupIdPtr->port * 16U));
    uint16            rawPortValue;
    Dio_PortLevelType result;

    if (GPIO_Port == NULL)
    {
        result = 0U; /* Invalid port, return 0 */
    }
    else
    {
        rawPortValue = GPIO_ReadInputData(GPIO_Port);
        /* Apply mask and shift offset to get right-aligned channel group value */
        result = (Dio_PortLevelType)((rawPortValue & ChannelGroupIdPtr->mask) >> ChannelGroupIdPtr->offset);
    }

    return result;
}

/**
 * @brief   Write a level to a subset of channels within a port.
 *
 * @details Writes only the bits defined by the channel group's
 *          mask. The Level value is left-shifted by the group's
 *          offset, masked, and merged with the current port value.
 *          Other channels in the port remain unchanged.
 *          [SWS_Dio_00138]
 *
 * @param[in]  ChannelGroupIdPtr   Pointer to the channel group
 *                                 definition (port, mask, offset).
 *                                 Must not be NULL.
 * @param[in]  Level               Right-aligned level value to
 *                                 write into the channel group.
 *
 * @return     None.
 */
void Dio_WriteChannelGroup(const Dio_ChannelGroupType *ChannelGroupIdPtr, Dio_PortLevelType Level)
{
    GPIO_TypeDef *GPIO_Port = Dio_GetGPIOPort((Dio_ChannelType)(ChannelGroupIdPtr->port * 16U));
    uint16 rawPortValue;

    if (GPIO_Port == NULL)
    {
        return; /* Invalid port ID, do nothing */
    }
    else
    {
        rawPortValue = GPIO_ReadInputData(GPIO_Port);
        rawPortValue = (rawPortValue & ~ChannelGroupIdPtr->mask) | ((Level << ChannelGroupIdPtr->offset) & ChannelGroupIdPtr->mask);
        GPIO_Write(GPIO_Port, rawPortValue);
    }
}

/**
 * @brief   Toggle the output level of a single DIO channel.
 *
 * @details If the current output level is STD_HIGH, it is set to
 *          STD_LOW, and vice versa. The new level after toggling
 *          is returned. If the channel is configured as input,
 *          this call has no effect on the physical pin.
 *          [SWS_Dio_00190]
 *
 * @param[in]  ChannelId   Numeric ID of the DIO channel to toggle.
 *                         Use the symbolic names defined in Dio.h.
 *
 * @return     Dio_LevelType
 *             - STD_HIGH (1U) : Pin level after toggling is HIGH.
 *             - STD_LOW  (0U) : Pin level after toggling is LOW.
 */
Dio_LevelType Dio_FlipChannel(Dio_ChannelType ChannelId)
{
    GPIO_TypeDef *GPIO_Port;
    uint16 GPIO_Pin;
    Dio_LevelType newLevel;

    GPIO_Port = Dio_GetGPIOPort(ChannelId);
    GPIO_Pin = Dio_GetGPIOPin(ChannelId);

    if (GPIO_Port == NULL || GPIO_Pin == 0U)
    {
        return STD_LOW; /* Invalid channel ID, return LOW as default */
    }

    /* Read current level and toggle it */
    if (GPIO_ReadOutputDataBit(GPIO_Port, GPIO_Pin) == Bit_SET)
    {
        GPIO_ResetBits(GPIO_Port, GPIO_Pin);
        newLevel = STD_LOW;
    }
    else
    {
        GPIO_SetBits(GPIO_Port, GPIO_Pin);
        newLevel = STD_HIGH;
    }

    return newLevel;
}
