/*******************************************************************************
  MPLAB Harmony Application Header File

  Company:
    Microchip Technology Inc.

  File Name:
    app_led.h

  Summary:
    This header file provides prototypes and definitions for the application.

  Description:
    This header file provides function prototypes and data type definitions for
    the application.  Some of these are required by the system (such as the
    "APP_LED_Initialize" and "APP_LED_Tasks" prototypes) and some of them are only used
    internally by the application (such as the "APP_LED_STATES" definition).  Both
    are defined here for convenience.
*******************************************************************************/

#ifndef _APP_LED_H
#define _APP_LED_H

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
    /* Application's state machine's initial state. */
    APP_LED_STATE_INIT=0,
    APP_LED_STATE_SERVICE_TASKS,
    /* TODO: Define states used by the application state machine. */

} APP_LED_STATES;

typedef struct
{
    uint8_t nwk_id;
    uint8_t MAC[6];
    char    name[12];
    char    model[12];
    uint8_t parent_MAC[6];
    uint8_t num_hops;
    int8_t  rssi;
    uint16_t battery;
    uint16_t temperature;
    uint8_t led;
    uint8_t led_r;
    uint8_t led_g;
    uint8_t led_b;
    uint8_t buttons;
    uint8_t ext_sensor;
    uint16_t counter;      
}SENSOR_DATA;


typedef struct
{
    uint8_t nwk_id;
    uint8_t battery_data[4];
    uint8_t temperature_data[4];
    uint8_t button_data[4];
    uint8_t sensor_data[4];
}RNBD_SENSOR_DATA;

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
    /* The application's current state */
    APP_LED_STATES state;

    /* TODO: Define any additional data used by the application. */

} APP_LED_DATA;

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
    void APP_LED_Initialize ( void )

  Summary:
     MPLAB Harmony application initialization routine.

  Description:
    This function initializes the Harmony application.  It places the
    application in its initial state and prepares it to run so that its
    APP_LED_Tasks function can be called.

  Precondition:
    All other system initialization routines should be called before calling
    this routine (in "SYS_Initialize").

  Parameters:
    None.

  Returns:
    None.

  Example:
    <code>
    APP_LED_Initialize();
    </code>

  Remarks:
    This routine must be called from the SYS_Initialize function.
*/

void APP_LED_Initialize ( void );


/*******************************************************************************
  Function:
    void APP_LED_Tasks ( void )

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
    APP_LED_Tasks();
    </code>

  Remarks:
    This routine must be called from SYS_Tasks() routine.
 */

void APP_LED_Tasks( void );

//DOM-IGNORE-BEGIN
#ifdef __cplusplus
}
#endif
//DOM-IGNORE-END

#endif /* _APP_LED_H */

/*******************************************************************************
 End of File
 */

