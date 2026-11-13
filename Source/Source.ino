const int potentiometerPin = 2; // Pin connected to the potentiometer
const int ledPin = 25;          // Pin connected to the LEDv

bool ledEnabled = false;
int potValue = 0;
int ledIntensity = 0;

void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  Serial.println("Hello, ESP32-S2!");

  // Set the LED pin as an output
  pinMode(ledPin, OUTPUT);
  pinMode(potentiometerPin, INPUT);
}

void loop() {
  // Read the analog input from the potentiometer
  potValue = analogRead(potentiometerPin);

  // Map the potentiometer values to LED intensity levels
  ledIntensity = map(potValue, 0, 4095, 0, 255);

  // Control the LED intensity using analogWrite
  analogWrite(ledPin, ledIntensity);

  // Print potentiometer values and LED intensity to Serial Monitor
  Serial.print("Potentiometer: ");
  Serial.print(potValue);
  Serial.print(" | LED Intensity: ");
  Serial.println(ledIntensity);

  delay(100); // Add a small delay to avoid flickering in the Serial Monitor
}
