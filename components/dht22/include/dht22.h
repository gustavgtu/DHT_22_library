#ifndef DHT22_H
#define DHT22_H
#include "driver/gpio.h"

/**
* @brief Sets the working pin for the dht22 sensor.
* 
* @return 0 on success, 1 on failure.
*/
int dht22_init(gpio_num_t pin);

/**
* @brief Reads temperature and humidity from dht22.
*
* Updates cached measurements after successful checksum.
*
* @return 0 on success, -1 on timeout, -2 on checksum failure.
*/
int dht22_read(void);

/**
* @brief Reads newly cached temperature
*
* @return last temperature measurement
*/
float dht22_get_temperature(void);

/**
* @brief Reads newly cached humidity
*
* @return last humidity measurement
*/
float dht22_get_humidity(void);

#endif