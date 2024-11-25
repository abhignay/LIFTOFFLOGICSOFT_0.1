#include <Arduino.h>
#include <RH_RF69.h>
#include <PWMServo.h>
#include <LED.h>


/*                                                             DECLARATIONS
---------------------------------------------------------------------------------------------------------------------------------------------------------------------*/
// declare pyro pins
int py1 = 8;
int py2 = 9;

int py1Cont = 15;
int py2Cont = 14;

// declare Servos
PWMServo Servo1;
PWMServo Servo2;

PWMServo Servo3;
PWMServo Servo4;
PWMServo Servo5;
PWMServo Servo6;

// RF69 init
#define RF69_FREQ 434.0 // 434mhz
#define RF69_CS 10
#define RF69_INT 16

uint8_t enc_key[] = { 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08,
                    0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08};

RH_RF69 rf69(RF69_CS, RF69_INT);

// telemetry  vars
struct {
  int countDown = 21;
  int holdStatus;
  int armStatus;
} radiopacket;

/*---------------------------------------------------------------------------------------------------------------------------------------------------------------------------*/

void setup() {
  Serial.begin(9600);

  // servo setup
  Servo1.attach(2);
  Servo2.attach(3);
  
  Servo3.attach(4);
  Servo4.attach(5);
  Servo5.attach(6);
  Servo6.attach(7);

  Servo1.write(90);
  Servo2.write(90);

  // rf69 setup
  rf69.init();
  rf69.setFrequency(RF69_FREQ);
  rf69.setTxPower(20, true);
  rf69.setEncryptionKey(enc_key);

  // pyro setup
  pinMode(py1, OUTPUT);
  pinMode(py2, OUTPUT);
  
}

void recvPackets(){
  if (rf69.available()) {
    // Should be a message for us now
    uint8_t buf[RH_RF69_MAX_MESSAGE_LEN];
    uint8_t len = sizeof(buf);
    if (rf69.recv(buf, &len)) {
      if (len == sizeof(radiopacket)) {  // Ensure correct size
        memcpy(&radiopacket, buf, sizeof(radiopacket));  // Copy received data into struct

        Serial.println("Data received:");
        Serial.print("Countdown Time: "); Serial.println(radiopacket.countDown);
        Serial.print("Hold Status: "); Serial.println(radiopacket.holdStatus);
        Serial.print("Arm Status: "); Serial.println(radiopacket.armStatus);
      }
    }
  }
}


void ActuateServos(int cntDWN, int HoldStatus, int ArmStatus){
  if (ArmStatus == 0){
    if (HoldStatus == 0){
      if (cntDWN == 0){
        Servo1.write(0);
        Servo2.write(0);
      }
      else{
        Servo1.write(90);
        Servo2.write(90);
      }
    }
  }
}

void armLED(){
  if (radiopacket.countDown <= -21){
    if (radiopacket.armStatus == 1){
      ledGreen();
      
    }
    else if (radiopacket.armStatus == 0){
      ledRed();
      
    }
  }
}

void holdLED(){
  if((radiopacket.armStatus == 0) && (radiopacket.countDown >= -20)){
    if (radiopacket.holdStatus == 1){
      ledOrange(); 
    }
    else if (radiopacket.holdStatus == 0){
      ledGreen(); 
    }
  }
}

void cntDWNLED(){
  if ((radiopacket.armStatus == 0) && (radiopacket.holdStatus == 0)){
    if (radiopacket.countDown >= -5){
      ledR_Orange();
    }
    else if (radiopacket.countDown >= -20){
      ledBlue();
    }
  }
}

void loop() {
  armLED();
  holdLED();
  cntDWNLED();
  recvPackets();
  ActuateServos(radiopacket.countDown, radiopacket.holdStatus, radiopacket.armStatus);
}