/*
  TWO_B_SSD1306 Library - Advanced Example
  
  Demonstrates advanced features including:
  - Scrolling text
  - Sensor data display
  - Custom graphics
  - Screen invert and dimming
  
  Hardware Required:
  - Arduino Board
  - SSD1306 OLED Display (128x64 recommended)
  - Optional: DHT sensor or other sensors
  
  Created by TWO_B
*/

#include <Wire.h>
#include <TWO_B_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define SCREEN_ADDRESS 0x3C

TWO_B_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// Variables for demo
unsigned long previousMillis = 0;
int counter = 0;
float temperature = 25.5;
int humidity = 60;

void setup() {
  Serial.begin(9600);
  
  if(!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    Serial.println(F("SSD1306 allocation failed"));
    for(;;);
  }

  // Show splash screen
  display.display();
  delay(2000);
  
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
}

void loop() {
  unsigned long currentMillis = millis();
  
  // Update display every 100ms
  if (currentMillis - previousMillis >= 100) {
    previousMillis = currentMillis;
    
    updateDisplay();
    counter++;
    
    // Simulate sensor data
    temperature += random(-10, 11) / 10.0;
    humidity = random(40, 80);
  }
  
  // Demo different features every 5 seconds
  if (counter % 50 == 0) {
    demoFeatures();
  }
}

void updateDisplay() {
  display.clearDisplay();
  
  // Header
  display.fillRect(0, 0, SCREEN_WIDTH, 12, SSD1306_WHITE);
  display.setTextColor(SSD1306_BLACK);
  display.setCursor(2, 2);
  display.print(F("TWO_B MONITOR"));
  
  // Reset text color
  display.setTextColor(SSD1306_WHITE);
  
  // Temperature display
  display.setCursor(0, 16);
  display.setTextSize(1);
  display.print(F("Temp: "));
  display.setTextSize(2);
  display.print(temperature, 1);
  display.setTextSize(1);
  display.print(F(" C"));
  
  // Humidity display
  display.setCursor(0, 35);
  display.print(F("Humidity: "));
  display.setTextSize(2);
  display.print(humidity);
  display.setTextSize(1);
  display.print(F(" %"));
  
  // Progress bar
  int barWidth = map(humidity, 0, 100, 0, SCREEN_WIDTH - 4);
  display.drawRect(0, 54, SCREEN_WIDTH, 10, SSD1306_WHITE);
  display.fillRect(2, 56, barWidth - 4, 6, SSD1306_WHITE);
  
  display.display();
}

void demoFeatures() {
  // Test scrolling
  display.clearDisplay();
  display.setTextSize(2);
  display.setCursor(0, 20);
  display.print(F("Scrolling"));
  display.display();
  delay(1000);
  
  display.startscrollright(0x00, 0x0F);
  delay(2000);
  display.stopscroll();
  delay(500);
  
  display.startscrollleft(0x00, 0x0F);
  delay(2000);
  display.stopscroll();
  delay(500);
  
  // Test invert display
  display.clearDisplay();
  display.setTextSize(2);
  display.setCursor(10, 20);
  display.print(F("INVERT"));
  display.display();
  delay(500);
  
  display.invertDisplay(true);
  delay(1000);
  display.invertDisplay(false);
  delay(500);
  
  // Test dim
  display.clearDisplay();
  display.setTextSize(2);
  display.setCursor(20, 20);
  display.print(F("DIMMED"));
  display.display();
  delay(500);
  
  display.dim(true);
  delay(2000);
  display.dim(false);
  delay(500);
  
  // Draw custom logo or pattern
  drawCustomPattern();
  delay(2000);
}

void drawCustomPattern() {
  display.clearDisplay();
  
  // Draw geometric pattern
  for(int i = 0; i < SCREEN_HEIGHT; i += 8) {
    display.drawLine(0, i, SCREEN_WIDTH, SCREEN_HEIGHT - i, SSD1306_WHITE);
  }
  
  for(int i = 0; i < SCREEN_WIDTH; i += 8) {
    display.drawLine(i, 0, SCREEN_WIDTH - i, SCREEN_HEIGHT, SSD1306_WHITE);
  }
  
  // Center text
  display.setTextSize(1);
  display.setTextColor(SSD1306_BLACK);
  display.fillRect(30, 28, 68, 10, SSD1306_WHITE);
  display.setCursor(35, 30);
  display.print(F("TWO_B TECH"));
  
  display.display();
}