// stack.cpp — стек на связном списке
#include "stack.h"

Stack::Stack() : top(nullptr) {}

Stack::~Stack() {
    clear();
}

bool Stack::isEmpty() const {
    return top == nullptr;
}

// O(1): новый узел становится вершиной, а старая вершина — под ним
void Stack::push(const string& value) {
    SNode* node = new SNode;
    node->value = value;
    node->next = top;
    top = node;
}

// O(1): снимаем вершину, следующий узел становится новой вершиной
string Stack::pop() {
    if (top == nullptr) error("стек пуст");
    SNode* old = top;
    string value = old->value;
    top = old->next;
    delete old;
    return value;
}

string Stack::print() const {
    if (top == nullptr) return "(пусто)";
    string result = "вершина - ";
    for (SNode* cur = top; cur != nullptr; cur = cur->next) {
        if (cur != top) result += " | ";
        result += cur->value;
    }
    return result;
}

string Stack::toText() const {
    string result;
    for (SNode* cur = top; cur != nullptr; cur = cur->next) {
        if (cur != top) result += ' ';
        result += cur->value;
    }
    return result;
}

void Stack::clear() {
    while (top != nullptr) {
        SNode* next = top->next;
        delete top;
        top = next;
    }
}

string Stack::command(const string& cmd, const vector<string>& args) {
    if (cmd == "SPUSH") {
        needArgs(args, 1, "SPUSH имя значение");
        push(args[0]);
        return args[0];
    }
    if (cmd == "SPOP") {
        needArgs(args, 0, "SPOP имя");
        return pop();
    }
    error("неизвестная команда " + cmd);
}
