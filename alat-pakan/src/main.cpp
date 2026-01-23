/* PROJECT: MONITORING GUDANG PAKAN (STORAGE ONLY)
   Hardware: ESP32 + 1 Load Cell (Storage)
   Feature: Auto Reconnect WiFi, HTTPS Secure, Realtime
*/

#include <Arduino.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <WiFiClientSecure.h> 
#include "HX711.h"

// ================= PENGATURAN USER (WAJIB DIISI) =================
const char* ssid = "eyloqr";        // <--- GANTI
const char* password = "yordanpp";   // <--- GANTI
float faktor_kalibrasi = 59;             // <--- GANTI HASIL KALIBRASI
String id_alat = "Sekat%201";                  // <--- ID ALAT
// =================================================================

String serverURL = "https://ternak-nuryadi.vercel.app/api/update";

// PIN SENSOR STORAGE
// Pastikan kabel DT ke Pin 16, SCK ke Pin 4
const int DOUT_PIN = 16; 
const int SCK_PIN = 4;

HX711 scale;

void setup() {
  Serial.begin(115200);
  Serial.println("\n\n--- MULAI SISTEM STORAGE ---");

  // 1. Setup Timbangan
  Serial.print("Menyiapkan Load Cell...");
  scale.begin(DOUT_PIN, SCK_PIN);
  scale.set_scale(faktor_kalibrasi);
  scale.tare(); // Nol-kan saat nyala (Pastikan kosong!)
  Serial.println(" OK!");
  
  // 2. Konek WiFi
  WiFi.begin(ssid, password);
  Serial.print("Menghubungkan WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nONLINE! Siap Lapor.");
}

void loop() {
  if (WiFi.status() == WL_CONNECTED) {
    
    // --- A. BACA SENSOR ---
    // Baca rata-rata 10x biar angka ga loncat-loncat
    float beratStorage = scale.get_units(10); 
    
    // Hilangkan minus kecil (noise)
    if (beratStorage < 0) beratStorage = 0.00; 

    Serial.print("[SENSOR] Storage: ");
    Serial.print(beratStorage, 2);
    Serial.print(" Kg -> ");

    // --- B. KIRIM KE VERCEL ---
    WiFiClientSecure client;
    client.setInsecure(); // Bypass sertifikat SSL biar cepet & anti ribet
    
    HTTPClient http;
    
    // Susun URL: ember kita kirim 0 karena sensornya ga ada
    String url = serverURL + "?id=" + id_alat 
               + "&storage=" + String(beratStorage) 
               + "&ember=0";

    http.begin(client, url); 
    int httpCode = http.GET();

    // --- C. CEK HASIL ---
    if (httpCode > 0) {
      Serial.println("Sukses Lapor! (Code: " + String(httpCode) + ")");
    } else {
      Serial.print("Gagal Lapor. Error: ");
      Serial.println(httpCode);
    }
    
    http.end(); // Tutup koneksi biar hemat memori
  } else {
    Serial.println("WiFi Putus! Mencoba Reconnect...");
    WiFi.disconnect();
    WiFi.reconnect();
  }

  // Update tiap 2 detik
  delay(2000); 
}