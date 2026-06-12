
#include <vector>
#include <stack>
#include <utility>

using namespace std;

/**
 * Класс для управления системой хранения контейнеров
 * Реализует алгоритм сортировки товаров по видам
 */
class StorageSystem {
private:
    int totalTypes;                    // Общее количество видов товаров
    vector<stack<int>> storageStacks;  // Массив стопок для хранения
    vector<pair<int, int>> moveHistory;// История выполненных перемещений

public:
    // Конструктор и деструктор
    StorageSystem(int typeCount);
    ~StorageSystem();

    // Основные методы
    void initializeStack(int position, const vector<int>& items);
    bool performSorting();
    void displayMoves();
    bool checkCompletion();
};