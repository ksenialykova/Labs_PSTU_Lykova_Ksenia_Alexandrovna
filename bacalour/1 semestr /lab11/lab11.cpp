#include <iostream>
#include <clocale>
using namespace std;

// ============================================================
// ОДНОНАПРАВЛЕННЫЙ СПИСОК
// ============================================================
struct Node {
    int data;
    Node* next;
    Node(int v) { data = v; next = nullptr; }
};

struct List {
    Node* head; Node* tail; int size = 0;
    List() { head = nullptr; tail = nullptr; }

    void pushfront(int n) {
        Node* temp = new Node(n);
        if (head == nullptr) {
            head = temp; tail = head;
            temp->next = nullptr;
            ++size;
            return;
        }
        temp->next = head;
        head = temp;
        ++size;
    }

    void pushback(int n) {
        Node* temp = new Node(n);
        if (head == nullptr) {
            head = temp;
            tail = head;
            ++size;
            return;
        }
        tail->next = temp;
        tail = temp;
        ++size;
    }

    void popback() {
        if (head == nullptr) return;
        else if (head->next == nullptr) {
            delete head; head = nullptr; tail = nullptr; size = 0;
        }
        else {
            Node* temp = head;
            while (temp->next != tail) temp = temp->next;
            delete temp->next;
            tail = temp; tail->next = nullptr;
            --size;
        }
    }

    void popfront() {
        if (head == nullptr) return;
        else if (head->next == nullptr) {
            delete head; head = nullptr; tail = nullptr; size = 0;
        }
        else {
            Node* temp = head;
            head = temp->next;
            delete temp;
            --size;
        }
    }

    Node* getAt(int k) {
        if (k < 0 || k >= size) return nullptr;
        Node* temp = head;
        int i = 0;
        while (i < k) {
            temp = temp->next;
            ++i;
        }
        return temp;
    }

    void incert(int k, int n) {
        Node* temp = new Node(n);
        Node* element = getAt(k - 1);
        if (element == nullptr) {
            cout << "Incorrect index" << endl;
            delete temp;
            return;
        }
        else if (element->next == nullptr) {
            delete temp;
            pushback(n); return;
        }
        temp->next = element->next;
        element->next = temp;
        ++size;
    }

    void postincert(int k, int n) {
        Node* temp = new Node(n);
        Node* element = getAt(k);
        if (element == nullptr) {
            cout << "Incorrect index" << endl;
            delete temp;
            return;
        }
        else if (element->next == nullptr) {
            delete temp;
            pushback(n); return;
        }
        temp->next = element->next;
        element->next = temp;
        ++size;
    }

    void previncert(int k, int n) {
        Node* temp = new Node(n);
        Node* element = getAt(k - 2);
        if (element == nullptr) {
            cout << "Incorrect index" << endl;
            delete temp;
            return;
        }
        else if (element->next == nullptr) {
            delete temp;
            pushback(n); return;
        }
        temp->next = element->next;
        element->next = temp;
        ++size;
    }

    void couter() {
        for (Node* i = head; i != nullptr; i = i->next) {
            cout << i->data << " ";
        }
        cout << endl;
    }

    void newelements(int k, int ind) {
        for (int i = 0; i < k; ++i) {
            int n; cin >> n;
            incert(ind, n); ++ind;
        }
    }

    void sorter() {
        if (head == nullptr || head->next == nullptr) return;
        int* m = new int[size];
        int j = 0, s = size;
        for (Node* i = head; i != nullptr; i = i->next, ++j) m[j] = i->data;

        for (int i = 0; i < s; ++i) {
            int min = m[i], k = i;
            for (int j = i; j < s; ++j) { if (m[j] <= min) { min = m[j]; k = j; } }
            m[k] = m[i];
            m[i] = min;
        }

        for (int i = 0; i < s; ++i) { pushback(m[i]); popfront(); cout << m[i] << " "; }
        delete[] m;
    }

