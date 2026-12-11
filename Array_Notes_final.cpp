#include <iostream>
#include <cmath>
#include <iomanip>
#include <string>

// ===== БЛОК КАЛИБРОВКИ =====

// Калибровочная нота
const int CALIBRATION_MIDI = 53;

// Длина струны при калибровочной ноте, мм
const float CALIBRATION_LENGTH_MM = 826.0;

// Длина струны в начальном положении HOME, мм
const float HOME_LENGTH_MM = 826.0;

// ===== ЭКСПЕРИМЕНТАЛЬНАЯ КАЛИБРОВКА МЕХАНИКИ =====

// По измерению коллеги:
// 800 импульсов STEP соответствуют 205 мм
const float CALIBRATION_PULSES = 800.0;
const float CALIBRATION_DISTANCE_MM = 205.0;

// Импульсов на миллиметр
const float PULSES_PER_MM =
    CALIBRATION_PULSES / CALIBRATION_DISTANCE_MM;

// Максимальный проверенный ход от HOME, мм
const float MAX_TRAVEL_MM = 826.0;


// ===== ПЕРЕВОД MIDI В ЧАСТОТУ =====

float midiToFrequency(int midiNote) {
    return 440.0 * pow(2.0, (midiNote - 69) / 12.0);
}


// ===== ПЕРЕВОД ЧАСТОТЫ В ДЛИНУ СТРУНЫ =====

float frequencyToLength(float frequencyHz) {

    float calibrationFreq =
        midiToFrequency(CALIBRATION_MIDI);

    return CALIBRATION_LENGTH_MM *
           (calibrationFreq / frequencyHz);
}


// ===== ПЕРЕВОД ДЛИНЫ В КООРДИНАТУ =====

long lengthToSteps(float targetLengthMM) {

    float distanceMM =
        HOME_LENGTH_MM - targetLengthMM;

    return lround(distanceMM * PULSES_PER_MM);
}


// ===== НАЗВАНИЕ НОТЫ =====

std::string getNoteName(int midiNote) {

    const std::string noteNames[] = {
        "C", "C#", "D", "D#", "E", "F",
        "F#", "G", "G#", "A", "A#", "B"
    };

    int octave = (midiNote / 12) - 1;
    int noteIndex = midiNote % 12;

    return noteNames[noteIndex] + std::to_string(octave);
}


// ===== ГЛАВНАЯ ПРОГРАММА =====

int main() {

    std::cout << "CALIBRATION" << std::endl;
    std::cout << "Home length: " << HOME_LENGTH_MM << " mm" << std::endl;
    std::cout << "Pulses per mm: " << PULSES_PER_MM << std::endl;
    std::cout << "Maximum travel: " << MAX_TRAVEL_MM << " mm\n" << std::endl;

    std::cout << std::setw(12) << "Note"
              << std::setw(15) << "Frequency"
              << std::setw(15) << "Length"
              << std::setw(15) << "Distance"
              << std::setw(15) << "Pulses"
              << std::setw(18) << "Status"
              << std::endl;
    std::cout << std::string(90, '-') << std::endl;

    // РАСШИРЕННЫЙ ДИАПАЗОН: проверяем ноты от MIDI 40 до MIDI 100
    for (int midi = 40; midi <= 100; midi++) {

        float frequency = midiToFrequency(midi);
        float length = frequencyToLength(frequency);
        float distance = HOME_LENGTH_MM - length;
        long steps = lengthToSteps(length);

        // Проверяем, влезает ли нота в физический ход каретки
        bool inRange = (distance >= 0 && distance <= MAX_TRAVEL_MM);

        // Если нота не влезает в диапазон, мы ее ПРОПУСКАЕМ и не выводим в консоль,
        // чтобы не засорять таблицу
        if (!inRange) {
            continue; 
        }

        std::cout << std::setw(12) << getNoteName(midi)
                  << std::setw(15) << std::fixed << std::setprecision(1) << frequency
                  << std::setw(15) << length
                  << std::setw(15) << distance
                  << std::setw(15) << steps
                  << std::setw(18) << "OK" // Тут всегда будет OK, так как остальные мы отсеяли
                  << std::endl;
    }

    return 0;
}