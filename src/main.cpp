#include <Arduino.h>
#include <AccelStepper.h>

// ========== КОНФИГУРАЦИЯ ==========

// Пины для шагового двигателя 28BYJ-48 с ULN2003
#define IN1 9
#define IN2 10
#define IN3 11
#define IN4 12

// Кнопка - подключите между GP14 и GND (рядом на гребенке)
#define BUTTON_PIN 14  // GP14 (физический пин 19) - рядом с GND (пин 18)

// Скорости вращения (градусов в секунду)
#define SPEED_SLOW_DEG 2.0   // Медленная скорость: 2°/сек
#define SPEED_FAST_DEG 4.0   // Быстрая скорость: 4°/сек

// ========== КОД ==========

// Режимы работы
enum Mode {
  CW_SLOW,    // По часовой, медленно
  CW_FAST,    // По часовой, быстро
  CCW_SLOW,   // Против часовой, медленно
  CCW_FAST    // Против часовой, быстро
};

// Прототипы функций
void switchMode();
void printMode();
void updateMotorSpeed();

Mode currentMode = CW_SLOW;
bool lastButtonState = HIGH;
unsigned long lastDebounceTime = 0;
const unsigned long debounceDelay = 50;

// Параметры двигателя 28BYJ-48
// В полушаговом режиме: 4096 шагов на оборот (2048 * 2)
const float STEPS_PER_REVOLUTION = 4096.0;
const float STEPS_PER_DEGREE = STEPS_PER_REVOLUTION / 360.0; // ~11.38 шагов/градус

// Скорости вращения (шагов в секунду)
const float SPEED_SLOW = STEPS_PER_DEGREE * SPEED_SLOW_DEG;
const float SPEED_FAST = STEPS_PER_DEGREE * SPEED_FAST_DEG;

// Создаём объект шагового двигателя (тип: полушаговый режим для 28BYJ-48)
// AccelStepper::HALF4WIRE = полушаговый режим, 4 провода
AccelStepper stepper(AccelStepper::HALF4WIRE, IN1, IN3, IN2, IN4);

void setup() {
  // Настраиваем кнопку с внутренней подтяжкой к питанию
  pinMode(BUTTON_PIN, INPUT_PULLUP);

  Serial.begin(115200);
  delay(1000);
  Serial.println("========================================");
  Serial.println("    Поворотный стол для 3D сканирования");
  Serial.println("========================================");
  Serial.print("Кнопка на пине GP");
  Serial.println(BUTTON_PIN);
  Serial.println("Подключите кнопку между GP14 и GND");

  // ОТЛАДКА: проверяем начальное состояние кнопки
  delay(500);
  bool initialState = digitalRead(BUTTON_PIN);
  Serial.print("Текущее состояние кнопки: ");
  Serial.println(initialState ? "HIGH (не нажата)" : "LOW (нажата)");
  Serial.println("Попробуйте нажать кнопку...");
  Serial.println();

  // Настраиваем двигатель
  stepper.setMaxSpeed(1000.0);      // Максимальная скорость (шагов/сек)
  stepper.setAcceleration(500.0);   // Ускорение (шагов/сек²)

  // Устанавливаем начальную скорость и запускаем
  updateMotorSpeed();
  printMode();
}

void loop() {
  // Обработка кнопки с антидребезгом
  bool buttonReading = digitalRead(BUTTON_PIN);

  if (buttonReading != lastButtonState) {
    lastDebounceTime = millis();

    // ОТЛАДКА: показываем изменение состояния кнопки
    Serial.print("Кнопка: ");
    Serial.print(buttonReading ? "HIGH (отпущена)" : "LOW (НАЖАТА)");
    Serial.print(" | Пин GP");
    Serial.println(BUTTON_PIN);
  }

  if ((millis() - lastDebounceTime) > debounceDelay) {
    if (buttonReading == LOW && lastButtonState == HIGH) {
      // Кнопка нажата - переключаем режим
      Serial.println("\n>>> ПЕРЕКЛЮЧЕНИЕ РЕЖИМА <<<\n");
      switchMode();
    }
  }

  lastButtonState = buttonReading;

  // Постоянно вращаем двигатель
  stepper.runSpeed();
}

void switchMode() {
  // Переключаем режим циклически
  currentMode = (Mode)((currentMode + 1) % 4);

  // Обновляем скорость и направление
  updateMotorSpeed();
  printMode();
}

void updateMotorSpeed() {
  bool clockwise = (currentMode == CW_SLOW || currentMode == CW_FAST);
  bool slow = (currentMode == CW_SLOW || currentMode == CCW_SLOW);

  float speed = slow ? SPEED_SLOW : SPEED_FAST;

  // Отрицательная скорость = против часовой стрелки
  if (!clockwise) {
    speed = -speed;
  }

  stepper.setSpeed(speed);
}

void printMode() {
  Serial.println("----------------------------------------");
  Serial.print("Режим: ");
  switch(currentMode) {
    case CW_SLOW:
      Serial.print("⟳ По часовой, ");
      Serial.print(SPEED_SLOW_DEG, 1);
      Serial.println("°/сек");
      break;
    case CW_FAST:
      Serial.print("⟳ По часовой, ");
      Serial.print(SPEED_FAST_DEG, 1);
      Serial.println("°/сек");
      break;
    case CCW_SLOW:
      Serial.print("⟲ Против часовой, ");
      Serial.print(SPEED_SLOW_DEG, 1);
      Serial.println("°/сек");
      break;
    case CCW_FAST:
      Serial.print("⟲ Против часовой, ");
      Serial.print(SPEED_FAST_DEG, 1);
      Serial.println("°/сек");
      break;
  }
  Serial.println("----------------------------------------");
}