# 🧯 Arduino "Kırmızı Yazı" Çevirmeni (Çocuklar İçin!)

[🏠 Ana Sayfa](../README.md) | [🧸 Çocuk Sözlüğü](COCUKLAR_ICIN_SOZLUK.md) | [🏅 Rozet Kartı](ROZET_VE_ILERLEME_KARTI.md)

Arduino IDE'nin altında bazen **kırmızı İngilizce yazılar** çıkar. Korkma! Her biri sana **tam olarak neyi düzelteceğini** söyleyen küçük bir ipucudur. İşte en sık çıkan 12 mesajın basit Türkçesi:

| # | Kırmızı Mesaj (İngilizce) | Ne Demek İstiyor? | Hemen Nasıl Düzeltirsin? |
| --- | --- | --- | --- |
| 1 | `expected ';' before ...` | Bir satırın sonunda **noktalı virgül (`;`)** unutulmuş! | Hata satırının **bir üst satırının sonuna** `;` ekle. |
| 2 | `expected '}' at end of input` | Bir **`{` açıp `}` ile kapatmayı** unutmuşsun! | Süslü parantezleri çift çift say (`{` sayısı = `}` sayısı). |
| 3 | `'...' was not declared in this scope` | Arduino bu kelimeyi **tanımadı**! | Büyük/küçük harf hatası var mı bak (`pinMode` doğru, `pinmode` yanlış!). |
| 4 | `No such file or directory` | Gerekli **kütüphane** bilgisayarda kurulu değil. | *Araçlar → Kütüphaneleri Yönet* bölümünden kütüphaneyi indir. |
| 5 | `redefinition of 'void setup()'` | Aynı fonksiyon **iki kere** yazılmış. | Sayfada yalnızca 1 tane `setup()` ve 1 tane `loop()` olmalı. |
| 6 | `too few arguments to function` | Bir komuta **eksik bilgi** vermişsin. | Örn: `digitalWrite(13)` yerine `digitalWrite(13, HIGH)` yaz. |
| 7 | `avrdude: stk500_recv(): programmer is not responding` | Kart bilgisayardan **kodu alamadı**. | **1)** Bluetooth modülünü çıkar! **2)** Güç anahtarını `AÇIK` yap. **3)** Doğru Port'u seç. |
| 8 | `Port not selected` / `Serial port not found` | Bilgisayar hangi USB deliğini kullanacağını bilmiyor. | USB kablosunu tak-çıkar, *Araçlar → Port* listesinden yeni çıkanı seç. |
| 9 | `Board not selected` | Hangi kartla çalıştığını seçmedin. | *Araçlar → Kart → Arduino AVR Boards → **Arduino Uno*** seç. |
| 10 | `cannot convert ... to ...` | Kutuya **yanlış türde** şey koymaya çalıştın. | Örn: sayı isteyen yere tırnak içinde yazı (`"13"`) koyma, `13` yaz. |
| 11 | `expected primary-expression before ')'` | Parantez içinde yarım kalmış bir ifade var. | `if (x == )` gibi boş kalan yeri doldur veya fazla virgülü sil. |
| 12 | `Sketch too big` / `Low memory available` | Kod veya resimler kartın hafızasına sığmıyor! | Yazıları `Serial.println(F("..."))` içine al, resimleri `PROGMEM` yap. |

> 💡 **Süper İpucu:** Birden fazla kırmızı hata çıkarsa panik yapma — **her zaman EN ÜSTTEKİ ilk hatayı** düzelt! Çoğu zaman diğer kırmızı satırlar kendiliğinden kaybolur.
