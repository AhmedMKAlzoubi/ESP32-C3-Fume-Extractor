// ESP32-C3 Super Mini fume extractor
// PWM via analogWrite() on GPIO0, pot on GPIO1, LEDs on 5/6/7/8

const int MOTOR_PWM_PIN  = 0;   // GPIO0 -> IRLZ44N gate
const int POT_PIN        = 1;   // GPIO1 / A1 -> pot wiper
const int LED_BLUE_PIN   = 5;   // ON/OFF indicator
const int LED_RED_PIN    = 6;   // High speed
const int LED_YELLOW_PIN = 7;   // Mid speed
const int LED_GREEN_PIN  = 8;   // Low speed

void setup() {
  pinMode(LED_BLUE_PIN,   OUTPUT);
  pinMode(LED_RED_PIN,    OUTPUT);
  pinMode(LED_YELLOW_PIN, OUTPUT);
  pinMode(LED_GREEN_PIN,  OUTPUT);
  digitalWrite(LED_BLUE_PIN,   LOW);
  digitalWrite(LED_RED_PIN,    LOW);
  digitalWrite(LED_YELLOW_PIN, LOW);
  digitalWrite(LED_GREEN_PIN,  LOW);

  pinMode(MOTOR_PWM_PIN, OUTPUT);
}

void loop() {
  int potRaw = analogRead(POT_PIN);
  int duty   = map(potRaw, 0, 4095, 0, 255);

  if (duty < 5) duty = 0;

  analogWrite(MOTOR_PWM_PIN, duty);

  // Blue LED: ON/OFF indicator
  digitalWrite(LED_BLUE_PIN, (duty == 0) ? LOW : HIGH);

  // Speed band LEDs
  digitalWrite(LED_GREEN_PIN,  LOW);
  digitalWrite(LED_YELLOW_PIN, LOW);
  digitalWrite(LED_RED_PIN,    LOW);

  if      (duty > 0   && duty <= 85)  digitalWrite(LED_GREEN_PIN,  HIGH); // Low
  else if (duty > 85  && duty <= 170) digitalWrite(LED_YELLOW_PIN, HIGH); // Mid
  else if (duty > 170)                digitalWrite(LED_RED_PIN,    HIGH); // High

  delay(10);
}