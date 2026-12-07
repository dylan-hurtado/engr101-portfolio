// Includes
#include <IRremote.hpp>

// global constants
#define PIN_DIR_LF  9
#define PIN_DIR_LB  8
#define PIN_DIR_RF  5
#define PIN_DIR_RB  6
#define PIN_EN_L    10
#define PIN_EN_R    7

#define PIN_IR 2            // Check Serial in
#define IR_FWD 0x46   //Ok
#define IR_BCK 0x15   //Ok
#define IR_RGT 0x43  // Fix 
#define IR_LFT 0x44   // Fix
#define IR_STP 0x45   // Fix this
#define IR_RECEIVE_PIN 2

#define STOP 0
#define FORWARD 1
#define BACKWARD 2
#define LEFT 3
#define RIGHT 4

#define DECODE_NEC 

int dead_time_ms = 0;
int state = 0;
constexpr uint8_t RECV_PIN {2};
constexpr uint8_t RFOWARD {12};

constexpr uint16_t RF = 0x46;
constexpr uint64_t ST = 0x45;  // Taste 5

uint16_t irReceive() {
  uint16_t received{0};
  
  if (IrReceiver.decode()) {
    IrReceiver.printIRResultShort(&Serial);
    if (IrReceiver.decodedIRData.protocol == UNKNOWN) {
      // We have an unknown protocol here, print more info
      IrReceiver.printIRResultRawFormatted(&Serial, true);
    }
    if (IrReceiver.decodedIRData.protocol == NEC) {
      received = IrReceiver.decodedIRData.command;
      Serial.print("Command: 0x");
      Serial.println(received, HEX);
    }
    IrReceiver.resume();
  }
  return received;
  uint64_t irReceive() {
  uint64_t received{0};
  
  if (IrReceiver.decode()) {
    IrReceiver.printIRResultShort(&Serial);
    if (IrReceiver.decodedIRData.protocol == UNKNOWN) {
      // We have an unknown protocol here, print more info
      IrReceiver.printIRResultRawFormatted(&Serial, true);
    }
    if (IrReceiver.decodedIRData.protocol == NEC) {
      received = IrReceiver.decodedIRData.command;
      Serial.print("Command: 0x");
      Serial.println(received, HEX);
    }
    IrReceiver.resume();
  }
  return received;
}

// Setup as output
void setup() {
  // IR LED serial input
  Serial.begin (115200);
  IrReceiver.begin(IR_RECEIVE_PIN, ENABLE_LED_FEEDBACK); // Start the receiver
  
  // pin outputs modes
  pinMode(PIN_DIR_LF, OUTPUT);
  pinMode(PIN_DIR_LB, OUTPUT);
  pinMode(PIN_DIR_RF, OUTPUT);
  pinMode(PIN_DIR_RB, OUTPUT);
  pinMode(PIN_EN_L, OUTPUT);
  pinMode(PIN_EN_R, OUTPUT);

}

// Get the information from the IR Remote Control
int get_IR_state(){

  {
  Serial.begin(9600);

  pinMode (PIN_DIR_RF, OUTPUT); 
  digitalWrite (PIN_DIR_RF, HIGH);

  IrReceiver.begin(RECV_PIN);
  Serial.print(F("Ready to receive IR signals at pin "));
  Serial.println(RECV_PIN);
}

  if(IrReceiver.decodedIRData.decodedRawData == IR_BCK){
    return BACKWARD;
  }

  if(IrReceiver.decodedIRData.decodedRawData == IR_LFT){
    return LEFT;
  }

  if(IrReceiver.decodedIRData.decodedRawData == IR_RGT){
    return RIGHT;
  }

  if(IrReceiver.decodedIRData.decodedRawData == IR_STP){
    return STOP;
  }

  return 0;
}

// Set the motor state, 
int motors_set(int state){
  //Enable the motors
  digitalWrite(PIN_EN_L, HIGH);
  digitalWrite(PIN_EN_R, HIGH);

  if (state == FORWARD){
    // Right forward
    digitalWrite(PIN_DIR_RF, HIGH);
    digitalWrite(PIN_DIR_RB, LOW);

    // Left forward
    digitalWrite(PIN_DIR_LF, HIGH);
    digitalWrite(PIN_DIR_LB, LOW);

    return 1;
  }
  else if (state == BACKWARD){
    // Right backwards
    digitalWrite(PIN_DIR_RF, LOW);
    digitalWrite(PIN_DIR_RB, HIGH);

    // Left backwarwds
    digitalWrite(PIN_DIR_LF, LOW);
    digitalWrite(PIN_DIR_LB, HIGH);

    return 1;
  }
  else if (state == RIGHT){
    // Right forward
    digitalWrite(PIN_DIR_RF, HIGH);
    digitalWrite(PIN_DIR_RB, LOW);

    // Left backwarwds
    digitalWrite(PIN_DIR_LF, LOW);
    digitalWrite(PIN_DIR_LB, HIGH);

    return 1;
  }
  else if (state == LEFT) {

    // Right backwards
    digitalWrite(PIN_DIR_RF, LOW);
    digitalWrite(PIN_DIR_RB, HIGH);

    // Left forward
    digitalWrite(PIN_DIR_LF, HIGH);
    digitalWrite(PIN_DIR_LB, LOW);

    return 1;
  }

  //Stop; Disable the motors
  else {
    digitalWrite(PIN_EN_L, LOW);
    digitalWrite(PIN_EN_R, LOW);
    return 0;
  }

  // Unreachable
  return -1;
}

void loop() {
  // state = get_IR_state();
  // motors_set(state);
  // delay(dead_time_ms);

   if (irReceive() == RF) { motors_set(FORWARD); }
   if (irReceive() == ST) { motors_set(STOP); }
   
}

