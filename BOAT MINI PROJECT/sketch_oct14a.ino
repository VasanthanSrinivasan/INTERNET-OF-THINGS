#define BLYNK_TEMPLATE_ID "TMPL3pcbJXRQX"
#define BLYNK_TEMPLATE_NAME "BOAT"
#define BLYNK_AUTH_TOKEN "AUYuCdqL2_Y4PUVNUQRcpU0IwD-dZqcT"

// Your WiFi credentials
char ssid[] = "Vasanth"; // Replace with your WiFi SSID
char pass[] = "12345678"; // Replace with your WiFi Password

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>

#define BUILTIN_LED_PIN 2 // GPIO 2 for the built-in LED
#define VPIN_LED V0 // Virtual pin for controlling the LED

// Motor control pins
#define ENA 5 // Enable pin for Motor A
#define IN1 18 // Input 1 for Motor A
#define IN2 19 // Input 2 for Motor A
#define ENB 23 // Enable pin for Motor B
#define IN3 22 // Input 1 for Motor B
#define IN4 21 // Input 2 for Motor B

// Virtual pins for motor control
#define VPIN_FORWARD V1
#define VPIN_STOP V2
#define VPIN_RIGHT V3
#define VPIN_LEFT V4

char auth[] = BLYNK_AUTH_TOKEN;

int toggleCount = 0; // Count of toggles
unsigned long lastToggleTime = 0; // Time of last toggle
const unsigned long toggleInterval = 1000; // 1 second interval for toggling

void setup() {
  Serial.begin(115200);

  // Attempt to connect to Wi-Fi
  Serial.print("Connecting to WiFi...");
  WiFi.begin(ssid, pass);

  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 20) { // 20 attempts max
    delay(500);
    Serial.print("."); // Print dots while connecting
    attempts++;
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println(" connected!");
    Serial.print("IP address: ");
    Serial.println(WiFi.localIP()); // Print the IP address
  } else {
    Serial.println("Failed to connect to WiFi.");
    while (true); // Stop further execution
  }

  pinMode(BUILTIN_LED_PIN, OUTPUT); // Set built-in LED pin as output
  digitalWrite(BUILTIN_LED_PIN, LOW); // Ensure LED is off initially

  // Motor control pins setup
  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(ENB, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  
  // Initialize motor control pins to low
  digitalWrite(ENA, LOW);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(ENB, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);

  Blynk.begin(auth, ssid, pass); // Connect to Blynk
  Serial.println("Connected to Blynk!");
}

// Function to control motors
void controlMotors(int command) {
  // Stop all motors initially
  digitalWrite(ENA, LOW);
  digitalWrite(ENB, LOW);

  // Turn off other controls
  Blynk.virtualWrite(VPIN_FORWARD, 0);
  Blynk.virtualWrite(VPIN_RIGHT, 0);
  Blynk.virtualWrite(VPIN_LEFT, 0);

  // Control motors based on command
  if (command == 1) { // Forward
    Serial.println("Moving Forward");
    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);
    digitalWrite(ENA, HIGH); // Enable motor A
    digitalWrite(IN3, HIGH);
    digitalWrite(IN4, LOW);
    digitalWrite(ENB, HIGH); // Enable motor B
    Blynk.virtualWrite(VPIN_FORWARD, 1); // Set forward pin high
  } else if (command == 3) { // Turn Right
    Serial.println("Turning Right");
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, LOW); // Stop left motor
    digitalWrite(ENA, LOW);
    digitalWrite(IN3, HIGH);
    digitalWrite(IN4, LOW);
    digitalWrite(ENB, HIGH); // Enable right motor
    Blynk.virtualWrite(VPIN_RIGHT, 1); // Set right pin high
  } else if (command == 4) { // Turn Left
    Serial.println("Turning Left");
    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);
    digitalWrite(ENA, HIGH); // Enable left motor
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, LOW); // Stop right motor
    digitalWrite(ENB, LOW);
    Blynk.virtualWrite(VPIN_LEFT, 1); // Set left pin high
  } else {
    // If no command is active, ensure both motors are off
    Serial.println("No command active. Stopping motors.");
    digitalWrite(ENA, LOW);
    digitalWrite(ENB, LOW);
  }
}

// Handle commands from Blynk app
BLYNK_WRITE(VPIN_FORWARD) {
  toggleSwitch();
  controlMotors(1); // Forward
}

BLYNK_WRITE(VPIN_STOP) {
  Serial.println("Stopping both motors.");
  digitalWrite(ENA, LOW);
  digitalWrite(ENB, LOW);
  toggleCount = 0; // Reset toggle count
}

BLYNK_WRITE(VPIN_LEFT) {
  toggleSwitch();
  controlMotors(4); // Turn Left
}

BLYNK_WRITE(VPIN_RIGHT) {
  toggleSwitch();
  controlMotors(3); // Turn Right
}

// Function to handle switch toggles
void toggleSwitch() {
  unsigned long currentMillis = millis();
  
  // Check if toggle interval has passed
  if (currentMillis - lastToggleTime < toggleInterval) {
    toggleCount++;
  } else {
    toggleCount = 1; // Reset count if interval exceeded
  }
  lastToggleTime = currentMillis;

  // If toggled twice quickly, toggle motors
  if (toggleCount == 2) {
    Serial.println("Toggled switch twice. Toggling motors state.");
    if (digitalRead(ENA) == LOW) {
      // If motors are off, turn them on
      Serial.println("Turning motors ON");
      digitalWrite(ENA, HIGH);
      digitalWrite(ENB, HIGH);
    } else {
      // If motors are on, turn them off
      Serial.println("Turning motors OFF");
      digitalWrite(ENA, LOW);
      digitalWrite(ENB, LOW);
    }
    toggleCount = 0; // Reset toggle count
  }
}

// Function to handle virtual pin writes for LED
BLYNK_WRITE(VPIN_LED) {
  int pinValue = param.asInt(); // Get value from Blynk app
  digitalWrite(BUILTIN_LED_PIN, pinValue); // Set LED state
  Serial.print("LED state changed to: ");
  Serial.println(pinValue); // Print the LED state
  Blynk.virtualWrite(VPIN_LED, pinValue); // Send state back to Blynk
}

void loop() {
  Blynk.run(); // Run Blynk
}
