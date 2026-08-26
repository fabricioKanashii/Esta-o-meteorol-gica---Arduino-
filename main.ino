#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>
#include <Adafruit_BMP280.h>

#define DHTPIN 2
#define DHTTYPE DHT22

DHT dht(DHTPIN, DHTTYPE);
Adafruit_BMP280 bmp;

LiquidCrystal_I2C lcd(0x27, 16, 2);

// =====================================================
// VARIÁVEIS DOS SENSORES
// =====================================================

float temperatura = 0;
float umidade = 0;
float pressao = 0;

// Máximas e mínimas
float tempMax = -100;
float tempMin = 100;

float umidMax = 0;
float umidMin = 100;

// Pressão anterior
float pressaoAnterior = 0;

// =====================================================
// CONTROLE DE TEMPO
// =====================================================

unsigned long ultimoSensor = 0;
unsigned long ultimaTela = 0;

const unsigned long intervaloSensor = 2000;
const unsigned long intervaloTela = 5000;

// Tela atual
byte telaAtual = 0;

// =====================================================
// CARACTERES PERSONALIZADOS
// =====================================================

// Termômetro
byte termometro[8] = {
  B00100,
  B01010,
  B01010,
  B01010,
  B01110,
  B11111,
  B11111,
  B01110
};

// Gota
byte gota[8] = {
  B00100,
  B00100,
  B01010,
  B01010,
  B10001,
  B10001,
  B10001,
  B01110
};

// Pressão
byte pressaoIcone[8] = {
  B00100,
  B01010,
  B10001,
  B10001,
  B10001,
  B01010,
  B00100,
  B00000
};

// Seta para cima
byte setaCima[8] = {
  B00100,
  B01110,
  B11111,
  B00100,
  B00100,
  B00100,
  B00100,
  B00000
};

// Seta para baixo
byte setaBaixo[8] = {
  B00100,
  B00100,
  B00100,
  B00100,
  B11111,
  B01110,
  B00100,
  B00000
};

// =====================================================
// FUNÇÃO DE CENTRALIZAÇÃO
// =====================================================

void centralizar(String texto, byte linha) {

  byte espacos = 0;

  if (texto.length() < 16) {
    espacos = (16 - texto.length()) / 2;
  }

  lcd.setCursor(0, linha);

  for (byte i = 0; i < 16; i++) {
    lcd.print(" ");
  }

  lcd.setCursor(espacos, linha);
  lcd.print(texto);
}

// =====================================================
// TELA DE INICIALIZAÇÃO
// =====================================================

void telaInicial() {

  lcd.clear();

  centralizar("ESTACAO", 0);
  centralizar("METEOROLOGICA", 1);

  delay(1500);

  lcd.clear();

  centralizar("Inicializando", 0);
  centralizar("Sensores...", 1);

  delay(1500);
}

// =====================================================
// LEITURA DOS SENSORES
// =====================================================

void lerSensores() {

  float novaTemperatura = dht.readTemperature();
  float novaUmidade = dht.readHumidity();

  if (!isnan(novaTemperatura) && !isnan(novaUmidade)) {

    temperatura = novaTemperatura;
    umidade = novaUmidade;

    // Máxima temperatura
    if (temperatura > tempMax) {
      tempMax = temperatura;
    }

    // Mínima temperatura
    if (temperatura < tempMin) {
      tempMin = temperatura;
    }

    // Máxima umidade
    if (umidade > umidMax) {
      umidMax = umidade;
    }

    // Mínima umidade
    if (umidade < umidMin) {
      umidMin = umidade;
    }
  }

  // Pressão em hPa
  float novaPressao = bmp.readPressure() / 100.0;

  if (!isnan(novaPressao)) {
    pressaoAnterior = pressao;
    pressao = novaPressao;
  }
}

// =====================================================
// TENDÊNCIA DA PRESSÃO
// =====================================================

String tendenciaPressao() {

  if (pressaoAnterior == 0) {
    return "ESTAVEL";
  }

  float diferenca = pressao - pressaoAnterior;

  if (diferenca > 0.5) {
    return "SUBINDO";
  }

  if (diferenca < -0.5) {
    return "CAINDO";
  }

  return "ESTAVEL";
}

// =====================================================
// TELA PRINCIPAL
// =====================================================

void telaPrincipal() {

  lcd.clear();

  // Linha 1
  lcd.setCursor(0, 0);

  lcd.write(byte(0));
  lcd.print(" ");
  lcd.print(temperatura, 1);
  lcd.print((char)223);
  lcd.print("C");

  lcd.setCursor(9, 0);

  lcd.write(byte(1));
  lcd.print(" ");
  lcd.print(umidade, 0);
  lcd.print("%");

  // Linha 2
  lcd.setCursor(0, 1);

  lcd.write(byte(2));
  lcd.print(" ");
  lcd.print(pressao, 0);
  lcd.print(" hPa");
}