    void del() {
        while (head != nullptr) popback();
        head = nullptr;
        size = 0;
    }

    void deleter(int col, int ind) {
        Node* start = getAt(ind - 1); Node* end = start;
        if (start == nullptr) {
            for (int i = 0; i < col; ++i) popfront();
            return;
        }
        for (int i = 0; i <= col && end != nullptr; ++i) end = end->next;
        if (end == nullptr) {
            for (int i = 0; i < col; ++i) popback();
            return;
        }
        Node* temp = start->next;
        for (int i = 0; i < col; ++i) {
            Node* todel = temp;
            temp = temp->next;
            delete todel;
        }
        start->next = end;
        size -= col;
    }
};

// ============================================================
// ДВУНАПРАВЛЕННЫЙ СПИСОК
// ============================================================
struct DNode {
    int data;
    DNode* next;
    DNode* prev;
    DNode(int v) { data = v; next = nullptr; prev = nullptr; }
};

struct DList {
    DNode* head; DNode* tail; int size = 0;
    DList() { head = nullptr; tail = nullptr; }

    void pushfront(int n) {
        DNode* temp = new DNode(n);
        if (head == nullptr) {
            head = temp; tail = temp;
        }
        else {
            temp->next = head;
            head->prev = temp;
            head = temp;
        }
        ++size;
    }

    void pushback(int n) {
        DNode* temp = new DNode(n);
        if (tail == nullptr) {
            head = temp; tail = temp;
        }
        else {
            temp->prev = tail;
            tail->next = temp;
            tail = temp;
        }
        ++size;
    }

    void popback() {
        if (tail == nullptr) return;
        DNode* temp = tail;
        tail = tail->prev;
        if (tail == nullptr) head = nullptr;
        else tail->next = nullptr;
        delete temp;
        --size;
    }

    void popfront() {
        if (head == nullptr) return;
        DNode* temp = head;
        head = head->next;
        if (head == nullptr) tail = nullptr;
        else head->prev = nullptr;
        delete temp;
        --size;
    }

    DNode* getAt(int k) {
        if (k < 0 || k >= size) return nullptr;
        DNode* temp = head;
        for (int i = 0; i < k; ++i) temp = temp->next;
        return temp;
    }

    void incert(int k, int n) {
        if (k < 0 || k > size) { cout << "Incorrect index" << endl; return; }
        if (k == 0) { pushfront(n); return; }
        DNode* element = getAt(k - 1);
        DNode* temp = new DNode(n);
        temp->prev = element;
        temp->next = element->next;
        if (element->next == nullptr) tail = temp;
        else element->next->prev = temp;
        element->next = temp;
        ++size;
    }

    void postincert(int k, int n) {
        if (k < 0 || k >= size) { cout << "Incorrect index" << endl; return; }
        DNode* element = getAt(k);
        DNode* temp = new DNode(n);
        temp->prev = element;
        temp->next = element->next;
        if (element->next == nullptr) tail = temp;
        else element->next->prev = temp;
        element->next = temp;
        ++size;
    }

    void previncert(int k, int n) {
        if (k < 0 || k >= size) { cout << "Incorrect index" << endl; return; }
        if (k == 0) { pushfront(n); return; }
        DNode* element = getAt(k);
        DNode* temp = new DNode(n);
        temp->prev = element->prev;
        temp->next = element;
        element->prev->next = temp;
        element->prev = temp;
        ++size;
    }

    void couter() {
        for (DNode* i = head; i != nullptr; i = i->next) {
            cout << i->data << " ";
        }
        cout << endl;
    }

    void couterRevers() {
        for (DNode* i = tail; i != nullptr; i = i->prev) {
            cout << i->data << " ";
        }
        cout << endl;
    }

    void newelements(int k, int ind) {
        for (int i = 0; i < k; ++i) {
            int n; cin >> n;
            incert(ind, n); ++ind;
        }
    }

