// 4WD Otonom İKA - Telemetri ve Engelden Kaçış Kodu
const int trigPin = 13;
const int echoPin = 12;

const int ENA = 9;   // Sol Motor PWM
const int IN1 = 4;
const int IN2 = 5;
const int IN3 = 6;
const int IN4 = 7;
const int ENB = 10;  // Sağ Motor PWM

const int solHizIleri = 165;
const int sagHizIleri = 120;
const int hizDonus = 185;
const int engelMesafesi = 25;

void setup() {
  Serial.begin(9600);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  // CSV Başlık Satırı
  Serial.println("Zaman_ms,Mesafe_cm,Sol_PWM,Sag_PWM,Durum");
}

long mesafeOlc() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  long sure = pulseIn(echoPin, HIGH, 25000);
  if (sure == 0) return 999;
  return sure * 0.034 / 2;
}

void loop() {
  long mesafe = mesafeOlc();
  int aktifSolPWM = 0;
  int aktifSagPWM = 0;
  String durum = "";

  if (mesafe > 0 && mesafe <= engelMesafesi) {
    // Engel algılandı: Sağa kaçış manevrası
    digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
    digitalWrite(IN3, LOW);  digitalWrite(IN4, HIGH);
    aktifSolPWM = hizDonus;
    aktifSagPWM = hizDonus;
    durum = "ENGEL_KACIS";
  } else {
    // Yol açık: Kalibreli düz sürüş
    digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
    digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);
    aktifSolPWM = solHizIleri;
    aktifSagPWM = sagHizIleri;
    durum = "DUZ_SURUS";
  }

  analogWrite(ENA, aktifSolPWM);
  analogWrite(ENB, aktifSagPWM);

  // Telemetri çıktısı
  Serial.print(millis());
  Serial.print(",");
  Serial.print(mesafe);
  Serial.print(",");
  Serial.print(aktifSolPWM);
  Serial.print(",");
  Serial.print(aktifSagPWM);
  Serial.print(",");
  Serial.println(durum);

  delay(100);
}