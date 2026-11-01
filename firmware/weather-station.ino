// Pico desk weather station
// Screen: 1.3" ST7789 240x240 (SPI) | Sensor: AHT10 (I2C, same library as AHT20) | Input: EC11 encoder + push switch
// Board package: "Raspberry Pi Pico" by Earle Philhower
// Libraries: Adafruit ST7735 and ST7789 Library, Adafruit GFX, Adafruit AHTX0

#include <Adafruit_GFX.h>
#include <Adafruit_ST7789.h>
#include <Adafruit_AHTX0.h>
#include <SPI.h>
#include <Wire.h>

// ---- Pins (match the schematic) ----
#define TFT_CS  17
#define TFT_DC  20
#define TFT_RST 21
#define TFT_BL  22   // drives the P-MOSFET gate: LOW = backlight ON
#define ENC_A   14
#define ENC_B   15
#define ENC_SW  13
#define I2C_SDA 4
#define I2C_SCL 5

Adafruit_ST7789 tft = Adafruit_ST7789(TFT_CS, TFT_DC, TFT_RST);
Adafruit_AHTX0 aht;

// ---- History: one sample per minute, newest on the right ----
#define HIST 200
float tHist[HIST];
float hHist[HIST];
int histCount = 0;

const uint8_t brightLevels[] = {255, 160, 80, 20};
int brightIndex = 0;

const int PAGES = 3;              // 0 = now, 1 = temperature graph, 2 = humidity graph
int page = 0;
bool needFullRedraw = true;

float temperature = 0, humidity = 0;
unsigned long lastRead = 0, lastSample = 0;

void setBrightness() {
  // MOSFET flips the logic, so invert the PWM value
  analogWrite(TFT_BL, 255 - brightLevels[brightIndex]);
}

// Returns +1 or -1 once per encoder click, otherwise 0
int8_t readEncoder() {
  static const int8_t table[16] = {0,-1,1,0, 1,0,0,-1, -1,0,0,1, 0,1,-1,0};
  static uint8_t prev = 0;
  static int8_t acc = 0;
  uint8_t cur = (digitalRead(ENC_A) << 1) | digitalRead(ENC_B);
  acc += table[(prev << 2) | cur];
  prev = cur;
  if (acc >= 4) { acc = 0; return 1; }
  if (acc <= -4) { acc = 0; return -1; }
  return 0;
}

void addSample() {
  if (histCount == HIST) {
    for (int i = 1; i < HIST; i++) { tHist[i - 1] = tHist[i]; hHist[i - 1] = hHist[i]; }
    histCount--;
  }
  tHist[histCount] = temperature;
  hHist[histCount] = humidity;
  histCount++;
}

void drawNow() {
  if (needFullRedraw) {
    tft.fillScreen(ST77XX_BLACK);
    tft.setTextSize(2);
    tft.setTextColor(ST77XX_CYAN, ST77XX_BLACK);
    tft.setCursor(10, 10);
    tft.print("Temperature");
    tft.setCursor(10, 130);
    tft.print("Humidity");
    needFullRedraw = false;
  }
  char buf[16];
  tft.setTextSize(5);
  tft.setTextColor(ST77XX_WHITE, ST77XX_BLACK);   // black background wipes old digits
  snprintf(buf, sizeof(buf), "%5.1f C", temperature);
  tft.setCursor(10, 50);
  tft.print(buf);
  tft.setTextColor(ST77XX_GREEN, ST77XX_BLACK);
  snprintf(buf, sizeof(buf), "%5.1f %%", humidity);
  tft.setCursor(10, 170);
  tft.print(buf);
}

