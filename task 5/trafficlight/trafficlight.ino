// CAR TRAFFIC LIGHT MICROCONTROLLER

// 1. Pins
int carRed = 10, carYellow = 9, carGreen = 8;

// 2. State & Pedestrian Request Memory (0 = no request, 1 = requested)
int state = 1;
int buttonPressed = 0;

// 3. Timers (in milliseconds)
unsigned long timer = 0;
unsigned long t10 = 10000; // 10 seconds
unsigned long t5  = 5000;  // 5 seconds
unsigned long t3  = 3000;  // 3 seconds

// Helper function to turn Car LEDs ON (1) or OFF (0)
void setCarLights(int cR, int cY, int cG) {
  digitalWrite(carRed, cR);
  digitalWrite(carYellow, cY);
  digitalWrite(carGreen, cG);
}

void checkPeerMessages() {
  while (Serial.available() > 0) {
    char c = (char)Serial.read();
    if (c == 'R') {
      buttonPressed = 1; // Pedestrian requested crossing
    } else if (c == 'D' && state == 5) {
      // Pedestrian finished 10s crossing -> back to State 1 (Both Red)
      setCarLights(1, 0, 0);
      state = 1;
      timer = millis();
    }
  }
}

void setup() {
  pinMode(carRed, OUTPUT);
  pinMode(carYellow, OUTPUT);
  pinMode(carGreen, OUTPUT);

  Serial.begin(9600);

  // Start in State 1: Car Red
  setCarLights(1, 0, 0);
  Serial.write('S'); // Pedestrian Stop (Red)
  timer = millis();
}

void loop() {
  checkPeerMessages();

  switch (state) {
    case 1: // Both RED (3s safety pause)
      if (millis() - timer >= t3) {
        setCarLights(1, 1, 0); // Car Red+Yellow
        state = 2;
        timer = millis();
      }
      break;

    case 2: // Car RED + YELLOW (3s)
      if (millis() - timer >= t3) {
        setCarLights(0, 0, 1); // Car Green
        state = 3;
        timer = millis();
      }
      break;

    case 3: // Car GREEN (waits for button request + at least 10s)
      if (buttonPressed == 1 && millis() - timer >= t10) {
        setCarLights(0, 1, 0); // Car Yellow
        buttonPressed = 0;        // Clear button memory
        state = 4;
        timer = millis();
      }
      break;

    case 4: // Car YELLOW (5s)
      if (millis() - timer >= t5) {
        setCarLights(1, 0, 0); // Car Red
        Serial.write('G');    // Tell Pedestrian µC: Pedestrian Green
        state = 5;
        timer = millis();
      }
      break;

    case 5: // Pedestrian GREEN active (10s crossing time tracked on Ped µC)
      setCarLights(1, 0, 0); // Keep Car Red
      break;
  }
}