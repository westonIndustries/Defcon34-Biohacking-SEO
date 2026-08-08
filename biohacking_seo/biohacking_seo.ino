#include <Wire.h>
#include <math.h>

#define LP55231_ADDRESS 0x32
#define SAO_SDA 21  
#define SAO_SCL 22  

// Uncomment if your SAO needs these pins driven HIGH to enable the chip
// #define SAO_GPIO1 2  
// #define SAO_GPIO2 4  

void writeRegister(uint8_t reg, uint8_t value) {
  Wire.beginTransmission(LP55231_ADDRESS);
  Wire.write(reg);
  Wire.write(value);
  Wire.endTransmission();
}

void setup() {
  Serial.begin(115200);
  
  #ifdef SAO_GPIO1
    pinMode(SAO_GPIO1, OUTPUT);
    digitalWrite(SAO_GPIO1, HIGH);
    delay(10);
  #endif
  #ifdef SAO_GPIO2
    pinMode(SAO_GPIO2, OUTPUT);
    digitalWrite(SAO_GPIO2, HIGH);
    delay(10); 
  #endif

  Wire.begin(SAO_SDA, SAO_SCL);

  writeRegister(0x00, 0x40); // Wake up chip
  delay(2);
  writeRegister(0x36, 0x36); // Set internal clock & auto charge pump

  // Set safe current limits (~17.5mA) for all 9 channels so they can illuminate
  for (uint8_t reg = 0x26; reg <= 0x2E; reg++) {
    writeRegister(reg, 0xAF); 
  }
}

void loop() {
  // Generates a biological "breathing" rhythm using a time variable
  float timeInSeconds = millis() / 1000.0;
  
  // A standard resting respiration rate is roughly 1 breathe every 4-5 seconds
  float breathSpeed = 1.5; 

  // Math formula for natural biological fading
  // Using the exponent of sin(x) creates a smooth, lifelike pulse profile
  float biologicalCurve = exp(sin(timeInSeconds * breathSpeed));
  
  // Normalize the value to fit nicely into a standard 0-255 PWM window
  // (exp(1) is ~2.718, exp(-1) is ~0.368)
  float normalizedValue = (biologicalCurve - 0.368) / (2.718 - 0.368);
  uint8_t baseBrightness = normalizedValue * 255;

  // Let's create an organic shifting wave color cycle. 
  // By splitting the 9 channels into 3 offset groups (e.g. Red, Green, Blue arrays),
  // the colors blend dynamically over time.
  
  for (int channel = 0; channel < 9; channel++) {
    uint8_t pwmRegister = 0x16 + channel;
    uint8_t channelBrightness = 0;

    // Shift the wave phase slightly depending on the channel index
    if (channel % 3 == 0) {
      // Group 1 (Channels 1, 4, 7): Standard pulse
      channelBrightness = baseBrightness;
    } 
    else if (channel % 3 == 1) {
      // Group 2 (Channels 2, 5, 8): Delayed phase shift
      float shiftCurve = exp(sin((timeInSeconds * breathSpeed) + 2.0));
      channelBrightness = ((shiftCurve - 0.368) / (2.718 - 0.368)) * 255;
    } 
    else {
      // Group 3 (Channels 3, 6, 9): Reverse phase pulse
      float shiftCurve = exp(cos(timeInSeconds * breathSpeed));
      channelBrightness = ((shiftCurve - 0.368) / (2.718 - 0.368)) * 255;
    }

    // Write the unique calculated value to each physical LED pin
    writeRegister(pwmRegister, channelBrightness);
  }

  delay(10); // Small pause to keep the ESP32 background tasks stable
}
