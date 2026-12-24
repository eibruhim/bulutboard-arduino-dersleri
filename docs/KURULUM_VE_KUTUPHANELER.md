# Kurulum ve Gerekli Kütüphaneler

Bulut Board'u Arduino IDE ile programlamak için bu adımları bir kez uygulamanız yeterlidir.

---

## 1. Arduino IDE Kurulumu

1. Resmi siteden **Arduino IDE 2.x** sürümünü indirip kurun: <https://www.arduino.cc/en/software>
2. (Opsiyonel — komut satırı kullanıcıları için) `arduino-cli` ile tüm dersleri tek komutla doğrulayabilirsiniz.

## 2. USB Sürücüsü (FT231X)

Bulut Board, USB–Seri dönüştürücü olarak **FTDI FT231X** çipi kullanır.
- **Windows 10/11 & macOS:** Genellikle otomatik tanınır. Tanınmazsa FTDI resmi VCP sürücüsünü kurun: <https://ftdichip.com/drivers/vcp-drivers/>
- **Linux:** Çekirdekte yerleşiktir (`/dev/ttyUSB0`). Gerekirse kullanıcınızı `dialout` grubuna ekleyin:
  ```bash
  sudo usermod -aG dialout $USER
  ```
  (Değişikliğin geçerli olması için oturumu kapatıp yeniden açın.)

## 3. Kart ve Port Seçimi

1. Bulut Board'u mavi USB kablosuyla bilgisayara bağlayın ve kart üzerindeki **`AÇIK / KAPALI`** anahtarını **`AÇIK`** konumuna getirin.
2. **Bluetooth Bulutcuk takılıysa kod yüklemeden önce çıkarın!**
3. Arduino IDE'de:
   - **Araçlar → Kart → Arduino AVR Boards → `Arduino Uno`**
   - **Araçlar → Port →** Bulut Board'un göründüğü `COMx` (Windows) veya `/dev/ttyUSB0` (Linux) / `/dev/cu.usbserial-*` (macOS) portunu seçin.

## 4. Gerekli Kütüphaneler

Arduino IDE'de **Araçlar → Kütüphaneleri Yönet** (Library Manager) bölümünü açın ve aşağıdaki kütüphaneleri kurun:

| Kütüphane Adı | Kullanıldığı Dersler | Doğrulanan Sürüm |
| --- | --- | --- |
| **Adafruit GFX Library** | 00, 10–20 (Nokia 5110 grafik çizim) | `2.0.1` |
| **Adafruit PCD8544 Nokia 5110 LCD library** | 00, 10–20 (Nokia 5110 sürücü) | `2.0.3` |
| **Adafruit NeoPixel** | 00, 05, 06, 08–13, 16, 19, 20 | `1.16.0` |
| **Servo** | 17, 20 (SG90 mini servo) | `1.3.0` |
| **EEPROM** | 15 (Yüksek skor kaydı — Arduino AVR ile yerleşik gelir) | Yerleşik |

> **İpucu:** `Adafruit PCD8544 Nokia 5110 LCD library` kurulumunda IDE **"Install all dependencies?"** diye sorarsa **`Install All`** seçeneğine tıklayın (`Adafruit BusIO` ve `Adafruit GFX Library` otomatik kurulur).

### `arduino-cli` ile Tek Komut Kurulum

```bash
arduino-cli core update-index
arduino-cli core install arduino:avr
arduino-cli lib install "Adafruit GFX Library" "Adafruit PCD8544 Nokia 5110 LCD library" "Adafruit NeoPixel" "Servo"
```

## 5. Nokia 5110 Ekran Ayarı

- Ekranın sol altındaki küçük anahtar **`KAPALI / EKRAN IŞIĞI / AÇIK`** ekran arka ışığını açıp kapatır.
- Yazılar çok soluk veya tamamen koyu görünüyorsa koddaki `ekran.setContrast(55);` değerini `45` ile `65` arasında ayarlayın.

## 6. Bluetooth Telefon Uygulaması (Ders 19–20)

- **Android:** *Serial Bluetooth Terminal* (Kai Morich) — ücretsiz ve reklamsız.
- **Eşleştirme:** Telefonun Bluetooth ayarlarından **`HC-06`** cihazını bulun; varsayılan şifre genellikle **`1234`** veya **`0000`**'dır.
- **Satır Sonu Ayarı:** Uygulama ayarlarında *Newline* (`\n` veya `\r\n`) aktif olmalıdır; bu depodaki kodlar `\n` (ve `\r\n`) ile komut sonunu algılar.
