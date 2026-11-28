#ifndef DHT22_H
#define DHT22_H
#include "driver/gpio.h"

int dht22_init(gpio_num_t pin);
int dht22_read(void);
float dht22_get_temperature(void);
float dht22_get_humidity(void);

#endif