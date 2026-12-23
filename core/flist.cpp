// flist.cpp — односвязный список
#include "flist.h"

FList::FList() : head(nullptr), tail(nullptr), size(0) {}

FList::~FList() {
    clear();
}

int FList::getSize() const {
    return size;
}

// Создать новый узел
static FNode* newNode(const string& value, FNode* next) {
    FNode* node = new FNode;
    node->value = value;
    node->next = next;
    return node;
}

// Найти узел по значению
FNode* FList::findNode(const string& value) const {
    for (FNode* cur = head; cur != nullptr; cur = cur->next) {
        if (cur->value == value) return cur;
    }
    error("элемент - " + value + " -  не найден");
}

// Найти узел, который стоит перед node
FNode* FList::prevOf(FNode* node) const {
    FNode* cur = head;
    while (cur->next != node) {
        cur = cur->next;
    }
    return cur;
}

// Вставить новый узел сразу после node
void FList::insertAfterNode(FNode* node, const string& value) {
    node->next = newNode(value, node->next);
    if (node == tail) tail = node->next;
    size++;
}

// Убрать узел node из списка, удалить его и вернуть значение
string FList::removeNode(FNode* node) {
    if (node == head) {
        head = node->next;
        if (head == nullptr) tail = nullptr;
    } else {
        FNode* prev = prevOf(node);
        prev->next = node->next; 
        if (node == tail) tail = prev;
    }
    string value = node->value;
    delete node;
    size--;
    return value;
}

// Добавление

void FList::pushHead(const string& value) {
    head = newNode(value, head);
    if (tail == nullptr) tail = head;
    size++;
}

void FList::pushTail(const string& value) {
    if (tail == nullptr) {
        pushHead(value);
    } else {
        insertAfterNode(tail, value);
    }
}

void FList::insertBefore(const string& target, const string& value) {
    FNode* node = findNode(target);
    if (node == head) {
        pushHead(value);
    } else {
        insertAfterNode(prevOf(node), value);
    }
}

void FList::insertAfter(const string& target, const string& value) {
    insertAfterNode(findNode(target), value);
}

//  Удаление 

string FList::delHead() {
    if (head == nullptr) error("список пуст");
    return removeNode(head);
}

string FList::delTail() {
    if (head == nullptr) error("список пуст");
    return removeNode(tail);
}

string FList::delBefore(const string& target) {
    FNode* node = findNode(target);
    if (node == head) error("перед - " + target + " -  нет элементов");
    return removeNode(prevOf(node));
}

string FList::delAfter(const string& target) {
    FNode* node = findNode(target);
    if (node->next == nullptr) error("после - " + target + " -  нет элементов");
    return removeNode(node->next);
}

string FList::delValue(const string& value) {
    return removeNode(findNode(value));
}

// Поиск и чтение 

int FList::find(const string& value) const {
    int index = 0;
    for (FNode* cur = head; cur != nullptr; cur = cur->next) {
        if (cur->value == value) return index;
        index++;
    }
    return -1;
}

string FList::get(int index) const {
    if (index >= size) {
        error("индекс " + to_string(index) + " вне списка - длина " + to_string(size));
    }
    FNode* cur = head;
    for (int i = 0; i < index; i++) {
        cur = cur->next;
    }
    return cur->value;
}

string FList::print() const {
    if (head == nullptr) return "(пусто)";
    string result;
    for (FNode* cur = head; cur != nullptr; cur = cur->next) {
        if (cur != head) result += " -> ";
        result += cur->value;
    }
    return result;
}

// сначала выводим всё, что после узла, потом сам узел
static void printBackwards(FNode* node, string& result) {
    if (node == nullptr) return;
    printBackwards(node->next, result);
    if (!result.empty()) result += " -> ";
    result += node->value;
}

string FList::printReverse() const {
    if (head == nullptr) return "(пусто)";
    string result;
    printBackwards(head, result);
    return result;
}

string FList::toText() const {
    string result;
    for (FNode* cur = head; cur != nullptr; cur = cur->next) {
        if (cur != head) result += ' ';
        result += cur->value;
    }
    return result;
}

void FList::clear() {
    while (head != nullptr) {
        FNode* next = head->next;
        delete head;
        head = next;
    }
    tail = nullptr;
    size = 0;
}

// Команды
string FList::command(const string& cmd, const vector<string>& args) {
    if (cmd == "FPUSHHEAD") {
        needArgs(args, 1, "FPUSHHEAD имя значение");
        pushHead(args[0]);
        return args[0];
    }
    if (cmd == "FPUSH" || cmd == "FPUSHTAIL") {
        needArgs(args, 1, cmd + " имя значение");
        pushTail(args[0]);
        return args[0];
    }
    if (cmd == "FINSERTBEFORE") {
        needArgs(args, 2, "FINSERTBEFORE имя цель значение");
        insertBefore(args[0], args[1]);
        return args[1];
    }
    if (cmd == "FINSERTAFTER") {
        needArgs(args, 2, "FINSERTAFTER имя цель значение");
        insertAfter(args[0], args[1]);
        return args[1];
    }
    if (cmd == "FDELHEAD") {
        needArgs(args, 0, "FDELHEAD имя");
        return delHead();
    }
    if (cmd == "FDELTAIL") {
        needArgs(args, 0, "FDELTAIL имя");
        return delTail();
    }
    if (cmd == "FDELBEFORE") {
        needArgs(args, 1, "FDELBEFORE имя цель");
        return delBefore(args[0]);
    }
    if (cmd == "FDELAFTER") {
        needArgs(args, 1, "FDELAFTER имя цель");
        return delAfter(args[0]);
    }
    if (cmd == "FDEL") {
        needArgs(args, 1, "FDEL имя значение");
        return delValue(args[0]);
    }
    if (cmd == "FFIND") {
        needArgs(args, 1, "FFIND имя значение");
        return to_string(find(args[0]));
    }
    if (cmd == "FGET") {
        needArgs(args, 1, "FGET имя индекс");
        return get(toIndex(args[0]));
    }
    if (cmd == "FPRINTREV") {
        needArgs(args, 0, "FPRINTREV имя");
        return printReverse();
    }
    error("неизвестная команда " + cmd);
}
