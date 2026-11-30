#include <iostream>
#include <windows.h>

using namespace std;

// ==================== 1. ОДНОНАПРАВЛЕННЫЙ СПИСОК ====================

struct Node1 {
    int data;
    Node1* next;
};

void print1(Node1* head) {
    if (head == NULL) {
        cout << "Список пуст" << endl;
        return;
    }
    Node1* p = head;
    while (p != NULL) {
        cout << p->data << " ";
        p = p->next;
    }
    cout << endl;
}

Node1* pushFront1(Node1* head, int val) {
    Node1* n = new Node1;
    n->data = val;
    n->next = head;
    return n;
}

Node1* pushBack1(Node1* head, int val) {
    Node1* n = new Node1;
    n->data = val;
    n->next = NULL;
    if (head == NULL) return n;

    Node1* p = head;
    while (p->next != NULL) {
        p = p->next;
    }
    p->next = n;
    return head;
}

Node1* insertAt1(Node1* head, int idx, int val) {
    if (idx <= 0 || head == NULL) {
        return pushFront1(head, val);
    }
    Node1* p = head;
    for (int i = 0; i < idx - 1 && p->next != NULL; i++) {
        p = p->next;
    }
    Node1* n = new Node1;
    n->data = val;
    n->next = p->next;
    p->next = n;
    return head;
}

Node1* insertBefore1(Node1* head, int target, int val) {
    if (head == NULL) return NULL;
    if (head->data == target) {
        return pushFront1(head, val);
    }
    Node1* p = head;
    while (p->next != NULL && p->next->data != target) {
        p = p->next;
    }
    if (p->next != NULL) {
        Node1* n = new Node1;
        n->data = val;
        n->next = p->next;
        p->next = n;
    }
    else {
        cout << "Элемент " << target << " не найден." << endl;
    }
    return head;
}

Node1* insertAfter1(Node1* head, int target, int val) {
    Node1* p = head;
    while (p != NULL && p->data != target) {
        p = p->next;
    }
    if (p != NULL) {
        Node1* n = new Node1;
        n->data = val;
        n->next = p->next;
        p->next = n;
    }
    else {
        cout << "Элемент " << target << " не найден." << endl;
    }
    return head;
}

Node1* deleteKAt1(Node1* head, int idx, int k) {
    if (head == NULL || idx < 0 || k <= 0) return head;

    if (idx == 0) {
        for (int i = 0; i < k && head != NULL; i++) {
            Node1* temp = head;
            head = head->next;
            delete temp;
        }
        return head;
    }

    Node1* p = head;
    for (int i = 0; i < idx - 1 && p != NULL; i++) {
        p = p->next;
    }
    if (p == NULL) return head;

    for (int i = 0; i < k && p->next != NULL; i++) {
        Node1* temp = p->next;
        p->next = temp->next;
        delete temp;
    }
    return head;
}

Node1* insertKAt1(Node1* head, int idx, int k) {
    for (int i = 0; i < k; i++) {
        int val;
        cout << "Введите значение нового элемента " << i + 1 << ": ";
        cin >> val;
        head = insertAt1(head, idx + i, val);
    }
    return head;
}

// Сортировка однонаправленного списка методом вставки (по возрастанию)
Node1* sortInsertion1(Node1* head) {
    Node1* sorted = NULL;
    Node1* curr = head;

    while (curr != NULL) {
        Node1* nextNode = curr->next;

        if (sorted == NULL || curr->data < sorted->data) {
            curr->next = sorted;
            sorted = curr;
        }
        else {
            Node1* p = sorted;
            while (p->next != NULL && p->next->data < curr->data) {
                p = p->next;
            }
            curr->next = p->next;
            p->next = curr;
        }
        curr = nextNode;
    }
    return sorted;
}

Node1* clear1(Node1* head) {
    while (head != NULL) {
        Node1* temp = head;
        head = head->next;
        delete temp;
    }
    return NULL;
}

// ==================== 2. ДВУНАПРАВЛЕННЫЙ СПИСОК ====================

