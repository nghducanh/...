/**********************************************************
 * ESP8266 + MQ-2 GAS LEAK DETECTION (BLYNK IoT)
 **********************************************************/

#define BLYNK_TEMPLATE_ID   "TMPL6IpEt0DS-"
#define BLYNK_TEMPLATE_NAME "Ro ri khi ga"
#define BLYNK_AUTH_TOKEN    "-G_ukVtAUwloVhLKea5OxUXrEC62_uOL"

#define BLYNK_PRINT Serial

#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>

char auth[] = BLYNK_AUTH_TOKEN;
char ssid[] = "Tom";
char pass[] = "tom1234567";

BlynkTimer timer;

// ===== PIN =====
#define MQ2_PIN     A0
#define LED_PIN     16   // D0
#define BUZZER_PIN  5    // D1 (ACTIVE HIGH)

// ===== VAR =====
int gasValue = 0;
int gasThreshold = 500;

bool systemEnabled = true;
bool buzzerEnabled = true;

// ===== BLYNK =====
BLYNK_WRITE(V3) { buzzerEnabled = param.asInt(); }
BLYNK_WRITE(V4) { systemEnabled = param.asInt(); }

// ===== SEND DATA =====
void sendData() {
  Blynk.virtualWrite(V1, gasValue);

  if (gasValue > gasThreshold) {
    Blynk.virtualWrite(V0, "⚠ GAS DETECTED");
    Blynk.virtualWrite(V2, 1);
  } else {
    Blynk.virtualWrite(V0, "Safe");
    Blynk.virtualWrite(V2, 0);
  }
}

// ===== SETUP =====
void setup() {
  Serial.begin(9600);

  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  digitalWrite(LED_PIN, LOW);
  digitalWrite(BUZZER_PIN, LOW); // ACTIVE HIGH → OFF

  Blynk.begin(auth, ssid, pass);
  timer.setInterval(1000L, sendData);
}

// ===== LOOP =====
void loop() {
  Blynk.run();
  timer.run();

  gasValue = analogRead(MQ2_PIN);
  Serial.println(gasValue);

  if (!systemEnabled) {
    digitalWrite(BUZZER_PIN, LOW);
    digitalWrite(LED_PIN, LOW);
    return;
  }

  if (gasValue > gasThreshold) {
    digitalWrite(LED_PIN, HIGH);

    if (buzzerEnabled)
      digitalWrite(BUZZER_PIN, HIGH);  // 🔔 KÊU
    else
      digitalWrite(BUZZER_PIN, LOW);
  }
  else {
    digitalWrite(LED_PIN, LOW);
    digitalWrite(BUZZER_PIN, LOW);     // 🔇
  }

  delay(200);
}
