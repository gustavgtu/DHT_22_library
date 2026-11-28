idf_component_register(SRCS "main.c" "../components/dht22/DHT_22.c"
                       PRIV_REQUIRES esp_driver_gpio
                       PRIV_REQUIRES esp_timer
                       INCLUDE_DIRS "")
