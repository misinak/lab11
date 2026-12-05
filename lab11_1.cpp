#include <iostream>
#include <vector>
#include <string>
using namespace std;

// ================== ОДНОНАПРАВЛЕННЫЙ СПИСОК ==================
struct Node1 {
    int data;
    Node1* next;
    Node1(int v) : data(v), next(nullptr) {}
};

class SinglyList {
    Node1* head = nullptr;
public:
    int size() const {
        int n = 0;
        for (Node1* p = head; p; p = p->next) ++n;
        return n;
    }

    // Добавление в начало
    void addFront(int v) {
        Node1* n = new Node1(v);
        n->next = head;
        head = n;
    }

    // Добавление в конец
    void addBack(int v) {
        Node1* n = new Node1(v);
        if (!head) { head = n; return; }
        Node1* p = head;
        while (p->next) p = p->next;
        p->next = n;
    }

    // Добавление по заданному индексу (pos = 0..size)
    bool addIndex(int v, int pos) {
        if (pos < 0 || pos > size()) return false;
        if (pos == 0) { addFront(v); return true; }
        Node1* p = head;
        for (int i = 0; i < pos - 1; ++i) p = p->next;
        Node1* n = new Node1(v);
        n->next = p->next;
        p->next = n;
        return true;
    }

    // Добавление перед заданным элементом (перед первым вхождением value)
    bool addBefore(int v, int value) {
        if (!head) return false;
        if (head->data == value) { addFront(v); return true; }
        Node1* p = head;
        while (p->next && p->next->data != value) p = p->next;
        if (!p->next) return false;
        Node1* n = new Node1(v);
        n->next = p->next;
        p->next = n;
        return true;
    }

    // Добавление после заданного элемента
    bool addAfter(int v, int value) {
        Node1* p = head;
        while (p && p->data != value) p = p->next;
        if (!p) return false;
        Node1* n = new Node1(v);
        n->next = p->next;
        p->next = n;
        return true;
    }

    // Удаление k элементов, начиная с заданного индекса
    bool removeK(int pos, int k) {
        if (pos < 0 || pos >= size()) return false;
        for (int i = 0; i < k && pos < size(); ++i) {
            if (pos == 0) {
                Node1* del = head;
                head = head->next;
                delete del;
            } else {
                Node1* p = head;
                for (int j = 0; j < pos - 1; ++j) p = p->next;
                Node1* del = p->next;
                p->next = del->next;
                delete del;
            }
        }
        return true;
    }

    // Вставка k элементов, начиная с заданного индекса
    bool insertK(int pos, const vector<int>& vals) {
        if (pos < 0 || pos > size()) return false;
        for (size_t i = 0; i < vals.size(); ++i)
            addIndex(vals[i], pos + (int)i);
        return true;
    }

    // Сортировка методом вставок (asc = true: по возрастанию)
    void insertionSort(bool asc) {
        Node1* sorted = nullptr;
        Node1* cur = head;
        while (cur) {
            Node1* nxt = cur->next;
            if (!sorted || (asc ? cur->data <= sorted->data
                                : cur->data >= sorted->data)) {
                cur->next = sorted;
                sorted = cur;
            } else {
                Node1* p = sorted;
                while (p->next && (asc ? p->next->data < cur->data
                                       : p->next->data > cur->data))
                    p = p->next;
                cur->next = p->next;
                p->next = cur;
            }
            cur = nxt;
        }
        head = sorted;
    }

    void print(const string& title) const {
        cout << title;
        for (Node1* p = head; p; p = p->next) cout << p->data << " -> ";
        cout << "NULL";
        if (!head) cout << " (пусто)";
        cout << "\n";
    }

    void clear() {
        while (head) { Node1* d = head; head = head->next; delete d; }
    }
    ~SinglyList() { clear(); }
};

// ================== ДВУНАПРАВЛЕННЫЙ СПИСОК ==================
struct Node2 {
    int data;
    Node2* prev;
    Node2* next;
    Node2(int v) : data(v), prev(nullptr), next(nullptr) {}
};

class DoublyList {
    Node2* head = nullptr;
    Node2* tail = nullptr;
public:
    int size() const {
        int n = 0;
        for (Node2* p = head; p; p = p->next) ++n;
        return n;
    }

    void addFront(int v) {
        Node2* n = new Node2(v);
        n->next = head;
        if (head) head->prev = n; else tail = n;
        head = n;
    }

    void addBack(int v) {
        Node2* n = new Node2(v);
        n->prev = tail;
        if (tail) tail->next = n; else head = n;
        tail = n;
    }

    bool addIndex(int v, int pos) {
        if (pos < 0 || pos > size()) return false;
        if (pos == 0) { addFront(v); return true; }
        if (pos == size()) { addBack(v); return true; }
        Node2* p = head;
        for (int i = 0; i < pos - 1; ++i) p = p->next;
        Node2* n = new Node2(v);
        n->prev = p;
        n->next = p->next;
        p->next->prev = n;
        p->next = n;
        return true;
    }

    bool addBefore(int v, int value) {
        Node2* p = head;
        while (p && p->data != value) p = p->next;
        if (!p) return false;
        Node2* n = new Node2(v);
        n->prev = p->prev;
        n->next = p;
        if (p->prev) p->prev->next = n; else head = n;
        p->prev = n;
        return true;
    }

