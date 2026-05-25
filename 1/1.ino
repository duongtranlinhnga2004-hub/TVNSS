// ==========================================
// ESP32 -> 2 outputs for H-Bridge test
// CH_A and CH_B are complementary
//
// Burst: 8.33 ms
// OFF  : 25 ms
//
// Inside burst:
// A HIGH 100us
// deadtime 50us
// B HIGH 100us
// deadtime 50us
// ==========================================

#define CH_A 25
#define CH_B 26

// ===== Timing =====
const uint32_t PULSE_TIME = 100;     // us
const uint32_t DEAD_TIME  = 50;      // us

const uint32_t BURST_ON   = 8333;    // 8.33 ms
const uint32_t BURST_OFF  = 25000;   // 25 ms

// =============================
// ALL OFF
// =============================
void allOff()
{
    digitalWrite(CH_A, LOW);
    digitalWrite(CH_B, LOW);
}

// =============================
// SETUP
// =============================
void setup()
{
    pinMode(CH_A, OUTPUT);
    pinMode(CH_B, OUTPUT);

    allOff();

    Serial.begin(115200);

    Serial.println("Dual pulse output start");
}

// =============================
// MAIN LOOP
// =============================
void loop()
{
    uint32_t burstStart = micros();

    // =========================
    // BURST ON
    // =========================
    while ((micros() - burstStart) < BURST_ON)
    {
        // ---------------------
        // Pulse A
        // ---------------------
        digitalWrite(CH_A, HIGH);
        digitalWrite(CH_B, LOW);

        delayMicroseconds(PULSE_TIME);

        // ---------------------
        // Deadtime
        // ---------------------
        allOff();

        delayMicroseconds(DEAD_TIME);

        // ---------------------
        // Pulse B
        // ---------------------
        digitalWrite(CH_A, LOW);
        digitalWrite(CH_B, HIGH);

        delayMicroseconds(PULSE_TIME);

        // ---------------------
        // Deadtime
        // ---------------------
        allOff();

        delayMicroseconds(DEAD_TIME);
    }

    // =========================
    // FULL OFF
    // =========================
    allOff();

    delayMicroseconds(BURST_OFF);
}