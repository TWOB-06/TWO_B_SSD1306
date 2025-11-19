/*
  TWO_B_SSD1306 Library - Basic Example
  
  Demonstrates the use of TWO_B_SSD1306 library with SSD1306 OLED display.
  This example shows text, graphics, and basic animations.
  
  Hardware Required:
  - Arduino Board (Uno, Nano, Mega, ESP8266, ESP32, etc.)
  - SSD1306 OLED Display (128x64 or 128x32)
  - I2C or SPI connections
  
  Circuit (for I2C):
  - Display SDA -> Arduino SDA (A4 on Uno)
  - Display SCL -> Arduino SCL (A5 on Uno)
  - Display VCC -> 5V (or 3.3V depending on module)
  - Display GND -> GND
  
  Created by TWO_B
  Based on Adafruit_SSD1306 library
*/

#include <Wire.h>
#include <TWO_B_SSD1306.h>

// Declaration for an SSD1306 display connected to I2C (SDA, SCL pins)
// Reset pin # (or -1 if sharing Arduino reset pin)
#define SCREEN_WIDTH 128 // OLED display width, in pixels
#define SCREEN_HEIGHT 32 // OLED display height, in pixels
#define OLED_RESET     -1 // Reset pin # (or -1 if sharing Arduino reset pin)
#define SCREEN_ADDRESS 0x3C // I2C address (0x3C for 128x32, 0x3D for some 128x64)

// Create display object
TWO_B_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

void setup() {
  Serial.begin(9600);
  
  // Initialize display
  if(!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    Serial.println(F("SSD1306 allocation failed"));
    for(;;); // Don't proceed, loop forever
  }

  // Show custom splash screen (from splash.h)
  display.display();
  delay(2000); // Pause for 2 seconds

  // Clear the buffer
  display.clearDisplay();
  
  // Display welcome text
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.println(F("TWO_B SSD1306"));
  display.println(F("Library v1.0"));
  display.println(F("Ready!"));
  display.display();
  delay(2000);
}

void loop() {
  // Test text display
  testText();
  delay(2000);
  
  // Test graphics
  testGraphics();
  delay(2000);
  
  // Test animation
  testAnimation();
  delay(2000);
}

void testText() {
  display.clearDisplay();
  
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.println(F("Text Size 1"));
  
  display.setTextSize(2);
  display.println(F("Size 2"));
  
  display.display();
}

void testGraphics() {
  display.clearDisplay();
  
  // Draw rectangles
  display.drawRect(0, 0, display.width(), display.height(), SSD1306_WHITE);
  display.fillRect(10, 10, 20, 10, SSD1306_WHITE);
  
  // Draw circles
  display.drawCircle(60, 16, 10, SSD1306_WHITE);
  display.fillCircle(90, 16, 8, SSD1306_WHITE);
  
  display.display();
}

void testAnimation() {
  // Moving ball animation
  for(int x = 0; x < display.width() - 8; x += 2) {
    display.clearDisplay();
    
    // Draw ball
    display.fillCircle(x + 4, display.height()/2, 4, SSD1306_WHITE);
    
    // Draw text
    display.setTextSize(1);
    display.setCursor(0, 0);
    display.print(F("Ball X: "));
    display.print(x);
    
    display.display();
    delay(30);
  }
}