struct Node2 {
    int data;
    Node2* next;
    Node2* prev;
};

void print2(Node2* head) {
    if (head == NULL) {
        cout << "Список пуст" << endl;
        return;
    }
    Node2* p = head;
    while (p != NULL) {
        cout << p->data << " ";
        p = p->next;
    }
    cout << endl;
}

Node2* pushFront2(Node2* head, int val) {
    Node2* n = new Node2;
    n->data = val;
    n->prev = NULL;
    n->next = head;
    if (head != NULL) {
        head->prev = n;
    }
    return n;
}

Node2* pushBack2(Node2* head, int val) {
    Node2* n = new Node2;
    n->data = val;
    n->next = NULL;
    if (head == NULL) {
        n->prev = NULL;
        return n;
    }
    Node2* p = head;
    while (p->next != NULL) {
        p = p->next;
    }
    p->next = n;
    n->prev = p;
    return head;
}

Node2* insertAt2(Node2* head, int idx, int val) {
    if (idx <= 0 || head == NULL) {
        return pushFront2(head, val);
    }
    Node2* p = head;
    for (int i = 0; i < idx - 1 && p->next != NULL; i++) {
        p = p->next;
    }
    Node2* n = new Node2;
    n->data = val;
    n->next = p->next;
    n->prev = p;
    if (p->next != NULL) {
        p->next->prev = n;
    }
    p->next = n;
    return head;
}

Node2* insertBefore2(Node2* head, int target, int val) {
    Node2* p = head;
    while (p != NULL && p->data != target) {
        p = p->next;
    }
    if (p == NULL) {
        cout << "Элемент " << target << " не найден." << endl;
        return head;
    }
    if (p == head) {
        return pushFront2(head, val);
    }
    Node2* n = new Node2;
    n->data = val;
    n->next = p;
    n->prev = p->prev;
    p->prev->next = n;
    p->prev = n;
    return head;
}

Node2* insertAfter2(Node2* head, int target, int val) {
    Node2* p = head;
    while (p != NULL && p->data != target) {
        p = p->next;
    }
    if (p == NULL) {
        cout << "Элемент " << target << " не найден." << endl;
        return head;
    }
    Node2* n = new Node2;
    n->data = val;
    n->next = p->next;
    n->prev = p;
    if (p->next != NULL) {
        p->next->prev = n;
    }
    p->next = n;
    return head;
}

Node2* deleteKAt2(Node2* head, int idx, int k) {
    if (head == NULL || idx < 0 || k <= 0) return head;

    Node2* p = head;
    for (int i = 0; i < idx && p != NULL; i++) {
        p = p->next;
    }

    for (int i = 0; i < k && p != NULL; i++) {
        Node2* nextNode = p->next;
        if (p->prev != NULL) {
            p->prev->next = p->next;
        }
        else {
            head = p->next;
        }
        if (p->next != NULL) {
            p->next->prev = p->prev;
        }
        delete p;
        p = nextNode;
    }
    return head;
}

Node2* insertKAt2(Node2* head, int idx, int k) {
    for (int i = 0; i < k; i++) {
        int val;
        cout << "Введите значение нового элемента " << i + 1 << ": ";
        cin >> val;
        head = insertAt2(head, idx + i, val);
    }
    return head;
}

// Сортировка двунаправленного списка методом вставки (по возрастанию)
Node2* sortInsertion2(Node2* head) {
    Node2* sorted = NULL;
    Node2* curr = head;

    while (curr != NULL) {
        Node2* nextNode = curr->next;
        curr->prev = NULL;
        curr->next = NULL;

        if (sorted == NULL || curr->data < sorted->data) {
            curr->next = sorted;
            if (sorted != NULL) sorted->prev = curr;
            sorted = curr;
        }
        else {
            Node2* p = sorted;
            while (p->next != NULL && p->next->data < curr->data) {
                p = p->next;
            }
            curr->next = p->next;
            if (p->next != NULL) p->next->prev = curr;
            p->next = curr;
            curr->prev = p;
        }
        curr = nextNode;
    }
    return sorted;
}

