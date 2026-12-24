
#include <Wire.h>
#include <DHT.h>
#include <LiquidCrystal_I2C.h>

// =====================================
// 1. PIN CONFIGURATION
// =====================================

#define DHT_PIN 15
#define DHT_TYPE DHT22
#define LED_PIN 2

// =====================================
// 2. LCD CONFIGURATION
// =====================================

#define LCD_ADDRESS 0x27
#define LCD_COLUMNS 16
#define LCD_ROWS 2

// =====================================
// 3. SENSOR AND LCD OBJECTS
// =====================================

DHT dht(DHT_PIN, DHT_TYPE);

LiquidCrystal_I2C lcd(
  LCD_ADDRESS,
  LCD_COLUMNS,
  LCD_ROWS
);

// =====================================
// 4. SYSTEM SETTINGS
// =====================================

const float TEMP_THRESHOLD = 30.0;
const unsigned long UPDATE_INTERVAL = 2000;

unsigned long previousMillis = 0;

// =====================================
// 5. SETUP
// =====================================

void setup() {

  Serial.begin(115200);

  // Initialize DHT22
  dht.begin();

  // Initialize LED
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  // Initialize I2C LCD
  Wire.begin(21, 22);

  lcd.init();
  lcd.backlight();

  // Startup display
  lcd.setCursor(0, 0);
  lcd.print("ESP32 MONITOR");

  lcd.setCursor(0, 1);
  lcd.print("Initializing...");

  Serial.println("==========================");
  Serial.println("ESP32 ENVIRONMENT MONITOR");
  Serial.println("System Initializing...");
  Serial.println("==========================");

  delay(2000);

  lcd.clear();

  Serial.println("System Ready!");
}

// =====================================
// 6. MAIN PROGRAM
// =====================================

void loop() {

  unsigned long currentMillis = millis();

  // Update readings every 2 seconds
  if (currentMillis - previousMillis >= UPDATE_INTERVAL) {

    previousMillis = currentMillis;

    // Read sensor data
    float temperature = dht.readTemperature();
    float humidity = dht.readHumidity();

    // =================================
    // 7. SENSOR ERROR HANDLING
    // =================================

    if (isnan(temperature) || isnan(humidity)) {

      lcd.clear();

      lcd.setCursor(0, 0);
      lcd.print("SENSOR ERROR!");

      lcd.setCursor(0, 1);
      lcd.print("Check DHT22");

      digitalWrite(LED_PIN, LOW);

      Serial.println("ERROR: Failed to read DHT22!");

      return;
    }

    // =================================
    // 8. LCD DISPLAY
    // =================================

    lcd.setCursor(0, 0);
    lcd.print("Temp: ");
    lcd.print(temperature, 1);
    lcd.write(byte(223));
    lcd.print("C   ");

    lcd.setCursor(0, 1);
    lcd.print("Humidity: ");
    lcd.print(humidity, 1);
    lcd.print("%   ");

    // =================================
    // 9. TEMPERATURE WARNING SYSTEM
    // =================================

    if (temperature >= TEMP_THRESHOLD) {

      digitalWrite(LED_PIN, HIGH);

      Serial.println("WARNING: HIGH TEMPERATURE!");

    } else {

      digitalWrite(LED_PIN, LOW);

      Serial.println("Temperature Normal");
    }

    // =================================
    // 10. SERIAL MONITOR OUTPUT
    // =================================

    Serial.println("--------------------------");

    Serial.print("Temperature: ");
    Serial.print(temperature, 1);
    Serial.println(" C");

    Serial.print("Humidity: ");
    Serial.print(humidity, 1);
    Serial.println(" %");

    Serial.print("LED Status: ");

    if (temperature >= TEMP_THRESHOLD) {
      Serial.println("ON - WARNING");
    } else {
      Serial.println("OFF - NORMAL");
    }

    Serial.println("--------------------------");
  }
}