    bool addAfter(int v, int value) {
        Node2* p = head;
        while (p && p->data != value) p = p->next;
        if (!p) return false;
        Node2* n = new Node2(v);
        n->prev = p;
        n->next = p->next;
        if (p->next) p->next->prev = n; else tail = n;
        p->next = n;
        return true;
    }

    bool removeK(int pos, int k) {
        if (pos < 0 || pos >= size()) return false;
        for (int i = 0; i < k; ++i) {
            Node2* p = head;
            for (int j = 0; j < pos && p; ++j) p = p->next;
            if (!p) break;
            if (p->prev) p->prev->next = p->next; else head = p->next;
            if (p->next) p->next->prev = p->prev; else tail = p->prev;
            delete p;
        }
        return true;
    }

    bool insertK(int pos, const vector<int>& vals) {
        if (pos < 0 || pos > size()) return false;
        for (size_t i = 0; i < vals.size(); ++i)
            addIndex(vals[i], pos + (int)i);
        return true;
    }

    void insertionSort(bool asc) {
        Node2* sorted = nullptr;
        Node2* cur = head;
        while (cur) {
            Node2* nxt = cur->next;
            cur->prev = cur->next = nullptr;
            if (!sorted) {
                sorted = cur;
            } else if (asc ? cur->data <= sorted->data
                           : cur->data >= sorted->data) {
                cur->next = sorted;
                sorted->prev = cur;
                sorted = cur;
            } else {
                Node2* p = sorted;
                while (p->next && (asc ? p->next->data < cur->data
                                       : p->next->data > cur->data))
                    p = p->next;
                cur->next = p->next;
                if (p->next) p->next->prev = cur;
                cur->prev = p;
                p->next = cur;
            }
            cur = nxt;
        }
        head = sorted;
        tail = head;
        while (tail && tail->next) tail = tail->next;
    }

    void print(const string& title) const {
        cout << title;
        for (Node2* p = head; p; p = p->next) cout << p->data << " <-> ";
        cout << "NULL";
        if (!head) cout << " (пусто)";
        cout << "\n";
    }

    void printBack(const string& title) const {
        cout << title;
        for (Node2* p = tail; p; p = p->prev) cout << p->data << " <-> ";
        cout << "NULL";
        if (!tail) cout << " (пусто)";
        cout << "\n";
    }

    void clear() {
        while (head) { Node2* d = head; head = head->next; delete d; }
        tail = nullptr;
    }
    ~DoublyList() { clear(); }
};

// ================== ДЕМОНСТРАЦИЯ ==================
int main() {
    setlocale(LC_ALL, "");

    cout << "================ ОДНОНАПРАВЛЕННЫЙ СПИСОК ================\n";
    SinglyList s;
    for (int x : {5, 3, 8, 1, 9, 4}) s.addBack(x);
    s.print("Начальный список:                        ");

    s.addFront(7);
    s.print("1. Добавление в начало (7):              ");

    s.addBack(6);
    s.print("1. Добавление в конец (6):               ");

    s.addIndex(10, 3);
    s.print("1. Добавление по индексу 3 (10):         ");

    s.addBefore(0, 8);
    s.print("2. Добавление перед элементом 8 (0):     ");

    s.addAfter(99, 4);
    s.print("2. Добавление после элемента 4 (99):     ");

    s.removeK(2, 3);
    s.print("3. Удалены 3 элемента с индекса 2:       ");

    s.insertK(2, {21, 22, 23});
    s.print("3. Вставлены 3 элемента в индекс 2:      ");

    s.insertionSort(true);
    s.print("4. Сортировка по возрастанию:            ");

    s.insertionSort(false);
    s.print("   Сортировка по убыванию:               ");

    s.clear();
    s.print("5. Список удалён:                        ");

    cout << "\n================ ДВУНАПРАВЛЕННЫЙ СПИСОК =================\n";
    DoublyList d;
    for (int x : {5, 3, 8, 1, 9, 4}) d.addBack(x);
    d.print("Начальный список:                        ");
    d.printBack("   (в обратном направлении):             ");

    d.addFront(7);
    d.print("1. Добавление в начало (7):              ");

    d.addBack(6);
    d.print("1. Добавление в конец (6):               ");

    d.addIndex(10, 3);
    d.print("1. Добавление по индексу 3 (10):         ");

    d.addBefore(0, 8);
    d.print("2. Добавление перед элементом 8 (0):     ");

    d.addAfter(99, 4);
    d.print("2. Добавление после элемента 4 (99):     ");

    d.removeK(2, 3);
    d.print("3. Удалены 3 элемента с индекса 2:       ");
    d.printBack("   (в обратном направлении):             ");

    d.insertK(2, {21, 22, 23});
    d.print("3. Вставлены 3 элемента в индекс 2:      ");

    d.insertionSort(true);
    d.print("4. Сортировка по возрастанию:            ");
    d.printBack("   (в обратном направлении):             ");

    d.insertionSort(false);
    d.print("   Сортировка по убыванию:               ");

    d.clear();
    d.print("5. Список удалён:                        ");

    return 0;
}
