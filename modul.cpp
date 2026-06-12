// StorageSystem.cpp
#include "Header.h"
#include <iostream>

// Конструктор системы хранения
StorageSystem::StorageSystem(int typeCount) {
    totalTypes = typeCount;
    storageStacks.resize(totalTypes);
}

// Деструктор
StorageSystem::~StorageSystem() {}

// Инициализация стопки контейнерами
void StorageSystem::initializeStack(int position, const vector<int>& items) {
    for (size_t i = 0; i < items.size(); i++) {
        storageStacks[position].push(items[i]);
    }
}

// Проверка достижения целевого состояния
bool StorageSystem::checkCompletion() {
    for (int i = 0; i < totalTypes; i++) {
        stack<int> tempStack = storageStacks[i];

        while (!tempStack.empty()) {
            // Каждый элемент должен соответствовать номеру стопки (+1)
            if (tempStack.top() != i + 1) {
                return false;
            }
            tempStack.pop();
        }
    }
    return true;
}

// Основной алгоритм сортировки
bool StorageSystem::performSorting() {
    moveHistory.clear();

    // Ограничиваем количество шагов для предотвращения бесконечного цикла
    for (int iteration = 0; iteration < 100000 && !checkCompletion(); iteration++) {
        bool operationPerformed = false;

        // Фаза 1: Прямое размещение правильных элементов
        for (int targetStack = 0; targetStack < totalTypes; targetStack++) {
            int requiredItem = targetStack + 1;

            // Ищем нужный элемент на вершине других стопок
            for (int sourceStack = 0; sourceStack < totalTypes; sourceStack++) {
                if (sourceStack == targetStack) continue;

                if (!storageStacks[sourceStack].empty() &&
                    storageStacks[sourceStack].top() == requiredItem) {

                    // Перемещаем элемент в целевую стопку
                    storageStacks[sourceStack].pop();
                    storageStacks[targetStack].push(requiredItem);
                    moveHistory.push_back({ sourceStack + 1, targetStack + 1 });
                    operationPerformed = true;
                    break;
                }
            }

            if (operationPerformed) break;
        }

        // Фаза 2: Освобождение заблокированных элементов
        if (!operationPerformed) {
            for (int currentStack = 0; currentStack < totalTypes; currentStack++) {
                if (storageStacks[currentStack].empty()) continue;

                // Если верхний элемент не на своем месте
                if (storageStacks[currentStack].top() != currentStack + 1) {
                    // Ищем свободную стопку для временного размещения
                    for (int auxiliaryStack = 0; auxiliaryStack < totalTypes; auxiliaryStack++) {
                        if (auxiliaryStack != currentStack) {
                            int itemValue = storageStacks[currentStack].top();
                            storageStacks[currentStack].pop();
                            storageStacks[auxiliaryStack].push(itemValue);
                            moveHistory.push_back({ currentStack + 1, auxiliaryStack + 1 });
                            operationPerformed = true;
                            break;
                        }
                    }

                    if (operationPerformed) break;
                }
            }
        }

        // Если ни одно действие не выполнено, задача неразрешима
        if (!operationPerformed) {
            break;
        }
    }

    return checkCompletion();
}

// Вывод истории перемещений
void StorageSystem::displayMoves() {
    // Если задача уже решена и нет операций, ничего не выводим
    if (checkCompletion() && moveHistory.empty()) {
        return;
    }

    // Если решение не найдено
    if (!checkCompletion()) {
        cout << 0 << endl;
        return;
    }

    // Выводим все выполненные операции
    for (const auto& move : moveHistory) {
        cout << move.first << " " << move.second << endl;
    }
}