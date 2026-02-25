/*******************************************************************************
  MPLAB Harmony Application Source File

  Company:
    Microchip Technology Inc.

  File Name:
    app_led.c

  Summary:
    This file contains the source code for the MPLAB Harmony application.

  Description:
    This file contains the source code for the MPLAB Harmony application.  It
    implements the logic of the application's state machine and it may call
    API routines of other MPLAB Harmony modules in the system, such as drivers,
    system services, and middleware.  However, it does not call any of the
    system interfaces (such as the "Initialize" and "Tasks" functions) of any of
    the modules in the system or make any assumptions about when those functions
    are called.  That is the responsibility of the configuration-specific system
    files.
 *******************************************************************************/

// *****************************************************************************
// *****************************************************************************
// Section: Included Files
// *****************************************************************************
// *****************************************************************************

#include "app_led.h"
#include "definitions.h"

// *****************************************************************************
// *****************************************************************************
// Section: Global Data Definitions
// *****************************************************************************
// *****************************************************************************

// *****************************************************************************
/* Application Data

  Summary:
    Holds application data

  Description:
    This structure holds the application's data.

  Remarks:
    This structure should be initialized by the APP_LED_Initialize function.

    Application strings and buffers are be defined outside this structure.
*/

APP_LED_DATA app_ledData;

SENSOR_DATA local_sensor;
SENSOR_DATA remote_sensor[10];

// *****************************************************************************
// *****************************************************************************
// Section: Application Callback Functions
// *****************************************************************************
// *****************************************************************************

/* TODO:  Add any necessary callback functions.
*/

// *****************************************************************************
// *****************************************************************************
// Section: Application Local Functions
// *****************************************************************************
// *****************************************************************************


/* TODO:  Add any necessary local functions.
*/


// *****************************************************************************
// *****************************************************************************
// Section: Application Initialization and State Machine Functions
// *****************************************************************************
// *****************************************************************************

/*******************************************************************************
  Function:
    void APP_LED_Initialize ( void )

  Remarks:
    See prototype in app_led.h.
 */

void APP_LED_Initialize ( void )
{
    /* Place the App state machine in its initial state. */
    app_ledData.state = APP_LED_STATE_INIT;
    local_sensor.nwk_id = 0;
    local_sensor.buttons = 0;
    local_sensor.counter = 0;
    local_sensor.temperature = 330;
    local_sensor.battery = 2700;
    local_sensor.led = 1;
    sprintf (local_sensor.name, "ETH_GW"); 
    sprintf (local_sensor.model,"PIC32CX-BZ6");

    /* TODO: Initialize your application's state machine and other
     * parameters.
     */
}


/******************************************************************************
  Function:
    void APP_LED_Tasks ( void )

  Remarks:
    See prototype in app_led.h.
 */

void APP_LED_Tasks ( void )
{

    /* Check the application's current state. */
    switch ( app_ledData.state )
    {
        /* Application's initial state. */
        case APP_LED_STATE_INIT:
        {
            bool appInitialized = true;


            if (appInitialized)
            {
                SYS_CONSOLE_PRINT("[LED] APP Init\n\r");
                app_ledData.state = APP_LED_STATE_SERVICE_TASKS;
            }
            break;
        }

        case APP_LED_STATE_SERVICE_TASKS:
        {
            if (local_sensor.led == 1)
            {
                RGB_LED_GREEN_On();
                local_sensor.led = 0;
            }else{
                RGB_LED_GREEN_Off();
                local_sensor.led = 1;
            }    
            
            local_sensor.counter = 0;    
            local_sensor.buttons = 0;
            if (!SWITCH1_Get())
                local_sensor.buttons += 1;
            if (!SWITCH2_Get())
                local_sensor.buttons += 2;
            
            
//            sprintf (wss_msg,"TEMP=%d\n\r",count++);
//            SYS_WSS_sendMessage(1, SYS_WSS_FRAME_TEXT, wss_msg, 10 , 0);
            break;
        }

        /* TODO: implement your application state machine.*/


        /* The default state should never be executed. */
        default:
        {
            /* TODO: Handle error in application's state machine. */
            break;
        }
    }
}


/*******************************************************************************
 End of File
 */
