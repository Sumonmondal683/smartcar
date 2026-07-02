/*
  ============================================================
  Tank RC Car — Optimized for Single-Click Toggling
  ============================================================
  Wiring remains identical. Rapid duplicate app commands are ignored.
  ============================================================
*/

// ── Pin Definitions ──────────────────────────────────────────
#define IN1  2    // Left  motors: direction A
#define IN2  3    // Left  motors: direction B
#define IN3  4    // Right motors: direction A
#define IN4  5    // Right motors: direction B
#define ENA  9    // Left  motors: PWM
#define ENB  10   // Right motors: PWM

// ── Speed & State Tracking ────────────────────────────────────
#define DEFAULT_SPEED  200
int motorSpeed = DEFAULT_SPEED;
char lastCmd = ' ';  // Stores the last processed command to prevent rapid re-triggering

void setup() {
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);

  stopMotors();
  Serial.begin(9600); 
}

void loop() {
  if (Serial.available() > 0) {
    char cmd = (char)Serial.read();
    
    // Ignore invisible characters like newline (\n) or carriage return (\r)
    if (cmd == '\n' || cmd == '\r') return; 

    // DEBOUNCE FILTER: Only change movement if the app sends a NEW command
    if (cmd != lastCmd) {
      handleCommand(cmd);
      lastCmd = cmd; // Lock in the current command
    }
  }
}

// ── Command Handler ───────────────────────────────────────────
void handleCommand(char cmd) {
  switch (cmd) {
    case 'F': moveForward();  break;
    case 'B': moveBackward(); break;
    case 'L': turnLeft();     break;
    case 'R': turnRight();    break;
    case 'S': stopMotors();   break;

    // Speed Mapping
    case '0': setSpeed(0);   break;
    case '1': setSpeed(28);  break;
    case '2': setSpeed(56);  break;
    case '3': setSpeed(85);  break;
    case '4': setSpeed(113); break;
    case '5': setSpeed(141); break;
    case '6': setSpeed(170); break;
    case '7': setSpeed(198); break;
    case '8': setSpeed(226); break;
    case '9': setSpeed(242); break;
    case 'q': setSpeed(255); break;

    default:  break; 
  }
}

// ── Drive Execution Helper ────────────────────────────────────
void drive(int in1State, int in2State, int in3State, int in4State, int leftSpd, int rightSpd) {
  digitalWrite(IN1, in1State);
  digitalWrite(IN2, in2State);
  digitalWrite(IN3, in3State);
  digitalWrite(IN4, in4State);
  
  analogWrite(ENA, leftSpd);
  analogWrite(ENB, rightSpd);
}

// ── Movement Functions ────────────────────────────────────────
void moveForward() {
  drive(HIGH, LOW, HIGH, LOW, motorSpeed, motorSpeed);
}

void moveBackward() {
  drive(LOW, HIGH, LOW, HIGH, motorSpeed, motorSpeed);
}

void turnLeft() {
  drive(LOW, LOW, HIGH, LOW, 0, motorSpeed);
}

void turnRight() {
  drive(HIGH, LOW, LOW, LOW, motorSpeed, 0);
}

void stopMotors() {
  drive(LOW, LOW, LOW, LOW, 0, 0);
}

void setSpeed(int spd) {
  motorSpeed = spd;
  // Re-apply speed to current moving direction if already driving
  if (lastCmd == 'F') moveForward();
  else if (lastCmd == 'B') moveBackward();
  else if (lastCmd == 'L') turnLeft();
  else if (lastCmd == 'R') turnRight();
}