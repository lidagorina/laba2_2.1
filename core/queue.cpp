// queue.cpp — очередь на связном списке
#include "queue.h"

Queue::Queue() : head(nullptr), tail(nullptr) {}

Queue::~Queue() {
    clear();
}

bool Queue::isEmpty() const {
    return head == nullptr;
}

// O(1): новый узел цепляем за последний
void Queue::push(const string& value) {
    QNode* node = new QNode;
    node->value = value;
    node->next = nullptr;
    if (tail == nullptr) {
        head = node;  
    } else {
        tail->next = node;
    }
    tail = node;
}

// O(1): забираем первый узел
string Queue::pop() {
    if (head == nullptr) error("очередь пуста");
    QNode* old = head;
    string value = old->value;
    head = old->next;
    if (head == nullptr) tail = nullptr;  
    delete old;
    return value;
}

string Queue::print() const {
    if (head == nullptr) return "(пусто)";
    string result = "начало - ";
    for (QNode* cur = head; cur != nullptr; cur = cur->next) {
        if (cur != head) result += " | ";
        result += cur->value;
    }
    return result + " - конец";
}

string Queue::toText() const {
    string result;
    for (QNode* cur = head; cur != nullptr; cur = cur->next) {
        if (cur != head) result += ' ';
        result += cur->value;
    }
    return result;
}

void Queue::clear() {
    while (head != nullptr) {
        QNode* next = head->next;
        delete head;
        head = next;
    }
    tail = nullptr;
}

string Queue::command(const string& cmd, const vector<string>& args) {
    if (cmd == "QPUSH") {
        needArgs(args, 1, "QPUSH имя значение");
        push(args[0]);
        return args[0];
    }
    if (cmd == "QPOP") {
        needArgs(args, 0, "QPOP имя");
        return pop();
    }
    error("неизвестная команда " + cmd);
}
