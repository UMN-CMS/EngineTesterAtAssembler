/* 
  uses: Adafruit ItsyBitsy M0 Express, -O3 optimization

  https://www.adafruit.com/product/3727
  https://learn.adafruit.com/introducing-itsy-bitsy-m0/using-with-arduino-ide
  https://cdn-learn.adafruit.com/assets/assets/000/110/623/original/adafruit_products_Adafruit_ItsyBitsy_M0_pinout.png

  install libraries:
  https://github.com/adafruit/Adafruit_BusIO
  https://github.com/adafruit/Adafruit_DotStar
*/

#include "Arduino.h"

// Library to turn off the ITSYBITSY DotStar.
#include <SPI.h> // Library for SPI interface.
#include <Adafruit_DotStar.h>


const float MIN_CURRENT_1V8 = 0.150; // Amps
const float MAX_CURRENT_1V8 = 0.450; // Amps

const float MIN_CURRENT_9V  = 0.002;   // Amps
const float MAX_CURRENT_9V  = 0.030; // Amps


/*
const float MIN_CURRENT_1V8 = 0.30; // Amps
const float MAX_CURRENT_1V8 = 0.85; // Amps

const float MIN_CURRENT_9V  = 0.002;   // Amps
const float MAX_CURRENT_9V  = 0.030; // Amps
*/

//const float SNS_RESISTANCE_1V8 = 0.1;       // Ohms
const float SNS_RESISTANCE_1V8 = 0.1;       // Ohms

const float SNS_RESISTANCE_9V = 1.0;        // Ohms

const char compile_date[] = __DATE__ " " __TIME__;

const int USE_USB = 0; // use usb serial port for general debugging 
const int USE_TERMINAL = 1; // use the Serial1 hardware terminal

int UseUsb = 0; // global variable
int UseTerminal = 0; // global variable

const int LED_ON  = 0; // inverted on pcb
const int LED_OFF = 1; // inverted on pcb

const int I_1V8_ADC = A2; // cpu pin
const int V_1V8_ADC = A3; // cpu pin
const int I_9V_ADC  = A4; // cpu pin
const int V_9V_ADC  = A5; // cpu pin

const int TX_PIN = 1; // cpu pin
const int RX_PIN = 0; // cpu pin

const int RED0_LED   = 10; // cpu pin
const int RED1_LED   = 11; // cpu pin
const int RED2_LED   = 12; // cpu pin
const int GREEN_LED  = 13; // cpu pin

const int SWITCH_BIT0 = 30; // cpu pin
const int SWITCH_BIT1 = 2;  // cpu pin
const int SWITCH_BIT2 = 29; // cpu pin
const int SWITCH_BIT3 = 28; // cpu pin

//=======================================================
// Arduino setup.
//=======================================================

void setup() {

  // initialize LEDs.
  pinMode(RED0_LED, OUTPUT); // set the pin as output
  digitalWrite(RED0_LED, LED_OFF); // led is off
  pinMode(RED1_LED, OUTPUT); // set the pin as output
  digitalWrite(RED1_LED, LED_OFF); // led is off
  pinMode(RED2_LED, OUTPUT); // set the pin as output
  digitalWrite(RED2_LED, LED_OFF); // led is off
  pinMode(GREEN_LED, OUTPUT); // set the pin as output
  digitalWrite(GREEN_LED, LED_OFF); // led is off

  //  Turn off the ItsyBitsy DoStar LED asap.
  SPI.begin(); // Start the SPI bus.
  Adafruit_DotStar dot = Adafruit_DotStar(1, 41, 40, DOTSTAR_BGR); // M0
  dot.begin();  // Initialize pins for output
  dot.show();   // Turn DotStar off ASAP

  // Set cpu ADC resolution
  // analogReadResolution(10); // 10 bits
  analogReadResolution(12); // 12 bits

  UseUsb = startUsb(USE_USB); // Start the usb Serial port.
  UseTerminal = startTerminal(USE_TERMINAL); // Start the hardware Serial1 port.

  // Print the date that the firmware was loaded.
  if (UseUsb) Serial.println(" ");
  if (UseUsb) Serial.println(compile_date);
  if (UseUsb) Serial.println(" ");
  if (UseTerminal) Serial1.println(" ");
  if (UseTerminal) Serial1.println(compile_date);
  if (UseTerminal) Serial1.println(" ");

  // Read the 4-bit rotary switch position. RD10RA16CTT
  pinMode(SWITCH_BIT0, INPUT_PULLUP); // set the pin as input with internal pullup resistor
  pinMode(SWITCH_BIT1, INPUT_PULLUP); // set the pin as input with internal pullup resistor
  pinMode(SWITCH_BIT2, INPUT_PULLUP); // set the pin as input with internal pullup resistor
  pinMode(SWITCH_BIT3, INPUT_PULLUP); // set the pin as input with internal pullup resistor
  int switch_val = 0;
  switch_val += digitalRead(SWITCH_BIT0) << 0;
  switch_val += digitalRead(SWITCH_BIT1) << 1;
  switch_val += digitalRead(SWITCH_BIT2) << 2;
  switch_val += digitalRead(SWITCH_BIT3) << 3;

  // Print the switch_val.
  if (UseUsb) {
    Serial.print("switch_val = ");
    Serial.println(switch_val);
  }
  if (UseTerminal) {
    Serial1.print("switch_val = ");
    Serial1.println(switch_val);
  }

  // Call the appropriate program.
  if (switch_val ==  0) program0(); // main program
  if (switch_val ==  1) program1(); // blink LEDs
  if (switch_val ==  2) program2(); // do nothing
  //if (switch_val ==  3) program3();
  //if (switch_val ==  4) program4();
  //if (switch_val ==  5) program5();
  //if (switch_val ==  6) program6();
  //if (switch_val ==  7) program7();
  //if (switch_val ==  8) program8();
  //if (switch_val ==  9) program9();
  //if (switch_val == 10) program10();
  //if (switch_val == 11) program11();
  //if (switch_val == 12) program12();
  //if (switch_val == 13) program13();
  //if (switch_val == 14) program14();
  //if (switch_val == 15) program15();

}  //end of setup()

