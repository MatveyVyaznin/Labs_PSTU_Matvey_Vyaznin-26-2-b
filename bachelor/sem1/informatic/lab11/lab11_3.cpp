#include <iostream>
#include <windows.h>

using namespace std;

// Структура узла очереди
struct Node {
    int data;
    Node* next;
};

// Добавление элемента в хвост очереди (Enqueue)
void enqueue(Node*& head, Node*& tail, int val) {
    Node* n = new Node;
    n->data = val;
    n->next = NULL;
    if (tail == NULL) {
        head = tail = n;
    } else {
        tail->next = n;
        tail = n;
    }
}

// Удаление элемента из головы очереди (Dequeue)
int dequeue(Node*& head, Node*& tail) {
    if (head == NULL) return 0;
    Node* temp = head;
    int val = temp->data;
    head = head->next;
    if (head == NULL) {
        tail = NULL;
    }
    delete temp;
    return val;
}

// Вывод очереди на экран
void printQueue(Node*& head, Node*& tail) {
    if (head == NULL) {
        cout << "Очередь пуста" << endl;
        return;
    }

    Node* tempHead = NULL;
    Node* tempTail = NULL;

    while (head != NULL) {
        int val = dequeue(head, tail);
        cout << val << " ";
        enqueue(tempHead, tempTail, val);
    }
    cout << endl;

    // Возвращаем элементы обратно
    while (tempHead != NULL) {
        enqueue(head, tail, dequeue(tempHead, tempTail));
    }
}

// Добавление в начало (в голову)
void pushFront(Node*& head, Node*& tail, int val) {
    Node* tempHead = NULL;
    Node* tempTail = NULL;
    enqueue(tempHead, tempTail, val);

    while (head != NULL) {
        enqueue(tempHead, tempTail, dequeue(head, tail));
    }

    head = tempHead;
    tail = tempTail;
}

// Добавление по индексу
void insertAt(Node*& head, Node*& tail, int idx, int val) {
    if (idx <= 0 || head == NULL) {
        pushFront(head, tail, val);
        return;
    }

    Node* tempHead = NULL;
    Node* tempTail = NULL;
    int i = 0;

    while (head != NULL && i < idx) {
        enqueue(tempHead, tempTail, dequeue(head, tail));
        i++;
    }

    enqueue(tempHead, tempTail, val);

    while (head != NULL) {
        enqueue(tempHead, tempTail, dequeue(head, tail));
    }

    head = tempHead;
    tail = tempTail;
}

// Добавление ПЕРЕД заданным элементом
void insertBefore(Node*& head, Node*& tail, int target, int val) {
    Node* tempHead = NULL;
    Node* tempTail = NULL;
    bool found = false;

    while (head != NULL) {
        if (head->data == target && !found) {
            enqueue(tempHead, tempTail, val);
            found = true;
        }
        enqueue(tempHead, tempTail, dequeue(head, tail));
    }

    if (!found) {
        cout << "Элемент " << target << " не найден." << endl;
    }

    head = tempHead;
    tail = tempTail;
}

// Добавление ПОСЛЕ заданного элемента
void insertAfter(Node*& head, Node*& tail, int target, int val) {
    Node* tempHead = NULL;
    Node* tempTail = NULL;
    bool found = false;

    while (head != NULL) {
        int x = dequeue(head, tail);
        enqueue(tempHead, tempTail, x);
        if (x == target && !found) {
            enqueue(tempHead, tempTail, val);
            found = true;
        }
    }

    if (!found) {
        cout << "Элемент " << target << " не найден." << endl;
    }

    head = tempHead;
    tail = tempTail;
}

// Удаление K элементов начиная с заданного индекса
void deleteKAt(Node*& head, Node*& tail, int idx, int k) {
    if (head == NULL || idx < 0 || k <= 0) return;

    Node* tempHead = NULL;
    Node* tempTail = NULL;
    int i = 0;

    while (head != NULL && i < idx) {
        enqueue(tempHead, tempTail, dequeue(head, tail));
        i++;
    }

    for (int j = 0; j < k && head != NULL; j++) {
        dequeue(head, tail);
    }

    while (head != NULL) {
        enqueue(tempHead, tempTail, dequeue(head, tail));
    }

    head = tempHead;
    tail = tempTail;
}

