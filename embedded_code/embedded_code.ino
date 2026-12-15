#include <LedControl.h>

#include <LedControl.h>

//#include <LedControl.h>

// MAX7219 connections
#define DIN 11
#define CLK 13
#define CS  10

// KY-040 connections
#define ENC_CLK 2
#define ENC_DT  3
#define ENC_SW  4

// MAX7219 object
LedControl matrix = LedControl(DIN, CLK, CS, 1);

// Counter variables
int count = 0;
bool running = true;

// Encoder variables
int lastCLK;

// Button debounce
bool lastButtonReading = HIGH;
bool stableButtonState = HIGH;
unsigned long lastButtonTime = 0;

const unsigned long debounceTime = 30;

// 3x5 digit patterns
// Each row contains three pixel bits
const byte digits[10][5] = {
  {7, 5, 5, 5, 7},  // 0
  {2, 6, 2, 2, 7},  // 1
  {7, 1, 7, 4, 7},  // 2
  {7, 1, 7, 1, 7},  // 3
  {5, 5, 7, 1, 1},  // 4
  {7, 4, 7, 1, 7},  // 5
  {7, 4, 7, 5, 7},  // 6
  {7, 1, 1, 1, 1},  // 7
  {7, 5, 7, 5, 7},  // 8
  {7, 5, 7, 1, 7}   // 9
};

// Display two-digit number
void displayCount(int number)
{
  int tens = number / 10;
  int ones = number % 10;

  matrix.clearDisplay(0);

  for (int row = 0; row < 5; row++)
  {
    for (int col = 0; col < 3; col++)
    {
      // First digit
      if (digits[tens][row] & (1 << (2 - col)))
      {
        matrix.setLed(0, row + 1, col, true);
      }

      // Second digit
      if (digits[ones][row] & (1 << (2 - col)))
      {
        matrix.setLed(0, row + 1, col + 4, true);
      }
    }
  }
}

// Read rotary encoder
void readEncoder()
{
  int currentCLK = digitalRead(ENC_CLK);

  // Detect falling edge of CLK
  if (currentCLK == LOW && lastCLK == HIGH)
  {
    // Small settling time for mechanical contacts
    delayMicroseconds(500);

    if (digitalRead(ENC_DT) != currentCLK)
    {
      // Clockwise
      if (count < 99)
        count++;
    }
    else
    {
      // Anticlockwise
      if (count > 0)
        count--;
    }

    displayCount(count);
  }

  lastCLK = currentCLK;
}

// Read push button
void readButton()
{
  bool reading = digitalRead(ENC_SW);

  if (reading != lastButtonReading)
  {
    lastButtonTime = millis();
  }

  if (millis() - lastButtonTime > debounceTime)
  {
    if (reading != stableButtonState)
    {
      stableButtonState = reading;

      if (stableButtonState == LOW)
      {
        running = !running;
      }
    }
  }

  lastButtonReading = reading;
}

void setup()
{
  pinMode(ENC_CLK, INPUT_PULLUP);
  pinMode(ENC_DT, INPUT_PULLUP);
  pinMode(ENC_SW, INPUT_PULLUP);

  // Initialize MAX7219
  matrix.shutdown(0, false);
  matrix.setIntensity(0, 5);
  matrix.clearDisplay(0);

  lastCLK = digitalRead(ENC_CLK);

  displayCount(count);
}

void loop()
{
  readButton();

  if (running)
  {
    readEncoder();
  }
}