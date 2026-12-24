# Ders 04 — Makey Portları ve İletken Nesnelerle Dokunmatik Org

## 🎯 Dersin Amacı
Bulut Board'un alt kenarındaki **Makey dokunmatik pad'lerini**, timsah kabloları ve **gerilim bölücü (voltage divider)** mantığını kullanarak meyve, kaşık, oyun hamuru veya kurşun kalem çizgisiyle çalışan bir org yapmak.

## 🧩 Kullanılan Modüller
- **4× Makey Dokunmatik Pad** (`A0`, `A1`, `A2`, `A3`) + **2× `GND` Pad**
- **Timsah (Krokodil) Kablolar**
- **Dahili Buzzer (`D2`)** ve **Mavi LED (`D13`)**
- Günlük iletken nesneler (muz, elma, alüminyum folyo, ıslak sünger, kurşun kalem)

## 🔌 Bağlantı Tablosu
```text
  GND Pad  ──[Timsah Kablo]──> (Elinizle tutun / bileklik)
  A0  Pad  ──[Timsah Kablo]──> Nesne 1 (DO4)
  A3  Pad  ──[Timsah Kablo]──> Nesne 2 (RE4)
  A2  Pad  ──[Timsah Kablo]──> Nesne 3 (MI4)
  A1  Pad  ──[Timsah Kablo]──> Nesne 4 (SOL4)
```

## 💡 Çalışma Mantığı (Neden `analogRead()`?)
`INPUT_PULLUP` açıkken mikrodenetleyici içinde **5 V**'a bağlı yaklaşık **35 kΩ**'luk bir direnç vardır.
- Dokunmadığınızda akım geçmez → pin değeri **`~1023`** okunur.
- Bir eliniz `GND`'deyken meyveye dokunduğunuzda vücut + meyve direnci (`R_vücut`) ile iç direnç bir **gerilim bölücü** oluşturur:
  `V_pin = 5V × R_vücut / (35kΩ + R_vücut)`
- Bu değer her zaman `digitalRead()`'in `LOW` eşiğine kadar inmez ama `analogRead()` ile örneğin `1023 → 880` düşüşünü bile **%100 yakalarız**!

## ⚠️ Sık Yapılan Hatalar
- **GND'ye dokunmamak:** Tek elle nesneye dokunursanız devre tamamlanmaz.
- **Kuru cilt / yüksek direnç:** Parmak ucunuz çok kuruysa Seri Monitör'deki ham değere bakıp `DOKUNMA_ESIGI` sabitini `960–980` civarına yükseltin.
- **Kendi kendine tetikleme:** Timsah kablolar birbirine değerse veya çok ıslak masaya temas ederse sürekli nota çalar.

## 🚀 Kendin Dene (Geliştirme Ödevleri)
1. **Kolay:** Bir kağıda kalın **6B / 2B kurşun kalemle** 4 piyano tuşu çizin ve kâğıt piyano yapın!
2. **Orta:** Seri Monitör'deki ham değere göre elinizi ıslattığınızda ve kuru tuttuğunuzda oluşan sayısal farkı ölçüp not alın.
3. **Zor:** Her dokunuşta **Rengarenk Bulutcuk** veya **Robot Gözleri** farklı bir renk yansın (Ders 05'ten sonra geri dönüp birleştirin!).