//=======================================================
//  Main arduino loop, does nothing.
//=======================================================

void loop() { // main loop
  delay(1000); // do nothing
}

//=======================================================
// Program 0, main program
//=======================================================

void program0() {
  int failure_1V8, failure_9V, short_1V8;
  float current_1V8, voltage_1V8;
  float current_9V, voltage_9V;

  delay(500); // wait 0.5 second.

  while (1) { // infinite loop

    if (UseUsb) Serial.println(" ");
    if (UseTerminal) Serial1.println(" ");

    if (UseUsb) Serial.println("program 0");
    if (UseTerminal) Serial1.println("program 0");

    current_1V8 = read_1V8_current();
    voltage_1V8 = read_1V8_voltage();
    current_9V = read_9V_current();
    voltage_9V = read_9V_voltage();

    failure_1V8 = 0;
    if (current_1V8 < MIN_CURRENT_1V8) failure_1V8 = 1;
    if (current_1V8 > MAX_CURRENT_1V8) failure_1V8 = 1;

    // LP38693MP-1.8 is shutdown when current > 0.8A
    short_1V8 = 0;
    if ((failure_1V8 == 1) && ((voltage_1V8 < 1.0) || (current_1V8 > MAX_CURRENT_1V8)) ) short_1V8 = 1;

    failure_9V = 0;
    if (current_9V < MIN_CURRENT_9V) failure_9V = 1;
    if (current_9V > MAX_CURRENT_9V) failure_9V = 1;

    if (failure_1V8 == 1) digitalWrite(RED0_LED, LED_ON); // led is on
    if (failure_9V == 1)  digitalWrite(RED1_LED, LED_ON); // led is on
    if (failure_9V == 1)  digitalWrite(RED2_LED, LED_ON); // led is on
    if ((failure_1V8 == 0) && (failure_9V == 0)) digitalWrite(GREEN_LED, LED_ON); // led is on

    if (short_1V8 == 1) delay(150); // wait for 0.15 second
    else delay(900); // wait for 0.9 second

    digitalWrite(RED0_LED, LED_OFF); // led is off
    digitalWrite(RED1_LED, LED_OFF); // led is off
    digitalWrite(RED2_LED, LED_OFF); // led is off
    digitalWrite(GREEN_LED, LED_OFF); // led is off

    delay(100); // wait for 0.1 second
  }

  return;
}

//=======================================================
// Program 1, blink LEDs
//=======================================================

void program1() {
  int state = 0;

  delay(500); // wait 0.5 second.

  while (1) { // infinite loop

    if (UseUsb) Serial.println(" ");
    if (UseTerminal) Serial1.println(" ");

    if (UseUsb) Serial.println("program 1");
    if (UseTerminal) Serial1.println("program 1");

    read_1V8_current();
    read_1V8_voltage();
    read_9V_current();
    read_9V_voltage();

    if (state == 0) digitalWrite(RED0_LED, LED_ON); // led is on
    if (state == 1) digitalWrite(RED1_LED, LED_ON); // led is on
    if (state == 2) digitalWrite(RED2_LED, LED_ON); // led is on
    if (state == 3) digitalWrite(GREEN_LED, LED_ON); // led is on

    delay(900); // wait for 0.9 second

    digitalWrite(RED0_LED, LED_OFF); // led is off
    digitalWrite(RED1_LED, LED_OFF); // led is off
    digitalWrite(RED2_LED, LED_OFF); // led is off
    digitalWrite(GREEN_LED, LED_OFF); // led is off

    delay(100); // wait for 0.1 second

    state += 1;
    state &= 3;
  }

  return;
}

