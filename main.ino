// arduino-cli compile --fqbn STMicroelectronics:stm32:GenF1:pnum=BLUEPILL_F103C8,usb=HID --output-dir ./build && stm32flash -w ./build/a.ino.bin -v -g 0x0 /dev/ttyUSB0


#include <Arduino.h>
#include <Keyboard.h> // Pulls in the native USB HID profile

void setup() {
  // 1. Force physical USB re-enumeration (The Blue Pill reset trick)
  // Pull D+ low briefly so the PC cleanly detects a "new" connection
  pinMode(PA12, OUTPUT);
  digitalWrite(PA12, LOW); 
  delay(100); 
  pinMode(PA12, INPUT); 

  pinMode(LED_BUILTIN, OUTPUT);
  
  // 2. CRITICAL FIX: Attach the PluggableUSB Keyboard descriptor.
  // This stops error -32/-71 by giving the PC a valid configuration map.
  Keyboard.begin(); 
}

bool isUsbHostAwake() {
  // Verify USB peripheral clock is running
  if (!(RCC->APB1ENR & RCC_APB1ENR_USBEN)) return false;

  // Check if the hardware bus is suspended (PC asleep / off)
  if (USB->ISTR & USB_ISTR_SUSP) return false;

  // Track Start-of-Frame (SOF) packets broadcasted by the active host
  static uint16_t lastFrame = 0;
  uint16_t currentFrame = USB->FNR & 0x07FF;
  bool framesMoving = (currentFrame != lastFrame);
  lastFrame = currentFrame;

  return framesMoving;
}

void loop() {
  if (isUsbHostAwake()) {
    digitalWrite(LED_BUILTIN, LOW);  // LED ON: PC is actively running
  } else {
    digitalWrite(LED_BUILTIN, HIGH); // LED OFF: PC is suspended or powered down
  }

  delay(100); 
}