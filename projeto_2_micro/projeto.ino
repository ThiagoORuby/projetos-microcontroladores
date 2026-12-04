#include <Servo.h>
#include <DHT.h>
#include <Adafruit_LiquidCrystal.h>

// PINAGEM
// LED RGB
const int pinoR = 3;
const int pinoG = 6;
const int pinoB = 11;

// Sensores
const int pinoLDR = A0;
const int PINO_DHT = A1;

// Atuadores
const int pinoBuzzer = 8;
const int pinoMotorDC = 5;
const int pinoServo = 7;

// LCD (via 74HC595)
Adafruit_LiquidCrystal lcd(2, 4, 12);
Servo escotilha;

// PARÂMETROS DO SISTEMA (HISTERESE)
const float TEMP_VENTILACAO = 28.0;
const float TEMP_DESLIGAMENTO = 27.0;
const float TEMP_CRITICA = 40.0;
const float TEMP_RECUPERACAO = 37.0;

// MOTOR DC (3V alimentado por 9V via L293D)
const int PWM_MIN_MOTOR = 170;
const int PWM_MAX_MOTOR = 255;
const int PWM_PARTIDA = 255;   // tranco para o motor sair do zero
const int TEMPO_PARTIDA = 150; // duração do tranco inicial

// SERVO: só muda o alvo se o ângulo mudar pelo menos isso
const int ZONA_MORTA_SERVO = 3;
// SERVO: anda no máximo isso por ciclo (movimentos pequenos = picos de corrente pequenos)
const int PASSO_SERVO = 2;

// DHT
#define TIPO_DHT DHT11
DHT dht(PINO_DHT, DHT11);
const unsigned long INTERVALO_DHT = 2000; // DHT11 lẽ a cada 2s
unsigned long ultimaLeituraDHT = 0;
float ultimaTemperatura = 25.0;

// MÁQUINA DE ESTADOS
const int NORMAL = 0;
const int VENTILACAO = 1;
const int EMERGENCIA = 2;

int estadoAtual = NORMAL;

// VARIÁVEIS AUXILIARES
unsigned long tempoAnteriorBuzzer = 0;
bool estadoBuzzer = false;
bool buzzerLimpo = true;
int anguloAtual = 0; // onde o servo está
int anguloAlvo = 0;  // para onde o servo deve ir
int velocidadePWM = 0;
int pwmAnterior = 0;
unsigned long inicioPartida = 0;
unsigned long ultimoReinitLCD = 0;

// Média de 16 leituras
int lerAnalogicoMedio(int pino) {
  long soma = 0;
  for (int i = 0; i < 16; i++) {
    soma += analogRead(pino);
  }
  return soma / 16;
}

// Leitura de temperatura via DHT (a cada 2 s)
float lerTemperatura() {
  if (millis() - ultimaLeituraDHT >= INTERVALO_DHT) {
    ultimaLeituraDHT = millis();
    float t = dht.readTemperature();
    if (!isnan(t)) {
      ultimaTemperatura = t;
    }
  }
  return ultimaTemperatura;
}

// Leitura da luminosidade do sensor LDR
int lerLuminosidade() {
  int leituraLuz = lerAnalogicoMedio(pinoLDR);
  int valorLuz = map(leituraLuz, 120, 630, 255, 0);
  return constrain(valorLuz, 0, 255);
}

// Controle da iluminação (brilho) do LED RGB
void controlarIluminacaoNormal(int brilho) {
  brilho = constrain(brilho, 0, 255);
  analogWrite(pinoR, brilho);
  analogWrite(pinoG, brilho);
  analogWrite(pinoB, brilho);
}

// Torna LED RGB vermelho para o estado EMERGENCIA
void sinalizarEmergenciaLED() {
  analogWrite(pinoR, 255);
  analogWrite(pinoG, 0);
  analogWrite(pinoB, 0);
}

// Define o alvo do servo, ignorando mudanças pequenas (ruído)
void moverServo(int novoAngulo) {
  if (abs(novoAngulo - anguloAlvo) >= ZONA_MORTA_SERVO || novoAngulo == 0 || novoAngulo == 90) {
    anguloAlvo = novoAngulo;
  }
}

// Leva o servo até o alvo em passos pequenos, um passo por ciclo
void atualizarServo() {
  if (anguloAtual == anguloAlvo) return;
  if (anguloAtual < anguloAlvo) {
    anguloAtual = min(anguloAtual + PASSO_SERVO, anguloAlvo);
  } else {
    anguloAtual = max(anguloAtual - PASSO_SERVO, anguloAlvo);
  }
  escotilha.write(anguloAtual);
}

// Motor com tranco inicial quando sai do zero
void atualizarMotor(int pwm) {
  if (pwm > 0 && pwmAnterior == 0) {
    inicioPartida = millis();
  }
  pwmAnterior = pwm;

  if (pwm > 0 && millis() - inicioPartida < TEMPO_PARTIDA) {
    analogWrite(pinoMotorDC, PWM_PARTIDA);
  } else {
    analogWrite(pinoMotorDC, pwm);
  }
}

