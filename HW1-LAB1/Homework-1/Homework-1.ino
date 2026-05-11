// ======================================================================
// 1. HARDWARE ABSTRACTION LAYER (HAL)
// ======================================================================
// Each constant represents one bit line of an 8-bit parallel output bus.
// The pins are mapped from LSB (2^0) to MSB (2^7).
// This structure simulates an 8-bit digital output register using LEDs.

const int PIN_BIT_0 = 9;  // LSB  - 2^0  = 1
const int PIN_BIT_1 = 8;  // 2^1  = 2
const int PIN_BIT_2 = 7;  // 2^2  = 4
const int PIN_BIT_3 = 6;  // 2^3  = 8
const int PIN_BIT_4 = 5;  // 2^4  = 16
const int PIN_BIT_5 = 4;  // 2^5  = 32
const int PIN_BIT_6 = 3;  // 2^6  = 64
const int PIN_BIT_7 = 2;  // MSB  - 2^7  = 128

// Defines the refresh rate of the binary counter.
// 1000 ms = 1 second between each increment.
const int CYCLE_DELAY_MS = 1000;


//=====================================================================
// 2. INITIALIZATION ROUTINE (void setup)
//=====================================================================
// This function runs once after system boot or reset.
// Responsible for configuring hardware and initializing communication.

void setup() {

 // --- GPIO Configuration ---
 // pinMode() configures each microcontroller pin as OUTPUT.
 // Internally this sets the Data Direction Register (DDR).
 // Each LED line now behaves as a digital output bit.
 pinMode(PIN_BIT_0, OUTPUT);
 pinMode(PIN_BIT_1, OUTPUT);
 pinMode(PIN_BIT_2, OUTPUT);
 pinMode(PIN_BIT_3, OUTPUT);
 pinMode(PIN_BIT_4, OUTPUT);
 pinMode(PIN_BIT_5, OUTPUT);
 pinMode(PIN_BIT_6, OUTPUT);
 pinMode(PIN_BIT_7, OUTPUT);

 // --- Telemetry Setup ---
 // Initialize UART communication at 9600 baud rate.
 // Used for debugging and observing decimal/binary conversion in real time.
 Serial.begin(9600);

 // Small stabilization delay for USB-based boards (e.g., R4 / USB-C boards)
 delay(1000);

 Serial.println(">>> SYSTEM BOOT: Binary Logic Engine Active <<<");
}


//======================================================================
// 3. MAIN APPLICATION LOOP (void loop)
//======================================================================
// This loop continuously runs after setup() completes.
// It implements a decimal-to-binary counter displayed via LEDs.

void loop() {

  // Counts from decimal 0 to 255 (8-bit maximum value).
  // When 255 is reached, loop() restarts automatically from 0.
  for (int number = 0; number <= 255; number++) {

    // --- TELEMETRY OUTPUT ---
    // Print current decimal value to serial monitor.
    Serial.print("Decimal: ");
    Serial.print(number);

    // Print separator and begin binary representation output.
    Serial.print("\t | \t Binary: ");

    // --- LOGIC ENGINE: Decimal to Binary Decomposition ---
    // Each section extracts one bit of the number.
    // Method: Divide by 2^n and check remainder (%2).

    // BIT 0 (2^0 = 1) → Checks if number is odd.
    if (number % 2 > 0) {
      digitalWrite(PIN_BIT_0, HIGH);
      Serial.print("1");
    } else {
      digitalWrite(PIN_BIT_0, LOW);
      Serial.print("0");
    }

    // BIT 1 (2^1 = 2)
    if ((number / 2) % 2 > 0) {
      digitalWrite(PIN_BIT_1, HIGH);
      Serial.print("1");
    } else {
      digitalWrite(PIN_BIT_1, LOW);
      Serial.print("0");
    }

    // BIT 2 (2^2 = 4)
    if ((number / 4) % 2 > 0) {
      digitalWrite(PIN_BIT_2, HIGH);
      Serial.print("1");
    } else {
      digitalWrite(PIN_BIT_2, LOW);
      Serial.print("0");
    }

    // BIT 3 (2^3 = 8)
    if ((number / 8) % 2 > 0) {
      digitalWrite(PIN_BIT_3, HIGH);
      Serial.print("1");
    } else {
      digitalWrite(PIN_BIT_3, LOW);
      Serial.print("0");
    }

    // BIT 4 (2^4 = 16)
    if ((number / 16) % 2 > 0) {
      digitalWrite(PIN_BIT_4, HIGH);
      Serial.print("1");
    } else {
      digitalWrite(PIN_BIT_4, LOW);
      Serial.print("0");
    }

    // BIT 5 (2^5 = 32)
    if ((number / 32) % 2 > 0) {
      digitalWrite(PIN_BIT_5, HIGH);
      Serial.print("1");
    } else {
      digitalWrite(PIN_BIT_5, LOW);
      Serial.print("0");
    }

    // BIT 6 (2^6 = 64)
    if ((number / 64) % 2 > 0) {
      digitalWrite(PIN_BIT_6, HIGH);
      Serial.print("1");
    } else {
      digitalWrite(PIN_BIT_6, LOW);
      Serial.print("0");
    }

    // BIT 7 (2^7 = 128)
    // Since the counter stops at 255, this bit will always remain LOW.
    // It is kept for structural completeness of the 8-bit architecture.
    if ((number / 128) % 2 > 0) {
      digitalWrite(PIN_BIT_7, HIGH);
      Serial.print("1");
    } else {
      digitalWrite(PIN_BIT_7, LOW);
      Serial.print("0");
    }

    // Move to next line in serial monitor.
    Serial.println("");

    // Blocking delay to make binary counting observable to human eye.
    delay(CYCLE_DELAY_MS);
  }
}

// After reaching 255, the for-loop ends.
// The Arduino runtime automatically calls loop() again,
// restarting the counter from 0 indefinitely.