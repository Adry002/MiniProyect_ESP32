#include <Arduino.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include "fms.h"

// Definición única de estructura de flags FMS
FMSFlagsState fmsFlagsState;
int lastLineSide = 1; // 1=derecha, -1=izquierda
// FMS Estado
enum FMSState {
    FMS_MANUAL,
    FMS_LINE,
    FMS_GYRO,
};

FMSState currentFMSState = FMS_MANUAL;
int dir = 4; // 4 significa stop

// ----------------- CALLBACKS -----------------
typedef void (*FMSCallback)(FMSFlagsState*);
//--Funciones dedicadas a los motores;

void leftMotor(int speed) {
    speed = constrain(speed, -255, 255);

    // Esta versión fuerza la dirección física correcta
    if (speed > 0) {
        // +PWM = adelante físico
        digitalWrite(IN1_LEFT, HIGH); // invertir el sentido en software
        digitalWrite(IN2_LEFT, LOW);
    } else if (speed < 0) {
        // -PWM = atrás físico
        digitalWrite(IN1_LEFT, LOW);
        digitalWrite(IN2_LEFT, HIGH);
        speed = -speed;
    } else {
        // PWM = 0 → parar motor correctamente
        digitalWrite(IN1_LEFT, LOW);
        digitalWrite(IN2_LEFT, LOW);
    }

    analogWrite(ENA_LEFT, speed);
}



void rightMotor(int speed) {
    speed = constrain(speed, -255, 255);

    if (speed > 0) {
        digitalWrite(IN1_RIGHT, HIGH);
        digitalWrite(IN2_RIGHT, LOW);
    } else if (speed < 0) {
        digitalWrite(IN1_RIGHT, LOW);
        digitalWrite(IN2_RIGHT, HIGH);
        speed = -speed;
    } else {
        digitalWrite(IN1_RIGHT, LOW);
        digitalWrite(IN2_RIGHT, LOW);
    }

    analogWrite(ENB_RIGHT, speed);
}

void stopMotors() {
    leftMotor(0);
    rightMotor(0);
}

void move(int pwmLeft, int pwmRight) {
    leftMotor(pwmLeft);
    rightMotor(pwmRight);
}


// --------------------- Función readLineError ---------------------
int readLineError(bool &lineLost) {
    int weights[8] = {-7, -5, -3, -1, 1, 3, 5, 7};
    int sum = 0;
    int count = 0;

    for (int i = 0; i < 8; i++) {
        if (infSensor[i]) { // true = negro
            sum += weights[i];
            count++;
        }
    }

    if (count == 0) {
        lineLost = true; // línea perdida
        return 0;
    }

    lineLost = false;

    // Guardar el último lado visto
    if (sum > 0) lastLineSide = 1;   // línea estaba a la derecha
    else if (sum < 0) lastLineSide = -1; // línea estaba a la izquierda

    return sum / count;
}

// --------------------- Función pidLINE ---------------------
void pidLINE() {
    static int lastError = 0;
    static float integral = 0;
    bool lineLost = false;

    // Obtener error y detectar si se perdió la línea
    int error = readLineError(lineLost);

    // === RECUPERACIÓN: girar sobre sí mismo si se pierde la línea ===
    if (lineLost) {
        int spinSpeed = 100; // velocidad de rotación
        if (lastLineSide > 0) {
            // Línea estaba a la derecha → girar a la derecha
            move(spinSpeed, -spinSpeed);
        } else {
            // Línea estaba a la izquierda → girar a la izquierda
            move(-spinSpeed, spinSpeed);
        }
        return; // esperar hasta recuperar la línea
    }

    // === PID normal ===
    int baseSpeed = 80; // velocidad base del robot

    float Kp = 18.0;
    float Ki = 1.0;
    float Kd = 7.0;

    // Anti-windup
    integral += error;
    integral = constrain(integral, -50, 50);

    int derivative = error - lastError;
    lastError = error;

    float correction = (Kp * error) + (Ki * integral) + (Kd * derivative);

    // Limitar corrección para línea gorda
    correction = constrain(correction, -80, 80);

    int pwmLeft  = baseSpeed - correction;
    int pwmRight = baseSpeed + correction;

    // Permitir valores negativos para que el motor maneje dirección
    pwmLeft  = constrain(pwmLeft, -255, 255);
    pwmRight = constrain(pwmRight, -255, 255);

    move(pwmLeft, pwmRight);
}


// Callback para modo manual
void manualMode(FMSFlagsState* flags) {
    if (flags->isManual) {
        flags->isActive = false;
    }

 
    switch (dir) {
        case 0: // adelante
            move(-200,-200);
            break;

        case 1: // atrás
           move(200,200);
            break;

        case 2: // derecha
           move(200,70);
            
            break;

        case 3: // izquierda
           move(70,200);
            break;

        case 4: // stop
           move(0,0);
            break;
    }
}

