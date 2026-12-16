set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

file(GLOB_RECURSE pizda_sources
    "*.*"
)

idf_component_register(
    SRCS ${pizda_sources}
    INCLUDE_DIRS "."
    REQUIRES
        esp_driver_ledc
        nvs_flash
        esp_adc
        YOBA
  		CPP-EMA-filter
        ESP-IDF-NVS-extensions
        ESP-IDF-ADC-voltmeter
        ESP-IDF-buzzer-audio
)

component_compile_options("-frtti")