// Добавление K элементов начиная с заданного индекса
void insertKAt(Node*& head, Node*& tail, int idx, int k) {
    for (int i = 0; i < k; i++) {
        int val;
        cout << "Введите значение нового элемента " << i + 1 << ": ";
        cin >> val;
        insertAt(head, tail, idx + i, val);
    }
}

// Сортировка очереди методом вставки (по возрастанию)
void sortInsertion(Node*& head, Node*& tail) {
    Node* sortedHead = NULL;
    Node* sortedTail = NULL;

    while (head != NULL) {
        int curr = dequeue(head, tail);

        if (sortedHead == NULL || curr < sortedHead->data) {
            Node* tempH = NULL;
            Node* tempT = NULL;
            enqueue(tempH, tempT, curr);
            while (sortedHead != NULL) {
                enqueue(tempH, tempT, dequeue(sortedHead, sortedTail));
            }
            sortedHead = tempH;
            sortedTail = tempT;
        } else {
            Node* tempH = NULL;
            Node* tempT = NULL;
            bool inserted = false;

            while (sortedHead != NULL) {
                int val = dequeue(sortedHead, sortedTail);
                enqueue(tempH, tempT, val);
                if (!inserted && (sortedHead == NULL || sortedHead->data > curr)) {
                    enqueue(tempH, tempT, curr);
                    inserted = true;
                }
            }
            sortedHead = tempH;
            sortedTail = tempT;
        }
    }

    head = sortedHead;
    tail = sortedTail;
}

// Полное удаление очереди
void clearQueue(Node*& head, Node*& tail) {
    while (head != NULL) {
        dequeue(head, tail);
    }
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    int n, val, idx, target, k;
    Node* head = NULL;
    Node* tail = NULL;

    // 1. Создание очереди
    cout << "Введите начальное количество элементов очереди: ";
    cin >> n;
    for (int i = 0; i < n; i++) {
        cout << "Элемент " << i + 1 << ": ";
        cin >> val;
        enqueue(head, tail, val);
    }

    cout << "\n--- 1. Исходная очередь (от головы к хвосту) ---" << endl;
    cout << "Очередь: "; printQueue(head, tail);

    // 2. Добавление в начало, в конец и по индексу
    cout << "\n--- 2. Добавление в начало, в конец и по индексу ---" << endl;
    cout << "Введите число для вставки в начало (в голову): ";
    cin >> val;
    pushFront(head, tail, val);

    cout << "Введите число для вставки в конец (в хвост): ";
    cin >> val;
    enqueue(head, tail, val);

    cout << "Введите индекс и число для вставки: ";
    cin >> idx >> val;
    insertAt(head, tail, idx, val);

    cout << "Очередь: "; printQueue(head, tail);

    // 3. Добавление перед заданным элементом и после заданного элемента
    cout << "\n--- 3. Вставка перед и после заданного элемента ---" << endl;
    cout << "Введите значение элемента, ПЕРЕД которым вставить, и новое число: ";
    cin >> target >> val;
    insertBefore(head, tail, target, val);

    cout << "Введите значение элемента, ПОСЛЕ которого вставить, и новое число: ";
    cin >> target >> val;
    insertAfter(head, tail, target, val);

    cout << "Очередь: "; printQueue(head, tail);

    // 4. Удалить и добавить K элементов начиная с заданного индекса
    cout << "\n--- 4. Удаление и добавление K элементов с индекса ---" << endl;
    cout << "Введите индекс и количество K для удаления: ";
    cin >> idx >> k;
    deleteKAt(head, tail, idx, k);
    cout << "После удаления: "; printQueue(head, tail);

    cout << "Введите индекс и количество K для добавления: ";
    cin >> idx >> k;
    insertKAt(head, tail, idx, k);
    cout << "После добавления: "; printQueue(head, tail);

    // 6. Сортировка методом вставки
    cout << "\n--- 6. Сортировка методом вставки (по возрастанию) ---" << endl;
    sortInsertion(head, tail);
    cout << "Отсортированная очередь: "; printQueue(head, tail);

    // 7. Удаление очереди
    cout << "\n--- 7. Полное удаление очереди ---" << endl;
    clearQueue(head, tail);
    cout << "Очередь: "; printQueue(head, tail);

    return 0;
}
