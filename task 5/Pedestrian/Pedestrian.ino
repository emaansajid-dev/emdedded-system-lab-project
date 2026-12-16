// PEDESTRIAN TRAFFIC LIGHT MICROCONTROLLER

// 1. Pins
int pedRed = 6, pedGreen = 5;
int button = 2;

// 2. State & Button Memory (0 = not pressed, 1 = pressed)
int state = 1;
int buttonPressed = 0;

// 3. Timers (in milliseconds)
unsigned long timer = 0;
unsigned long t10 = 10000; // 10 seconds

// Helper function to turn Pedestrian LEDs ON (1) or OFF (0)
void setPedLights(int pR, int pG) {
  digitalWrite(pedRed, pR);
  digitalWrite(pedGreen, pG);
}

void checkPeerMessages() {
  while (Serial.available() > 0) {
    char c = (char)Serial.read();
    if (c == 'G' && state == 1) {
      // Car µC cleared the road -> start State 5: Pedestrian GREEN (10s)
      setPedLights(0, 1);
      buttonPressed = 0;
      state = 5;
      timer = millis();
    } else if (c == 'S' && state != 5) {
      setPedLights(1, 0); // Pedestrian Red
    }
  }
}

void setup() {
  pinMode(pedRed, OUTPUT);
  pinMode(pedGreen, OUTPUT);
  pinMode(button, INPUT_PULLUP); // Button connected to GND

  Serial.begin(9600);

  // Start in State 1: Pedestrian Red
  setPedLights(1, 0);
}

void loop() {
  // Remember if the button is pressed at any time
  if (digitalRead(button) == LOW) {
    if (buttonPressed == 0) {
      buttonPressed = 1;
      Serial.write('R'); // Send request to Car µC
    }
  }

  checkPeerMessages();

  if (state == 5) { // Pedestrian GREEN (10s crossing time)
    if (millis() - timer >= t10) {
      setPedLights(1, 0); // Back to Pedestrian Red
      Serial.write('D');  // Tell Car µC: crossing finished
      state = 1;
    }
  }
}