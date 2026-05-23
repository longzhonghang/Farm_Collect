#include "main.h"

int fputc(int ch, FILE *f)
{
    uint32_t timeout = 10000;
    while(USART_GetFlagStatus(USART2, USART_FLAG_TXE) == RESET && timeout--)
    {
        __asm__ volatile ("nop");
    }
    if(timeout > 0) 
    {
        USART_SendData(USART2, (uint8_t)ch);
    }
    return ch;
}

uint8_t lora_data1[7];
char hex_buffer[32] = {0};
Wife_Data wife_data={0};
Lora_Data lora_data={0};
extern DHT11_DATA_TYPEDEF dht11_data;

static uint8_t dht_temp = 0;  
static uint8_t dht_humi = 0; 

void Lora_Pack_Hex_Stream(void)
{
    lora_data1[0] = 0x00;  
    lora_data1[1] = 0x01;  
    lora_data1[2] = 0x02; 
    
    DHT11_Read_Data(&dht_temp, &dht_humi);
    
    lora_data1[3] = dht_temp; 
    lora_data1[4] = dht_humi; 
    lora_data1[5] = (unsigned char)TS_GetData();  
    lora_data1[6] = (unsigned char)TS1_GetVoltage();
    unsigned short crc_result = crc16(lora_data1 + 3, 4);
    memcpy(lora_data.main_data, lora_data1, 7); 
    lora_data.main_data[7] = (unsigned char)(crc_result >> 8); 
    lora_data.main_data[8] = (unsigned char)(crc_result & 0xFF); 
    
    Usart_Send_loradata(lora_data.main_data,9);
    printf("16进制字节流打包完成（9字节）：");
    for(int i=0; i<9; i++)
    {
        printf("0x%02X ", lora_data.main_data[i]);
    }
    printf("\n"); 
}

int main(void)
{ 
    HardLayer_init();
    DHT11_Init();    
    GPIO_WriteBit(GPIOA, GPIO_Pin_7, Bit_RESET); // M0=0
    GPIO_WriteBit(GPIOA, GPIO_Pin_8, Bit_RESET);   // M1=1
    while(1)
    {
        if(time_flag==1)
        {
            led1_out;
            led2_out;
            led3_out;
            led1_on;
            led2_on;
            led3_on;
            Lora_Pack_Hex_Stream();
            led1_out;
            led2_out;
            led3_out;
            time_flag=0;
        }
    }
}
