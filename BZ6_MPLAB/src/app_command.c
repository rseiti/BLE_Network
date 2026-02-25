/* ************************************************************************** */
/** Descriptive File Name

  @Company
    Company Name

  @File Name
    app_command.c

  @Summary
    Brief description of the file.

  @Description
    Describe the purpose of this file.
 */
/* ************************************************************************** */

#include "definitions.h"   // Harmony system definitions
#include "app_command.h"
#include <string.h>
#include <stdlib.h>
#include "app.h"
#include "app_ble_handler.h"

extern CONNECTION_DATA_DEF scan_data[MAX_PERIPHERAL_DEVICES];
extern uint32_t scan_completed;
extern uint32_t scan_index;



/* Handler: led_on */
static void _LED_On_Command(SYS_CMD_DEVICE_NODE* pCmdIO,
                            int argc, char** argv)
{
    if (argc < 2)
    {
        SYS_CONSOLE_PRINT("Uso: led_on <n>\r\n");
        return;
    }

    int led = atoi(argv[1]);

    switch (led)
    {
        case 1: RGB_LED_BLUE_On(); break;
        case 2: RGB_LED_RED_On(); break;
        default:
            SYS_CONSOLE_PRINT("LED invalido\r\n");
            return;
    }

    SYS_CONSOLE_PRINT("LED %d ligado\r\n", led);
}

/* Handler: led_off */
static void _LED_Off_Command(SYS_CMD_DEVICE_NODE* pCmdIO,
                             int argc, char** argv)
{
    if (argc < 2)
    {
        SYS_CONSOLE_PRINT("Uso: led_off <n>\r\n");
        return;
    }

    int led = atoi(argv[1]);

    switch (led)
    {
        case 1: RGB_LED_BLUE_Off(); break;
        case 2: RGB_LED_RED_Off(); break;
        default:
            SYS_CONSOLE_PRINT("LED invalido\r\n");
            return;
    }

    SYS_CONSOLE_PRINT("LED %d desligado\r\n", led);
}

static void _BLE_Start_Scan(SYS_CMD_DEVICE_NODE* pCmdIO,
                             int argc, char** argv)
{
    APP_Ble_Start_Scan();
    SYS_CONSOLE_PRINT("Command Start Scan\r\n");
    scan_completed = 0;
    scan_index = 0;
}

static void _BLE_List_Scan(SYS_CMD_DEVICE_NODE* pCmdIO,
                             int argc, char** argv)
{
    APP_Ble_Scan_List ();
}

static void _BLE_Connect_Device(SYS_CMD_DEVICE_NODE* pCmdIO,
                             int argc, char** argv)
{
     int dev = atoi(argv[1]);
     APP_Ble_Connect_device (dev);
     SYS_CONSOLE_PRINT("Command Connect Device %d\r\n", dev);
}

static void _BLE_List_Devices(SYS_CMD_DEVICE_NODE* pCmdIO,
                             int argc, char** argv)
{
     //SYS_CONSOLE_PRINT("Connected Device list Scan\r\n");
    APP_Ble_Connected_List();
}

static void _BLE_Send_message(SYS_CMD_DEVICE_NODE* pCmdIO,
                             int argc, char** argv)
{
     SYS_CONSOLE_PRINT("Send message to Device\r\n");
     int dev = atoi(argv[1]);
     APP_Ble_Send_Message(dev);
}

static void _BLE_Send_Remote_Command (SYS_CMD_DEVICE_NODE* pCmdIO,
                             int argc, char** argv)
{
    uint8_t index = atoi(argv[1]);
    uint8_t command = atoi(argv[2]);
    uint8_t remote_index = atoi(argv[3]);
    SYS_CONSOLE_PRINT("Send Command to Device\r\n");
    APP_Ble_Send_Remote_Command (index,command,remote_index);
}

static const SYS_CMD_DESCRIPTOR appCmdTbl[] =
{
    { "led_on",  _LED_On_Command,  ": Liga um LED -> led_on <n>"  },
    { "led_off", _LED_Off_Command, ": Desliga um LED -> led_off <n>" },
    { "ble_scan", _BLE_Start_Scan, ": Start BLE Scan <n>" },
    { "ble_scan_list", _BLE_List_Scan, ": Tabela de dispositivos scaneados <n>" },
    { "ble_connect", _BLE_Connect_Device, ": Conecta dispositivo da Lista de scan <n>" },
    { "ble_list", _BLE_List_Devices, ": Tabela de dispositivos conectados <n>" },
    { "ble_send", _BLE_Send_message, ": Envia mensagem para dispositivo <n>" },
    { "ble_command", _BLE_Send_Remote_Command, ": Envia Comandos para dispositivo <n> <c> - n-index; c-comando" }
};

void APP_Commands_Register(void)
{
    SYS_CMD_ADDGRP(appCmdTbl,
                   sizeof(appCmdTbl) / sizeof(SYS_CMD_DESCRIPTOR),
                   "led",
                   ": Comandos para controle de LEDs");
}

/* *****************************************************************************
 End of File
 */
