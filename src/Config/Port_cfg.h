/**********************************************************
 * @file    Port_cfg.h
 * @brief   Port Driver Configuration Header File
 * @details Contains the configuration definitions for Port pins
 *          used by the Port Driver as per AUTOSAR standard,
 *          targeting STM32F103 with the SPL library.
 *
 * @version 1.0
 * @date    2024-06-19
 * @author  HALA Academy
 **********************************************************/

#ifndef PORT_CFG_H
#define PORT_CFG_H

#include "Port.h"   /* Includes standard Port Driver data types */

/**********************************************************
 * Total number of Port pins configured for this project.
 * Adjust this value to match the number of entries in
 * the PortCfg_Pins array defined in Port_cfg.c.
 **********************************************************/
#define PortCfg_PinsCount    4U

/**********************************************************
 * External declaration of the pin configuration array.
 * The actual definition is provided in Port_cfg.c.
 **********************************************************/
extern const Port_PinConfigType PortCfg_Pins[PortCfg_PinsCount];

#endif /* PORT_CFG_H */
