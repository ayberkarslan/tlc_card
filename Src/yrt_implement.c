#include "yrt_api.h"
#include "LoRa.h"
#include <stdint.h>

// LoRa configuration pins
#define NSS_GPIO_Port     GPIOA
#define NSS_Pin     GPIO_PIN_4
#define RESET_GPIO_Port     GPIOB
#define RESET_Pin     GPIO_PIN_0
#define DIO0_GPIO_Port     GPIOC
#define DIO0_Pin     GPIO_PIN_4




static LoRa my_lora;




//LoRa init

uint16_t yrt_LoRa_init(const yrt_LoRa_conf_t *config){


    my_lora = newLoRa();

    my_lora.CS_port         = NSS_GPIO_Port;
    my_lora.CS_pin          = NSS_Pin;
    my_lora.reset_port      = RESET_GPIO_Port;
    my_lora.reset_pin       = RESET_Pin;
    my_lora.DIO0_port       = DIO0_GPIO_Port;
    my_lora.DIO0_pin        = DIO0_Pin;
    my_lora.hSPIx           = &hspi3;

    my_lora.frequency             = config -> frequency;             // default = 433 MHz
    my_lora.spredingFactor        = config ->spredingFactor;            // default = SF_7
    my_lora.bandWidth             = config ->bandWidth;       // default = BW_125KHz
    my_lora.crcRate               = CR_4_8;          // default = CR_4_5
    my_lora.power                 = config ->power;      // default = 20db
    my_lora.overCurrentProtection = 130;             // default = 100 mA
    my_lora.preamble              = 10;              // default = 8;


    return LoRa_init(&my_lora);
   
}



// LoRa transmit
uint8_t yrt_LoRa_Transmit(const uint8_t *data, uint8_t length, uint16_t timeout){

LoRa_transmit(&my_lora, (uint8_t*)data, length, timeout);

}


// LoRa receive
uint8_t yrt_LoRa_Receive(uint8_t *send_data, uint8_t length, uint16_t timeout){

    LoRa_startReceiving(&my_lora);
    //uint8_t LoRa_receive(LoRa* _LoRa, uint8_t* data, uint8_t length);
    //şimdilik dursun burası, asıl receive fonksiyonunu ekleyeceğiz
   
}





