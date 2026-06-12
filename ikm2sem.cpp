// main.cpp
#include "Header.h"
#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <locale>

using namespace std;

// Функция для безопасного ввода целого числа с проверкой диапазона
int getInputWithValidation(const string& message, int lowerBound, int upperBound) {
    int result;
    while (true) {
        cout << message;
        string userInput;
        cin >> userInput;

        try {
            size_t processedChars;
            result = stoi(userInput, &processedChars);

            // Проверяем, что вся строка была обработана как число
            if (processedChars != userInput.length()) {
                throw invalid_argument("введено не число");
            }

            // Проверяем диапазон значений
            if (result < lowerBound || result > upperBound) {
                throw out_of_range("значение вне допустимых границ");
            }

            break;
        }
        catch (...) {
            cout << "Некорректный ввод! Пожалуйста, введите число от "
                << lowerBound << " до " << upperBound << ": ";
        }
    }
    return result;
}

// Чтение данных о контейнерах из одной строки
vector<int> parseStackData(int maxTypeValue) {
    vector<int> stackInfo;
    string inputLine;

    while (true) {
        getline(cin, inputLine);

        // Пропускаем пустые строки
        if (inputLine.empty()) {
            continue;
        }

        stringstream dataStream(inputLine);
        int containerCount;
        dataStream >> containerCount;

        // Валидация количества контейнеров
        if (containerCount < 0 || containerCount > 500) {
            cout << "Ошибка! Количество контейнеров должно быть от 0 до 500. Повторите ввод: ";
            continue;
        }

        stackInfo.push_back(containerCount);
        bool validInput = true;

        // Чтение типов товаров в контейнерах
        for (int i = 0; i < containerCount; ++i) {
            int productType;
            dataStream >> productType;

            // Проверка корректности типа товара
            if (productType < 1 || productType > maxTypeValue) {
                cout << "Ошибка! Тип товара должен быть от 1 до " << maxTypeValue
                    << ". Повторите ввод всей строки: ";
                stackInfo.clear();
                validInput = false;
                break;
            }
            stackInfo.push_back(productType);
        }

        // Если все данные считаны корректно, выходим из цикла
        if (validInput && stackInfo.size() == static_cast<size_t>(containerCount + 1)) {
            break;
        }
        else {
            stackInfo.clear();
        }
    }

    return stackInfo;
}

int main() {
    // Настройка локали для корректного отображения русских символов
    setlocale(LC_ALL, "Russian");

    cout << "Задача: организовать контейнеры так, чтобы в каждой стопке находились только товары одного вида." << endl;
    cout << endl;

    // Получаем количество видов товаров от пользователя
    int productTypes = getInputWithValidation(
        "Укажите количество видов товаров N (1..500): ", 1, 500);

    // Создаем объект системы хранения
    StorageSystem storage(productTypes);

    // Очищаем буфер ввода
    cin.ignore();

    // Загружаем данные о начальной конфигурации стопок
    for (int stackIndex = 0; stackIndex < productTypes; ++stackIndex) {
        cout << "Введите данные для стопки " << stackIndex + 1 << " (снизу вверх): ";
        vector<int> rawData = parseStackData(productTypes);

        if (rawData.size() > 1) {
            // Извлекаем только типы товаров, исключая счетчик
            vector<int> containers(rawData.begin() + 1, rawData.end());
            storage.initializeStack(stackIndex, containers);
        }
    }

    cout << endl << "Начинаем процесс сортировки..." << endl;

    // Выполняем алгоритм сортировки
    if (storage.performSorting()) {
        cout << endl << "Последовательность операций перемещения (откуда -> куда):" << endl;
        storage.displayMoves();
        cout << "Сортировка успешно завершена!" << endl;
    }
    else {
        cout << endl << "Решение задачи невозможно при заданных условиях." << endl;
        cout << 0 << endl;
    }

    cout << endl << "Для выхода нажмите Enter...";
    cin.ignore();
    cin.get();

    return 0;
}