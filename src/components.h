#ifndef COMPONENTS_H
#define COMPONENTS_H

#include <LiquidCrystal_I2C.h>

class Screen {
private:
    LiquidCrystal_I2C lcd_obj;
public:
    Screen(int width = 16, int height = 2, int addr = 0x27);
    void begin();
    void print(const char * text, int cursor_x = 0, int cursor_y = 0);
    void print(int text, int cursor_x = 0, int cursor_y = 0);
    void print(float text, int cursor_x = 0, int cursor_y = 0);
    void flash(int flashes = 1, int interval = 200);
};

class JoyStick {
private:
    int x_adj;
    int y_adj;
    int x_pin;
    int y_pin;
    int button_pin;
public:
    JoyStick(int xpin, int ypin, int button);
    void calibrate();
    float get_direction();
    int get_pressure();
    int get_x();
    int get_y();
    bool is_pressed();
};

class MPU {
private:
    int address;
public:
    MPU(int addr = 0x68);
    void begin();
    float get_x_accel();
    float get_y_accel();
    float get_z_accel();
    float get_x_rotation();
    float get_y_rotation();
    float get_z_rotation();
    float get_roll();
    float get_pitch();
    float get_total_g();
};

#endif
