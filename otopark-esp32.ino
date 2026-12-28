// Adim 5: kendi sifreli sunucumuz (EMQX)
#include <WiFi.h>
#include <Ticker.h>
#include <Preferences.h>
#include <time.h>
#include "mqtt_client.h"

// --- BURAYI SEN DOLDUR (sifreleri kimseyle paylasma) ---
const char* WIFI_AD = "Wokwi-GUEST";
const char* WIFI_SIFRE = "";
const char* MQTT_SIFRE = "ESP32_SIFRESI";   // EMQX'teki esp32 kullanicisinin sifresi
// -------------------------------------------------------
const char* MQTT_KULLANICI = "esp32";
const char* SUNUCU = "mqtts://l1a771aa.aka.eu-central-1.emqxsl.com:8883";
#define KOK "ev"
const char* K_KOMUT = KOK "/otopark/komut";
const char* K_CEVAP = KOK "/otopark/cevap";
const char* K_DURUM = KOK "/otopark/durum";
const char* K_AYAR  = KOK "/otopark/ayar";

// sunucunun gercek oldugunu dogrulayan kok sertifikalar (gizli degil)
const char SERTIFIKA[] = R"PEM(-----BEGIN CERTIFICATE-----
MIIDrzCCApegAwIBAgIQCDvgVpBCRrGhdWrJWZHHSjANBgkqhkiG9w0BAQUFADBh
MQswCQYDVQQGEwJVUzEVMBMGA1UEChMMRGlnaUNlcnQgSW5jMRkwFwYDVQQLExB3
d3cuZGlnaWNlcnQuY29tMSAwHgYDVQQDExdEaWdpQ2VydCBHbG9iYWwgUm9vdCBD
QTAeFw0wNjExMTAwMDAwMDBaFw0zMTExMTAwMDAwMDBaMGExCzAJBgNVBAYTAlVT
MRUwEwYDVQQKEwxEaWdpQ2VydCBJbmMxGTAXBgNVBAsTEHd3dy5kaWdpY2VydC5j
b20xIDAeBgNVBAMTF0RpZ2lDZXJ0IEdsb2JhbCBSb290IENBMIIBIjANBgkqhkiG
9w0BAQEFAAOCAQ8AMIIBCgKCAQEA4jvhEXLeqKTTo1eqUKKPC3eQyaKl7hLOllsB
CSDMAZOnTjC3U/dDxGkAV53ijSLdhwZAAIEJzs4bg7/fzTtxRuLWZscFs3YnFo97
nh6Vfe63SKMI2tavegw5BmV/Sl0fvBf4q77uKNd0f3p4mVmFaG5cIzJLv07A6Fpt
43C/dxC//AH2hdmoRBBYMql1GNXRor5H4idq9Joz+EkIYIvUX7Q6hL+hqkpMfT7P
T19sdl6gSzeRntwi5m3OFBqOasv+zbMUZBfHWymeMr/y7vrTC0LUq7dBMtoM1O/4
gdW7jVg/tRvoSSiicNoxBN33shbyTApOB6jtSj1etX+jkMOvJwIDAQABo2MwYTAO
BgNVHQ8BAf8EBAMCAYYwDwYDVR0TAQH/BAUwAwEB/zAdBgNVHQ4EFgQUA95QNVbR
TLtm8KPiGxvDl7I90VUwHwYDVR0jBBgwFoAUA95QNVbRTLtm8KPiGxvDl7I90VUw
DQYJKoZIhvcNAQEFBQADggEBAMucN6pIExIK+t1EnE9SsPTfrgT1eXkIoyQY/Esr
hMAtudXH/vTBH1jLuG2cenTnmCmrEbXjcKChzUyImZOMkXDiqw8cvpOp/2PV5Adg
06O/nVsJ8dWO41P0jmP6P6fbtGbfYmbW0W5BjfIttep3Sp+dWOIrWcBAI+0tKIJF
PnlUkiaY4IBIqDfv8NZ5YBberOgOzW6sRBc4L0na4UU+Krk2U886UAb3LujEV0ls
YSEY1QSteDwsOoBrp+uvFRTp2InBuThs4pFsiv9kuXclVzDAGySj4dzp30d8tbQk
CAUw7C29C79Fv1C5qfPrmAESrciIxpg0X40KPMbp1ZWVbd4=
-----END CERTIFICATE-----
-----BEGIN CERTIFICATE-----
MIIDjjCCAnagAwIBAgIQAzrx5qcRqaC7KGSxHQn65TANBgkqhkiG9w0BAQsFADBh
MQswCQYDVQQGEwJVUzEVMBMGA1UEChMMRGlnaUNlcnQgSW5jMRkwFwYDVQQLExB3
d3cuZGlnaWNlcnQuY29tMSAwHgYDVQQDExdEaWdpQ2VydCBHbG9iYWwgUm9vdCBH
MjAeFw0xMzA4MDExMjAwMDBaFw0zODAxMTUxMjAwMDBaMGExCzAJBgNVBAYTAlVT
MRUwEwYDVQQKEwxEaWdpQ2VydCBJbmMxGTAXBgNVBAsTEHd3dy5kaWdpY2VydC5j
b20xIDAeBgNVBAMTF0RpZ2lDZXJ0IEdsb2JhbCBSb290IEcyMIIBIjANBgkqhkiG
9w0BAQEFAAOCAQ8AMIIBCgKCAQEAuzfNNNx7a8myaJCtSnX/RrohCgiN9RlUyfuI
2/Ou8jqJkTx65qsGGmvPrC3oXgkkRLpimn7Wo6h+4FR1IAWsULecYxpsMNzaHxmx
1x7e/dfgy5SDN67sH0NO3Xss0r0upS/kqbitOtSZpLYl6ZtrAGCSYP9PIUkY92eQ
q2EGnI/yuum06ZIya7XzV+hdG82MHauVBJVJ8zUtluNJbd134/tJS7SsVQepj5Wz
tCO7TG1F8PapspUwtP1MVYwnSlcUfIKdzXOS0xZKBgyMUNGPHgm+F6HmIcr9g+UQ
vIOlCsRnKPZzFBQ9RnbDhxSJITRNrw9FDKZJobq7nMWxM4MphQIDAQABo0IwQDAP
BgNVHRMBAf8EBTADAQH/MA4GA1UdDwEB/wQEAwIBhjAdBgNVHQ4EFgQUTiJUIBiV
5uNu5g/6+rkS7QYXjzkwDQYJKoZIhvcNAQELBQADggEBAGBnKJRvDkhj6zHd6mcY
1Yl9PMWLSn/pvtsrF9+wX3N3KjITOYFnQoQj8kVnNeyIv/iPsGEMNKSuIEyExtv4
NeF22d+mQrvHRAiGfzZ0JFrabA0UWTW98kndth/Jsw1HKj2ZL7tcu7XUIOGZX1NG
Fdtom/DzMNU+MeKNhJ7jitralj41E6Vf8PlwUHBHQRFXGU7Aj64GxJUTFy8bJZ91
8rGOmaFvE7FBcf6IKshPECBV1/MUReXgRPTqh5Uykw7+U0b6LJ3/iyK5S9kJRaTe
pLiaWN0bfVKfjllDiIGknibVb63dDcY3fe0Dkhvld1927jyNxF1WW6LZZm6zNTfl
MrY=
-----END CERTIFICATE-----
)PEM";

