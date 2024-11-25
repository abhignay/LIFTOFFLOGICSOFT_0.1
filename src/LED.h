#include <Adafruit_NeoPixel.h>

// defining led and buzzer
#define PIN 20
Adafruit_NeoPixel led = Adafruit_NeoPixel(1, PIN);

int buzzer = 21; // buzzer pin is 15
unsigned long lastPeriodStart; // just defining the variables for the buzzer to beep without delay
const int onDuration = 500;
const int periodDuration = 1000;


void ledRed(){
    led.begin();
    led.show();
    led.setBrightness(100);
    pinMode(buzzer, OUTPUT);
    
    int blink = (millis() % 1000) < 900; // 1000 is the period between blinks, 500 is the length of blink
    led.setPixelColor( 0, blink * 255, blink * 0, blink * 0); // white
    led.show();

    if (millis()- lastPeriodStart >= periodDuration){
        lastPeriodStart = millis();
        tone(buzzer, 1567, onDuration); // play 2451 Hz tone in background for 'onDuration'
    }
}

void ledGreen(){
    led.begin();
    led.show();
    led.setBrightness(100);
    pinMode(buzzer, OUTPUT);
    
    int blink = (millis() % 1000) < 900; // 1000 is the period between blinks, 500 is the length of blink
    led.setPixelColor( 0, blink * 0, blink * 255, blink * 0); // white
    led.show();

    if (millis()- lastPeriodStart >= periodDuration){
        lastPeriodStart = millis();
        tone(buzzer, 2451, onDuration); // play 2451 Hz tone in background for 'onDuration'
    }
}

void ledOrange(){
    led.begin();
    led.show();
    led.setBrightness(100);
    pinMode(buzzer, OUTPUT);
    
    int blink = (millis() % 1000) < 900; // 1000 is the period between blinks, 500 is the length of blink
    led.setPixelColor( 0, blink * 255, blink * 43, blink * 0); // white
    led.show();

    if (millis()- lastPeriodStart >= periodDuration){
        lastPeriodStart = millis();
        tone(buzzer, 1750, onDuration); // play 2451 Hz tone in background for 'onDuration'
    }
}

void ledBlue(){
    led.begin();
    led.show();
    led.setBrightness(100);
    pinMode(buzzer, OUTPUT);
    
    int blink = (millis() % 1000) < 900; // 1000 is the period between blinks, 500 is the length of blink
    led.setPixelColor( 0, blink * 0, blink * 0, blink * 255); // white
    led.show();

    if (millis()- lastPeriodStart >= periodDuration){
        lastPeriodStart = millis();
        tone(buzzer, 570, onDuration); // play 2451 Hz tone in background for 'onDuration'
    }
}

void ledR_Orange(){
    led.begin();
    led.show();
    led.setBrightness(100);
    pinMode(buzzer, OUTPUT);
    
    int blink = (millis() % 1000) < 900; // 1000 is the period between blinks, 500 is the length of blink
    led.setPixelColor( 0, blink * 255, blink * 45, blink * 20); // white
    led.show();

    if (millis()- lastPeriodStart >= periodDuration){
        lastPeriodStart = millis();
        tone(buzzer, 1234, onDuration); // play 2451 Hz tone in background for 'onDuration'
    }
}