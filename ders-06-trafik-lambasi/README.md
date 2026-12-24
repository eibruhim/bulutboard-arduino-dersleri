# Ders 06 — Trafik Lambası Bulutcuk ve Durum Makinesi

## 🎯 Dersin Amacı
Gerçek dünya mühendislik sistemlerinin temeli olan **Durum Makinesi (State Machine — `enum` + `switch`)** ve **`millis()` ile bloklamasız programlama** tekniğini **Trafik Lambası Bulutcuk** üzerinde öğrenmek.

## 🧩 Kullanılan Modüller
- **Trafik Lambası Bulutcuk** (3× adreslenebilir LED)
- **Yeşil Buton (`A0`)** — yaya geçidi butonu
- **Dahili Buzzer (`D2`)** — görme engelli yaya sesli uyarısı
- **1× Kolay Bağlantı (RJ) Kablosu**

## 🔌 Bağlantı Tablosu
| Modül | Port | Arduino Pini |
| --- | --- | --- |
| **Trafik Lambası Bulutcuk** | **Port E (Mor)** | `D6` |
| Yaya Butonu | Dahili (Yeşil) | `A0` |
| Buzzer | Dahili | `D2` |

## 💡 Çalışma Mantığı
```text
   ┌─────────────────────────────────────┐
   ▼                                     │
KIRMIZI (5 sn) ──> KIRMIZI+SARI (1.5 sn) │
                         │               │
                         ▼               │
   SARI (2 sn) <── YESIL (5 sn / talep=2 sn)
```
- **Neden `delay(5000)` kullanmadık?** `delay(5000)` sırasında işlemci **tamamen uyur**; yaya tam o sırada butona bassa bile algılayamaz! `millis()` sayesinde buton her milisaniye anında yakalanır.

## ⚠️ Sık Yapılan Hatalar
- Trafik lambası sırası ters yanıyorsa (üst yeşil, alt kırmızı) LED indekslerini (`0` ↔ `2`) yer değiştirin.
- Yeşil ve kırmızı renkler yer değiştirmişse `NEO_GRB` yerine `NEO_RGB` deneyin.

## 🚀 Kendin Dene (Geliştirme Ödevleri)
1. **Kolay:** Kırmızı bekleme süresini `8000` ms yapın.
2. **Orta:** **Mavi Buton (`A1`)**'a basıldığında gece modu açılsın ve yalnızca **Sarı lamba saniyede 1 kez yanıp sönsün**.
3. **Zor:** Kırmızıya geçerken son 2 saniyede sarı LED'i de yakıp söndürerek yayalara "acele et" uyarısı ekleyin.