// Callback para modo línea
void lineMode(FMSFlagsState* flags) {
    if (flags->isLine) {
        flags->isActive = false;
    }
    pidLINE();
}
/*void gyroMode(FMSFlagsState* flags) {
    if (!flags->isGyro) return;

    // Normalizar giros
    float forward = 0;
    float turn = 0;

    // Adelante / atrás
    if (abs(gyroY) > GYRO_THRESHOLD) forward = gyroY;
    // Izquierda / derecha
    if (abs(gyroX) > GYRO_THRESHOLD) turn = gyroX;

    // Sensibilidad: reducir turn para giros más suaves si quieres
    float turnFactor = 0.3; // 0..1, ajustar según tu preferencia
    turn *= turnFactor;

    // Convertir a PWM
    int pwmForward = map(constrain(forward, -90, 90), -90, 90, -255, 255);
    int pwmTurn    = map(constrain(turn, -90, 90), -90, 90, -255, 255);

    // Arcade drive
    int pwmLeft  = pwmForward + pwmTurn;
    int pwmRight = pwmForward - pwmTurn;

    // Limitar PWM
    pwmLeft  = constrain(pwmLeft, -255, 255);
    pwmRight = constrain(pwmRight, -255, 255);

    // Mover motores
    move(pwmLeft, pwmRight);

    // Debug
    Serial.print("PWM Left: ");
    Serial.print(pwmLeft);
    Serial.print(" PWM Right: ");
    Serial.println(pwmRight);
}
*/
void gyroMode(FMSFlagsState* flags) {
    if (!flags->isGyro) return;

    float forward = 0;
    float turn = 0;

    // Adelante / atrás
    if (abs(gyroY) > GYRO_THRESHOLD) {
        forward = gyroY;
    }

    // Izquierda / derecha
    if (abs(gyroX) > GYRO_THRESHOLD) {
        turn = gyroX;
    }

    // Convertir a PWM
    int pwmForward = map(constrain(forward, -90, 90), -90, 90, -200, 200);
    int pwmTurn    = map(constrain(turn,    -90, 90), -90, 90, -180, 180);

    int pwmLeft;
    int pwmRight;

    // ===============================
    // GIRO SOBRE SÍ MISMO
    // ===============================
    if (abs(pwmForward) < 20 && abs(pwmTurn) > 0) {
        // Sin avanzar → girar en el sitio
        pwmLeft  =  pwmTurn;
        pwmRight = -pwmTurn;
    }
    else {
        // Modo normal (avanzar + girar)
        pwmLeft  = pwmForward + pwmTurn;
        pwmRight = pwmForward - pwmTurn;
    }

    // Limitar PWM
    pwmLeft  = constrain(pwmLeft,  -255, 255);
    pwmRight = constrain(pwmRight, -255, 255);

    move(pwmLeft, pwmRight);

    // Debug
    Serial.print("L: ");
    Serial.print(pwmLeft);
    Serial.print(" R: ");
    Serial.println(pwmRight);
}



// Tabla de callbacks
FMSCallback fmsCallbacks[] = {
    manualMode, // FMS_MANUAL
    lineMode,   // FMS_LINE
    gyroMode    // FMS_GYRO
};




void initMotors() {
    // Configurar pines de los motores
    pinMode(IN1_LEFT, OUTPUT);
    pinMode(IN2_LEFT, OUTPUT);
    pinMode(ENA_LEFT, OUTPUT);

    pinMode(IN1_RIGHT, OUTPUT);
    pinMode(IN2_RIGHT, OUTPUT);
    pinMode(ENB_RIGHT, OUTPUT);

    // Inicializar motores detenidos
    stopMotors();
}   
// ----------------- Inicialización -----------------
void initFMS(FMSFlagsState* flags) {
    flags->isActive = true;
    flags->isLine = false;
    flags->isManual = true; //El FMS se incia en modo manual siempre
    flags->isGyro = false;
    flags->isConecting = true;
    currentFMSState = FMS_MANUAL;
}



// ----------------- Actualización del FMS -----------------
void updateFMS(FMSFlagsState* flags) {
    // Cambiar estado según los flags
    
    //move(100,100,100);
    if (flags->isManual) {
        currentFMSState = FMS_MANUAL;
        //initFMS(flags);
    } else if (flags->isLine) {
        currentFMSState = FMS_LINE;
        //initFMS(flags);
    } else if (flags->isGyro) {
        currentFMSState = FMS_GYRO;
        //initFMS(flags);
    }

    // Ejecutar callback en funcion del estado
    fmsCallbacks[currentFMSState](flags);

}
