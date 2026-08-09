#include <Ecoanemo.h>

#include <Adafruit_PCF8574.h>   // Only needed with EcoBoard
Adafruit_PCF8574 expander;      // Only needed with EcoBoard
const int led_p5 = 5;

const int analogResolution  = 12;       // 10 or 12

/* Wind speed */
const byte pin_windSpeed = 14;                       // (A0)
/* Wind direction */
const byte pin_windDritection = 15;                  // (A1)


Ecoanemo anemo(pin_windSpeed, pin_windDritection, true); // Last parameter: debug

void setup() {
/*
   * There is no need to define the pinMode for the wind speed and direction,
   * because the pinMode is defined in the library (Ecoanemo::begin())
   */
  Serial.begin(9600);
  anemo.begin();
  delay(8000);                                      // Wait for the terminal

  // set
  Serial.println(F("[OK] analog reference"));
  analogReference(AR_DEFAULT);                      // 3.3V

  Serial.print(F("[OK] Set analogResolution: "));
  analogReadResolution(analogResolution);
  Serial.println(analogResolution);

  //Only needed with EcoBoard
  Serial.println(F("\r\n# PCF8574"));
  expander.begin(0x27);
  expander.pinMode(0, OUTPUT);
  expander.pinMode(1, OUTPUT);
  expander.pinMode(2, OUTPUT);
  expander.pinMode(3, OUTPUT);
  expander.pinMode(4, OUTPUT);
  expander.pinMode(5, OUTPUT);
  expander.pinMode(6, OUTPUT);
  for (int p = 1; p < 7; p++) {
    expander.digitalWrite(p, LOW);
    delay(50);
    //delayMicroseconds(50000);
    Serial.print(F("\tP")); Serial.print(p); Serial.print(F(":"));
    Serial.println(expander.digitalRead(p) ? "HIGH" : "LOW");
    delay(50);
    //delayMicroseconds(50000);
  }

  // Flash the LED
  expander.digitalWrite(led_p5, LOW);
  delay(100);
  expander.digitalWrite(led_p5, HIGH);
  delay(100);
  expander.digitalWrite(led_p5, LOW);
  delay(100);
  expander.digitalWrite(led_p5, HIGH);
  delay(100);
  expander.digitalWrite(led_p5, LOW);
  delay(100);
    expander.digitalWrite(led_p5, HIGH);
  delay(100);


  Serial.print("[Info] Offset: "); Serial.println(anemo.WindDirectionOffset);

  Serial.println(F("\r\n# Start"));
  
}

void loop() {
  
  expander.digitalWrite(led_p5, HIGH);  // Only needed with EcoBoard
  expander.digitalWrite(0, HIGH);       // Only needed with EcoBoard
  delay(1000);

  Serial.println(F("\r\nWIND DIRECTION"));
  Serial.print("[Info] Offset: "); Serial.println(anemo.WindDirectionOffset);
  int degree = anemo.get_windDirectionDegree(true);
  //Serial.print("Degree:"); Serial.println(degree);

  //anemo.get_windDirectionCoord(degree);

  Serial.println(F("\r\nWIND SPEED"));
  anemo.get_windspeed(true);
  
  expander.digitalWrite(led_p5, LOW); // Only needed with EcoBoard
  expander.digitalWrite(0, LOW);      // Only needed with EcoBoard

 
  delay(1000);
  

}