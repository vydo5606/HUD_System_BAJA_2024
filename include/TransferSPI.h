/*
 * Purpose: This is the header file for the TransferSPI.cpp. It includes the
 * definitions for the pin that needed for SPI communication and a table Index that 
 * includes all the commands that can be sent to the display. There are two function 
 * for reading and sending data to the screen.
*/
#pragma once 

#include <SPI.h>

#define TFT_CHIP_SELECT         10
#define TFT_RESET               8 // Or set to -1 and connect to Arduino RESET pin
#define TFT_DATA_COMMAND        9
#define TFT_MOSI                11
#define TFT_MISO                12
#define TFT_SERIAL_CLOCK        13


struct SAMPLE 
{
    uint8_t address;
    int length;
};
enum Index  
{
    NOP=0,
    SWRESET,
    RD_ID,
    RD_DIS,
    RD_DIS_PW,
    RD_DIS_MADCTL,
    RD_DIS_COLMOD,
    READ_DD_IM,
    READ_DD_SM,
    READ_DD_SDR,
    SLEEPIN,
    SLEEPOUT,
    PT_DIS_ON,
    NOR_DIS_ON,
    DIS_INV_OFF,
    DIS_INV_ON,
    GAM_SET,
    TURN_OFF_DIS,
    TURN_ON_DIS,
    COL_ADD,
    ROW_ADD,
    MEMO_WRI,
    MEMO_REA,
    PAR_ARE,
    VER_SCRO_DEF,
    TEA_EFF_LIN_OFF,
    TEA_EFF_LIN_ON,
    MEMO_ACCESS,
    VER_SCROL_ADD_RAM,
    IDLE_MO_OFF,
    IDLE_MO_ON,
    INTER_PIX_FOR,
    WRI_MEM_CON,
    REA_MEM_CON,
    SET_TEAR_SCAN,
    GET_SCAN_LINE,
    WRI_DIS_BRI,
    REA_DIS_BRI_VAL,
    WRI_CTRL_DIS,
    REA_CTRL_VAL_DIS,
    WRI_CON_ADAP_BRI_CC,
    REA_CON_ADP_BRI_CTRL,
    WRI_CABC,
    REA_CABC,
    REA_BRI_CTRL_SELF_DIA,
    REA_ID1,
    REA_ID2,
    REA_ID3,
    RAM_CTRL,
    RGB_CTRL,
    POR_SET,
    FRA_CTRL,
    PAR_CTRL,
    GATE_CTRL_VGH_VGL,
    GATE_TIME_ADJ,
    DIG_GAM_ENA,
    VCOMS_SET,
    LCM_CTRL,
    ID_COD_SET,
    VDV_VDR,
    VRH_SET,
    VDV_SET,
    VCOMS_OFF_SET,
    FRA_CTRL_NOR,
    REG_VAL_SEL_1,
    REG_VAL_SEL_2,
    PMW_FREQ,
    POW_CTRL_1,
    VAP_VAN,
    COM_2_ENA,
    POS_VOL_GAM_CTRL,
    NEG_VOL_GAM_CTRL,
    DIG_GAM_RED,
    DIG_GAM_BLUE,
    GATE_CTRL,
    SPI2_ENA,
    POW_CTRL_2,
    EQUA_TIM_CTRL,
    PRO_MODE_CTRL,
    PRO_MODE_ENA,
    NVM_SET,
    PRO_ACT
};

int send_lcd_register(Index idx, uint8_t* buffer_send);
int read_lcd_register(Index idx, uint8_t* buffer_read);