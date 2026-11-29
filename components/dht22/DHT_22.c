#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_timer.h"
#include <inttypes.h>
#include "driver/gpio.h"
#include "esp_rom_sys.h"
#include <math.h>
#include "include/dht22.h"
#include <stdbool.h>

#define LOW 0
#define HIGH 1
#define DHT_TIMEOUT_US 200
#define TIMEOUT -1
#define CHECKSUM_FAILURE -2

static int wait_while_level(int level);
static int dht22_start(void);
static int dht22_receive(uint16_t transmission_time[80]);
static int dht22_decode(float *humidity, float *temperature, uint16_t transmission_time[80]);
static int checksum(uint8_t data[]);



static float humidity = NAN;
static float temperature = NAN;
static gpio_num_t dht_data_pin;

int dht22_init(gpio_num_t pin){

    if(GPIO_IS_VALID_OUTPUT_GPIO(pin)){
        dht_data_pin = pin;
        return 0;
    }
    else{
        return 1;
    }
}

int dht22_read(void){
    uint16_t transmission_time[80];

    if(dht22_start() == TIMEOUT){
        return TIMEOUT;
    }

    if(dht22_receive(transmission_time) == TIMEOUT){
        return TIMEOUT;
    }

    if(dht22_decode(&humidity, &temperature, transmission_time) == CHECKSUM_FAILURE){
        return CHECKSUM_FAILURE;
    }

    return 0;
}

float dht22_get_humidity(void){
    return humidity;
}

float dht22_get_temperature(void){
    return temperature;
}

//waits for dht22 to change level and checks for timeout
//returns -1 if timeout
int wait_while_level(int level){
    int64_t timeout_timer=esp_timer_get_time();
    while(gpio_get_level(dht_data_pin) == level){
        if( esp_timer_get_time() - timeout_timer > DHT_TIMEOUT_US ){
            return TIMEOUT;
        }
    }
    return 0;
}

    //Starts communication with dht22 and gets ready to receive data
int dht22_start(void){
    //output low for atleast 1ms and high for 20-40us is the start signal for dht22
    gpio_set_direction(dht_data_pin, GPIO_MODE_OUTPUT);
    gpio_set_level(dht_data_pin, LOW);
    esp_rom_delay_us(1100);
    gpio_set_level(dht_data_pin, HIGH);
    esp_rom_delay_us(40);
    //switch to input pullup mode for receiving data
    gpio_set_direction(dht_data_pin, GPIO_MODE_INPUT);
    gpio_set_pull_mode(dht_data_pin, GPIO_PULLUP_ONLY);

    //skipping 80us low and high dht22 starting signals
    if(wait_while_level(LOW) == TIMEOUT){
        return TIMEOUT;
    }
    if(wait_while_level(HIGH) == TIMEOUT){
        return TIMEOUT;
    }
    return 0;
}

//Collects dht22 transmission times which store the 
//temperature and humidity data
int dht22_receive(uint16_t transmission_time[80]){
    int64_t transmission_end, transmission_start;

    for(int i=0; i<80; i=i+2){

    transmission_start = esp_timer_get_time();
    if(wait_while_level(LOW) == TIMEOUT){
        return TIMEOUT;
    }
    transmission_end = esp_timer_get_time();
    transmission_time[i] = transmission_end - transmission_start;

    transmission_start = esp_timer_get_time();
    if(wait_while_level(HIGH) == TIMEOUT){
        return TIMEOUT;
    }
    transmission_end = esp_timer_get_time();
    transmission_time[i+1] = transmission_end - transmission_start;
    }
    
    return 0;
}


//Decodes signal transmission times into bits, 
//does checksum and converts into humidity and temperature
int dht22_decode(float *humidity, float *temperature, uint16_t transmission_time[80]){
    uint16_t raw_humidity, raw_temperature, low_time, high_time;
    uint8_t data[5] = {0, 0, 0, 0, 0};
    

        for(int i=0; i<40; ++i){
        low_time = transmission_time[2*i];
        high_time = transmission_time[2*i+1];

        data[i/8] <<= 1;

        if(high_time > low_time){
            data[i/8] |= 1;
        }
    }

    if(checksum(data) == CHECKSUM_FAILURE){
        return CHECKSUM_FAILURE;
    }

    raw_humidity = data[0];
    raw_humidity <<= 8;
    raw_humidity |= data[1];
    *humidity = raw_humidity / 10.0f;

    raw_temperature = data[2];
    raw_temperature <<= 8;
    raw_temperature |= data[3];
    
    
    bool neg_temp = false;
    //negative temperature check, if msb 1, temperature is negative
    if (raw_temperature & (1 << 15)){
        raw_temperature &= ~(1 << 15);
        neg_temp = true;
    }
    
    *temperature = raw_temperature / 10.0f;

    if(neg_temp){
        *temperature *= -1;
    }

    return 0;

}

//dht22 checksum works by adding the all the integral and decimal
//temp and humidity values and taking the lowest 8 bits of that
//the checksum is done by comparing those 8 bits to the cheksum
//value, if it matches its correct.
 int checksum(uint8_t data[]){
    uint8_t checksum = data[0]+data[1]+data[2]+data[3];
    //checksum
    if(checksum == data[4]){
        return 0;
    }
    else{
        return CHECKSUM_FAILURE;
    }
 }