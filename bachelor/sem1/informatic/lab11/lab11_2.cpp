#include <iostream>
#include <windows.h>

using namespace std;

// Структура узла стека
struct Node {
    int data;
    Node* next;
};

// Базовая операция: положить элемент на вершину стека (PUSH)
void push(Node*& top, int val) {
    Node* n = new Node;
    n->data = val;
    n->next = top;
    top = n;
}

// Базовая операция: снять элемент с вершины стека (POP)
int pop(Node*& top) {
    if (top == NULL) return 0;
    Node* temp = top;
    int val = temp->data;
    top = top->next;
    delete temp;
    return val;
}

// Вывод стека на экран (от вершины ко дну) через вспомогательный стек
void printStack(Node*& top) {
    if (top == NULL) {
        cout << "Стек пуст" << endl;
        return;
    }

    Node* temp = NULL;
    while (top != NULL) {
        int val = pop(top);
        cout << val << " ";
        push(temp, val);
    }
    cout << endl;

    // Возвращаем элементы обратно в основной стек
    while (temp != NULL) {
        push(top, pop(temp));
    }
}

// Добавление элемента в конец (на дно стека)
void pushBack(Node*& top, int val) {
    Node* temp = NULL;
    while (top != NULL) {
        push(temp, pop(top));
    }

    push(top, val);

    while (temp != NULL) {
        push(top, pop(temp));
    }
}

// Добавление элемента по заданному индексу (0 - вершина стека)
void insertAt(Node*& top, int idx, int val) {
    if (idx <= 0 || top == NULL) {
        push(top, val);
        return;
    }

    Node* temp = NULL;
    for (int i = 0; i < idx && top != NULL; i++) {
        push(temp, pop(top));
    }

    push(top, val);

    while (temp != NULL) {
        push(top, pop(temp));
    }
}

// Добавление элемента ПЕРЕД заданным элементом (ближе к вершине)
void insertBefore(Node*& top, int target, int val) {
    Node* temp = NULL;
    bool found = false;

    while (top != NULL) {
        if (top->data == target) {
            found = true;
            break;
        }
        push(temp, pop(top));
    }

    if (found) {
        push(top, val);
    } else {
        cout << "Элемент " << target << " не найден." << endl;
    }

    while (temp != NULL) {
        push(top, pop(temp));
    }
}

// Добавление элемента ПОСЛЕ заданного элемента (глубже под ним)
void insertAfter(Node*& top, int target, int val) {
    Node* temp = NULL;
    bool found = false;

    while (top != NULL) {
        int x = pop(top);
        push(temp, x);
        if (x == target) {
            found = true;
            break;
        }
    }

    if (found) {
        push(top, val);
    } else {
        cout << "Элемент " << target << " не найден." << endl;
    }

    while (temp != NULL) {
        push(top, pop(temp));
    }
}

// Удаление K элементов начиная с заданного индекса
void deleteKAt(Node*& top, int idx, int k) {
    if (top == NULL || idx < 0 || k <= 0) return;

    Node* temp = NULL;
    for (int i = 0; i < idx && top != NULL; i++) {
        push(temp, pop(top));
    }

    for (int i = 0; i < k && top != NULL; i++) {
        pop(top);
    }

    while (temp != NULL) {
        push(top, pop(temp));
    }
}

// Добавление K элементов начиная с заданного индекса
void insertKAt(Node*& top, int idx, int k) {
    if (idx < 0 || k <= 0) return;

    Node* temp = NULL;
    for (int i = 0; i < idx && top != NULL; i++) {
        push(temp, pop(top));
    }

    for (int i = 0; i < k; i++) {
        int val;
        cout << "Введите значение нового элемента " << i + 1 << ": ";
        cin >> val;
        push(temp, val);
    }

    while (temp != NULL) {
        push(top, pop(temp));
    }
}

// Сортировка стека методом вставки (по возрастанию от вершины ко дну)
void sortInsertion(Node*& top) {
    Node* sorted = NULL;

    while (top != NULL) {
        int curr = pop(top);

        while (sorted != NULL && sorted->data < curr) {
            push(top, pop(sorted));
        }

        push(sorted, curr);
    }

    top = sorted;
}

// Полное удаление стека
void clearStack(Node*& top) {
    while (top != NULL) {
        pop(top);
    }
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    int n, val, idx, target, k;
    Node* stack = NULL;

    // 1. Создание стека
    cout << "Введите начальное количество элементов стека: ";
    cin >> n;
    for (int i = 0; i < n; i++) {
        cout << "Элемент " << i + 1 << ": ";
        cin >> val;
        push(stack, val);
    }

    cout << "\n--- 1. Исходный стек (от вершины ко дну) ---" << endl;
    cout << "Стек: "; printStack(stack);

    // 2. Добавление в начало (на вершину), в конец (на дно) и по индексу
    cout << "\n--- 2. Добавление на вершину, на дно и по индексу ---" << endl;
    cout << "Введите число для вставки в начало (на вершину): ";
    cin >> val;
    push(stack, val);

    cout << "Введите число для вставки в конец (на дно): ";
    cin >> val;
    pushBack(stack, val);

    cout << "Введите индекс (от вершины) и число для вставки: ";
    cin >> idx >> val;
    insertAt(stack, idx, val);

    cout << "Стек: "; printStack(stack);

    // 3. Добавление перед заданным элементом и после заданного элемента
    cout << "\n--- 3. Вставка перед и после заданного элемента ---" << endl;
    cout << "Введите значение элемента, ПЕРЕД которым вставить, и новое число: ";
    cin >> target >> val;
    insertBefore(stack, target, val);

    cout << "Введите значение элемента, ПОСЛЕ которого вставить, и новое число: ";
    cin >> target >> val;
    insertAfter(stack, target, val);

    cout << "Стек: "; printStack(stack);

    // 4. Удалить и добавить K элементов начиная с заданного индекса
    cout << "\n--- 4. Удаление и добавление K элементов с индекса ---" << endl;
    cout << "Введите индекс и количество K для удаления: ";
    cin >> idx >> k;
    deleteKAt(stack, idx, k);
    cout << "После удаления: "; printStack(stack);

    cout << "Введите индекс и количество K для добавления: ";
    cin >> idx >> k;
    insertKAt(stack, idx, k);
    cout << "После добавления: "; printStack(stack);

    // 6. Сортировка методом вставки
    cout << "\n--- 6. Сортировка методом вставки (по возрастанию) ---" << endl;
    sortInsertion(stack);
    cout << "Отсортированный стек: "; printStack(stack);

    // 7. Удаление стека
    cout << "\n--- 7. Полное удаление стека ---" << endl;
    clearStack(stack);
    cout << "Стек: "; printStack(stack);

    return 0;
}
