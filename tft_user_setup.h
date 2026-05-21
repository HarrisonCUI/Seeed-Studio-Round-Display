// TFT_eSPI User_Setup for Seeed XIAO ESP32S3 + Round Display (GC9A01, 240x240)
#define USER_SETUP_ID 220

#define GC9A01_DRIVER
#define TFT_WIDTH  240
#define TFT_HEIGHT 240

#define TFT_MOSI  9
#define TFT_SCLK  7
#define TFT_CS    2
#define TFT_DC    4
#define TFT_RST  -1
#define TFT_BL   43
#define TFT_BACKLIGHT_ON HIGH

#define LOAD_GLCD
#define LOAD_FONT2
#define LOAD_FONT4
#define LOAD_FONT6
#define LOAD_FONT7
#define LOAD_FONT8
#define LOAD_GFXFF
#define SMOOTH_FONT

#define USE_HSPI_PORT

#define SPI_FREQUENCY       40000000
#define SPI_READ_FREQUENCY  20000000
