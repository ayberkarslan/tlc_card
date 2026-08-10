#ifndef YRT_API_H
#define YRT_API_H



/*
typedef struct{


//delay fonksiyonu
void (*delay_ms)(uint32_t period);

}japi;

void yrt_delay(){

    
}
*/


typedef struct{

	int 		frequency;
    uint8_t		spredingFactor;
	uint8_t		bandWidth;
    uint8_t     power;

}yrt_LoRa_conf_t;




//lora prototypes

uint8_t yrt_LoRa_init(const yrt_LoRa_conf_t *config);

uint8_t yrt_LoRa_Transmit(const uint8_t *data, uint8_t length, uint16_t timeout);

uint8_t yrt_LoRa_Receive(uint8_t *send_data, uint8_t length, uint16_t timeout);



#endif