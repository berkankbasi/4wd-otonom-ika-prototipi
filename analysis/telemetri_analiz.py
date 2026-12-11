import pandas as pd
import matplotlib.pyplot as plt

# 1. Gerçek test verisini oku
df = pd.read_csv("test_verileri.csv", on_bad_lines="skip").dropna()
df["Zaman_sn"] = (df["Zaman_ms"] - df["Zaman_ms"].min()) / 1000.0
df["Mesafe_cm"] = df["Mesafe_cm"].clip(upper=150)  # Grafikte 999 değerlerini kırp

# 2. Mühendislik özet metriklerini hesapla
toplam_sure = df["Zaman_sn"].max()
kacis_sayisi = (df["Durum"] == "ENGEL_KACIS").sum()
min_mesafe = df["Mesafe_cm"].min()

print(f"Toplam Test Süresi: {toplam_sure:.1f} sn")
print(f"Minimum Algılanan Engel Mesafesi: {min_mesafe:.1f} cm")
print(f"Engel Kaçış Tepki Sayısı (Örneklem): {kacis_sayisi}")

# 3. İki panelli teknik grafik oluştur
fig, (ax1, ax2) = plt.subplots(2, 1, figsize=(10, 6), sharex=True)

# Üst grafik: Ultrasonik Mesafe ve Kritik Eşik
ax1.plot(df["Zaman_sn"], df["Mesafe_cm"], color="#1B365D", linewidth=2, label="HC-SR04 Mesafe (cm)")
ax1.axhline(25, color="#D9534F", linestyle="--", linewidth=1.5, label="Kritik Engel Eşiği (25 cm)")
ax1.set_ylabel("Mesafe (cm)", fontweight="bold")
ax1.set_title("4WD Otonom İKA - Engel Algılama ve Motor PWM Tepki Analizi", fontweight="bold")
ax1.grid(True, linestyle=":", alpha=0.6)
ax1.legend(loc="upper right")

# Alt grafik: Sol ve Sağ Motor PWM Dengeleme Profili
ax2.step(df["Zaman_sn"], df["Sol_PWM"], where="post", color="#2E7D32", linewidth=2, label="Sol Motor (ENA PWM)")
ax2.step(df["Zaman_sn"], df["Sag_PWM"], where="post", color="#F57C00", linewidth=2, label="Sağ Motor (ENB PWM)")
ax2.set_xlabel("Zaman (Saniye)", fontweight="bold")
ax2.set_ylabel("PWM Görev Döngüsü (0-255)", fontweight="bold")
ax2.set_ylim(0, 220)
ax2.grid(True, linestyle=":", alpha=0.6)
ax2.legend(loc="upper right")

plt.tight_layout()
plt.savefig("performans_grafigi.png", dpi=300)
plt.show()
