/*
 * Purpose: This file includes setting for the SPI communication. The command_lookup
 * has the hex address and the length (numbers of parameters) for each command. 
*/
#include <SPI.h>
#include <Adafruit_ST7789.h> 
#include "TransferSPI.h"

SPISettings settings = SPISettings(20000000, MSBFIRST, SPI_MODE0);

#define ST7789V 240
SAMPLE command_lookup[ST7789V] 
{
    // 0 NOP
    {
        .address =0X00,
        .length = 1,
    },
    // 1 SWRESET
    {
        .address=0x01,
        .length=1,

    },
    // 2 RD_ID
    {
        .address=0x04,
        .length=5, 
    },
    // 3 RD_DIS
    {
        .address=0x09,
        .length=6,
    },
    // 4 RD_DIS_PW
    {
        .address=0x0A,
        .length=3,
    },
    // 5 RD_DIS_MADCTL
    {
        .address=0x0B,
        .length=3,
    },
     //6 RD_DIS_COLMOD
    {
        .address=0x0C,
        .length=3,
    },
      //7 RD_DD_IM
    {
        .address=0x0D,
        .length=3,
    },
      //8 RD_DIS_SM
    {
        .address=0x0E,
        .length=3,
    },
        //9 READ_DD_SDR
    {
        .address=0x0F,
        .length=3,
    },
        //10 SLEEP_IN
    {
        .address=0x10,
        .length=1,
    },
        //11 SLEEP_OUT
    {
        .address=0x11,
        .length=1,
    },
        //12 PT_DIS_ON
    {
        .address=0x12,
        .length=1,
    },
        //13 NOR_DIS_ON
    {
        .address=0x13,
        .length=1,
    },
        //14 DIS_INV_OFF
    {
        .address=0x20,
        .length=1,
    },
        //15 DIS_INV_ON
    {
        .address=0x21,
        .length=1,
    },
        //16 GAM_SET
    {
        .address=0x26,
        .length=2,
    },
        //17 TURN_OFF_DIS
    {
        .address=0x28,
        .length=1,
    },
        //18 TURN_ON_DIS
    {
        .address=0x29,
        .length=1,
    },
        //19 COL_ADD
    {
        .address=0x2A,
        .length=5,
    },
        //20 ROW_ADD
    {
        .address=0x2B,
        .length=5,
    },
        //21 MEMO_WRI
    {
        .address=0x2C,
        .length=320, //what length for data
    },
        //22 MEMO_REA
    {
        .address=0x2E,
        .length=320, //what length for data
    },
        //23 PAR_ARE
    {
        .address=0x30,
        .length=5, 
    },
        //24 VER_SCRO_DEF
    {
        .address=0x33,
        .length=7, 
    },
        //25 TEA_EFF_LIN_OFF
    {
        .address=0x34,
        .length=1, 
    },
        //26 TEA_EFF_LIN_ON
    {
        .address=0x35,
        .length=2, 
    },
        //27 MEMO_ACCESS
    {
        .address=0x36,
        .length=2, 
    },
        //28 VER_SCROL_ADD_RAM
    {
        .address=0x37,
        .length=3, 
    },
        //29 IDLE_MO_OFF
    {
        .address=0x38,
        .length=2, 
    },
        //30 IDLE_MO_ON
    {
        .address=0x39,
        .length=2, 
    },
        //31 INTER_PIX_FOR
    {
        .address=0x3A,
        .length=2, 
    },
        //32 WRI_MEM_CON
    {
        .address=0x3C,
        .length=320, 
    },
        //33 REA_MEM_CON
    {
        .address=0x3E,
        .length=320, 
    },
        //34 SET_TEAR_SCAN
    {
        .address=0x44,
        .length=3, 
    },
        //35 GET_SCAN_LINE
    {
        .address=0x45,
        .length=4, 
    },
        //36 WRI_DIS_BRI
    {
        .address=0x51,
        .length=2, 
    },
        //37 REA_DIS_BRI_VAL
    {
        .address=0x52,
        .length=3, 
    },
        //38 WRI_CTRL_DIS
    {
        .address=0x53,
        .length=2, 
    },
        //39 REA_CTRL_VAL_DIS
    {
        .address=0x54,
        .length=3, 
    },
        //40 WRI_CON_ADAP_BRI_CC
    {
        .address=0x55,
        .length=2, 
    },
        //41 REA_CON_ADAP_BRI_CC
    {
        .address=0x56,
        .length=3, 
    },
        //42 WRI_CABC
    {
        .address=0x5E,
        .length=2, 
    },
        //43 REA_CABC
    {
        .address=0x5F,
        .length=3, 
    },
        //44 REA_BRI_CTRL_SELF_DIA
    {
        .address=0x68,
        .length=3, 
    },
        //45 REA_ID1
    {
        .address=0xDA,
        .length=3, 
    },
        //46 REA_ID2
    {
        .address=0xDB,
        .length=3, 
    },
        //47 REA_ID3
    {
        .address=0xDC,
        .length=3, 
    },
        //48 RAM_CTRL
    {
        .address=0xB0,
        .length=3, 
    },
        //49 RGB_CTRL
    {
        .address=0xB1,
        .length=4, 
    },
        //50 POR_SET
    {
        .address=0xB2,
        .length=6, 
    },
        //51 FRA_CTRL
    {
        .address=0xB3,
        .length=4, 
    },
        //52 PAR_CTRL
    {
        .address=0xB5,
        .length=2, 
    },
        //53 GATE_CTRL_VGH_VGL
    {
        .address=0xB7,
        .length=2, 
    },
        //54 GATE_TIME_ADJ
    {
        .address=0xB8,
        .length=5, 
    },
        //55 DIG_GAM_ENA
    {
        .address=0xBA,
        .length=2, 
    },
        //56 VCOMS_SET
    {
        .address=0xBB,
        .length=2, 
    },
        //57 LCM_CTRL
    {
        .address=0xC0,
        .length=2, 
    },
        //58 ID_COD_SET
    {
        .address=0xC1,
        .length=4, 
    },
        //59 VDV_VDR
    {
        .address=0xC2,
        .length=3, 
    },
        //60 VRH_SET
    {
        .address=0xC3,
        .length=2, 
    },
        //61 VDV_SET
    {
        .address=0xC4,
        .length=2, 
    },
        //62 VCOM_OFF_SET
    {
        .address=0xC5,
        .length=2, 
    },
        //63 FRA_CTRL_NOR
    {
        .address=0xC6,
        .length=2, 
    },
        //64 CABC_CTRL
    {
        .address=0xC7,
        .length=2, 
    },
        //65 REG_VAL_SEL_1
    {
        .address=0xC8,
        .length=2, 
    },
        //66 REG_VAL_SEL_2
    {
        .address=0xCA,
        .length=2, 
    },
        //67 PMW_FREQ
    {
        .address=0xCC,
        .length=2, 
    },
        //68 POW_CTRL_1
    {
        .address=0xD0,
        .length=3, 
    },
        //69 VAP_VAN
    {
        .address=0xD2,
        .length=2, 
    },
        //70 COM_2_ENA
    {
        .address=0xDF,
        .length=5, 
    },
        //71 POS_VOL_GAM_CTRL
    {
        .address=0xE0,
        .length=15, 
    },
        //72 NEG_VOL_GAM_CTRL
    {
        .address=0xE1,
        .length=15, 
    },
        //73 DIG_RAM_RED
    {
        .address=0xE2,
        .length=65, 
    },
        //74 DIG_RAM_BLUE
    {
        .address=0xE3,
        .length=65, 
    },
        //75 GATE_CTRL
    {
        .address=0xE4,
        .length=4, 
    },
        //76 SPI2_ENA
    {
        .address=0xE7,
        .length=2, 
    },
        //77 POW_CTRL_2
    {
        .address=0xE8,
        .length=2, 
    },
      //78 EQUA_TIM_CTRL
    {
        .address=0xE9,
        .length=4, 
    },
        //79 PRO_MODE_CTRL
    {
        .address=0xEC,
        .length=2, 
    },
        //80 PRO_MODE_ENA
    {
        .address=0xFA,
        .length=5, 
    },
        //81 NVM_SET
    {
        .address=0xFC,
        .length=3, 
    },
        //82 PRO_ACT
    {
        .address=0xFE,
        .length=3,  
    },
};

