idf_component_register(SRCS "clock_mechanism.c"
                        SRCS "lcd_driver/esp32-smbus/smbus.c"
                        SRCS "lcd_driver/esp32-i2c-lcd1602/i2c-lcd1602.c"
                        SRCS "lcd_driver/lcd1602/lcd1602.c"
                        SRCS "controller_driver/controller-driver.c"
                        SRCS "lcd_driver/lcd1602/scenario/standart_scenario/standart_scenario.c"
                        SRCS "buzzer_driver/buzzer_driver.c"
                        SRCS "remotes_protocol/wifi_protocol/wifi_protocol.c"

                    INCLUDE_DIRS "."
                    INCLUDE_DIRS "lcd_driver"
                    INCLUDE_DIRS "lcd_driver/esp32-smbus"
                    INCLUDE_DIRS "lcd_driver/esp32-i2c-lcd1602"
                    INCLUDE_DIRS "lcd_driver/lcd1602"
                    INCLUDE_DIRS "controller_driver"
                    INCLUDE_DIRS "lcd_driver/lcd1602/scenario"
                    INCLUDE_DIRS "lcd_driver/lcd1602/scenario/standart_scenario"
                    INCLUDE_DIRS "buzzer_driver"
                    INCLUDE_DIRS "remotes_protocol"
                    INCLUDE_DIRS "remotes_protocol/wifi_protocol"


)