Node2* clear2(Node2* head) {
    while (head != NULL) {
        Node2* temp = head;
        head = head->next;
        delete temp;
    }
    return NULL;
}

// ==================== ГЛАВНАЯ ПРОГРАММА ====================

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    int n, val, idx, target, k;
    Node1* list1 = NULL;
    Node2* list2 = NULL;

    // 1. Создание обоих списков
    cout << "Введите начальное количество элементов: ";
    cin >> n;
    for (int i = 0; i < n; i++) {
        cout << "Элемент [" << i << "]: ";
        cin >> val;
        list1 = pushBack1(list1, val);
        list2 = pushBack2(list2, val);
    }

    cout << "\n--- 1. Исходные списки ---" << endl;
    cout << "Однонаправленный: "; print1(list1);
    cout << "Двунаправленный:  "; print2(list2);

    // 2. Добавление в начало, конец и по индексу
    cout << "\n--- 2. Добавление в начало, конец и по индексу ---" << endl;
    cout << "Введите число для вставки в начало: ";
    cin >> val;
    list1 = pushFront1(list1, val);
    list2 = pushFront2(list2, val);

    cout << "Введите число для вставки в конец: ";
    cin >> val;
    list1 = pushBack1(list1, val);
    list2 = pushBack2(list2, val);

    cout << "Введите индекс и число для вставки по индексу: ";
    cin >> idx >> val;
    list1 = insertAt1(list1, idx, val);
    list2 = insertAt2(list2, idx, val);

    cout << "Однонаправленный: "; print1(list1);
    cout << "Двунаправленный:  "; print2(list2);

    // 3. Добавление перед заданным элементом и после заданного элемента
    cout << "\n--- 3. Вставка перед и после заданного элемента ---" << endl;
    cout << "Введите значение элемента, ПЕРЕД которым вставить, и новое число: ";
    cin >> target >> val;
    list1 = insertBefore1(list1, target, val);
    list2 = insertBefore2(list2, target, val);

    cout << "Введите значение элемента, ПОСЛЕ которого вставить, и новое число: ";
    cin >> target >> val;
    list1 = insertAfter1(list1, target, val);
    list2 = insertAfter2(list2, target, val);

    cout << "Однонаправленный: "; print1(list1);
    cout << "Двунаправленный:  "; print2(list2);

    // 4. Удалить и добавить K элементов начиная с заданного индекса
    cout << "\n--- 4. Удаление и добавление K элементов с индекса ---" << endl;
    cout << "Введите индекс и количество K для удаления: ";
    cin >> idx >> k;
    list1 = deleteKAt1(list1, idx, k);
    list2 = deleteKAt2(list2, idx, k);
    cout << "После удаления (однонапр.): "; print1(list1);
    cout << "После удаления (двунапр.):  "; print2(list2);

    cout << "Введите индекс и количество K для добавления: ";
    cin >> idx >> k;
    cout << "Ввод для однонаправленного списка:" << endl;
    list1 = insertKAt1(list1, idx, k);
    cout << "Ввод для двунаправленного списка:" << endl;
    list2 = insertKAt2(list2, idx, k);
    cout << "После добавления (однонапр.): "; print1(list1);
    cout << "После добавления (двунапр.):  "; print2(list2);

    // 6. Сортировка методом вставки
    cout << "\n--- 6. Сортировка методом вставки (по возрастанию) ---" << endl;
    list1 = sortInsertion1(list1);
    list2 = sortInsertion2(list2);
    cout << "Отсортированный (однонапр.): "; print1(list1);
    cout << "Отсортированный (двунапр.):  "; print2(list2);

    // 7. Удаление списков
    cout << "\n--- 7. Полное удаление списков ---" << endl;
    list1 = clear1(list1);
    list2 = clear2(list2);
    cout << "Однонаправленный: "; print1(list1);
    cout << "Двунаправленный:  "; print2(list2);

    return 0;
}
