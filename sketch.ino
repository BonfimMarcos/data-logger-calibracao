/*
  Registrador de Dados de Calibracao (data logger)
  Arduino Uno + DS18B20 + RTC DS1307 (simulado no Wokwi)

  Registra temperatura com data/hora, compara com um valor de referencia
  e gera, a cada serie de N leituras, um relatorio com erro e incerteza
  (tipo A, resolucao, padrao; combinada e expandida).
*/

#include <OneWire.h>
#include <DallasTemperature.h>
#include <Wire.h>
#include <RTClib.h>

const int PINO_SENSOR = 2;
OneWire oneWire(PINO_SENSOR);
DallasTemperature sensor(&oneWire);
RTC_DS1307 rtc;

// ---- Parametros da calibracao ----
const float REFERENCIA_C = 25.00;   // valor lido no padrao de referencia
const float U_REF_C      = 0.05;    // incerteza padrao do padrao (valor declarado)
const float RESOLUCAO_C  = 0.0625;  // resolucao do DS18B20 em 12 bits
const float K_COBERT     = 2.0;     // fator de abrangencia (~95 %)
const int   N_LEITURAS   = 10;      // leituras por serie

float leituras[N_LEITURAS];
int contador = 0;

void p2(int v) {
  if (v < 10) Serial.print("0");
  Serial.print(v);
}

void imprimeDataHora(DateTime t) {
  p2(t.day());    Serial.print("/");
  p2(t.month());  Serial.print("/");
  Serial.print(t.year()); Serial.print(";");
  p2(t.hour());   Serial.print(":");
  p2(t.minute()); Serial.print(":");
  p2(t.second());
}

void imprimeRelatorio(DateTime t) {
  float soma = 0;
  for (int i = 0; i < N_LEITURAS; i++) soma += leituras[i];
  float media = soma / N_LEITURAS;

  float somaQuad = 0;
  for (int i = 0; i < N_LEITURAS; i++)
    somaQuad += (leituras[i] - media) * (leituras[i] - media);
  float desvio = sqrt(somaQuad / (N_LEITURAS - 1));

  float uA   = desvio / sqrt((float)N_LEITURAS);
  float uRes = RESOLUCAO_C / (2.0 * sqrt(3.0));
  float uC   = sqrt(uA * uA + uRes * uRes + U_REF_C * U_REF_C);
  float U    = K_COBERT * uC;
  float erro = media - REFERENCIA_C;

  Serial.println("# ===== RELATORIO DE CALIBRACAO =====");
  Serial.print("# Data/hora: "); imprimeDataHora(t); Serial.println();
  Serial.print("# Referencia (C): "); Serial.println(REFERENCIA_C, 3);
  Serial.print("# Media medida (C): "); Serial.println(media, 3);
  Serial.print("# Erro (medido - ref) (C): "); Serial.println(erro, 3);
  Serial.print("# Correcao (C): "); Serial.println(-erro, 3);
  Serial.print("# Desvio padrao (C): "); Serial.println(desvio, 3);
  Serial.print("# u_A repetibilidade (C): "); Serial.println(uA, 3);
  Serial.print("# u_res resolucao (C): "); Serial.println(uRes, 3);
  Serial.print("# u_ref padrao (C): "); Serial.println(U_REF_C, 3);
  Serial.print("# u_c combinada (C): "); Serial.println(uC, 3);
  Serial.print("# U expandida, k="); Serial.print(K_COBERT, 0);
  Serial.print(" (C): "); Serial.println(U, 3);
  Serial.print("# Resultado: erro = "); Serial.print(erro, 3);
  Serial.print(" +/- "); Serial.print(U, 3); Serial.println(" C");
  Serial.println("# ====================================");
}

void setup() {
  Serial.begin(9600);
  sensor.begin();
  if (!rtc.begin()) {
    Serial.println("RTC nao encontrado");
    while (true);
  }
  rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
  Serial.println("data;hora;referencia_C;medido_C;erro_C");
}

void loop() {
  sensor.requestTemperatures();
  float medido = sensor.getTempCByIndex(0);
  float erro = medido - REFERENCIA_C;
  DateTime agora = rtc.now();

  leituras[contador++] = medido;

  imprimeDataHora(agora); Serial.print(";");
  Serial.print(REFERENCIA_C, 2); Serial.print(";");
  Serial.print(medido, 2);       Serial.print(";");
  Serial.println(erro, 2);

  if (contador == N_LEITURAS) {
    imprimeRelatorio(agora);
    contador = 0;
  }
  delay(1000);
}