//=======================================================
// Program 2, do nothing
//=======================================================

void program2() {
  delay(500); // wait 0.5 second.

  if (UseUsb) Serial.println(" ");
  if (UseTerminal) Serial1.println(" ");

  if (UseUsb) Serial.println("program 2");
  if (UseTerminal) Serial1.println("program 2");

  return;
}

//=======================================================
// low-level routines
//=======================================================

float read_1V8_current() {
  int adc;
  float amps;
  adc = analogRead(I_1V8_ADC); // 10-bit ADC on the ItsyBitsy
  amps = adc; // convert to float
  // amps *= 3.3 / 1024.0; // adc voltage
  amps *= 3.3 / 4096.0; // adc voltage
  amps /= 20.0; // undo amplifier MAX4372TEUK+T
  amps /= SNS_RESISTANCE_1V8; // current sense resistor on pcb

  if (UseUsb) {
    Serial.print("1.8V current (A) = ");
    Serial.println(amps,3);
  }
  if (UseTerminal) {
    Serial1.print("1.8V current (A) = ");
    Serial1.println(amps,3);
  }
  return(amps);
}

float read_1V8_voltage() {
  int adc;
  float volts;
  adc = analogRead(V_1V8_ADC); // 10-bit ADC on the ItsyBitsy
  volts = adc; // convert to float
  // volts *= 3.3 / 1024.0; // adc voltage
  volts *= 3.3 / 4096.0; // adc voltage
  volts *= 2.0; // undo resistor divider on pcb

  if (UseUsb) {
    Serial.print("1.8V voltage (V) = ");
    Serial.println(volts,3);
  }
  if (UseTerminal) {
    Serial1.print("1.8V voltage (V) = ");
    Serial1.println(volts,3);
  }
  return(volts);
}

float read_9V_current() {
  int adc;
  float amps;
  adc = analogRead(I_9V_ADC); // 10-bit ADC on the ItsyBitsy
  amps = adc; // convert to float
  // amps *= 3.3 / 1024.0; // adc voltage
  amps *= 3.3 / 4096.0; // adc voltage
  amps /= 20.0; // undo amplifier MAX4372TEUK+T
  amps /= SNS_RESISTANCE_9V; // current sense resistor on pcb

  if (UseUsb) {
    Serial.print("9V current (A) = ");
    Serial.println(amps,3);
  }
  if (UseTerminal) {
    Serial1.print("9V current (A) = ");
    Serial1.println(amps,3);
  }
  return(amps);
}

float read_9V_voltage() {
  int adc;
  float volts;
  adc = analogRead(V_9V_ADC); // 10-bit ADC on the ItsyBitsy
  volts = adc; // convert to float
  // volts *= 3.3 / 1024.0; // adc voltage
  volts *= 3.3 / 4096.0; // adc voltage
  volts *= 11.0; // undo resistor divider on pcb

  if (UseUsb) {
    Serial.print("9V voltage (V) = ");
    Serial.println(volts,3);
  }
  if (UseTerminal) {
    Serial1.print("9V voltage (V) = ");
    Serial1.println(volts,3);
  }
  return(volts);
}

// ===========================================================================
// Initialize Serial port for debugging.
// ===========================================================================

int startUsb(int enable) {
  int use_usb = 0;
  if (enable != 0) {
    int t = 20;
    Serial.begin(115200); // set baud rate
    while (!Serial) { // Wait max 2 seconds
      delay(100); // 100 milliseconds
      if ((t--) == 0) break;
    }
    if (t > 0) use_usb = 1;
    else use_usb = 0;
  }
  return(use_usb);
}

// ===========================================================================
// Initialize Serial1 port for the hardware TX and RX pins.
// For user interface display in real life.
// ===========================================================================

int startTerminal(int enable) {
  int use_terminal = 0;
  if (enable != 0) {
    int t = 20;
    Serial1.begin(115200); // set baud rate
    while (!Serial1) { // Wait max 2 seconds
      delay(100); // 100 milliseconds
      if ((t--) == 0) break;
    }
    if (t > 0) use_terminal = 1;
    else use_terminal = 0;
  }
  return(use_terminal);
}