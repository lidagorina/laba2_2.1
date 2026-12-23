/*tree.h — Complete Binary Tree (команды на букву T).

левый потомок в ячейке 2*i+1
правый потомок в ячейке 2*i+2
родитель в ячейке (i-1)/2*/

#ifndef TREE_H
#define TREE_H

#include "common.h"

struct TNode {
    string value;
    TNode* left = nullptr;   // левый потомок
    TNode* right = nullptr;  // правый потомок
};

class Tree {
public:
    Tree();
    ~Tree();

    void insert(const string& value);
    void insertAt(int index, const string& value);
    bool contains(const string& value) const;
    bool isComplete() const;
    bool isFull() const;
    bool isEmpty() const;

    string drawUpright() const;
    string print() const;
    string toText() const;
    void load(const vector<string>& items);
    void clear();

    string command(const string& cmd, const vector<string>& args);

private:
    TNode* root;

    TNode* nodeAt(int i) const;
    bool has(int i) const;
    int count() const;
    void attach(int i, const string& value);
};

#endif