void drawGraph(const char* title, float* data, uint16_t colour, const char* unit) {
  tft.fillScreen(ST77XX_BLACK);
  tft.setTextSize(2);
  tft.setTextColor(colour, ST77XX_BLACK);
  tft.setCursor(10, 8);
  tft.print(title);

  const int gx = 30, gy = 40, gw = 200, gh = 160;
  tft.drawRect(gx - 1, gy - 1, gw + 2, gh + 2, ST77XX_WHITE);
  if (histCount < 2) {
    tft.setTextSize(1);
    tft.setTextColor(ST77XX_WHITE, ST77XX_BLACK);
    tft.setCursor(gx + 10, gy + 10);
    tft.print("Collecting data...");
    return;
  }

  float lo = data[0], hi = data[0];
  for (int i = 1; i < histCount; i++) {
    if (data[i] < lo) lo = data[i];
    if (data[i] > hi) hi = data[i];
  }
  if (hi - lo < 1.0) { hi += 0.5; lo -= 0.5; }   // avoid a flat-line divide-by-zero

  for (int i = 1; i < histCount; i++) {
    int x0 = gx + (i - 1) * gw / HIST, x1 = gx + i * gw / HIST;
    int y0 = gy + gh - (int)((data[i - 1] - lo) / (hi - lo) * gh);
    int y1 = gy + gh - (int)((data[i] - lo) / (hi - lo) * gh);
    tft.drawLine(x0, y0, x1, y1, colour);
  }

  tft.setTextSize(1);
  tft.setTextColor(ST77XX_WHITE, ST77XX_BLACK);
  char buf[16];
  snprintf(buf, sizeof(buf), "%.1f%s", hi, unit);
  tft.setCursor(0, gy);
  tft.print(buf);
  snprintf(buf, sizeof(buf), "%.1f%s", lo, unit);
  tft.setCursor(0, gy + gh - 8);
  tft.print(buf);
  tft.setCursor(gx, gy + gh + 8);
  tft.print("oldest");
  tft.setCursor(gx + gw - 18, gy + gh + 8);
  tft.print("now");
}

void drawPage() {
  if (page == 0) drawNow();
  else if (page == 1) drawGraph("Temp history", tHist, ST77XX_ORANGE, "C");
  else drawGraph("Humidity history", hHist, ST77XX_GREEN, "%");
}

void readSensor() {
  sensors_event_t h, t;
  aht.getEvent(&h, &t);
  temperature = t.temperature;
  humidity = h.relative_humidity;
}

void setup() {
  pinMode(ENC_A, INPUT_PULLUP);
  pinMode(ENC_B, INPUT_PULLUP);
  pinMode(ENC_SW, INPUT_PULLUP);
  pinMode(TFT_BL, OUTPUT);
  setBrightness();

  Wire.setSDA(I2C_SDA);
  Wire.setSCL(I2C_SCL);
  Wire.begin();

  tft.init(240, 240);
  tft.setRotation(0);
  tft.fillScreen(ST77XX_BLACK);

  if (!aht.begin()) {
    tft.setTextSize(2);
    tft.setTextColor(ST77XX_RED);
    tft.setCursor(10, 100);
    tft.print("AHT20 not found");
    while (true) delay(100);
  }
  readSensor();
  addSample();
  drawPage();
}

void loop() {
  unsigned long now = millis();

  // Encoder: change page
  int8_t step = readEncoder();
  if (step != 0) {
    page = (page + step + PAGES) % PAGES;
    needFullRedraw = true;
    drawPage();
  }

  // Encoder switch: cycle backlight brightness
  static bool lastSw = HIGH;
  bool sw = digitalRead(ENC_SW);
  if (sw == LOW && lastSw == HIGH) {
    brightIndex = (brightIndex + 1) % 4;
    setBrightness();
    delay(20);   // cheap debounce
  }
  lastSw = sw;

  // Read the sensor every 2 s
  if (now - lastRead >= 2000) {
    lastRead = now;
    readSensor();
    if (page == 0) drawNow();
  }

  // Store a history sample every minute
  if (now - lastSample >= 60000UL) {
    lastSample = now;
    addSample();
    if (page != 0) drawPage();
  }

  delay(1);
}
