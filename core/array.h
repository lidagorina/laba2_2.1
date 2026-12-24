#ifndef ARRAY_H
#define ARRAY_H

#include "common.h"

class Array {
public:
    Array();
    ~Array();

    void push(const string& value);
    void insert(int index, const string& value);
    string get(int index) const;
    void set(int index, const string& value);
    string remove(int index);

    int getSize() const;
    int getCapacity() const;
    string print() const;
    string toText() const;
    void clear();

    string command(const string& cmd, const vector<string>& args);

private:
    string* data;
    int size;
    int capacity;  // сколько поместится без расширения

    void grow();
    void checkIndex(int index) const;
};

#endif
