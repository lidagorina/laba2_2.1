#ifndef HASH_H
#define HASH_H

#include "common.h"

struct HNode {
    string key;
    string value;
    HNode* next = nullptr;
};

class Hash {
public:
    Hash();
    ~Hash();

    void set(const string& key, const string& value);
    string get(const string& key) const;
    bool contains(const string& key) const;
    string remove(const string& key);
    int getSize() const;
    int getCapacity() const;

    string print() const;
    string toText() const;
    void clear();

    string command(const string& cmd, const vector<string>& args);

private:
    HNode** buckets; // массив корзин
    int capacity;
    int size;

    void rehash();
    HNode* findNode(const string& key) const;
};

#endif
