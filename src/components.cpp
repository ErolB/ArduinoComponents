#include <Arduino.h>
#include <Wire.h>
#include <math.h>
#include "components.h"

// define LCD methods

Screen::Screen(int width, int height, int addr)
: lcd_obj(addr, width, height)
{}

void Screen::begin(){
    Wire.begin();
    lcd_obj.init();
    lcd_obj.backlight();
}

void Screen::print(const char * text, int cursor_x, int cursor_y){
    lcd_obj.clear();
    lcd_obj.setCursor(cursor_x, cursor_y);
    lcd_obj.print(text);
}

void Screen::print(int text, int cursor_x, int cursor_y){
    lcd_obj.clear();
    lcd_obj.setCursor(cursor_x, cursor_y);
    char buffer[12];
    char * str_text = itoa(text, buffer, 10);
    lcd_obj.print(str_text);
}

void Screen::print(float text, int cursor_x, int cursor_y){
    lcd_obj.clear();
    lcd_obj.setCursor(cursor_x, cursor_y);
    lcd_obj.print(text);
}

void Screen::flash(int flashes, int interval){
    for (int i = 0; i < flashes; i++){
        lcd_obj.noBacklight();
        delay(interval);
        lcd_obj.backlight();
        delay(interval);
    }
}

// define joystick methods

JoyStick::JoyStick(int xpin, int ypin, int button){
    x_pin = xpin;
    y_pin = ypin;
    button_pin = button;
    pinMode(x_pin, INPUT);
    pinMode(y_pin, INPUT);
    pinMode(button_pin, INPUT);
}

void JoyStick::calibrate(){
    x_adj = analogRead(x_pin);
    y_adj = analogRead(y_pin);
}

int JoyStick::get_x(){
    return analogRead(x_pin) - x_adj;
}

int JoyStick::get_y(){
    return analogRead(y_pin) - y_adj;
}

bool JoyStick::is_pressed(){
    int button_val = analogRead(button_pin);
    if (button_val > 100){
        return false;
    } else {
        return true;
    }
}

float JoyStick::get_direction(){
    float x = analogRead(x_pin) - x_adj;
    float y = analogRead(y_pin) - y_adj;
    if ((abs(x) < 20) && (abs(y) < 20)){
        return 0;
    }
    return atan2(y, x) * (180.0 / 3.14);
}

int JoyStick::get_pressure(){
    int x = analogRead(x_pin) - x_adj;
    int y = analogRead(y_pin) - y_adj;
    return sqrt(x*x + y*y);
}

// define MPU methods

MPU::MPU(int addr){
    address = addr;
}

void MPU::begin(){
    Wire.begin();
    // reset sensor
    Wire.beginTransmission(address); 
    Wire.write(0x6B);
    Wire.write(0x00); // reset
    Wire.endTransmission(true);
    // configure senstitivity
    Wire.beginTransmission(address);
    Wire.write(0x1C);
    Wire.write(0x10);
    Wire.endTransmission(true);
    Wire.beginTransmission(address);
    Wire.write(0x1B);
    Wire.write(0x10);
    Wire.endTransmission(true);  
}

float MPU::get_x_accel(){
    Wire.beginTransmission(address);
    Wire.write(0x3B); // X acceleration register
    Wire.endTransmission(false);
    Wire.requestFrom(address, 2, true);  // request 2 bytes
    float accel = (int16_t)(Wire.read() << 8 | Wire.read()) / 4096.0;
    //Wire.endTransmission(true);
    return accel;
}

float MPU::get_y_accel(){
    Wire.beginTransmission(address);
    Wire.write(0x3D); // Y acceleration register
    Wire.endTransmission(false);
    Wire.requestFrom(address, 2, true);  // request 2 bytes
    float accel = (int16_t)(Wire.read() << 8 | Wire.read()) / 4096.0;
    Wire.endTransmission(true);
    return accel;
}

float MPU::get_z_accel(){
    Wire.beginTransmission(address);
    Wire.write(0x3F); // x acceleration register
    Wire.endTransmission(false);
    Wire.requestFrom(address, 2, true);  // request 2 bytes
    float accel = (int16_t)(Wire.read() << 8 | Wire.read()) / 4096.0;
    Wire.endTransmission(true);
    return accel;
}

float MPU::get_pitch(){
    float y_accel = get_y_accel();
    float z_accel = get_z_accel();
    return atan2(y_accel, z_accel) * (180.0 / PI);
}

float MPU::get_roll(){
    float x_accel = get_x_accel();
    float z_accel = get_z_accel();
    return atan2(x_accel, z_accel) * (180.0 / PI);
}

float MPU::get_x_rotation(){
    Wire.beginTransmission(address);
    Wire.write(0x43); // X acceleration register
    Wire.endTransmission(false);
    Wire.requestFrom(address, 2, true);  // request 2 bytes
    float rotation = (int16_t)(Wire.read() << 8 | Wire.read()) / 32.8;
    Wire.endTransmission(true);
    return rotation;
}

float MPU::get_y_rotation(){
    Wire.beginTransmission(address);
    Wire.write(0x45); // Y acceleration register
    Wire.endTransmission(false);
    Wire.requestFrom(address, 2, true);  // request 2 bytes
    float rotation = (int16_t)(Wire.read() << 8 | Wire.read()) / 32.8;
    Wire.endTransmission(true);
    return rotation;
}

float MPU::get_z_rotation(){
    Wire.beginTransmission(address);
    Wire.write(0x47); // Z acceleration register
    Wire.endTransmission(false);
    Wire.requestFrom(address, 2, true);  // request 2 bytes
    float rotation = (int16_t)(Wire.read() << 8 | Wire.read()) / 32.8;
    Wire.endTransmission(true);
    return rotation;
}

float MPU::get_total_g(){
    float x = get_x_accel();
    float y = get_y_accel();
    float z = get_z_accel();
    return sqrt(x*x + y*y + z*z);
}