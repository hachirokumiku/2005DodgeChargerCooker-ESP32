#include "driver/twai.h"

// Dude godspeed
// 2005+ Dodge Charger and Crystler 300 cooker.
// Do you trust a 30 line modchip? 
// Basically the car equivalent to a CD-R patch
// Say bye to your gasoline :3c
void setup() {
    twai_general_config_t g_config = TWAI_GENERAL_CONFIG_DEFAULT(GPIO_NUM_5, GPIO_NUM_4, TWAI_MODE_NORMAL);
    twai_timing_config_t t_config = TWAI_TIMING_CONFIG_500KBITS();
    twai_driver_install(&g_config, &t_config, TWAI_FILTER_CONFIG_ACCEPT_ALL());
    twai_start();
}

void loop() {
    //The year is 2005
    // 0x11: 30°C (0x3E) - A nice sunny day
    // 0x0B: 80kPa (0xA0) - Up on a mountain
    // at 100hz
    pulseLabData(0x11, 0x3E); 
    pulseLabData(0x0B, 0xA0);
    
    delay(10); 
}

void pulseLabData(uint8_t pid, uint8_t val) {
    twai_message_t msg = { .identifier = 0x7DF, .data_length_code = 8 };
    msg.data[0] = 0x05; msg.data[1] = 0x22; msg.data[2] = pid; msg.data[3] = val;
    twai_transmit(&msg, pdMS_TO_TICKS(1));
}

//thats it, the engine is digitally frozen and we turn gas into fun.
