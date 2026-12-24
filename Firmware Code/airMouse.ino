#include <BleMouse.h>
#include <Adafruit_MPU6050.h>
#include <Wire.h> // Necessary for I2C

#define LEFTBUTTON 19
#define RIGHTBUTTON 18
#define SPEED 10

Adafruit_MPU6050 mpu;
BleMouse bleMouse("ESP32 Air Mouse", "Maker", 100); // Added name/battery for better visibility

bool mpuInitialized = false;

void setup() {
  Serial.begin(115200);

  pinMode(LEFTBUTTON, INPUT_PULLUP);
  pinMode(RIGHTBUTTON, INPUT_PULLUP);

  Wire.begin(21, 22); // Explicitly tell ESP32 which pins to use
  bleMouse.begin();

  Serial.println("Bluetooth started. Waiting for connection...");
}

void loop() {
  if (bleMouse.isConnected()) {
    
    // Initialize MPU only once after connection is established
    if (!mpuInitialized) {
      if (!mpu.begin(0x68)) {
        Serial.println("Could not find MPU6050!");
        delay(1000);
        return;
      }
      Serial.println("MPU6050 Ready!");
      mpu.setFilterBandwidth(MPU6050_BAND_21_HZ);
      mpuInitialized = true;
    }

    sensors_event_t a, g, temp;
    mpu.getEvent(&a, &g, &temp);

    // Using Gyro Z and X for mouse movement
    // We cast to int because bleMouse.move expects integers
    int moveX = (int)(g.gyro.z * -SPEED);
    int moveY = (int)(g.gyro.x * -SPEED);
    
    if (abs(moveX) > 1 || abs(moveY) > 1) { // Deadzone to prevent drifting
      bleMouse.move(moveX, moveY);
    }

    // Smoother Button Logic
    if (digitalRead(LEFTBUTTON) == LOW) {
      if (!bleMouse.isPressed(MOUSE_LEFT)) {
        bleMouse.press(MOUSE_LEFT);
      }
    } else {
      if (bleMouse.isPressed(MOUSE_LEFT)) {
        bleMouse.release(MOUSE_LEFT);
      }
    }

    if (digitalRead(RIGHTBUTTON) == LOW) {
       bleMouse.click(MOUSE_RIGHT);
       delay(200); // Smaller delay for right click
    }
  }
}