const int ROLE = 26;
const int BUTON = 27;
const int ROLE_CEK = HIGH;          // role ters calisirsa LOW yap
const int ROLE_BIRAK = !ROLE_CEK;
// sureler (ms): ilk degerler, uygulamadaki Ayarlar'dan degisir, karta kaydedilir
unsigned long kisa = 500;    // tam ac / hareket halinde dur
unsigned long uzun = 2500;   // yaya gecisi (kapi 2 sn istiyor)
unsigned long ara  = 300;    // role biraktiktan sonra en az bekleme
const long long ESKI = 10000;       // 10 sn'den eski komut reddedilir

struct Komut { char id[17]; long long zaman; char is[8]; unsigned long v[3]; };
QueueHandle_t kuyruk;
esp_mqtt_client_handle_t mqtt;
Ticker birakici;
Preferences hafiza;
unsigned long cekme = 0, sure = 0;
bool hicCekmedi = true;
char gecmis[8][17];                 // son 8 komut kimligi
int gecmisSira = 0;

void roleBirak() { digitalWrite(ROLE, ROLE_BIRAK); }

bool kapiDarbesi(unsigned long ms) {
  if (!hicCekmedi && millis() - cekme < sure + ara) return false;
  hicCekmedi = false;
  cekme = millis();
  sure = ms;
  digitalWrite(ROLE, ROLE_CEK);
  birakici.once_ms(ms, roleBirak);  // internet takilsa da role birakir
  return true;
}

