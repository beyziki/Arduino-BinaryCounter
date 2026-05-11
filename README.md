# 💡 Arduino 8-bit Binary LED Sayaç — HW1

Arduino Uno ile 8 LED kullanarak 0'dan 255'e kadar binary (ikili) sayma yapan dijital sayaç projesi. Her LED bir biti temsil eder ve sayı her saniye bir artarak binary formatta görselleştirilir.

## 📸 Proje Fotoğrafları

| Görünüm 1 | Görünüm 2 | Görünüm 3 |
|-----------|-----------|-----------|
| ![](HW1-LAB1/HomeworkImage-1.jpeg) | ![](HW1-LAB1/HomeworkImage-2.jpeg) | ![](HW1-LAB1/HomeworkImage-3.jpeg) |

## 🔧 Donanım

| Bileşen | Detay |
|---------|-------|
| Mikrodenetleyici | Arduino Uno R4 |
| LED Sayısı | 8 adet |
| Bağlantı | Breadboard + Direnç |

## 📌 Pin Haritası

| Pin | Bit | Değer |
|-----|-----|-------|
| D9  | BIT 0 | 2⁰ = 1 (LSB) |
| D8  | BIT 1 | 2¹ = 2 |
| D7  | BIT 2 | 2² = 4 |
| D6  | BIT 3 | 2³ = 8 |
| D5  | BIT 4 | 2⁴ = 16 |
| D4  | BIT 5 | 2⁵ = 32 |
| D3  | BIT 6 | 2⁶ = 64 |
| D2  | BIT 7 | 2⁷ = 128 (MSB) |

## ⚙️ Çalışma Mantığı

1. 0'dan 255'e kadar her sayı için binary karşılığı hesaplanır
2. Her bit `(number / 2ⁿ) % 2` formülü ile ayrıştırılır
3. İlgili LED HIGH veya LOW yapılır
4. Serial Monitor'da decimal ve binary değer aynı anda gösterilir
5. 1 saniye beklenir, sonraki sayıya geçilir
6. 255'ten sonra otomatik 0'a döner

## 📊 Serial Monitor Çıktısı

```
>>> SYSTEM BOOT: Binary Logic Engine Active <
Decimal: 0    |   Binary: 00000000
Decimal: 1    |   Binary: 10000000
Decimal: 2    |   Binary: 01000000
Decimal: 3    |   Binary: 11000000
...
Decimal: 255  |   Binary: 11111111
```

## 💻 Kaynak Kod

```cpp
// ======================================================================
// 1. HARDWARE ABSTRACTION LAYER (HAL)
// ======================================================================
const int PIN_BIT_0 = 9;  // LSB  - 2^0  = 1
const int PIN_BIT_1 = 8;  // 2^1  = 2
const int PIN_BIT_2 = 7;  // 2^2  = 4
const int PIN_BIT_3 = 6;  // 2^3  = 8
const int PIN_BIT_4 = 5;  // 2^4  = 16
const int PIN_BIT_5 = 4;  // 2^5  = 32
const int PIN_BIT_6 = 3;  // 2^6  = 64
const int PIN_BIT_7 = 2;  // MSB  - 2^7  = 128

const int CYCLE_DELAY_MS = 1000;

void setup() {
  pinMode(PIN_BIT_0, OUTPUT);
  pinMode(PIN_BIT_1, OUTPUT);
  pinMode(PIN_BIT_2, OUTPUT);
  pinMode(PIN_BIT_3, OUTPUT);
  pinMode(PIN_BIT_4, OUTPUT);
  pinMode(PIN_BIT_5, OUTPUT);
  pinMode(PIN_BIT_6, OUTPUT);
  pinMode(PIN_BIT_7, OUTPUT);
  Serial.begin(9600);
  delay(1000);
  Serial.println(">>> SYSTEM BOOT: Binary Logic Engine Active <<<");
}

void loop() {
  for (int number = 0; number <= 255; number++) {
    Serial.print("Decimal: ");
    Serial.print(number);
    Serial.print("\t | \t Binary: ");

    digitalWrite(PIN_BIT_0, (number % 2 > 0)       ? HIGH : LOW);
    digitalWrite(PIN_BIT_1, ((number / 2) % 2 > 0)   ? HIGH : LOW);
    digitalWrite(PIN_BIT_2, ((number / 4) % 2 > 0)   ? HIGH : LOW);
    digitalWrite(PIN_BIT_3, ((number / 8) % 2 > 0)   ? HIGH : LOW);
    digitalWrite(PIN_BIT_4, ((number / 16) % 2 > 0)  ? HIGH : LOW);
    digitalWrite(PIN_BIT_5, ((number / 32) % 2 > 0)  ? HIGH : LOW);
    digitalWrite(PIN_BIT_6, ((number / 64) % 2 > 0)  ? HIGH : LOW);
    digitalWrite(PIN_BIT_7, ((number / 128) % 2 > 0) ? HIGH : LOW);

    Serial.println("");
    delay(CYCLE_DELAY_MS);
  }
}
```

## 📁 Dosyalar

| Dosya | Açıklama |
|-------|----------|
| `HW1-LAB1/Homework-1/Homework-1.ino` | Arduino kaynak kodu |
| `HW1-LAB1/HomeworkImage-1.jpeg` | Proje fotoğrafı 1 |
| `HW1-LAB1/HomeworkImage-2.jpeg` | Proje fotoğrafı 2 |
| `HW1-LAB1/HomeworkImage-3.jpeg` | Proje fotoğrafı 3 |
| `Kayıt 2026-02-23 221947.mp4` | Demo video |

## 📚 Ders Bilgisi
**EE304 — Embedded Systems  |  HW1**

## 👩‍💻 Geliştirici
**Beyza Erdem** — 2211051049
