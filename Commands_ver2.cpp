#include <ESP32Servo.h>
 
// Структура, описывающая музыкальное событие
struct NoteEvent {
  long targetSteps;
  unsigned long durationMs;
};
 
// Массив структур - мелодия
// Twinkle Twinkle Little Star (Широкий диапазон - Октава выше)
const NoteEvent melody[] = {
  // Twinkle, twinkle, little star (C C G G A A G)
  {2148, 400}, // C5
  {2148, 400}, // C5
  {2505, 400}, // G5
  {2505, 400}, // G5
  {2584, 400}, // A5
  {2584, 400}, // A5
  {2505, 800}, // G5 (половинная)

  // How I wonder what you are (F F E E D D C)
  {2418, 400}, // F5
  {2418, 400}, // F5
  {2370, 400}, // E5
  {2370, 400}, // E5
  {2265, 400}, // D5
  {2265, 400}, // D5
  {2148, 800}, // C5 (половинная)

  // Up above the world so high (G G F F E E D)
  {2505, 400}, // G5
  {2505, 400}, // G5
  {2418, 400}, // F5
  {2418, 400}, // F5
  {2370, 400}, // E5
  {2370, 400}, // E5
  {2265, 800}, // D5 (половинная)

  // Like a diamond in the sky (G G F F E E D)
  {2505, 400}, // G5
  {2505, 400}, // G5
  {2418, 400}, // F5
  {2418, 400}, // F5
  {2370, 400}, // E5
  {2370, 400}, // E5
  {2265, 800}, // D5 (половинная)

  // Twinkle, twinkle, little star (C C G G A A G)
  {2148, 400}, // C5
  {2148, 400}, // C5
  {2505, 400}, // G5
  {2505, 400}, // G5
  {2584, 400}, // A5
  {2584, 400}, // A5
  {2505, 800}, // G5 (половинная)

  // How I wonder what you are (F F E E D D C)
  {2418, 400}, // F5
  {2418, 400}, // F5
  {2370, 400}, // E5
  {2370, 400}, // E5
  {2265, 400}, // D5
  {2265, 400}, // D5
  {2148, 800}  // C5 (половинная)
};
 
// Размер массива
const int MELODY_SIZE = sizeof(melody)/sizeof(melody[0]);
 
// Распиновка для ESP32-C3 Super Mini
const int STEP_PIN   = 6; // STEP на A4988 white
const int DIR_PIN    = 4; // DIR на A4988 green
const int EN_PIN     = 5; // ENABLE на A4988 yellow
const int SERVO1_PIN = 2; // Первый сервопривод (пин 2 — прижим)
const int SERVO2_PIN = 3; // Второй сервопривод (пин 3 — щипок)
 
// Настройки скорости шагового двигателя
const int STEP_HIGH_US = 800;
const int STEP_LOW_US  = 800;
 
long currentPositionSteps = 0;
 
Servo servo1; // Сервопривод на пине 2
Servo servo2; // Сервопривод на пине 3
 
void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println("ESP32 STARTED");
  
  pinMode(STEP_PIN, OUTPUT);
  pinMode(DIR_PIN, OUTPUT);
  pinMode(EN_PIN, OUTPUT);
 
  // Включаем драйвер A4988
  digitalWrite(EN_PIN, LOW);
 
  // Подключаем сервоприводы
  servo1.attach(SERVO1_PIN);
  servo2.attach(SERVO2_PIN);
 
  // Ставим оба в начальное положение 0 градусов
  servo1.write(0);
  delay(1000);
  servo2.write(0);
  delay(1000);
}
 
void moveToPosition(long targetSteps) {
  long difference = targetSteps - currentPositionSteps;
  if (difference == 0) return;
 
  digitalWrite(DIR_PIN, difference > 0 ? HIGH : LOW);
  delayMicroseconds(5);
 
  long numberOfPulses = labs(difference);
  for (long i = 0; i < numberOfPulses; i++) {
    digitalWrite(STEP_PIN, HIGH);
    delayMicroseconds(STEP_HIGH_US);
    digitalWrite(STEP_PIN, LOW);
    delayMicroseconds(STEP_LOW_US);
    
    yield(); // Защита от перезагрузки ESP32
  }
 
  currentPositionSteps = targetSteps;
}
 
// Функция, проигрывающая одно музыкальное "событие"
void play_note(const NoteEvent &event, int angle) {
  servo2.write(angle);
  delay(event.durationMs);
  delay(1000);
}
 
void play_melody() {
  int i = 0;
 
  while (i < MELODY_SIZE) {
 
    // Запоминаем положение текущей ноты
    long currentNote = melody[i].targetSteps;
 
    // Перемещаем шаговый двигатель
    moveToPosition(currentNote);
 
    // Один раз прижимаем струну
    servo1.write(90);
    delay(1000);
 
    // Проверяем, есть ли следующие ноты
    // с таким же значением targetSteps
    while (i < MELODY_SIZE &&
           melody[i].targetSteps == currentNote) {
 
      int angle;
 
      if (i % 2 == 0) {
        angle = 90;
      }
      else {
        angle = 0;
      }
 
      // Выполняем отдельный щипок
      play_note(melody[i], angle);
 
      i++;
    }
 
    // Отпускаем струну после всех одинаковых нот
    servo1.write(0);
    delay(500);
  }
}
 
void loop (){
  play_melody();
 
  while (true){
    delay(1000);
  }
}