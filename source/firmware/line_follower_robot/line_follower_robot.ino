#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// --- Pin Configuration ---
const int rightMotorFwd = 6;
const int rightMotorBwd = 4;
const int leftMotorFwd = 3;
const int leftMotorBwd = 2;
const int rightMotorPWM = 9;
const int leftMotorPWM = 10;

const int leftOuter = 8;
const int leftInner = 5;
const int center = 11;
const int rightInner = 12;
const int rightOuter = A0;

const int btnUp = 7;
const int btnSelect = A2;
const int btnDown = A3;

// --- Global Variables ---
float Kp = 3.5; 
float Kd = 3.0; 
int lastError = 0;
int baseSpeed = 50; 
int turnSpeed = 0; 

int junctionCount = 0;   
bool flagJunction = false; 
bool zoneSelected = false; 

// Tumhara exact 18-step path mapping + 'R' and 'P' fix at the end
char leftZonePath[] =  { 'S', 'S', 'S', 'R', 'S', 'S', 'R', 'S', 'S', 'S', 'L', 'S', 'S', 'S', 'S', 'L', 'S', 'R', 'P' };
char rightZonePath[] = { 'S', 'S', 'S', 'L', 'S', 'S', 'L', 'S', 'S', 'S', 'R', 'S', 'S', 'S', 'S', 'R', 'S', 'L', 'P' };
char* currentPath;

void setup() {
  Serial.begin(9600);
  
  pinMode(rightMotorFwd, OUTPUT);
  pinMode(rightMotorBwd, OUTPUT);
  pinMode(leftMotorFwd, OUTPUT);
  pinMode(leftMotorBwd, OUTPUT);
  pinMode(rightMotorPWM, OUTPUT);
  pinMode(leftMotorPWM, OUTPUT);

  pinMode(leftOuter, INPUT);
  pinMode(leftInner, INPUT);
  pinMode(center, INPUT);
  pinMode(rightInner, INPUT);
  pinMode(rightOuter, INPUT);

  pinMode(btnUp, INPUT_PULLUP);
  pinMode(btnSelect, INPUT_PULLUP);
  pinMode(btnDown, INPUT_PULLUP);

  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("OLED failed"));
    for(;;);
  }
  
  initMenu();
}

void loop() {
  readSensorsAndFollow();
}

void initMenu() {
  bool confirmed = false;
  while (!confirmed) {
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(WHITE);
    display.setCursor(0,0);
    display.println("Select Zone:");
    
    if (!zoneSelected) {
      display.println("> LEFT ZONE");
      display.println("  RIGHT ZONE");
    } else {
      display.println("  LEFT ZONE");
      display.println("> RIGHT ZONE");
    }
    display.display();

    if (digitalRead(btnUp) == LOW || digitalRead(btnDown) == LOW) {
      zoneSelected = !zoneSelected;
      delay(200); 
    }

    if (digitalRead(btnSelect) == LOW) {
      confirmed = true;
      delay(200);
    }
  }

  if (!zoneSelected) {
    currentPath = leftZonePath;
  } else {
    currentPath = rightZonePath;
  }
  
  // Initial Screen Update
  updateOLED(0, currentPath[0]);
  delay(1000);
}

// OLED counter display function
void updateOLED(int count, char nextAction) {
  display.clearDisplay();
  display.setTextSize(2);
  display.setTextColor(WHITE);
  display.setCursor(0, 10);
  display.print("JUNC: ");
  display.println(count);
  display.print("NEXT: ");
  display.println(nextAction);
  display.display();
}