// Som de alerta com ritmo controlado sem bloqueio do fluxo do programa
void atualizarBuzzerNaoBloqueante(bool ativo) {
  if (!ativo) {
    if (!buzzerLimpo) {
      noTone(pinoBuzzer);
      buzzerLimpo = true;
      estadoBuzzer = false;
    }
    return;
  }
  buzzerLimpo = false;
  unsigned long agora = millis();
  if (agora - tempoAnteriorBuzzer >= 300) {
    tempoAnteriorBuzzer = agora;
    estadoBuzzer = !estadoBuzzer;
    if (estadoBuzzer) {
      tone(pinoBuzzer, 1000);
    } else {
      noTone(pinoBuzzer);
    }
  }
}

void atualizarLCD(float temp, int brilhoLuz, int angulo, int velocidade, int estado) {
  // Atualiza o LCD só a cada 300 ms
  static unsigned long ultimoLCD = 0;
  if (millis() - ultimoLCD < 300) return;
  ultimoLCD = millis();

  // Reinicializa a cada 10 s: se o LCD corromper, ele se recupera sozinho
  if (millis() - ultimoReinitLCD >= 10000) {
    lcd.begin(16, 2);
    ultimoReinitLCD = millis();
  }

  // Escreve conteúdo do estado EMERGENCIA no LCD
  lcd.setCursor(0, 0);
  if (estado == EMERGENCIA) {
    lcd.print("!ALERTA CRITICO!");
  } else {
    lcd.print("T:");
    lcd.print(temp, 1);
    lcd.print((char)223);
    lcd.print("C L:");
    lcd.print((brilhoLuz * 100L) / 255);
    lcd.print("%   ");
  }

  // Escreve conteúdo dos demais estados no LCD
  lcd.setCursor(0, 1);
  lcd.print("A:");
  lcd.print(angulo);
  lcd.print((char)223);
  lcd.print(" V:");
  lcd.print((velocidade * 100L) / PWM_MAX_MOTOR);
  lcd.print("%   ");
}

void setup() {
  
  Serial.begin(9600);
  
  // Configuração do Servo
  escotilha.write(0);
  escotilha.attach(pinoServo);

  // Configuração dos pinos (LED, Buzzer e Motor DC)
  pinMode(pinoR, OUTPUT);
  pinMode(pinoG, OUTPUT);
  pinMode(pinoB, OUTPUT);
  pinMode(pinoBuzzer, OUTPUT);
  pinMode(pinoMotorDC, OUTPUT);
  analogWrite(pinoMotorDC, 0);

  // Inicialização do LCD
  lcd.begin(16, 2);
  lcd.print("Iniciando...");
  dht.begin();
  delay(1500); // DHT precisa de 1s depois de ligado

  // Realiza primeira leitura de temperatura
  float t = dht.readTemperature();
  if (!isnan(t)) ultimaTemperatura = t;
  ultimaLeituraDHT = millis();
  lcd.begin(16, 2); // reinicia depois do tranco inicial do servo
  ultimoReinitLCD = millis();
}

void loop() {
  // Leitura dos sensores
  float temperatura = lerTemperatura();
  int brilhoLuz = lerLuminosidade();

  // 1. TRANSIÇÃO DE ESTADOS
  switch (estadoAtual) {
    case NORMAL:
      if (temperatura >= TEMP_CRITICA) estadoAtual = EMERGENCIA;
      else if (temperatura > TEMP_VENTILACAO) estadoAtual = VENTILACAO;
      break;

    case VENTILACAO:
      if (temperatura >= TEMP_CRITICA) estadoAtual = EMERGENCIA;
      else if (temperatura < TEMP_DESLIGAMENTO) estadoAtual = NORMAL;
      break;

    case EMERGENCIA:
      if (temperatura < TEMP_RECUPERACAO) {
        estadoAtual = (temperatura > TEMP_VENTILACAO) ? VENTILACAO : NORMAL;
      }
      break;
  }

  // 2. AÇÕES DO ESTADO ATUAL
  switch (estadoAtual) {
    case NORMAL:
      velocidadePWM = 0;
      moverServo(0);
      atualizarBuzzerNaoBloqueante(false);
      controlarIluminacaoNormal(brilhoLuz);
      break;

    case VENTILACAO: {
      // Mapeamento dos valores para os motores a partir da leitura dos sensores
      int tempInt = (int)(temperatura * 10);
      int pwm = map(tempInt, (int)(TEMP_VENTILACAO * 10), (int)(TEMP_CRITICA * 10), PWM_MIN_MOTOR, PWM_MAX_MOTOR);
      int ang = map(tempInt, (int)(TEMP_VENTILACAO * 10), (int)(TEMP_CRITICA * 10), 15, 90);

      velocidadePWM = constrain(pwm, PWM_MIN_MOTOR, PWM_MAX_MOTOR);
      
      moverServo(constrain(ang, 15, 90));
      atualizarBuzzerNaoBloqueante(false);
      controlarIluminacaoNormal(brilhoLuz);
      break;
    }

    case EMERGENCIA:
      // Motores com valores máximos em estado EMERGENCIA
      velocidadePWM = PWM_MAX_MOTOR;
      moverServo(90);
      atualizarBuzzerNaoBloqueante(true);
      sinalizarEmergenciaLED();
      break;
  }

  atualizarMotor(velocidadePWM);
  atualizarServo();
  atualizarLCD(temperatura, brilhoLuz, anguloAtual, velocidadePWM, estadoAtual);

  delay(40); // ciclo curto para a rampa do servo não ficar lenta
}
