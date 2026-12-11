# 4WD Otonom Engelden Kaçan İnsansız Kara Aracı (İKA) Prototipi

Arduino Uno tabanlı, ultrasonik ve kızılötesi (IR) sensör füzyonu ile çevresel algılama yapabilen 4 çeker (4WD) otonom kara aracı prototipi ve Python tabanlı telemetri analiz çalışması.

## Donanım Mimarisi ve Prototip Görselleri

![4WD Otonom İKA Üstten Görünüm](docs/arac_ust_gorunum.jpg)

* **Kontrolcü:** Arduino Uno R3
* **Tahrik ve Güç:** L298N Çift H-Köprüsü Motor Sürücü, 4x DC Redüktörlü Motor
* **Sensörler:** HC-SR04 Ultrasonik Mesafe Sensörü ve 2x Kızılötesi (IR) Kenar/Engel Sensörü
* **Kalibrasyon:** Sağ ve sol motor grupları arasındaki mekanik sürtünme farkını dengelemek için asimetrik PWM kontrolü (`Sol PWM: 165`, `Sağ PWM: 120`) uygulanmıştır.

![4WD Otonom İKA Ön Sensör Yerleşimi](docs/arac_on_gorunum.jpg)

## Gömülü Yazılım ve Telemetri Analizi

* **`firmware/otonom_surus/otonom_surus.ino`:** 25 cm kritik mesafe eşiğine göre otonom kaçış manevrası üreten ve Seri Port üzerinden `100 ms` periyotla CSV formatında telemetri akışı sağlayan gömülü C/C++ kodu.
* **`analysis/telemetri_analiz.py`:** Toplanan mesafe ve motor PWM görev döngüsü verilerini `pandas` ve `matplotlib` kullanarak işleyen analiz betiği.

![Telemetri ve Engel Kaçış Analizi](analysis/performans_grafigi.png)

## Depo Yapısı

* `firmware/otonom_surus/` — Arduino mikrodenetleyici kaynak kodları
* `analysis/` — Test veri seti (`.csv`), Python analiz kodu (`.py`) ve performans grafiği (`.png`)
* `docs/` — Prototip donanım ve sensör yerleşimi fotoğrafları
