#include <Arduino.h>
#include <Adafruit_TinyUSB.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7789.h>

// arduino pin numbers for xiao nrf52840 (sense)
constexpr uint8_t LCD_CS = 0; // d0
constexpr uint8_t LCD_DC = 1; //d1
constexpr uint8_t LCD_RST = 2; //d2
constexpr uint8_t LCD_BL = 3; //d3
constexpr uint8_t LCD_CLK = 8; //d8
constexpr uint8_t LCD_DIN = 10; //d10
constexpr uint8_t SW1_PIN = 9; //d9
constexpr uint8_t SW2_PIN = 5; //d5
constexpr uint32_t DEBOUNCE_MS = 25;

class AgentBuddyDisplay: public Adafruit_ST7789 {
    public:
        // Software SPI Leaves D9 available for SW1
        AgentBuddyDisplay() : Adafruit_ST7789(LCD_CS, LCD_DC, LCD_DIN, LCD_CLK, LCD_RST) {}

        void beginRev() {
            init(240, 284);
            // waveshare rev2 uses a zero row sofftset in portrait mode
            _rowstart2 = 0;
            setRotation(2);
        }
};

struct Button {
    uint8_t pin;
    const char* name;
    bool lastReading;
    bool stableReading;
    uint32_t changedAt;
    uint32_t presses;
};

AgentBuddyDisplay screen;
Button sw1{SW1_PIN, "SW1", HIGH, HIGH, 0, 0};
Button sw2{SW2_PIN, "SW2", HIGH, HIGH, 0, 0};

bool buttonPressed(Button& button) {
    const bool reading = digitalRead(button.pin);
    const uint32_t now = millis();

    if (reading != button.lastReading) {
        button.lastReading = reading;
        button.changedAt = now;
    }

    if (reading != button.stableReading &&
        now - button.changedAt > DEBOUNCE_MS) {
        button.stableReading = reading;
        return reading == LOW; // button pressed
    }
    return false;
}

void drawCounts() {
    screen.fillRect(16, 85, 208, 64, ST77XX_BLACK);
    screen.setTextSize(2);
    screen.setTextColor(ST77XX_GREEN);

    screen.setCursor(16, 85);
    screen.print("SW1: ");
    screen.print(sw1.presses);

    screen.setCursor(16, 115);
    screen.print("SW2: ");
    screen.print(sw2.presses);
}

void setup() {
    Serial.begin(115200);
    pinMode(SW1_PIN, INPUT_PULLUP);
    pinMode(SW2_PIN, INPUT_PULLUP);

    pinMode(LCD_BL, OUTPUT);
    digitalWrite(LCD_BL, LOW);

    screen.beginRev();
    screen.fillScreen(ST77XX_BLACK);
    screen.println("AgentBuddy");

    drawCounts();
    digitalWrite(LCD_BL, HIGH);
    Serial.println("AgentBuddy ready");
}

void loop() {
    bool redraw = false;
    Button* const buttons[] = {&sw1, &sw2};

    for (Button* button : buttons) {
        if (buttonPressed(*button)) {
            button->presses++;
            Serial.print(button->name);
            Serial.print(" pressed: ");
            Serial.println(button->presses);
            redraw = true;
        }
    }

    if (redraw) {
        drawCounts();
    }
}
