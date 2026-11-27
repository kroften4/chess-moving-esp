#include <Arduino.h>

// Creality 42-40: 1.8 градуса на полный шаг -> 200 полных шагов на оборот
const uint16_t FULL_STEPS_PER_REV = 200;
// Микростеппирование выставлено дип-переключателями MS1/MS2 на драйверах
const uint8_t MICROSTEPS = 16;
const uint32_t STEPS_PER_REV = FULL_STEPS_PER_REV * MICROSTEPS;

// Спокойная скорость: один оборот примерно за 3 секунды
const float SPEED_RPM = 20.0f;
const uint32_t STEP_HIGH_US = 5;
const uint32_t STEP_PERIOD_US = static_cast<uint32_t>(60000000.0f / (SPEED_RPM * STEPS_PER_REV));

// Если моторы крутят не в ту сторону — поменять эти два значения местами
const uint8_t DIR_FORWARD = HIGH;
const uint8_t DIR_BACKWARD = LOW;

// Минимальное время установки DIR относительно фронта STEP по datasheet
const uint32_t DIR_SETUP_US = 50;

struct Motor {
  uint8_t enPin;
  uint8_t stepPin;
  uint8_t dirPin;

  void begin() const {
    pinMode(enPin, OUTPUT);
    pinMode(stepPin, OUTPUT);
    pinMode(dirPin, OUTPUT);

    digitalWrite(stepPin, LOW);
    digitalWrite(dirPin, DIR_FORWARD);
    digitalWrite(enPin, LOW);  // у TMC2209 enable активный LOW
  }

  void setDirection(uint8_t direction) const {
    digitalWrite(dirPin, direction);
  }

  void setStepLevel(uint8_t level) const {
    digitalWrite(stepPin, level);
  }
};

// EN, STEP, DIR
Motor motors[] = {
  {5, 4, 2},     // первый драйвер
  {25, 26, 27},  // второй драйвер
};
const size_t MOTOR_COUNT = sizeof(motors) / sizeof(motors[0]);

void setStepLevelForAll(uint8_t level) {
  for (size_t i = 0; i < MOTOR_COUNT; ++i) {
    motors[i].setStepLevel(level);
  }
}

void rotateBothOneRevolution(uint8_t direction) {
  for (size_t i = 0; i < MOTOR_COUNT; ++i) {
    motors[i].setDirection(direction);
  }
  delayMicroseconds(DIR_SETUP_US);

  for (uint32_t step = 0; step < STEPS_PER_REV; ++step) {
    setStepLevelForAll(HIGH);
    delayMicroseconds(STEP_HIGH_US);
    setStepLevelForAll(LOW);
    delayMicroseconds(STEP_PERIOD_US - STEP_HIGH_US);
  }
}

void setup() {
  for (size_t i = 0; i < MOTOR_COUNT; ++i) {
    motors[i].begin();
  }
}

void loop() {
  rotateBothOneRevolution(DIR_FORWARD);
  rotateBothOneRevolution(DIR_BACKWARD);
}
