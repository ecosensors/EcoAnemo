#include <Ecoanemo.h>

const int analogResolution  = 12;       // 10 or 12
  
/* Wind direction */
const int pin_windDritection = 14;                  // (A1)
/* Wind speed */
const int pin_windSpeed = 15;                       // (A0)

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
  Serial.println(F("[OK ] analog reference"));
  analogReference(AR_DEFAULT);                      // 3.3V

  Serial.print(F("[OK] Set analogResolution:"));
  Serial.println(analogResolution);

  Serial.print("[Info] Offset: "); Serial.println(anemo.WindDirectionOffset);

  Serial.println(F("\r\n# Start"));
}

void loop() {
  Serial.println(F("\r\nWIND DIRECTION"));
  Serial.print("[Info] Offset: "); Serial.println(anemo.WindDirectionOffset);
  int degree = anemo.get_windDirectionDegree(true);
  Serial.print("Degree::"); Serial.println(degree);

  anemo.get_windDirectionCoord(degree);

  Serial.println(F("\r\nWIND SPEED"));
  anemo.get_windspeed(true);

  delay(1000);

}