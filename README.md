# Isıl Deney Simülasyonu

Bursa Teknik Üniversitesi, Algoritmalar ve Programlama dersi proje ödevi.

Hazırlayan: Ömer Faruk Akay

Bir malzeme mühendisinin laboratuvarda 8 malzeme (Alüminyum, Bakır, Demir, Gümüş, Altın, Kurşun, Titanyum, Cam) üzerinde ısıl deneyler yapmasını taklit eden, C ile yazılmış konsol tabanlı bir simülasyondur.

## Deneyler
1. Isı Miktarı: Q = m·c·ΔT
2. Sıcaklık Değişimi: ΔT = Q / (m·c)
3. Kütle Ölçüm: m = ρ·V
4. Isı Sığası: C = ρ·V·c
5. Boyca Uzama: ΔL = L₀·α·ΔT
6. Hacimce Genleşme: ΔV = V₀·3α·ΔT
7. Isı İletimi: P = k·A·(T₁ − T₂) / d
8. Isıtıcı Süresi: t = m·c·ΔT / P
9. Isıl Denge (Kalorimetre): T_son = (m₁·c·T₁ + m₂·c_su·T₂) / (m₁·c + m₂·c_su)

Her deneyin sonucu 8 malzeme için ayrı ayrı yazdırılır, en yüksek ve en düşük sonucu veren malzeme belirtilir. Menüde `0` girilince oturum özeti yazdırılıp program kapanır.

## Derleme ve Çalıştırma
```
gcc IsilDeneySimulasyonu.c -o IsilDeneySimulasyonu
./IsilDeneySimulasyonu
```
Code::Blocks ile de `IsilDeneySimulasyonu.c` dosyası açılıp derlenebilir.
