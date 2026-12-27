// Slice_AQEC bench test sketch, for the steps of docs/testing.md. It is not the
// product firmware: no calibration, no conductivity, nothing on I2C.
//
// Serial, 115200 baud, one line per second:
//   A0:329 D2:0
// A0 is one raw reading in ADC counts, 1023 at the Nano's +5V. D2 is the e-stop
// input, 0 = stop.
#include <Arduino.h>
#include <avr/wdt.h>
#include <bread_slice_core.h>
#include <bsc_status_led.h>

static const uint8_t ESTOP_PIN = 2;
static const uint8_t INT_PIN = 3;
static const uint8_t SYNC_PIN = 4;
static const unsigned long PRINT_MS = 1000;

// No internal pull-up, as on every Slice. The Nano drives no outputs, and no
// pin of it stops the cell's drive, so a stop only shows; readings go on.
static bsc::EStop estop(ESTOP_PIN, bsc::EStop::NoPullUp);
static bsc::StatusLed statusLed;

void setup()
{
    // The flag of a watchdog reset keeps the watchdog on, at 16 ms, whatever
    // wdt_disable() does. Without a bootloader nothing else clears it.
    MCUSR = 0;
    wdt_disable();
    // Both go straight to the slot bus, which other Slices share.
    pinMode(INT_PIN, INPUT);
    pinMode(SYNC_PIN, INPUT);
    estop.begin();
    statusLed.begin();
    statusLed.set(bsc::StatusLed::Boot);
    Serial.begin(115200);
    bsc::bootWait(estop, 1000, nullptr);
    wdt_enable(WDTO_1S);
}

void loop()
{
    wdt_reset();
    const unsigned long now = millis();
    estop.poll(now);
    statusLed.set(bsc::StatusLed::stateFor(estop.asserted(), false));

    static unsigned long lastPrint = 0;
    if (now - lastPrint < PRINT_MS)
        return;
    lastPrint = now;
    Serial.print(F("A0:"));
    Serial.print(analogRead(A0));
    Serial.print(F(" D2:"));
    Serial.println(digitalRead(ESTOP_PIN));
}
