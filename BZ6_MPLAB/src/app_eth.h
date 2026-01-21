/*******************************************************************************
  MPLAB Harmony Application Header File

  Company:
    Microchip Technology Inc.

  File Name:
    app_eth.h

  Summary:
    This header file provides prototypes and definitions for the application.

  Description:
    This header file provides function prototypes and data type definitions for
    the application.  Some of these are required by the system (such as the
    "APP_ETH_Initialize" and "APP_ETH_Tasks" prototypes) and some of them are only used
    internally by the application (such as the "APP_ETH_STATES" definition).  Both
    are defined here for convenience.
*******************************************************************************/

#ifndef _APP_ETH_H
#define _APP_ETH_H

// *****************************************************************************
// *****************************************************************************
// Section: Included Files
// *****************************************************************************
// *****************************************************************************

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
#include "configuration.h"
#include "definitions.h" 
#include "tcpip/tcpip.h"


// DOM-IGNORE-BEGIN
#ifdef __cplusplus  // Provide C++ Compatibility

extern "C" {

#endif
// DOM-IGNORE-END

// *****************************************************************************
// *****************************************************************************
// Section: Type Definitions
// *****************************************************************************
// *****************************************************************************
#define APP_SYS_FS_NVM_VOL          "/dev/nvma1"
#define APP_SYS_FS_MOUNT_POINT      "/mnt/mchpSite1"
#define APP_SYS_FS_TYPE             MPFS2
#define APP_SYS_FS_TYPE_STRING      "MPFS2"
// *****************************************************************************
/* Application states

  Summary:
    Application states enumeration

  Description:
    This enumeration defines the valid application states.  These states
    determine the behavior of the application at various times.
*/

typedef enum
{
/* The application mounts the disk. */
    APP_ETH_PRE_INIT = 0,
    
    APP_ETH_MOUNT_DISK,

    /* In this state, the application waits for the initialization of the TCP/IP stack
       to complete. */
    APP_ETH_TCPIP_WAIT_INIT,

    /* The application configures the Wi-Fi settings. */
    APP_ETH_WIFI_CONFIG,

    /* In this state, the application runs the Wi-Fi prescan. */
    APP_ETH_WIFI_PRESCAN,

    /* In this state, the application enables TCP/IP modules such as DHCP, NBNS and mDNS
       in all available interfaces. */
    APP_ETH_TCPIP_MODULES_ENABLE,

    /* In this state, the application can do TCP/IP transactions. */
    APP_ETH_TCPIP_TRANSACT,

    /* In this state, the application performs module FW update over the air. */
    APP_ETH_FW_OTA_UPDATE,

    /* In this state, the application waits till FW update gets completed. */
    APP_ETH_WAIT_FOR_FW_UPDATE,

    APP_ETH_TCPIP_ERROR,

} APP_ETH_STATES;


// *****************************************************************************
/* Application Data

  Summary:
    Holds application data

  Description:
    This structure holds the application's data.

  Remarks:
    Application strings and buffers are be defined outside this structure.
 */

typedef struct
{
    /* SYS_FS file handle */
    SYS_FS_HANDLE fileHandle;
    /* The application's current state */
    APP_ETH_STATES state;

     TCP_SOCKET              socket;

} APP_ETH_DATA;

// *****************************************************************************
// *****************************************************************************
// Section: Application Callback Routines
// *****************************************************************************
// *****************************************************************************
/* These routines are called by drivers when certain events occur.
*/

// *****************************************************************************
// *****************************************************************************
// Section: Application Initialization and State Machine Functions
// *****************************************************************************
// *****************************************************************************

/*******************************************************************************
  Function:
    void APP_ETH_Initialize ( void )

  Summary:
     MPLAB Harmony application initialization routine.

  Description:
    This function initializes the Harmony application.  It places the
    application in its initial state and prepares it to run so that its
    APP_ETH_Tasks function can be called.

  Precondition:
    All other system initialization routines should be called before calling
    this routine (in "SYS_Initialize").

  Parameters:
    None.

  Returns:
    None.

  Example:
    <code>
    APP_ETH_Initialize();
    </code>

  Remarks:
    This routine must be called from the SYS_Initialize function.
*/

void APP_ETH_Initialize ( void );


/*******************************************************************************
  Function:
    void APP_ETH_Tasks ( void )

  Summary:
    MPLAB Harmony Demo application tasks function

  Description:
    This routine is the Harmony Demo application's tasks function.  It
    defines the application's state machine and core logic.

  Precondition:
    The system and application initialization ("SYS_Initialize") should be
    called before calling this.

  Parameters:
    None.

  Returns:
    None.

  Example:
    <code>
    APP_ETH_Tasks();
    </code>

  Remarks:
    This routine must be called from SYS_Tasks() routine.
 */

void APP_ETH_Tasks( void );


// HTTP application processing
#if defined(TCPIP_STACK_USE_HTTP_NET_SERVER)
#include "http_net_print.h"
#endif // defined(TCPIP_STACK_USE_HTTP_NET_SERVER)

//DOM-IGNORE-BEGIN
#ifdef __cplusplus
}
#endif
//DOM-IGNORE-END

#endif /* _APP_ETH_H */

/*******************************************************************************
 End of File
 */

