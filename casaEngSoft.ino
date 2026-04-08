#include <Servo.h>

// ---------- PINOS DO SENSOR ULTRASSÔNICO ----------
const int trigPin = 12; // Pino D6 no NodeMCU
const int echoPin = 13; // Pino D5 no NodeMCU
const int ledPin = 8; //Pino 8 no arduino
const int slumPin = A1;
Servo janela;

// ---------- CONSTANTES PARA CÁLCULO ----------
#define SOUND_VELOCITY 0.034

void setup() {
  // Inicia o Monitor Serial
  Serial.begin(115200);

  // Configuração dos pinos do sensor
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(ledPin, OUTPUT);
  pinMode(slumPin, INPUT);
  janela.attach(7);

}

void loop() {
  
    // ---------- LEITURA DO SENSOR ULTRASSÔNICO ----------
    long duration;
    float distanciaCM;
    float luminosidade;

    // Gera o pulso no pino trig 
    digitalWrite(trigPin, LOW);
    delayMicroseconds(2);
    digitalWrite(trigPin, HIGH);
    delayMicroseconds(10);
    digitalWrite(trigPin, LOW);

    // Lê o tempo de retorno do pulso no pino echo
    duration = pulseIn(echoPin, HIGH); 

    // Calcula a distância em centímetros
    distanciaCM = duration * SOUND_VELOCITY / 2;
    luminosidade =  analogRead(slumPin);

    // Verifica se a leitura é válida
    if (isnan(distanciaCM)) { 
      Serial.println("Falha na leitura do sensor!");
      return;
    }
    if (distanciaCM < 0) {
      distanciaCM = 0;
    }

    Serial.print("Distancia Medida: ");
    Serial.print(distanciaCM);
    Serial.println(" cm");
    Serial.print("Luminosodade: ");
    Serial.println(luminosidade);
    
    if(distanciaCM < 10){
      digitalWrite(ledPin, HIGH);
    }
    else{
      digitalWrite(ledPin, LOW);
    }

    if(luminosidade < 400){
      janela.write(90);
    }
    else{
      janela.write(20);
    }

}
