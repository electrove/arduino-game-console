#include <LedControl.h>

const int JOY_X = A0;
const int JOY_Y = A1;
const int JOY_SW = 2;

const int CENTER = 512;
const int DEAD_ZONE = 200;   

//matrix
const int DIN_PIN = 12;
const int CLK_PIN = 11;
const int CS_PIN = 10;
LedControl matrix(DIN_PIN, CLK_PIN, CS_PIN, 1);


enum Direction { NONE, UP, DOWN, LEFT, RIGHT };

//forward declaration
Direction readDirection();
const char* directionName(Direction d);

//states for the dot
int dotX = 3;
int dotY = 3;
const unsigned long MOVE_INTERVAL = 200;
unsigned long lastMove = 0;

void setup() {
  pinMode(JOY_SW, INPUT_PULLUP);
  Serial.begin(9600);

  matrix.shutdown(0, false);
  matrix.setIntensity(0, 2);
  matrix.clearDisplay(0);
  matrix.setLed(0, dotY, dotX, true);
}

void loop() {
  Direction dir = readDirection();

  if (millis() - lastMove >= MOVE_INTERVAL)
  {
    lastMove = millis();
    matrix.setLed(0, dotY, dotX, false);
    
    if (dir == UP)
    {
      dotY--;
    } else if (dir == DOWN) {
      dotY++;
    } else if (dir == RIGHT){
      dotX++;
    } else if (dir == LEFT) {
      dotX--;
    }

    if (dotX > 7)
    {
      dotX = 0;
    } else if (dotX < 0){
      dotX = 7;
    }

    if (dotY > 7){
      dotY = 0;
    }else if (dotY < 0){
      dotY = 7;
    }
    matrix.setLed(0, dotY, dotX, true);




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