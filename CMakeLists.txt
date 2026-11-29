idf_component_register(SRCS "DHT_22.c"
                       PRIV_REQUIRES esp_driver_gpio
                       PRIV_REQUIRES esp_timer esp_rom
                       INCLUDE_DIRS "include")
