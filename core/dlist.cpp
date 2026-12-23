// dlist.cpp — двусвязный список.


#include "dlist.h"

DList::DList() : head(nullptr), tail(nullptr), size(0) {}

DList::~DList() {
    clear();
}

int DList::getSize() const {
    return size;
}


DNode* DList::findNode(const string& value) const {
    for (DNode* cur = head; cur != nullptr; cur = cur->next) {
        if (cur->value == value) return cur;
    }
    error("элемент - " + value + " - не найден");
}

// Вставить новый узел сразу после node
void DList::insertAfterNode(DNode* node, const string& value) {
    DNode* fresh = new DNode;
    fresh->value = value;
    fresh->prev = node;
    fresh->next = node->next;
    if (node->next != nullptr) {
        node->next->prev = fresh;
    } else {
        tail = fresh;
    }
    node->next = fresh;
    size++;
}

// Убрать узел из списка
string DList::removeNode(DNode* node) {
    if (node->prev != nullptr) {
        node->prev->next = node->next;
    } else {
        head = node->next;
    }
    if (node->next != nullptr) {
        node->next->prev = node->prev;
    } else {
        tail = node->prev;
    }
    string value = node->value;
    delete node;
    size--;
    return value;
}

// Добавление

void DList::pushHead(const string& value) {
    DNode* node = new DNode;
    node->value = value;
    node->prev = nullptr;
    node->next = head;
    if (head != nullptr) {
        head->prev = node;
    } else {
        tail = node;
    }
    head = node;
    size++;
}

void DList::pushTail(const string& value) {
    if (tail == nullptr) {
        pushHead(value);
    } else {
        insertAfterNode(tail, value);
    }
}

void DList::insertBefore(const string& target, const string& value) {
    DNode* node = findNode(target);
    if (node->prev == nullptr) {
        pushHead(value);
    } else {
        insertAfterNode(node->prev, value);
    }
}

void DList::insertAfter(const string& target, const string& value) {
    insertAfterNode(findNode(target), value);
}

// Удаление

string DList::delHead() {
    if (head == nullptr) error("список пуст");
    return removeNode(head);
}

string DList::delTail() {
    if (head == nullptr) error("список пуст");
    return removeNode(tail);
}

string DList::delBefore(const string& target) {
    DNode* node = findNode(target);
    if (node->prev == nullptr) error("перед '" + target + "' нет элементов");
    return removeNode(node->prev);
}

string DList::delAfter(const string& target) {
    DNode* node = findNode(target);
    if (node->next == nullptr) error("после '" + target + "' нет элементов");
    return removeNode(node->next);
}

string DList::delValue(const string& value) {
    return removeNode(findNode(value));
}

// Поиск и чтение
int DList::find(const string& value) const {
    int index = 0;
    for (DNode* cur = head; cur != nullptr; cur = cur->next) {
        if (cur->value == value) return index;
        index++;
    }
    return -1;
}

string DList::get(int index) const {
    if (index >= size) {
        error("индекс " + to_string(index) + " вне списка (длина " + to_string(size) + ")");
    }
    DNode* cur = head;
    for (int i = 0; i < index; i++) {
        cur = cur->next;
    }
    return cur->value;
}

string DList::print() const {
    if (head == nullptr) return "(пусто)";
    string result;
    for (DNode* cur = head; cur != nullptr; cur = cur->next) {
        if (cur != head) result += " <-> ";
        result += cur->value;
    }
    return result;
}

// Идём с хвоста по ссылкам prev
string DList::printReverse() const {
    if (tail  == nullptr) return "(пусто)";
    string result;
    for (DNode* cur = tail; cur != nullptr; cur = cur->prev) {
        if (cur != tail) result += " <-> ";
        result += cur->value;
    }
    return result;
}

string DList::toText() const {
    string result;
    for (DNode* cur = head; cur != nullptr; cur = cur->next) {
        if (cur != head) result += ' ';
        result += cur->value;
    }
    return result;
}

void DList::clear() {
    while (head != nullptr) {
        DNode* next = head->next;
        delete head;
        head = next;
    }
    tail = nullptr;
    size = 0;
}

// Команды

string DList::command(const string& cmd, const vector<string>& args) {
    if (cmd == "LPUSHHEAD") {
        needArgs(args, 1, "LPUSHHEAD имя значение");
        pushHead(args[0]);
        return args[0];
    }
    if (cmd == "LPUSH" || cmd == "LPUSHTAIL") {
        needArgs(args, 1, cmd + " имя значение");
        pushTail(args[0]);
        return args[0];
    }
    if (cmd == "LINSERTBEFORE") {
        needArgs(args, 2, "LINSERTBEFORE имя цель значение");
        insertBefore(args[0], args[1]);
        return args[1];
    }
    if (cmd == "LINSERTAFTER") {
        needArgs(args, 2, "LINSERTAFTER имя цель значение");
        insertAfter(args[0], args[1]);
        return args[1];
    }
    if (cmd == "LDELHEAD") {
        needArgs(args, 0, "LDELHEAD имя");
        return delHead();
    }
    if (cmd == "LDELTAIL") {
        needArgs(args, 0, "LDELTAIL имя");
        return delTail();
    }
    if (cmd == "LDELBEFORE") {
        needArgs(args, 1, "LDELBEFORE имя цель");
        return delBefore(args[0]);
    }
    if (cmd == "LDELAFTER") {
        needArgs(args, 1, "LDELAFTER имя цель");
        return delAfter(args[0]);
    }
    if (cmd == "LDEL") {
        needArgs(args, 1, "LDEL имя значение");
        return delValue(args[0]);
    }
    if (cmd == "LFIND") {
        needArgs(args, 1, "LFIND имя значение");
        return to_string(find(args[0]));
    }
    if (cmd == "LGET") {
        needArgs(args, 1, "LGET имя индекс");
        return get(toIndex(args[0]));
    }
    if (cmd == "LPRINTREV") {
        needArgs(args, 0, "LPRINTREV имя");
        return printReverse();
    }
    error("неизвестная команда " + cmd);
}