    void sorter() {
        if (head == nullptr || head->next == nullptr) return;
        int* m = new int[size];
        int j = 0, s = size;
        for (DNode* i = head; i != nullptr; i = i->next, ++j) m[j] = i->data;

        for (int i = 0; i < s; ++i) {
            int min = m[i], k = i;
            for (int j = i; j < s; ++j) { if (m[j] <= min) { min = m[j]; k = j; } }
            m[k] = m[i];
            m[i] = min;
        }

        for (int i = 0; i < s; ++i) { pushback(m[i]); popfront(); cout << m[i] << " "; }
        delete[] m;
    }

    void del() {
        while (head != nullptr) popfront();
    }

    void deleter(int col, int ind) {
        DNode* start = getAt(ind);
        if (start == nullptr) {
            cout << "Incorrect index" << endl;
            return;
        }
        for (int i = 0; i < col && start != nullptr; ++i) {
            DNode* todel = start;
            start = start->next;
            if (todel->prev == nullptr) head = start;
            else todel->prev->next = start;
            if (start == nullptr) tail = todel->prev;
            else start->prev = todel->prev;
            delete todel;
            --size;
        }
    }
};

// ============================================================
// MAIN
// ============================================================
int main() {
    setlocale(LC_ALL, "RU");
    int k, ind, col;

    cout << "========== ОДНОНАПРАВЛЕННЫЙ СПИСОК ==========" << endl;
    {
        cin >> k;
        List list;
        cout << "Ввод: ";
        for (int i = 0; i < k; ++i) {
            int n; cin >> n;
            list.pushback(n);
        }
        list.couter();
        cout << endl << "Добавление элемента в начало: "; cin >> k;
        list.pushfront(k);
        list.couter();
        cout << endl << "Добавление элемента в конец: "; cin >> k;
        list.pushback(k);
        list.couter();
        cout << endl << "Добавление элемента по индексу: "; cin >> ind >> k;
        list.incert(ind, k);
        list.couter();
        cout << endl << "Добавление элемента перед элементом с индексом: "; cin >> ind >> k;
        list.previncert(ind, k);
        list.couter();
        cout << endl << "Добавление элемента после элемента с индексом: "; cin >> ind >> k;
        list.postincert(ind, k);
        list.couter();
        cout << endl << "Удаление k элементов: "; cin >> col >> ind;
        list.deleter(col, ind);
        list.couter();
        cout << endl << "Добавление k элементов: "; cin >> col >> ind;
        list.newelements(col, ind);
        list.couter();
        cout << endl << "Отсортированный список по возрастанию: ";
        list.sorter();
        cout << endl;
        list.del();
    }

    cout << endl << "========== ДВУНАПРАВЛЕННЫЙ СПИСОК ==========" << endl;
    {
        cin >> k;
        DList list;
        cout << "Ввод: ";
        for (int i = 0; i < k; ++i) {
            int n; cin >> n;
            list.pushback(n);
        }
        list.couter();
        cout << endl << "Добавление элемента в начало: "; cin >> k;
        list.pushfront(k);
        list.couter();
        cout << endl << "Добавление элемента в конец: "; cin >> k;
        list.pushback(k);
        list.couter();
        cout << endl << "Добавление элемента по индексу: "; cin >> ind >> k;
        list.incert(ind, k);
        list.couter();
        cout << endl << "Добавление элемента перед элементом с индексом: "; cin >> ind >> k;
        list.previncert(ind, k);
        list.couter();
        cout << endl << "Добавление элемента после элемента с индексом: "; cin >> ind >> k;
        list.postincert(ind, k);
        list.couter();
        cout << endl << "Удаление k элементов: "; cin >> col >> ind;
        list.deleter(col, ind);
        list.couter();
        cout << endl << "Добавление k элементов: "; cin >> col >> ind;
        list.newelements(col, ind);
        list.couter();
        cout << endl << "Отсортированный список по возрастанию: ";
        list.sorter();
        cout << endl;
        list.couter();
        list.del();
    }

    return 0;
}
