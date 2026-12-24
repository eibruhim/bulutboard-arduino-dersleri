#!/usr/bin/env python3
"""
Bulut Board deposu otomatik bütünlük ve kalite denetleyicisi.

Kontrol edilenler:
  1. Her .ino dosyasının kaynak kodu kardeş README.md içine BİREBİR gömülü mü?
  2. Tüm yerel Markdown bağlantıları geçerli dosyalara işaret ediyor mu?
  3. Nokia 5110 kurucu sırası (8, 9, 10, 12, 11) doğru mu?
  4. SRAM parçalayan String sınıfı kullanılıyor mu?
  5. A6/A7 üzerinde hatalı digitalRead() çağrısı var mı?
  6. Zaman aşımsız pulseIn() çağrısı var mı?
  7. EEPROM.write() yerine EEPROM.update() kullanılıyor mu?
"""

import os
import re
import sys

REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
hatalar = []
ino_sayisi = 0
md_sayisi = 0

for root, dirs, files in sorted(os.walk(REPO)):
    if ".git" in root or "__pycache__" in root:
        continue
    for f in sorted(files):
        yol = os.path.join(root, f)
        rel = os.path.relpath(yol, REPO)

        if f.endswith(".ino"):
            ino_sayisi += 1
            kod = open(yol, encoding="utf-8").read().rstrip("\n")

            # 1) Kardeş README.md içinde birebir gömülü kod kontrolü
            readme_yolu = os.path.join(root, "README.md")
            if not os.path.exists(readme_yolu):
                hatalar.append(f"[EKSIK README] {rel} icin README.md yok!")
            else:
                readme = open(readme_yolu, encoding="utf-8").read()
                if f"```cpp\n{kod}\n```" not in readme:
                    hatalar.append(f"[KOD UYUMSUZ] {rel} kodu README.md icinde birebir bulunamadi!")

            # 3) Nokia 5110 kurucu sırası
            if "Adafruit_PCD8544" in kod and "(8, 9, 10, 12, 11)" not in kod:
                hatalar.append(f"[LCD SIRASI] {rel}: (8, 9, 10, 12, 11) degil!")

            # 4) String sınıfı (SRAM parçalanması riski)
            if re.search(r"\bString\b", kod):
                hatalar.append(f"[STRING KULLANIMI] {rel}: char[] kullanin!")

            # 5) A6 / A7 digitalRead hatası
            if re.search(r"digitalRead\s*\(\s*A[67]\s*\)", kod):
                hatalar.append(f"[A6/A7 DIJITAL] {rel}: A6/A7 sadece analogRead() destekler!")

            # 6) pulseIn timeout kontrolü
            if "pulseIn(" in kod:
                tum = re.findall(r"pulseIn\s*\(([^)]+)\)", kod)
                for arg in tum:
                    if arg.count(",") < 2:
                        hatalar.append(f"[PULSEIN TIMEOUT] {rel}: zaman asimi parametresi eksik!")

            # 7) EEPROM.write -> EEPROM.update
            if "EEPROM.write(" in kod:
                hatalar.append(f"[EEPROM WRITE] {rel}: EEPROM.update() kullanin!")

        if f.endswith(".md"):
            md_sayisi += 1
            txt = open(yol, encoding="utf-8").read()
            for m in re.finditer(r"\]\((?!https?://|#|mailto:)([^)]+)\)", txt):
                hedef = m.group(1).split("#")[0]
                if not hedef:
                    continue
                tam = os.path.normpath(os.path.join(root, hedef))
                if not os.path.exists(tam):
                    hatalar.append(f"[KIRIK LINK] {rel} -> {hedef}")

print(f"Taranan: {ino_sayisi} .ino dosyasi, {md_sayisi} .md dosyasi")
if hatalar:
    print(f"BASARISIZ: {len(hatalar)} sorun bulundu!")
    for h in hatalar:
        print("  -", h)
    sys.exit(1)
else:
    print("BASARILI: Hicbir hata veya uyumsuzluk yok!")
