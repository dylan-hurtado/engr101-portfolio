// Includes
#include <IRremote.hpp>

// global constants
#define PIN_DIR_LF  9
#define PIN_DIR_LB  8
#define PIN_DIR_RF  5
#define PIN_DIR_RB  6
#define PIN_EN_L    10
#define PIN_EN_R    7

#define IR_RECEIVE_PIN 2

#define STOP 0
#define FORWARD 1
#define BACKWARD 2
#define LEFT 3
#define RIGHT 4

// Remote IR Codes
constexpr uint16_t RF_FORWARD = 0x46; // Forward
constexpr uint16_t RF_BACKW = 0x15; // Back
constexpr uint16_t RF_RIGHT = 0x44; // Right
constexpr uint16_t RF_LEFT = 0x43; // Left
constexpr uint16_t RF_STOP = 0x45; // Stop

int dead_time_ms = 100; // Delay


uint16_t getIRCommand() {
  uint16_t received = 0;
  
  if (IrReceiver.decode()) {
    IrReceiver.printIRResultShort(&Serial);
    
    if (IrReceiver.decodedIRData.protocol == UNKNOWN) {
      IrReceiver.printIRResultRawFormatted(&Serial, true);
    } else {
      received = IrReceiver.decodedIRData.command;
      Serial.print("Command Received: 0x");
      Serial.println(received, HEX);
    }
    IrReceiver.resume(); // Receive the next value
  }
  return received;
}

// Set the motor state
int motors_set(int state){
  // Enable the motors
  digitalWrite(PIN_EN_L, HIGH);
  digitalWrite(PIN_EN_R, HIGH);

  if (state == FORWARD){
    digitalWrite(PIN_DIR_RF, HIGH);
    digitalWrite(PIN_DIR_RB, LOW);
    digitalWrite(PIN_DIR_LF, HIGH);
    digitalWrite(PIN_DIR_LB, LOW);
    return 1;
  }
  else if (state == BACKWARD){
    digitalWrite(PIN_DIR_RF, LOW);
    digitalWrite(PIN_DIR_RB, HIGH);
    digitalWrite(PIN_DIR_LF, LOW);
    digitalWrite(PIN_DIR_LB, HIGH);
    return 1;
  }
  else if (state == RIGHT){
    digitalWrite(PIN_DIR_RF, HIGH);
    digitalWrite(PIN_DIR_RB, LOW);
    digitalWrite(PIN_DIR_LF, LOW);
    digitalWrite(PIN_DIR_LB, HIGH);
    return 1;
  }
  else if (state == LEFT) {
    digitalWrite(PIN_DIR_RF, LOW);
    digitalWrite(PIN_DIR_RB, HIGH);
    digitalWrite(PIN_DIR_LF, HIGH);
    digitalWrite(PIN_DIR_LB, LOW);
    return 1;
  }
  // Stop 
  else {
    digitalWrite(PIN_EN_L, LOW);
    digitalWrite(PIN_EN_R, LOW);
    return 0;
  }
}

void setup() {
  Serial.begin(115200);
  IrReceiver.begin(IR_RECEIVE_PIN, ENABLE_LED_FEEDBACK); // Start the receiver
  
  // pin outputs modes
  pinMode(PIN_DIR_LF, OUTPUT);
  pinMode(PIN_DIR_LB, OUTPUT);
  pinMode(PIN_DIR_RF, OUTPUT);
  pinMode(PIN_DIR_RB, OUTPUT);
  pinMode(PIN_EN_L, OUTPUT);
  pinMode(PIN_EN_R, OUTPUT);
}

void loop() {
  // 1. Read the command ONCE per loop cycle
  uint16_t cmd = getIRCommand();
  
  // 2. Check if a valid button was pressed and act on it
  if (cmd != 0) {
    if (cmd == RF_FORWARD) { motors_set(FORWARD); }
    else if (cmd == RF_BACKW)   { motors_set(BACKWARD); }
    else if (cmd == RF_LEFT)    { motors_set(LEFT); }
    else if (cmd == RF_RIGHT)   { motors_set(RIGHT); }
    else if (cmd == RF_STOP)    { motors_set(STOP); }
  }
  
  delay(dead_time_ms);
}