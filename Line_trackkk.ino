// Motor Driver Pins
#define ENA 5
#define ENB 6
#define IN1 7
#define IN2 8
#define IN3 9
#define IN4 10

// Ultrasonic Sensor Pins
#define TRIG_PIN 4
#define ECHO_PIN 11

// Settings
#define carSpeed 150     // Speed (0-255)
#define stopLimit 20     // Distance in cm to stop the car

void setup() {
  Serial.begin(9600);
  
  // Set Motor Pins as Output
  pinMode(ENA, OUTPUT); pinMode(ENB, OUTPUT);
  pinMode(IN1, OUTPUT); pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT); pinMode(IN4, OUTPUT);

  // Set Sensor Pins
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  
  Serial.println("System Ready. Monitoring obstacles...");
}

// Function to measure distance using the HC-SR04
long readDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  
  // pulseIn measures how long the sound took to return
  long duration = pulseIn(ECHO_PIN, HIGH);
  
  // Calculate distance in cm: (Time * Speed of Sound) / 2
  long distance = duration * 0.034 / 2;
  return distance;
}

void moveForward() {
  analogWrite(ENA, carSpeed);
  analogWrite(ENB, carSpeed);
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  Serial.println("Path Clear: Moving Forward");
}

void stopRobot() {
  digitalWrite(ENA, LOW);
  digitalWrite(ENB, LOW);
  Serial.println("OBSTACLE DETECTED: Stopped");
}

void loop() {
  long currentDistance = readDistance();

  // Logic: Move if clear, stop if blocked
  // Note: 0 usually means the sensor timed out or is out of range
  if (currentDistance > stopLimit || currentDistance == 0) {
    moveForward();
  } 
  else {
    stopRobot();
  }

  delay(30); // Small delay to keep the sensor readings stable
}