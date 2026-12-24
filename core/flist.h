#ifndef FLIST_H
#define FLIST_H

#include "common.h"

struct FNode {
    string value;
    FNode* next;
};

class FList {
public:
    FList();
    ~FList();

    void pushHead(const string& value);
    void pushTail(const string& value);
    void insertBefore(const string& target, const string& value);
    void insertAfter(const string& target, const string& value);

    string delHead();
    string delTail();
    string delBefore(const string& target);
    string delAfter(const string& target);
    string delValue(const string& value);

    int find(const string& value) const;
    string get(int index) const;
    int getSize() const;
    string print() const;
    string printReverse() const;

    string toText() const;
    void clear();

    string command(const string& cmd, const vector<string>& args);

private:
    FNode* head;
    FNode* tail;
    int size;     // для проверки индекса без обхода

    FNode* findNode(const string& value) const;
    FNode* prevOf(FNode* node) const;
    void insertAfterNode(FNode* node, const string& value);
    string removeNode(FNode* node);
};

#endif
