// ================== PINOS ==================

// MOTORES
uint8_t motorD1 = 5;
uint8_t motorD2 = 6;
uint8_t motorE1 = 9;
uint8_t motorE2 = 10;

// SENSORES DE LINHA
uint8_t sensorD = 2;
uint8_t sensorM = 7;
uint8_t sensorE = 8;

// ULTRASSÔNICOS
uint8_t trigF = 3;
uint8_t echoF = 4;

uint8_t trigD = 11;
uint8_t echoD = 12;

uint8_t trigE = 13;
uint8_t echoE = A0; // usando analógico como digital

// ================== CONTROLE TEMPO ==================
unsigned long tempoFim = 0;
bool emAcao = false;

// ================== SETUP ==================
void setup() {
  Serial.begin(9600);

  pinMode(sensorD, INPUT);
  pinMode(sensorM, INPUT);
  pinMode(sensorE, INPUT);

  pinMode(motorD1, OUTPUT);
  pinMode(motorD2, OUTPUT);
  pinMode(motorE1, OUTPUT);
  pinMode(motorE2, OUTPUT);

  pinMode(trigF, OUTPUT);
  pinMode(echoF, INPUT);

  pinMode(trigD, OUTPUT);
  pinMode(echoD, INPUT);

  pinMode(trigE, OUTPUT);
  pinMode(echoE, INPUT);
}

// ================== ULTRASSÔNICO ==================
long medirDistancia(int trig, int echo) {
  digitalWrite(trig, LOW);
  delayMicroseconds(2);

  digitalWrite(trig, HIGH);
  delayMicroseconds(10);
  digitalWrite(trig, LOW);

  long duracao = pulseIn(echo, HIGH, 30000);

  long distancia = duracao * 0.034 / 2;

  if (distancia == 0) distancia = 999;

  return distancia;
}

// ================== MOVIMENTO ==================
void frente(int vel) {
  analogWrite(motorD1, vel);
  analogWrite(motorD2, 0);
  analogWrite(motorE1, vel);
  analogWrite(motorE2, 0);
}

void direita(int D, int E) {
  analogWrite(motorD1, 0);
  analogWrite(motorD2, D);
  analogWrite(motorE1, E);
  analogWrite(motorE2, 0);
}

void esquerda(int D, int E) {
  analogWrite(motorD1, D);
  analogWrite(motorD2, 0);
  analogWrite(motorE1, 0);
  analogWrite(motorE2, E);
}

void parar() {
  analogWrite(motorD1, 0);
  analogWrite(motorD2, 0);
  analogWrite(motorE1, 0);
  analogWrite(motorE2, 0);
}

// ================== LOOP ==================
void loop() {

  unsigned long agora = millis();

  // ⏳ Se estiver executando ação, espera terminar
  if (emAcao) {
    if (agora >= tempoFim) {
      emAcao = false;
    } else {
      return;
    }
  }

  // ===== LEITURA =====
  int dir = digitalRead(sensorD);
  int meio = digitalRead(sensorM);
  int esq = digitalRead(sensorE);

  long distF = medirDistancia(trigF, echoF);
  long distD = medirDistancia(trigD, echoD);
  long distE = medirDistancia(trigE, echoE);

  // ===== DEBUG =====
  Serial.print("Linha D:");
  Serial.print(dir);
  Serial.print(" M:");
  Serial.print(meio);
  Serial.print(" E:");
  Serial.print(esq);

  Serial.print(" | F:");
  Serial.print(distF);
  Serial.print(" D:");
  Serial.print(distD);
  Serial.print(" E:");
  Serial.println(distE);

  // ================== DESVIO ==================

  if (distF < 15 && distE < 15 && distD < 15) {
    parar();
    tempoFim = agora + 500;
    emAcao = true;
  }

  else if (distF < 15 && distE < 15) {
    direita(50,100);
    tempoFim = agora + 400;
    emAcao = true;
  }

  else if (distF < 15 && distD < 15) {
    esquerda(100,50);
    tempoFim = agora + 400;
    emAcao = true;
  }

  else if (distF < 15) {
    if (distE > distD) {
      esquerda(100,50);
    } else {
      direita(50,100);
    }
    tempoFim = agora + 300;
    emAcao = true;
  }

  else if (distE < 15) {
    direita(50,100);
    tempoFim = agora + 200;
    emAcao = true;
  }

  else if (distD < 15) {
    esquerda(100,50);
    tempoFim = agora + 200;
    emAcao = true;
  }

  // ================== SEGUE LINHA ==================
  else {
    // padrão comum:
    // 0 = preto | 1 = branco

    if (dir == 1 && esq == 1) {
      frente(100);
    }
    else if (dir == 0 && esq == 1) {
      direita(50,100);
    }
    else if (dir == 1 && esq == 0) {
      esquerda(100,50);
    }
    else {
      parar();
    }
  }
}