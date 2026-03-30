/*******************************************************************************
  MPLAB Harmony Application Source File

  Company:
    Microchip Technology Inc.

  File Name:
    app_rnbd.c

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
#include "definitions.h"
#include "app_rnbd.h"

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
    This structure should be initialized by the APP_RNBD_Initialize function.

    Application strings and buffers are be defined outside this structure.
*/

APP_RNBD_DATA app_rnbdData;
SENSOR_DATA   local_data;
extern uint8_t sw_status;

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
void APP_RNBD_Timer_Callback (uintptr_t context)
{
    printf ("[RNBD] Time to Transmit\n\r");
    local_data.buttons = sw_status;
    local_data.ext_sensor++;
    if ((BT_STATUS_IND1_Get() == 1) && (BT_STATUS_IND2_Get() == 1))
    {
        printf ("[RNBD] Connected\n\r");
        sprintf (app_rnbdData.rnbd_buffer_tx,"$%04X%04X%04X%04X",local_data.battery,local_data.temperature,local_data.buttons,local_data.ext_sensor);
        printf ("%s\n\r",app_rnbdData.rnbd_buffer_tx);
        SERCOM0_USART_Write (app_rnbdData.rnbd_buffer_tx,17);
    }
}
/*******************************************************************************
  Function:
    void APP_RNBD_Initialize ( void )

  Remarks:
    See prototype in app_rnbd.h.
 */

void APP_RNBD_Initialize ( void )
{
    /* Place the App state machine in its initial state. */
    app_rnbdData.state = APP_RNBD_STATE_INIT;



    /* TODO: Initialize your application's state machine and other
     * parameters.
     */
}


/******************************************************************************
  Function:
    void APP_RNBD_Tasks ( void )

  Remarks:
    See prototype in app_rnbd.h.
 */

void APP_RNBD_Tasks ( void )
{

    /* Check the application's current state. */
    switch ( app_rnbdData.state )
    {
        /* Application's initial state. */
        case APP_RNBD_STATE_INIT:
        {
            bool appInitialized = true;


            if (appInitialized)
            {   
                printf("[RNBD] Init\n\r");
                //sysObj.sysTime = SYS_TIME_Initialize(SYS_TIME_INDEX_0, (SYS_MODULE_INIT *)&sysTimeInitData);
                SYS_TIME_HANDLE handle = SYS_TIME_CallbackRegisterMS(APP_RNBD_Timer_Callback, (uintptr_t)0, 1000, SYS_TIME_PERIODIC);              
                local_data.battery = 3300;
                local_data.temperature = 380;
                local_data.buttons = 0;
                local_data.ext_sensor = 0;
                
                if (handle != SYS_TIME_HANDLE_INVALID)
                {

                }
                app_rnbdData.state = APP_RNBD_STATE_SERVICE_TASKS;
            }
            break;
        }

        case APP_RNBD_STATE_SERVICE_TASKS:
        {
            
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