// "kimlik,zaman_ms,kisa" | "...,uzun" | "...,ayar,500,2500,300"
bool ayir(char* m, Komut& k) {
  char* p[6]; char* kalan; int n = 0;
  for (char* t = strtok_r(m, ",", &kalan); t && n < 6; t = strtok_r(NULL, ",", &kalan)) p[n++] = t;
  if ((n != 3 && n != 6) || strlen(p[0]) > 16 || strlen(p[2]) > 7) return false;
  if ((n == 6) != (strcmp(p[2], "ayar") == 0)) return false;
  strcpy(k.id, p[0]);
  k.zaman = atoll(p[1]);
  strcpy(k.is, p[2]);
  for (int i = 0; i < 3; i++) k.v[i] = n == 6 ? strtoul(p[3 + i], NULL, 10) : 0;
  return true;
}

void ayarBildir() {
  char b[40];
  snprintf(b, sizeof b, "%lu,%lu,%lu", kisa, uzun, ara);
  esp_mqtt_client_publish(mqtt, K_AYAR, b, 0, 1, 1);
}

const char* ayarla(const Komut& k) {
  if (k.v[0] < 200 || k.v[0] > 1500 || k.v[1] < 2000 || k.v[1] > 6000 || k.v[2] < 200 || k.v[2] > 3000) return "gecersiz";
  kisa = k.v[0]; uzun = k.v[1]; ara = k.v[2];
  hafiza.putULong("kisa", kisa); hafiza.putULong("uzun", uzun); hafiza.putULong("ara", ara);
  ayarBildir();
  return "kaydedildi";
}

const char* isle(const Komut& k, long long simdi) {
  if (simdi < 1700000000000LL) return "saat-yok";
  long long fark = simdi - k.zaman;
  if (fark > ESKI || fark < -ESKI) return "eski";
  for (auto& g : gecmis) if (strcmp(g, k.id) == 0) return "tekrar";
  strcpy(gecmis[gecmisSira], k.id);
  gecmisSira = (gecmisSira + 1) % 8;
  if (strcmp(k.is, "ayar") == 0) return ayarla(k);
  if (strcmp(k.is, "kisa") == 0) return kapiDarbesi(kisa) ? "tamam" : "cok-erken";
  if (strcmp(k.is, "uzun") == 0) return kapiDarbesi(uzun) ? "tamam" : "cok-erken";
  return "bilinmeyen";
}

void mqttOlay(void*, esp_event_base_t, int32_t no, void* veri) {
  esp_mqtt_event_handle_t e = (esp_mqtt_event_handle_t)veri;
  if (no == MQTT_EVENT_CONNECTED) {
    esp_mqtt_client_subscribe(mqtt, (char*)K_KOMUT, 1);
    esp_mqtt_client_publish(mqtt, K_DURUM, "cevrimici", 0, 1, 1);
    ayarBildir();
    Serial.println("MQTT baglandi, komut bekleniyor");
  } else if (no == MQTT_EVENT_DISCONNECTED) {
    Serial.println("MQTT koptu, yeniden denenecek");
  } else if (no == MQTT_EVENT_ERROR) {
    if (e->error_handle->error_type == MQTT_ERROR_TYPE_CONNECTION_REFUSED) Serial.println("Sunucu reddetti: MQTT_SIFRE yanlis olabilir");
    else Serial.println("Sunucuya ulasilamadi ya da sertifika kabul edilmedi");
  } else if (no == MQTT_EVENT_DATA) {
    char m[80];
    if (e->retain || e->data_len >= (int)sizeof(m) || e->data_len != e->total_data_len) return;
    memcpy(m, e->data, e->data_len); m[e->data_len] = 0;
    Komut k;
    if (ayir(m, k)) xQueueSend(kuyruk, &k, 0);
  }
}

