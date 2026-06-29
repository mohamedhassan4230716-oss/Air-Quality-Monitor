#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>

// إعدادات الشاشة OLED
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET    -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// تعريف دبابيس الحساسات والأجهزة
#define DHTPIN 4
#define DHTTYPE DHT22
DHT dht(DHTPIN, DHTTYPE);

#define MQ135_PIN 34
#define LED_PIN 25
#define BUZZER_PIN 26

// متغيرات لتخزين القراءات
float temperature = 0.0;
float humidity = 0.0;
int gasValue = 0;
String aqLevel = "Good";

void setup() {
  Serial.begin(115200);
  
  // تهيئة الحساسات والمخرجات
  dht.begin();
  pinMode(MQ135_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  
  // إطفاء التحذيرات في البداية
  digitalWrite(LED_PIN, LOW);
  digitalWrite(BUZZER_PIN, LOW);

  // تهيئة الشاشة
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("SSD1306 allocation failed"));
    for(;;);
  }
  
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(10, 20);
  display.println("Air Quality Monitor");
  display.setCursor(25, 40);
  display.println("Initializing...");
  display.display();
  delay(2000);
}

void loop() {
  // قراءة الحساسات كل 2 ثانية
  temperature = dht.readTemperature();
  humidity = dht.readHumidity();
  gasValue = analogRead(MQ135_PIN);

  // التحقق من سلامة قراءة الـ DHT22
  if (isnan(temperature) || isnan(humidity)) {
    Serial.println("Failed to read from DHT sensor!");
    return;
  }

  // تحديد مستوى جودة الهواء (AQI Level) بناءً على قراءة الحساس التماثلية
  // في Wokwi الحساس الافتراضي يعطي قيم حتى 4095
  if (gasValue < 1000) {
    aqLevel = "Good";
    digitalWrite(LED_PIN, LOW);
    digitalWrite(BUZZER_PIN, LOW);
  } 
  else if (gasValue >= 1000 && gasValue < 2500) {
    aqLevel = "Moderate";
    digitalWrite(LED_PIN, LOW);
    digitalWrite(BUZZER_PIN, LOW);
  } 
  else {
    aqLevel = "Bad";
    // تفعيل الإنذار (وميض للمبة وصوت للبازر)
    digitalWrite(LED_PIN, HIGH);
    digitalWrite(BUZZER_PIN, HIGH);
  }

  // طباعة القراءات على الـ Serial Monitor للمتابعة
  Serial.print("Gas AO: "); Serial.print(gasValue);
  Serial.print(" | Temp: "); Serial.print(temperature);
  Serial.print(" | Hum: "); Serial.println(humidity);

  // عرض البيانات على شاشة OLED
  display.clearDisplay();
  
  // السطر الأول: جودة الهواء
  display.setTextSize(1);
  display.setCursor(0, 4);
  display.print("AQI: ");
  display.print(gasValue);
  display.print(" (");
  display.print(aqLevel);
  display.print(")");

  // رسم خط فاصل بشكل جمالي
  display.drawFastHLine(0, 18, 128, SSD1306_WHITE);

  // السطر الثاني: درجة الحرارة
  display.setCursor(0, 28);
  display.print("Temp: ");
  display.print(temperature, 1);
  display.write(247); // رمز الدرجة المئوية (°)
  display.print("C");

  // السطر الثالث: الرطوبة
  display.setCursor(0, 48);
  display.print("Hum:  ");
  display.print(humidity, 1);
  display.print(" %");

  display.display();

  // الانتظار لمدة ثانيتين قبل التحديث القادم
  delay(2000);
}