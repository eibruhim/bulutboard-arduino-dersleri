# Ders 03 — 4 Yön Butonu ile Dijital Giriş ve Mini Piyano

## 🎯 Dersin Amacı
`INPUT_PULLUP`, `digitalRead()`, `if / else` karar yapıları, **dizi (array)** ile çoklu buton yönetimi ve mekanik butonlarda hayati önem taşıyan **ark önleme (debounce)** tekniğini öğrenmek.

## 🧩 Kullanılan Modüller
- **4× Dahili Buton** (`A0` Yeşil, `A3` Sarı, `A2` Kırmızı, `A1` Mavi)
- **Dahili Buzzer (`D2`)** ve **Mavi LED (`D13`)**

## 🔌 Bağlantı Tablosu
Harici bağlantı gerekmez!

| Buton | Arduino Pini | Nota |
| --- | --- | --- |
| 🟢 Yeşil | `A0` | `DO4` (262 Hz) |
| 🟡 Sarı | `A3` | `RE4` (294 Hz) |
| 🔴 Kırmızı | `A2` | `MI4` (330 Hz) |
| 🔵 Mavi | `A1` | `SOL4` (392 Hz) |

## 💡 Çalışma Mantığı
1. **Neden `INPUT_PULLUP`?** Boşta duran bir giriş pini anten gibi elektriksel gürültü toplar ve rastgele `0`/`1` döner. `INPUT_PULLUP`, işlemcinin içindeki ~20–50 kΩ direnci **5 V**'a bağlayarak pini güvenle `HIGH` tutar; butona basınca pin `GND`'ye bağlanır ve `LOW` olur.
2. **Neden Debounce (25 ms)?** Mekanik bir butona bir kez bastığınızda metal kontaklar birkaç milisaniye içinde 5–20 kez titreşir. `millis()` tabanlı debounce olmadan tek basış 10 kez sayılabilir!

## ⚠️ Sık Yapılan Hatalar
- `INPUT_PULLUP` kullanırken "basılı = `HIGH`" sanmak (tam tersidir: basılı = `LOW`).
- Debounce için `delay(200)` kullanmak (diğer tuşlara hızlı geçişi hantallaştırır; `millis()` çok daha iyidir).

## 🚀 Kendin Dene (Geliştirme Ödevleri)
1. **Kolay:** Notaları `FA4 (349), SOL4 (392), LA4 (440), DO5 (523)` yaparak farklı bir gam elde edin.
2. **Orta:** İki tuşa **aynı anda** basıldığında (ör. Yeşil + Mavi) özel bir `SI4 (494 Hz)` notası çaldırın.
3. **Zor:** Basılan son 4 tuşun sırasını kontrol eden basit bir **"Şifreli Kilit"** (`Yeşil - Kırmızı - Mavi - Sarı` girilince başarı melodisi çalsın!) yapın.
