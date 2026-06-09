/* =====================================================================
   OrbitalFire - Braco Robotico de Coleta de Amostras (Docking & Retrieval)
   PBML - Project-Based Maker Lab | FIAP Global Solution 2026 - Industria Espacial

   Hardware:
     - Arduino Uno
     - 2x servomotor 9g (SG90)  -> articulacoes do braco
     - 1x LED de status (com resistor 220 ohm)
     - Alimentacao: fonte de bancada 5V/6V (simulador)

   Controle: via Monitor Serial (9600 baud). Comandos de 1 letra:
     U -> Up    : eleva o braco
     D -> Down  : abaixa o braco
     O -> Open  : abre a garra
     C -> Close : fecha a garra (captura a amostra)
     H -> Home  : retorna a posicao inicial
     S -> Status: imprime os angulos atuais

   LED de status:
     - aceso        : garra fechada (segurando amostra)
     - pisca rapido : durante um movimento
     - apagado      : ocioso / garra aberta
   ===================================================================== */

#include <Servo.h>

// -------------------- Pinagem --------------------
const uint8_t PINO_SERVO_BRACO = 9;   // articulacao de elevacao
const uint8_t PINO_SERVO_GARRA = 10;  // abre/fecha a garra
const uint8_t PINO_LED_STATUS  = 7;   // LED de status (+ resistor 220R)

// -------------------- Angulos de referencia --------------------
const int BRACO_BAIXO  = 30;
const int BRACO_ALTO   = 120;
const int BRACO_HOME   = 75;

const int GARRA_ABERTA  = 90;
const int GARRA_FECHADA = 20;

// -------------------- Estado --------------------
Servo servoBraco;
Servo servoGarra;
int anguloBraco = BRACO_HOME;
int anguloGarra = GARRA_ABERTA;
bool segurandoAmostra = false;

// -------------------- Auxiliares --------------------

// Movimento suave: desloca o servo grau a grau, piscando o LED (atividade).
void moverSuave(Servo &servo, int &atual, int destino) {
  int passo = (destino > atual) ? 1 : -1;
  while (atual != destino) {
    atual += passo;
    servo.write(atual);
    if (atual % 10 == 0) {                 // pisca a cada 10 graus
      digitalWrite(PINO_LED_STATUS, !digitalRead(PINO_LED_STATUS));
    }
    delay(15);
  }
  // Ao terminar, o LED reflete o estado (aceso se segurando amostra)
  digitalWrite(PINO_LED_STATUS, segurandoAmostra ? HIGH : LOW);
}

void imprimirStatus() {
  Serial.print(F("[STATUS] braco="));
  Serial.print(anguloBraco);
  Serial.print(F("  garra="));
  Serial.print(anguloGarra);
  Serial.print(F("  amostra="));
  Serial.println(segurandoAmostra ? F("CAPTURADA") : F("livre"));
}

void ajuda() {
  Serial.println(F("=== OrbitalFire | Braco de Coleta de Amostras ==="));
  Serial.println(F("Comandos: U=subir  D=descer  O=abrir  C=fechar  H=home  S=status"));
}

// -------------------- Setup --------------------
void setup() {
  Serial.begin(9600);
  pinMode(PINO_LED_STATUS, OUTPUT);
  digitalWrite(PINO_LED_STATUS, LOW);

  servoBraco.attach(PINO_SERVO_BRACO);
  servoGarra.attach(PINO_SERVO_GARRA);
  servoBraco.write(anguloBraco);
  servoGarra.write(anguloGarra);

  ajuda();
  imprimirStatus();
}

// -------------------- Loop --------------------
void loop() {
  if (!Serial.available()) return;

  char cmd = Serial.read();
  if (cmd == '\n' || cmd == '\r' || cmd == ' ') return;  // ignora separadores
  cmd = toupper(cmd);

  switch (cmd) {
    case 'U':
      Serial.println(F("> Elevando o braco..."));
      moverSuave(servoBraco, anguloBraco, BRACO_ALTO);
      break;
    case 'D':
      Serial.println(F("> Abaixando o braco..."));
      moverSuave(servoBraco, anguloBraco, BRACO_BAIXO);
      break;
    case 'O':
      Serial.println(F("> Abrindo a garra..."));
      segurandoAmostra = false;
      moverSuave(servoGarra, anguloGarra, GARRA_ABERTA);
      break;
    case 'C':
      Serial.println(F("> Fechando a garra (capturando amostra)..."));
      moverSuave(servoGarra, anguloGarra, GARRA_FECHADA);
      segurandoAmostra = true;
      digitalWrite(PINO_LED_STATUS, HIGH);   // LED aceso = amostra capturada
      break;
    case 'H':
      Serial.println(F("> Retornando para HOME..."));
      moverSuave(servoBraco, anguloBraco, BRACO_HOME);
      segurandoAmostra = false;
      moverSuave(servoGarra, anguloGarra, GARRA_ABERTA);
      break;
    case 'S':
      imprimirStatus();
      return;
    default:
      Serial.print(F("Comando invalido: "));
      Serial.println(cmd);
      ajuda();
      return;
  }
  imprimirStatus();
}
