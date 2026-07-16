/**********************************************************
 * @file    Dio.h
 * @brief   Header file for DIO Driver according to AUTOSAR standard
 * @details Declares all public types, channel/port identifiers,
 *          and function prototypes for the DIO Driver module
 *          as per AUTOSAR SWS_Dio. Provides read/write access
 *          to individual channels, ports, and channel groups.
 *
 * @version 1.0
 * @date    2026-07-14
 * @author  DuongVu
 **********************************************************/
#ifndef DIO_H
#define DIO_H

#include "Std_Types.h"

/*==========================================================
 *  Dio_ChannelType
 *  Numeric identifier of a DIO channel (a single GPIO pin).
 *  [SWS_Dio_00182]
 *==========================================================*/
typedef uint8 Dio_ChannelType;

/*==========================================================
 *  Dio_PortType
 *  Numeric identifier of a DIO port (group of 8/16 channels).
 *  [SWS_Dio_00183]
 *==========================================================*/
typedef uint8 Dio_PortType;

/*==========================================================
 *  Dio_LevelType
 *  Level value of a DIO channel: STD_HIGH or STD_LOW.
 *  [SWS_Dio_00185]
 *==========================================================*/
typedef uint8 Dio_LevelType;

/*==========================================================
 *  Dio_PortLevelType
 *  Level value of all channels of a DIO port (bit-mapped).
 *  [SWS_Dio_00186]
 *==========================================================*/
typedef uint16 Dio_PortLevelType;

/*==========================================================
 *  Dio_ChannelGroupType
 *  Defines a subset of channels within a single port,
 *  identified by a mask and bit offset.
 *  [SWS_Dio_00184]
 *==========================================================*/
typedef struct
{
    Dio_PortType        port;   /* Port that contains this channel group        */
    uint8               offset; /* Bit offset of the channel group within port  */
    Dio_PortLevelType   mask;   /* Bit mask to extract the channel group        */
} Dio_ChannelGroupType;

/*==========================================================
 *  DIO Channel symbolic names
 *  Map logical channel IDs to physical GPIO pins.
 *==========================================================*/
#define DIO_CHANNEL_PA0     ((Dio_ChannelType)0U)
#define DIO_CHANNEL_PA1     ((Dio_ChannelType)1U)
#define DIO_CHANNEL_PB0     ((Dio_ChannelType)16U)
#define DIO_CHANNEL_PC13    ((Dio_ChannelType)45U)

/*==========================================================
 *  DIO Port symbolic names
 *==========================================================*/
#define DIO_PORT_A          ((Dio_PortType)0U)
#define DIO_PORT_B          ((Dio_PortType)1U)
#define DIO_PORT_C          ((Dio_PortType)2U)

/*==========================================================
 *  Function Prototypes
 *==========================================================*/

/**
 * @brief   Read the level of a single DIO channel.
 * @details Returns STD_HIGH if the pin is logic HIGH,
 *          STD_LOW if the pin is logic LOW.
 *          [SWS_Dio_00133]
 *
 * @param[in]  ChannelId   ID of the DIO channel to read.
 * @return     Dio_LevelType  STD_HIGH or STD_LOW.
 */
Dio_LevelType Dio_ReadChannel(Dio_ChannelType ChannelId);

/**
 * @brief   Write a level to a single DIO channel.
 * @details Sets the pin to STD_HIGH or STD_LOW.
 *          Has no effect on pins configured as input.
 *          [SWS_Dio_00134]
 *
 * @param[in]  ChannelId   ID of the DIO channel to write.
 * @param[in]  Level       STD_HIGH or STD_LOW.
 */
void Dio_WriteChannel(Dio_ChannelType ChannelId, Dio_LevelType Level);

/**
 * @brief   Read the level of all channels of a DIO port.
 * @details Returns a bit-mapped value representing the level
 *          of each channel in the port.
 *          [SWS_Dio_00135]
 *
 * @param[in]  PortId      ID of the DIO port to read.
 * @return     Dio_PortLevelType  Bit-mapped port level.
 */
Dio_PortLevelType Dio_ReadPort(Dio_PortType PortId);

/**
 * @brief   Write a level to all channels of a DIO port.
 * @details Sets the output level of each channel in the port
 *          according to the bit-mapped Level value.
 *          [SWS_Dio_00136]
 *
 * @param[in]  PortId      ID of the DIO port to write.
 * @param[in]  Level       Bit-mapped level for each channel.
 */
void Dio_WritePort(Dio_PortType PortId, Dio_PortLevelType Level);

/**
 * @brief   Read the level of a channel group within a port.
 * @details Reads the channels defined by the group mask and
 *          returns the right-aligned result after applying offset.
 *          [SWS_Dio_00137]
 *
 * @param[in]  ChannelGroupIdPtr  Pointer to channel group definition.
 * @return     Dio_PortLevelType  Masked and shifted channel group level.
 */
Dio_PortLevelType Dio_ReadChannelGroup(const Dio_ChannelGroupType *ChannelGroupIdPtr);

/**
 * @brief   Write a level to a channel group within a port.
 * @details Writes only the bits defined by the group mask,
 *          leaving other channels in the port unchanged.
 *          [SWS_Dio_00138]
 *
 * @param[in]  ChannelGroupIdPtr  Pointer to channel group definition.
 * @param[in]  Level              Level value for the channel group.
 */
void Dio_WriteChannelGroup(const Dio_ChannelGroupType *ChannelGroupIdPtr, Dio_PortLevelType Level);

/**
 * @brief   Toggle the output level of a single DIO channel.
 * @details If the channel is HIGH it becomes LOW, and vice versa.
 *          Has no effect on pins configured as input.
 *          [SWS_Dio_00190]
 *
 * @param[in]  ChannelId   ID of the DIO channel to flip.
 * @return     Dio_LevelType  New level after toggling.
 */
Dio_LevelType Dio_FlipChannel(Dio_ChannelType ChannelId);

#endif /* DIO_H */