void setup() {
  digitalWrite(ROLE, ROLE_BIRAK);   // acilista role cekmesin
  pinMode(ROLE, OUTPUT);
  digitalWrite(ROLE, ROLE_BIRAK);
  pinMode(BUTON, INPUT_PULLUP);
  Serial.begin(115200);
  kuyruk = xQueueCreate(4, sizeof(Komut));
  hafiza.begin("kapi", false);
  kisa = hafiza.getULong("kisa", kisa);
  uzun = hafiza.getULong("uzun", uzun);
  ara  = hafiza.getULong("ara", ara);

  Serial.print("Wi-Fi baglaniyor");
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_AD, WIFI_SIFRE);
  while (WiFi.status() != WL_CONNECTED) { delay(250); Serial.print("."); }
  Serial.println(" tamam");
  configTime(0, 0, "pool.ntp.org", "time.google.com");

  // ayni kimlikli iki cihaz birbirini dusurur, o yuzden rastgele
  static String kimlik = String("esp-") + String(esp_random(), HEX);
  esp_mqtt_client_config_t c = {};
#if ESP_IDF_VERSION_MAJOR >= 5
  c.broker.address.uri = SUNUCU;
  c.broker.verification.certificate = SERTIFIKA;
  c.credentials.client_id = kimlik.c_str();
  c.credentials.username = MQTT_KULLANICI;
  c.credentials.authentication.password = MQTT_SIFRE;
  c.session.keepalive = 20;
  c.session.last_will.topic = K_DURUM;
  c.session.last_will.msg = "cevrimdisi";
  c.session.last_will.qos = 1;
  c.session.last_will.retain = 1;
#else
  c.uri = SUNUCU;
  c.cert_pem = SERTIFIKA;
  c.client_id = kimlik.c_str();
  c.username = MQTT_KULLANICI;
  c.password = MQTT_SIFRE;
  c.keepalive = 20;
  c.lwt_topic = K_DURUM;
  c.lwt_msg = "cevrimdisi";
  c.lwt_qos = 1;
  c.lwt_retain = 1;
#endif
  mqtt = esp_mqtt_client_init(&c);
  esp_mqtt_client_register_event(mqtt, (esp_mqtt_event_id_t)ESP_EVENT_ANY_ID, mqttOlay, NULL);
  esp_mqtt_client_start(mqtt);
}

void loop() {
  static unsigned long sonDurum = 0;
  if (millis() - sonDurum > 10000) {   // 10 sn'de bir "buradayim" de
    sonDurum = millis();
    esp_mqtt_client_publish(mqtt, K_DURUM, "cevrimici", 0, 0, 1);
  }

  Komut k;
  if (xQueueReceive(kuyruk, &k, 0)) {
    struct timeval t; gettimeofday(&t, NULL);
    const char* s = isle(k, (long long)t.tv_sec * 1000 + t.tv_usec / 1000);
    String c = String(k.id) + "," + s;
    esp_mqtt_client_publish(mqtt, K_CEVAP, c.c_str(), 0, 1, 0);
    Serial.printf("Telefondan %s komut: %s\n", k.is, s);
  }

  static int sonOkuma = HIGH, durum = HIGH;
  static unsigned long degisim = 0;
  int o = digitalRead(BUTON);
  if (o != sonOkuma) { sonOkuma = o; degisim = millis(); }
  if (millis() - degisim > 40 && o != durum) {
    durum = o;
    if (o == LOW) Serial.println(kapiDarbesi(kisa) ? "Buton: role cekti" : "Buton: cok erken");
  }
  delay(5);
}
