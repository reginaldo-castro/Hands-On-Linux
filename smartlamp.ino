// Defina os pinos de LED e LDR
// Defina uma variável com valor máximo do LDR (4000)
// Defina uma variável para guardar o valor atual do LED (10)
int ledPin = 2;
int ledValue = 0;

int ldrPin = 34;
// Faça testes no sensor ldr para encontrar o valor maximo e atribua a variável ldrMax
int ldrMax = 3500;
int thesholdValue = 50;

unsigned long previousMillis = 0;
const unsigned long interval = 2000; // Intervalo de leitura do LDR em milissegundos

void setup() {

    Serial.begin(9600);
    
    pinMode(ledPin, OUTPUT);
    pinMode(ldrPin, INPUT);
    
    Serial.printf("SmartLamp Initialized.\n");

}

// Função loop será executada infinitamente pelo ESP32
void loop() {
    //Obtenha os comandos enviados pela serial 
    //e processe-os com a função processCommand
    if (Serial.available() > 0) {

        String cmd = Serial.readStringUntil('\n');

        cmd.trim(); // Remove espaços em branco

        processCommand(cmd);
    }

    unsigned long currentMillis = millis();

    if (currentMillis - previousMillis >= interval) {
        
        previousMillis = currentMillis;

        int ldr = ldrGetValue();
        
        Serial.println("RES GET_LDR: %d\n", ldr);
    }
}


void processCommand(String command) {
    // compare o comando com os comandos possíveis e execute a ação correspondente
    if (command.startsWith("SET_LED")) {
        int value = command.substring(8).toInt();
        ledValue = constrain(value, 0, 210); // Limite o valor do LED entre 0 e 255
        
        ledUpdate();

        Serial.println("RES SET_LED: OK\n");
    }

    else if (command.startsWith("GET_LDR")) {
        
        int ldr = ldrGetValue();

        Serial.println("RES GET_LDR: %d\n", ldr);
    }

    else if (command.startsWith("SET_THRESHOLD")) {
        
        int value = command.substring(14).toInt();
        
        thesholdValue = constrain(value, 0, 100); // Limite o valor do threshold entre 0 e 100
        
        Serial.println("RES SET_THRESHOLD: OK\n");
    }
    else {
        Serial.println("RES ERROR: Unknown command\n");
    }
}

// Função para atualizar o valor do LED
void ledUpdate() {
    // Valor deve convertar o valor recebido pelo comando SET_LED para 0 e 255
    // Normalize o valor do LED antes de enviar para a porta correspondente
    int pwmValue = map(ledValue, 0, 100, 0, 255);
    analogWrite(ledPin, pwmValue);

}

// Função para ler o valor do LDR
int ldrGetValue() {
    // Leia o sensor LDR e retorne o valor normalizado entre 0 e 100
    // faça testes para encontrar o valor maximo do ldr (exemplo: aponte a lanterna do celular para o sensor)       
    // Atribua o valor para a variável ldrMax e utilize esse valor para a normalização

    int rawValue = analogRead(ldrPin);

    int normalized = map(rawValue, 0, ldrMax, 0, 100);
    normalized = constrain(normalized, 0, 100); // Limite o valor entre 0 e 100
    return normalized;
}