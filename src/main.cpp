#include <WiFi.h>
#include <AsyncTCP.h>
#include <ESPAsyncWebServer.h>
#include <DHT.h>
#include <Adafruit_Sensor.h>

// ====== CONFIGURAÇÕES DO WIFI ======
const char* ssid = "Sua mae";
const char* password = "jujuba22";

// ====== CONFIGURAÇÃO DO SENSOR DHT ======
#define DHTPIN 4
#define DHTTYPE DHT22
DHT dht(DHTPIN, DHTTYPE);

// ====== CRIA O SERVIDOR ASSÍNCRONO ======
AsyncWebServer server(80);

// ====== FUNÇÕES DE LEITURA ======
String readDHTTemperature() {
  float t = dht.readTemperature();
  if (isnan(t)) {
    Serial.println("Erro ao ler temperatura");
    return "--";
  } else {
    Serial.println("Temperatura: " + String(t));
    return String(t, 1);
  }
}

String readDHTHumidity() {
  float h = dht.readHumidity();
  if (isnan(h)) {
    Serial.println("Erro ao ler umidade");
    return "--";
  } else {
    Serial.println("Umidade: " + String(h));
    return String(h, 1);
  }
}

// ====== HTML ARMAZENADO NA FLASH (PROGMEM) ======
const char index_html[] PROGMEM = R"rawliteral(
<!DOCTYPE HTML><html>
<head>
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <link rel="stylesheet" href="https://use.fontawesome.com/releases/v5.7.2/css/all.css">
  <style>
    html { font-family: Arial; text-align: center; }
    h2 { font-size: 3.0rem; }
    p { font-size: 2.0rem; }
    .units { font-size: 1.2rem; }
    .dht-labels { font-size: 1.5rem; vertical-align: middle; padding-bottom: 15px; }
  </style>
</head>
<body>
  <h2>ESP32 DHT Server</h2>
  <p>
    <i class="fas fa-thermometer-half" style="color:#059e8a;"></i> 
    <span class="dht-labels">Temperatura</span> 
    <span id="temperature">%TEMPERATURE%</span>
    <sup class="units">&deg;C</sup>
  </p>
  <p>
    <i class="fas fa-tint" style="color:#00add6;"></i> 
    <span class="dht-labels">Umidade</span>
    <span id="humidity">%HUMIDITY%</span>
    <sup class="units">&percnt;</sup>
  </p>

<script>
  setInterval(() => {
    fetch('/temperature')
      .then(res => res.text())
      .then(data => document.getElementById('temperature').innerHTML = data)
      .catch(err => console.error("Erro ao buscar temperatura:", err));

    fetch('/humidity')
      .then(res => res.text())
      .then(data => document.getElementById('humidity').innerHTML = data)
      .catch(err => console.error("Erro ao buscar umidade:", err));
  }, 10000);
</script>

</body>
</html>
)rawliteral";

// ====== SUBSTITUI PLACEHOLDERS NO HTML ======
String processor(const String& var) {
  if (var == "TEMPERATURE") {
    return readDHTTemperature();
  } else if (var == "HUMIDITY") {
    return readDHTHumidity();
  }
  return String();
}

// ====== SETUP ======
void setup() {
  Serial.begin(115200);
  dht.begin();

  // Conectar ao WiFi
  WiFi.begin(ssid, password);
  Serial.print("Conectando ao WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("WiFi conectado!");
  Serial.print("Endereço IP: ");
  Serial.println(WiFi.localIP());

  // Rota principal (webpage)
  server.on("/", HTTP_GET, [](AsyncWebServerRequest *request) {
    request->send_P(200, "text/html", index_html, processor);
  });

  // Rota de temperatura (fetch)
  server.on("/temperature", HTTP_GET, [](AsyncWebServerRequest *request) {
    request->send(200, "text/plain", readDHTTemperature());
  });

  // Rota de umidade (fetch)
  server.on("/humidity", HTTP_GET, [](AsyncWebServerRequest *request) {
    request->send(200, "text/plain", readDHTHumidity());
  });

  server.begin();
}

// ====== LOOP VAZIO ======
void loop() {
  // Nada aqui. Tudo é assíncrono!
}
