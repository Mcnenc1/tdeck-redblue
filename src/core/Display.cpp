#include "core/Display.h"
#include "config/pins.h"

LGFX_TDeck::LGFX_TDeck() {
    {   // SPI bus (shared display/LoRa/SD bus)
        auto c = bus_.config();
        c.spi_host   = SPI2_HOST;
        c.spi_mode   = 0;
        c.freq_write = 40000000;
        c.freq_read  = 16000000;
        c.pin_sclk   = BOARD_SPI_SCK;
        c.pin_mosi   = BOARD_SPI_MOSI;
        c.pin_miso   = BOARD_SPI_MISO;
        c.pin_dc     = BOARD_TFT_DC;
        bus_.config(c);
        panel_.setBus(&bus_);
    }
    {   // ST7789 panel
        auto c = panel_.config();
        c.pin_cs         = BOARD_TFT_CS;
        c.pin_rst        = -1;            // tied to board reset
        c.panel_width    = 240;
        c.panel_height   = 320;
        c.offset_x       = 0;
        c.offset_y       = 0;
        c.invert         = true;          // TUNE if colors look inverted
        c.rgb_order      = false;
        panel_.config(c);
    }
    {   // Backlight
        auto c = light_.config();
        c.pin_bl = BOARD_TFT_BL;
        c.freq   = 12000;
        c.pwm_channel = 7;
        light_.config(c);
        panel_.setLight(&light_);
    }
    {   // GT911 capacitive touch (shares the I2C bus with the keyboard)
        auto c = touch_.config();
        c.i2c_port = 0;
        c.pin_sda  = BOARD_I2C_SDA;
        c.pin_scl  = BOARD_I2C_SCL;
        c.pin_int  = 16;                  // touch INT
        c.freq     = 400000;
        c.i2c_addr = 0x5D;                // TUNE: some boards use 0x14
        c.x_min = 0; c.x_max = 319;
        c.y_min = 0; c.y_max = 239;
        touch_.config(c);
        panel_.setTouch(&touch_);
    }
    setPanel(&panel_);
}

namespace display {

LGFX_TDeck gfx;
Canvas     canvas(&gfx);

void begin() {
    gfx.init();
    gfx.setRotation(1);                 // landscape 320x240
    gfx.setBrightness(200);
    canvas.setPsram(true);              // framebuffer in PSRAM
    canvas.setColorDepth(16);
    canvas.createSprite(W, H);
}

void flush() {
    canvas.pushSprite(0, 0);
}

bool touch(int& x, int& y) {
    int32_t px, py;
    if (gfx.getTouch(&px, &py)) { x = px; y = py; return true; }
    return false;
}

} // namespace display
