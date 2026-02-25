/*******************************************************************************
  MPLAB Harmony WSS system service Source File

  Company:
    Microchip Technology Inc.

  File Name:
    app_wss.h

  Summary:
    This header file provides implementation of the WSS system service.

  Description:
    This header file provides implementation of the WSS system service. 
 *******************************************************************************/
/*******************************************************************************
Copyright (C) 2021 released Microchip Technology Inc.  All rights reserved.

Microchip licenses to you the right to use, modify, copy and distribute
Software only when embedded on a Microchip microcontroller or digital signal
controller that is integrated into your product or third party product
(pursuant to the sublicense terms in the accompanying license agreement).

You should refer to the license agreement accompanying this Software for
additional information regarding your rights and obligations.

SOFTWARE AND DOCUMENTATION ARE PROVIDED AS IS WITHOUT WARRANTY OF ANY KIND,
EITHER EXPRESS OR IMPLIED, INCLUDING WITHOUT LIMITATION, ANY WARRANTY OF
MERCHANTABILITY, TITLE, NON-INFRINGEMENT AND FITNESS FOR A PARTICULAR PURPOSE.
IN NO EVENT SHALL MICROCHIP OR ITS LICENSORS BE LIABLE OR OBLIGATED UNDER
CONTRACT, NEGLIGENCE, STRICT LIABILITY, CONTRIBUTION, BREACH OF WARRANTY, OR
OTHER LEGAL EQUITABLE THEORY ANY DIRECT OR INDIRECT DAMAGES OR EXPENSES
INCLUDING BUT NOT LIMITED TO ANY INCIDENTAL, SPECIAL, INDIRECT, PUNITIVE OR
CONSEQUENTIAL DAMAGES, LOST PROFITS OR LOST DATA, COST OF PROCUREMENT OF
SUBSTITUTE GOODS, TECHNOLOGY, SERVICES, OR ANY CLAIMS BY THIRD PARTIES
(INCLUDING BUT NOT LIMITED TO ANY DEFENSE THEREOF), OR OTHER SIMILAR COSTS.
 *******************************************************************************/

#ifndef _APP_WSS_H
#define _APP_WSS_H

#include "app_eth.h"

typedef enum
{
    /* Application's state machine's initial state. */
    APP_WSS_STATE_INIT=0,
    APP_WSS_STATE_WAIT_CONNECTION,
    APP_WSS_STATE_CONNECTED,
    APP_WSS_STATE_DISCONNECTED,        
    /* TODO: Define states used by the application state machine. */

} APP_WSS_STATES;

typedef enum
{
    APP_WSS_DATA_DEVICE_ADD=0,
    APP_WSS_DATA_DEVICE_UPDATE,
    APP_WSS_DATA_DEVICE_REMOVE,
} APP_WSS_DATA_CMD;

typedef struct
{
    APP_WSS_STATES state;
    uint8_t connection_status[SYS_WSS_MAX_NUM_CLIENTS];        
}APP_WSS_CONNECTION;

#define SENSOR_NEW_DEV_HEADER "{\"cmd\":\"device_add\",\"device\":{\"id\":%d,\"name\":\"%s\",\"model\":\"%s\",\"MAC\":\"%02X:%02X:%02X:%02X:%02X:%02X\"}}\0"

#define SENSOR_DATA_HEADER "{\"cmd\":\"device_update\",\"id\":%d,\"parentMAC\":\"%02X:%02X:%02X:%02X:%02X:%02X\",\"temp\":%d,\"battery\":%d,\"button\":%d,\"r\":%d,\"g\":%d,\"b\":%d}\0"

#define SENSOR_REMOVE_DEV_HEADER "{\"cmd\":\"device_remove\",\"id\":%d]}\0"

#define SCAN_DATA_HEADER "{\"cmd\":\"scan_result\",\"clientId\":1,\"scan\":["
#define SCAN_DATA_TEMPLATE "{\"id\":\"%02X:%02X\",\"name\":\"%s\"}"
#define SCAN_DATA_END "]}\0"


void wss_app_init (void);

void wss_user_callback(uint32_t event, void *data, int32_t clientIndex, void *cookie);
//void wss_user_callback(SYS_WSS_EVENTS event, void *data, int32_t clientIndex, void *cookie);

#endif /* _APP_WSS_H */
