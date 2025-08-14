#include <AccelStepper.h>
// the value of the 'other' resistor
#define SERIESRESISTOR 4700
// What pin to connect the sensor to
#define THERMISTORPIN A13
//#define TEMP_0_PIN		13   // ANALOG NUMBERING

// resistance at 25 degrees C
#define THERMISTORNOMINAL 100000
// temp. for nominal resistance (almost always 25 C)
#define TEMPERATURENOMINAL 25
// The beta coefficient of the thermistor (usually 3000-4000)
#define BCOEFFICIENT 3950
#define HOTENDPIN 10
//#define BEOOGDETEMP 70

int BEOOGDETEMP = 200.00;
const int dirPin = 28;
const int stepPin = 26;
#define E_ENABLE_PIN 24
#define ExtruderFan 9
AccelStepper myStepper(AccelStepper::DRIVER, stepPin, dirPin);  // works for a4988 (Bipolar, constant current, step/direction driver)

void setup() {
  Serial.begin(9600);
  pinMode(ExtruderFan, OUTPUT);
  pinMode(HOTENDPIN, OUTPUT);
  pinMode(E_ENABLE_PIN, OUTPUT);
  digitalWrite(E_ENABLE_PIN, LOW);
  myStepper.setMaxSpeed(1000.);
}

void loop() {
  float reading;
  reading = analogRead(THERMISTORPIN);
  //Serial.print("Analog reading ");
  //Serial.println(reading);
  // convert the value to resistance
  reading = (1023 / reading) - 1;      // (1023/ADC - 1)
  reading = SERIESRESISTOR / reading;  // 10K / (1023/ADC - 1)
  //Serial.print("Thermistor resistance ");
  //Serial.println(reading);


  float steinhart;
  steinhart = reading / THERMISTORNOMINAL;           // (R/Ro)
  steinhart = log(steinhart);                        // ln(R/Ro)
  steinhart /= BCOEFFICIENT;                         // 1/B * ln(R/Ro)
  steinhart += 1.0 / (TEMPERATURENOMINAL + 273.15);  // + (1/To)
  steinhart = 1.0 / steinhart;                       // Invert
  steinhart -= 273.15;                               // convert absolute temp to C
  steinhart = steinhart;                             /*+ 273.15;*/

  Serial.print("Temperature ");
  Serial.print(steinhart);
  Serial.println(" *C");
  //Serial.print(",");
  /*
  if (steinhart > BEOOGDETEMP-5) {
    digitalWrite(HOTENDPIN, LOW);
    digitalWrite(ExtruderFan, HIGH);
    myStepper.move(20);
    myStepper.setSpeed(20);
    myStepper.runSpeed();
    /* while(steinhart>190.00) {
      digitalWrite(HOTENDPIN, LOW);
    }
    //Serial.println("OP TEMPERATUUR");
  } 
  else {
    digitalWrite(HOTENDPIN, HIGH);
    digitalWrite(ExtruderFan, LOW);
    //Serial.println("AAN HET VERWARMEN");
  }*/
  if (steinhart < BEOOGDETEMP+5+5) {
    digitalWrite(HOTENDPIN, HIGH);
    digitalWrite(ExtruderFan, HIGH);

    /* while(steinhart>190.00) {
      digitalWrite(HOTENDPIN, LOW);
    }*/
    //Serial.println("OP TEMPERATUUR");
  } else {
    digitalWrite(HOTENDPIN, LOW);
    digitalWrite(ExtruderFan, HIGH);

    //Serial.println("AAN HET VERWARMEN");
  }
  if (steinhart > BEOOGDETEMP) {
    myStepper.move(-32);
    myStepper.setSpeed(-32);
    myStepper.runSpeed();
  }/*else {
    myStepper.move(-0.5);
    myStepper.setSpeed(-5);
    myStepper.runSpeed();
  }*/
  while (millis()>60000*30){
    digitalWrite (HOTENDPIN, LOW);
      }
      
  /*float time = millis() / 1000;
  Serial.println(time);*/

}