int send_lcd_register(Index idx, uint8_t* buffer_send)
{
    const SAMPLE* sample =&command_lookup[idx];
    int idy=0;
    int status =0;
    Serial.println("send_lcd_register -> Sending register...\n");

    digitalWrite(TFT_DATA_COMMAND,LOW);
    digitalWrite(TFT_CHIP_SELECT, LOW);
    delay(5);
    SPI.transfer(sample->address);

    //Read data into the buffer. 
    //The data length will change per command structure (based on the length that defined)
    //Draw the data through the buffer
    for (idy = 0; idy<sample->length; idy++)
    {
        buffer_send[idy]= SPI.transfer(0x00);
        Serial.print("buffer: "); Serial.println(buffer_send[idy],HEX);   
        delay(1);
    }

    delay(5);
    SPI.endTransaction();
    digitalWrite(TFT_CHIP_SELECT,HIGH);

    return status;

}

int read_lcd_register(Index idx, uint8_t* buffer_read)
{
    const SAMPLE* sample =&command_lookup[idx];
    int idy=0;
    int status =0;
    Serial.println("read_lcd_register -> Reading register...\n");

    digitalWrite(TFT_DATA_COMMAND,LOW);
    digitalWrite(TFT_CHIP_SELECT, LOW);
    delay(5);
    SPI.transfer(sample->address);

    //Read data into the buffer. 
    //The data length will change per command structure (based on the length that defined)
    //Draw the data through the buffer
    for (idy = 0; idy<sample->length; idy++)
    {
        buffer_read[idy]= SPI.transfer(0x00);
        Serial.print("buffer: "); Serial.println(buffer_read[idy],HEX);   
        delay(1);
    }
    delay(5);
    SPI.endTransaction();
    digitalWrite(TFT_CHIP_SELECT,HIGH);

    return status;
}