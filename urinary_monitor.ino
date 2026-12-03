#include <LiquidCrystal.h>

// LCD connections: RS, E, D4, D5, D6, D7
LiquidCrystal lcd(2, 15, 19, 18, 5, 4);

// Ultrasonic sensor connections
#define TRIG_PIN 23
#define ECHO_PIN 22

// Buzzer connection
#define BUZZER_PIN 21

// Distance thresholds in centimeters
const float FULL_DISTANCE = 10.0;
const float WARNING_DISTANCE = 5.0;

// Buzzer timing
unsigned long lastBeepTime = 0;
bool buzzerState = false;

void setup() {
  Serial.begin(115200);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  digitalWrite(TRIG_PIN, LOW);
  digitalWrite(BUZZER_PIN, LOW);

  // Initialize LCD
  lcd.begin(16, 2);

  lcd.setCursor(0, 0);
  lcd.print("Urinary Bottle");
  lcd.setCursor(0, 1);
  lcd.print("Level Monitor");
  delay(2000);

  lcd.clear();
}

// Read distance from ultrasonic sensor
float getDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(3);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  // Wait up to 30 ms for echo
  unsigned long duration = pulseIn(ECHO_PIN, HIGH, 30000UL);

  if (duration == 0) {
    return -1.0; // Invalid reading
  }

  // Convert echo time to distance in centimeters
  return duration * 0.0343 / 2.0;
}

void loop() {
  float distance = getDistance();

  // Handle sensor errors
  if (distance < 0) {
    lcd.setCursor(0, 0);
    lcd.print("Sensor Error    ");
    lcd.setCursor(0, 1);
    lcd.print("Check Sensor    ");

    digitalWrite(BUZZER_PIN, LOW);
    buzzerState = false;

    Serial.println("Sensor error: No echo detected");
    delay(300);
    return;
  }

  // Print distance to Serial Monitor
  Serial.print("Distance: ");
  Serial.print(distance, 1);
  Serial.println(" cm");

  // Display measured distance
  lcd.setCursor(0, 0);
  lcd.print("Distance:");
  lcd.print(distance, 1);
  lcd.print("cm   ");

  // LEVEL 1: BOTTLE FULL
  // Small distance = high liquid level
  if (distance >FULL_DISTANCE) {
    lcd.setCursor(0, 1);
    lcd.print("BOTTLE: LOW    ");

    digitalWrite(BUZZER_PIN, LOW);
    buzzerState = false;
  }

  // LEVEL 2: WARNING
  // Medium distance = liquid level has dropped
  else if (distance >=WARNING_DISTANCE) {
    lcd.setCursor(0, 1);
    lcd.print("WARNING: MEDIUM   ");

    // Intermittent beep
    //if (millis() - lastBeepTime >= 300) 
    //lastBeepTime = millis();
    //buzzerState = !buzzerState;
    //digitalWrite(BUZZER_PIN, buzzerState);
    
  }

  // LEVEL 3: NEARLY EMPTY
  // Large distance = low liquid level
  else {
    lcd.setCursor(0, 1);
    lcd.print("ALERT: FULL      ");

    // Continuous buzzer
    digitalWrite(BUZZER_PIN, HIGH);
    buzzerState = true;
  }

  delay(50);
}
