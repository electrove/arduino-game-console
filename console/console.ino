const int JOY_X = A0;
const int JOY_Y = A1;
const int JOY_SW = 2;

const int CENTER = 512;
const int DEAD_ZONE = 200;   // distance from center that counts as "pushed"

enum Direction { NONE, UP, DOWN, LEFT, RIGHT };

Direction lastDirection = NONE;   // global: survives between loop() passes

void setup() {
  pinMode(JOY_SW, INPUT_PULLUP);
  Serial.begin(9600);
}

void loop() {
  Direction current = readDirection();   // read the hardware once per pass

  if (current != lastDirection) {
    Serial.println(directionName(current));
    lastDirection = current;
  }
}

Direction readDirection() {
  int dx = analogRead(JOY_X) - CENTER;   // negative = left, positive = right
  int dy = analogRead(JOY_Y) - CENTER;   // negative = up, positive = down

  if (abs(dx) < DEAD_ZONE && abs(dy) < DEAD_ZONE) {
    return NONE;                         // stick is near the center
  }

  if (abs(dx) > abs(dy)) {               // horizontal push is stronger
    return (dx < 0) ? LEFT : RIGHT;
  } else {                               // vertical push is stronger
    return (dy < 0) ? UP : DOWN;
  }
}

const char* directionName(Direction d) {
  switch (d) {
    case UP:    return "UP";
    case DOWN:  return "DOWN";
    case LEFT:  return "LEFT";
    case RIGHT: return "RIGHT";
    default:    return "NONE";
  }
}