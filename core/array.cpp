// array.cpp —  массив
#include "array.h"

Array::Array() : data(nullptr), size(0), capacity(0) {}

Array::~Array() {
    clear();
}

int Array::getSize() const {
    return size;
}

int Array::getCapacity() const {
    return capacity;
}

// Увеличить память в 2 раза
void Array::grow() {
    int newCapacity = (capacity == 0) ? 4 : capacity * 2;
    string* newData = new string[newCapacity];
    for (int i = 0; i < size; i++) {
        newData[i] = data[i];
    }
    delete[] data;
    data = newData;
    capacity = newCapacity;
}

void Array::checkIndex(int index) const {
    if (index >= size) {
        error("индекс " + to_string(index) + " вне массива - длина " + to_string(size));
    }
}

// O(1) в среднем: обычно просто кладём в свободную ячейку
void Array::push(const string& value) {
    if (size == capacity) grow();
    data[size] = value;
    size++;
}

// O(n): элементы правее индекса сдвигаются на одну ячейку вправо
void Array::insert(int index, const string& value) {
    if (index > size) {
        error("индекс " + to_string(index) + " вне массива - длина " + to_string(size));
    }
  
    if (size == capacity) grow();
    for (int i = size; i > index; i--) {
        data[i] = data[i - 1];
    }
    data[index] = value;
    size++;
}

// O(1): сразу берём ячейку по номеру
string Array::get(int index) const {
    checkIndex(index);
    return data[index];
}

// O(1)
void Array::set(int index, const string& value) {
    checkIndex(index);
    data[index] = value;
}

// O(n): элементы правее индекса сдвигаются на одну ячейку влево
string Array::remove(int index) {
    checkIndex(index);
    string removed = data[index];
    for (int i = index; i < size - 1; i++) {
        data[i] = data[i + 1];
    }
    size--;
    return removed;
}

string Array::print() const {
    string result = "[";
    for (int i = 0; i < size; i++) {
        if (i > 0){
            result += ", ";
        }
        result += data[i];
    }
    return result + "]" + " - красивый вывод";
}

string Array::toText() const {
    string result;
    for (int i = 0; i < size; i++) {
        if (i > 0) result += ' ';
        result += data[i];
    }
    return result;
}

void Array::clear() {
    delete[] data;
    data = nullptr;
    size = 0;
    capacity = 0;
}

string Array::command(const string& cmd, const vector<string>& args) {
    if (cmd == "MCREATE") {
        needArgs(args, 0, "MCREATE имя");
        return "OK - создали";
    } else if (cmd == "MPUSH") {
        needArgs(args, 1, "MPUSH имя значение");
        push(args[0]);
        return args[0];
    } else if (cmd == "MINSERT") {
        needArgs(args, 2, "MINSERT имя индекс значение");
        insert(toIndex(args[0]), args[1]);
        return args[1];
    } else if (cmd == "MGET") {
        needArgs(args, 1, "MGET имя индекс");
        return get(toIndex(args[0]));
    } else if (cmd == "MSET") {
        needArgs(args, 2, "MSET имя индекс значение");
        set(toIndex(args[0]), args[1]);
        return args[1];
    }else if (cmd == "MDEL") {
        needArgs(args, 1, "MDEL имя индекс");
        return remove(toIndex(args[0]));
    }else if (cmd == "MLEN") {
        needArgs(args, 0, "MLEN имя");
        return to_string(size);
    }
    error("неизвестная команда " + cmd);
}
