/**
 * @file bulutboard_pinler.h
 * @brief Bulut Board (ATmega328P / Nokia 5110 GLCD) ana kart ve Bulutcuk port pin tanımları.
 *
 * Pin numaraları doğrudan fiziksel Bulut Board PCB baskısı ve Bulutcuk modül
 * etiketleri incelenerek doğrulanmıştır. Ayrıntılar için docs/PINOUT.md dosyasına bakın.
 */

#ifndef BULUTBOARD_PINLER_H
#define BULUTBOARD_PINLER_H

#include <Arduino.h>

// =============================================================================
// 1. DAHİLİ BİLEŞENLER (Ana Kart Üzerinde)
// =============================================================================

// Bluetooth Modül Yuvası (HC-06 — UART Donanımsal Seri Port)
// DİKKAT: USB'den kod yüklerken Bluetooth Bulutcuk'u çıkarın!
constexpr uint8_t BB_BT_RX_PIN = 0;   // PCB: "TX 0" (HC-06 TX -> Arduino D0/RX)
constexpr uint8_t BB_BT_TX_PIN = 1;   // PCB: "RX 1" (HC-06 RX -> Arduino D1/TX)

// Buzzer (Timer2 kullanır -> tone() çalışırken D3 üzerinde PWM devre dışı kalır)
constexpr uint8_t BB_BUZZER_PIN = 2;  // PCB: "2 Buzzer"

// Nokia 5110 Grafik LCD Ekran (PCD8544, 84x48 piksel, Yazılımsal SPI)
// DİKKAT: Adafruit_PCD8544 kurucu sırası: (CLK, DIN, DC, CE/CS, RST) -> (8, 9, 10, 12, 11)
constexpr uint8_t BB_LCD_CLK = 8;     // PCB: "8 CLK"
constexpr uint8_t BB_LCD_DIN = 9;     // PCB: "9 DIN"
constexpr uint8_t BB_LCD_DC  = 10;    // PCB: "10 DC"
constexpr uint8_t BB_LCD_RST = 11;    // PCB: "11 RST"
constexpr uint8_t BB_LCD_CE  = 12;    // PCB: "12 CE"

// Mavi LED ve Robot Gözleri (2x WS2812B adreslenebilir RGB LED)
// PCB baskısında hem mavi LED yanında hem robot başı üstünde "13" yazılıdır.
constexpr uint8_t BB_LED_MAVI_PIN  = 13;
constexpr uint8_t BB_RGB_GOZ_PIN   = 13;
constexpr uint8_t BB_RGB_GOZ_ADET  = 2;

// 4x Renkli Buton ve 4x Dokunmatik (Makey) Pad (ortak pinler!)
constexpr uint8_t BB_BTN_YESIL   = A0; // Sol 1. Makey pad
constexpr uint8_t BB_BTN_MAVI    = A1; // Sağ 4. Makey pad
constexpr uint8_t BB_BTN_KIRMIZI = A2; // Orta-alt 3. Makey pad
constexpr uint8_t BB_BTN_SARI    = A3; // Orta-sol 2. Makey pad

// =============================================================================
// 2. BULUTCUK PORTLARI (A, B, C, D, E)
// =============================================================================

// Port A (Yeşil) — Dijital
constexpr uint8_t BB_PORT_A_PIN1 = 4;  // Modül etiketlerinde doğrulandı: "A 4"
// NOT: 2. pin donanım revizyonuna göre D7 olabilir; 00-donanim-testi ile doğrulayın.
constexpr uint8_t BB_PORT_A_PIN2 = 7;

// Port B (Mavi) — Dijital/PWM + Yalnızca Analog
constexpr uint8_t BB_PORT_B_DIJ    = 3;  // PCB: "3~" (PWM destekli)
constexpr uint8_t BB_PORT_B_ANALOG = A6; // PCB: "A6" (YALNIZCA analogRead!)

// Port C (Kırmızı) — I2C / Çift Analog / Çift Dijital
constexpr uint8_t BB_PORT_C_PIN1 = A4; // PCB: "A4 : SDA" (Joystick Y)
constexpr uint8_t BB_PORT_C_PIN2 = A5; // PCB: "A5 : SCL" (Joystick X)
constexpr uint8_t BB_JOY_Y_PIN   = A4; // Joystick Bulutcuk etiketi: "Y-A4"
constexpr uint8_t BB_JOY_X_PIN   = A5; // Joystick Bulutcuk etiketi: "X-A5"

// Port D (Sarı) — Dijital/PWM + Yalnızca Analog
constexpr uint8_t BB_PORT_D_DIJ    = 5;  // PCB: "5~" (PWM destekli)
constexpr uint8_t BB_PORT_D_ANALOG = A7; // PCB: "A7" (YALNIZCA analogRead!)

// Port E (Mor) — Dijital/PWM
constexpr uint8_t BB_PORT_E_PIN1 = 6;  // PCB: "6~" (PWM destekli)
// NOT: 2. pin donanım revizyonuna göre D7 olabilir; 2 pinli modüllerde Port C (A4/A5) önerilir.
constexpr uint8_t BB_PORT_E_PIN2 = 7;

#endif // BULUTBOARD_PINLER_H
