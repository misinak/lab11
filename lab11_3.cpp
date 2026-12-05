#include <iostream>
#include <vector>
#include <string>
using namespace std;

// ================== ОДНОНАПРАВЛЕННЫЙ СПИСОК (база) ==================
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

    void addFront(int v) {
        Node1* n = new Node1(v);
        n->next = head;
        head = n;
    }

    void addBack(int v) {
        Node1* n = new Node1(v);
        if (!head) { head = n; return; }
        Node1* p = head;
        while (p->next) p = p->next;
        p->next = n;
    }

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

    bool addAfter(int v, int value) {
        Node1* p = head;
        while (p && p->data != value) p = p->next;
        if (!p) return false;
        Node1* n = new Node1(v);
        n->next = p->next;
        p->next = n;
        return true;
    }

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

    bool insertK(int pos, const vector<int>& vals) {
        if (pos < 0 || pos > size()) return false;
        for (size_t i = 0; i < vals.size(); ++i)
            addIndex(vals[i], pos + (int)i);
        return true;
    }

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

    bool peekFront(int& out) const {
        if (!head) return false;
        out = head->data;
        return true;
    }

    bool peekBack(int& out) const {
        if (!head) return false;
        Node1* p = head;
        while (p->next) p = p->next;
        out = p->data;
        return true;
    }

    bool removeFront() {
        if (!head) return false;
        Node1* d = head;
        head = head->next;
        delete d;
        return true;
    }

    bool removeBack() {
        if (!head) return false;
        if (!head->next) { delete head; head = nullptr; return true; }
        Node1* p = head;
        while (p->next->next) p = p->next;
        delete p->next;
        p->next = nullptr;
        return true;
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

// ================== ДВУНАПРАВЛЕННЫЙ СПИСОК (база) ==================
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

    bool peekFront(int& out) const {
        if (!head) return false;
        out = head->data;
        return true;
    }

    bool peekBack(int& out) const {
        if (!tail) return false;
        out = tail->data;
        return true;
    }

    bool removeFront() {
        if (!head) return false;
        Node2* d = head;
        head = head->next;
        if (head) head->prev = nullptr; else tail = nullptr;
        delete d;
        return true;
    }

    bool removeBack() {
        if (!tail) return false;
        Node2* d = tail;
        tail = tail->prev;
        if (tail) tail->next = nullptr; else head = nullptr;
        delete d;
        return true;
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

// ================== ОЧЕРЕДЬ НА ОДНОНАПРАВЛЕННОМ СПИСКЕ ==================
// Голова списка - начало очереди: dequeue за O(1), enqueue за O(n)
class Queue1 : public SinglyList {
public:
    void enqueue(int v) { addBack(v); }           // в конец очереди

    bool dequeue(int& out) {                       // из начала очереди
        if (!peekFront(out)) return false;
        removeFront();
        return true;
    }

    bool front(int& out) const { return peekFront(out); }
    bool back(int& out) const { return peekBack(out); }   // O(n)
};

// ================== ОЧЕРЕДЬ НА ДВУНАПРАВЛЕННОМ СПИСКЕ ==================
// enqueue и dequeue оба за O(1) благодаря указателям head и tail
class Queue2 : public DoublyList {
public:
    void enqueue(int v) { addBack(v); }

    bool dequeue(int& out) {
        if (!peekFront(out)) return false;
        removeFront();
        return true;
    }

    bool front(int& out) const { return peekFront(out); }
    bool back(int& out) const { return peekBack(out); }
};

// ================== ДЕМОНСТРАЦИЯ ==================
int main() {
    setlocale(LC_ALL, "");
    int v;

    cout << "========== ОЧЕРЕДЬ НА ОДНОНАПРАВЛЕННОМ СПИСКЕ ==========\n";
    cout << "(начало очереди - первый элемент строки вывода)\n";
    Queue1 s;
    for (int x : {5, 3, 8, 1}) s.enqueue(x);
    s.print("1. enqueue 5,3,8,1:                      ");

    s.front(v); cout << "2. front() = " << v;
    s.back(v);  cout << ", back() = " << v << "\n";

    s.dequeue(v);
    cout << "3. dequeue() извлёк: " << v << "\n";
    s.print("   Очередь после dequeue:                ");

    s.enqueue(99);
    s.print("4. enqueue(99) - в конец очереди:        ");

    s.addIndex(10, 2);
    s.print("5. Вставка 10 по индексу 2 (от начала):  ");

    s.addBefore(0, 8);
    s.print("6. Вставка 0 перед элементом 8:          ");

    s.addAfter(77, 99);
    s.print("6. Вставка 77 после элемента 99:         ");

    s.removeK(1, 2);
    s.print("7. Удалены 2 элемента с индекса 1:       ");

    s.insertK(1, {21, 22, 23});
    s.print("7. Вставлены 3 элемента с индекса 1:     ");

    s.insertionSort(true);
    s.print("8. Сортировка по возрастанию:            ");

    s.insertionSort(false);
    s.print("   Сортировка по убыванию:               ");

    s.clear();
    s.print("9. Очередь удалена:                      ");

    cout << "\n========== ОЧЕРЕДЬ НА ДВУНАПРАВЛЕННОМ СПИСКЕ ===========\n";
    cout << "(начало очереди - первый элемент строки вывода)\n";
    Queue2 d;
    for (int x : {5, 3, 8, 1}) d.enqueue(x);
    d.print("1. enqueue 5,3,8,1:                      ");
    d.printBack("   (с конца к началу):                   ");

    d.front(v); cout << "2. front() = " << v;
    d.back(v);  cout << ", back() = " << v << "\n";

    d.dequeue(v);
    cout << "3. dequeue() извлёк: " << v << "\n";
    d.print("   Очередь после dequeue:                ");
    d.printBack("   (с конца к началу):                   ");

    d.enqueue(99);
    d.print("4. enqueue(99) - в конец очереди:        ");

    d.addIndex(10, 2);
    d.print("5. Вставка 10 по индексу 2 (от начала):  ");

    d.addBefore(0, 8);
    d.print("6. Вставка 0 перед элементом 8:          ");

    d.addAfter(77, 99);
    d.print("6. Вставка 77 после элемента 99:         ");

    d.removeK(1, 2);
    d.print("7. Удалены 2 элемента с индекса 1:       ");
    d.printBack("   (с конца к началу):                   ");

    d.insertK(1, {21, 22, 23});
    d.print("7. Вставлены 3 элемента с индекса 1:     ");

    d.insertionSort(true);
    d.print("8. Сортировка по возрастанию:            ");
    d.printBack("   (с конца к началу):                   ");

    d.insertionSort(false);
    d.print("   Сортировка по убыванию:               ");

    d.clear();
    d.print("9. Очередь удалена:                      ");

    return 0;
}