// =====================================================
// TELA DE TEMPERATURA
// =====================================================

void telaTemperatura() {

  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.write(byte(0));
  lcd.print(" TEMPERATURA");

  lcd.setCursor(0, 1);
  lcd.print("Atual:");
  lcd.print(temperatura, 1);
  lcd.print((char)223);
  lcd.print("C");

  delay(1000);

  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("MAX:");
  lcd.print(tempMax, 1);
  lcd.print((char)223);
  lcd.print("C");

  lcd.setCursor(0, 1);
  lcd.print("MIN:");
  lcd.print(tempMin, 1);
  lcd.print((char)223);
  lcd.print("C");
}

// =====================================================
// TELA DE UMIDADE
// =====================================================

void telaUmidade() {

  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.write(byte(1));
  lcd.print(" UMIDADE");

  lcd.setCursor(0, 1);
  lcd.print("Atual:");
  lcd.print(umidade, 0);
  lcd.print("%");

  delay(1000);

  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("MAX:");
  lcd.print(umidMax, 0);
  lcd.print("%");

  lcd.setCursor(0, 1);
  lcd.print("MIN:");
  lcd.print(umidMin, 0);
  lcd.print("%");
}

// =====================================================
// TELA DE PRESSÃO
// =====================================================

void telaPressao() {

  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.write(byte(2));
  lcd.print(" PRESSAO");

  lcd.setCursor(0, 1);
  lcd.print(pressao, 0);
  lcd.print(" hPa ");

  String tendencia = tendenciaPressao();

  if (tendencia == "SUBINDO") {
    lcd.write(byte(3));
  }
  else if (tendencia == "CAINDO") {
    lcd.write(byte(4));
  }
}

// =====================================================
// ERRO DE SENSOR
// =====================================================

void erroSensor(String sensor) {

  lcd.clear();

  centralizar("ERRO SENSOR", 0);
  centralizar(sensor, 1);

  delay(2000);
}

void setup() {

  Serial.begin(9600);

  // Inicializa LCD
  lcd.init();
  lcd.backlight();

  // Cria os caracteres
  lcd.createChar(0, termometro);
  lcd.createChar(1, gota);
  lcd.createChar(2, pressaoIcone);
  lcd.createChar(3, setaCima);
  lcd.createChar(4, setaBaixo);

  // Tela inicial
  telaInicial();

  // Inicializa DHT
  dht.begin();

  // Inicializa BMP280
  if (!bmp.begin(0x76)) {

    // Tenta endereço alternativo
    if (!bmp.begin(0x77)) {

      lcd.clear();

      centralizar("ERRO BMP280", 0);
      centralizar("Verifique fios", 1);

      while (1);
    }
  }

  // Configuração do BMP280
  bmp.setSampling(
    Adafruit_BMP280::MODE_NORMAL,
    Adafruit_BMP280::SAMPLING_X2,
    Adafruit_BMP280::SAMPLING_X16,
    Adafruit_BMP280::FILTER_X16,
    Adafruit_BMP280::STANDBY_MS_500
  );

  // Primeira leitura
  lerSensores();

  lcd.clear();
}

void loop() {

  unsigned long agora = millis();

  // ---------------------------------------------------
  // ATUALIZA SENSOR
  // ---------------------------------------------------

  if (agora - ultimoSensor >= intervaloSensor) {

    ultimoSensor = agora;

    lerSensores();

    // Monitor Serial
    Serial.println("-----------------------");

    Serial.print("Temperatura: ");
    Serial.print(temperatura);
    Serial.println(" C");

    Serial.print("Umidade: ");
    Serial.print(umidade);
    Serial.println(" %");

    Serial.print("Pressao: ");
    Serial.print(pressao);
    Serial.println(" hPa");

    Serial.print("Temp MAX: ");
    Serial.print(tempMax);
    Serial.println(" C");

    Serial.print("Temp MIN: ");
    Serial.print(tempMin);
    Serial.println(" C");

    Serial.print("Tendencia: ");
    Serial.println(tendenciaPressao());
  }

  // ---------------------------------------------------
  // TROCA DE TELA
  // ---------------------------------------------------

  if (agora - ultimaTela >= intervaloTela) {

    ultimaTela = agora;

    telaAtual++;

    if (telaAtual > 3) {
      telaAtual = 0;
    }

    switch (telaAtual) {

      case 0:
        telaPrincipal();
        break;

      case 1:
        telaTemperatura();
        break;

      case 2:
        telaUmidade();
        break;

      case 3:
        telaPressao();
        break;
    }
  }
}
