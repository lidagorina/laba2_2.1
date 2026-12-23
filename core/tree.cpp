// tree.cpp — Complete Binary Tree на массиве
#include "tree.h"

Tree::Tree() : root(nullptr) {}

Tree::~Tree() {
    clear();
}

bool Tree::isEmpty() const {
    return root == nullptr;
}
#include <queue>


static const char* EMPTY = "#";  // пустая ячейка

// Создать новый узел
TNode* Tree::nodeAt(int i) const {
    if (i == 0) return root;
    TNode* parent = nodeAt((i - 1) / 2);
    if (parent == nullptr) return nullptr;
    return (i % 2 == 1) ? parent->left : parent->right;  // вернуть левого ребёнка родителя или правого
}

// Есть ли узел в ячейке i
bool Tree::has(int i) const {
    return nodeAt(i) != nullptr;
}

// Самый большой номер узла в поддереве
static int lastIndex(TNode* node, int i) {
    if (node == nullptr) return -1;
    int best = i;
    int l = lastIndex(node->left, 2 * i + 1);
    int r = lastIndex(node->right, 2 * i + 2);
    if (l > best) best = l;
    if (r > best) best = r;
    return best;
}

// размер
int Tree::count() const {
    return lastIndex(root, 0) + 1;
}

//новый узел на место с номером i 
void Tree::attach(int i, const string& value) {
    TNode* node = new TNode;
    node->value = value;
    if (i == 0) {
        root = node;
    } else if (i % 2 == 1) {
        nodeAt((i - 1) / 2)->left = node; //нечётный - левый ребёнок родителя
    } else {
        nodeAt((i - 1) / 2)->right = node; // чётный  правый ребёнок родителя
    }
    
}


// Вставка в первую свободную ячейку (по уровням, слева направо)
void Tree::insert(const string& value) {
    if (value == EMPTY) error("значение '#' занято под пустые ячейки");
    for (int i = 0; i <= count(); i++) {
        if (!has(i) && (i == 0 || has((i - 1) / 2))) {
            attach(i, value);
            return;
        }
    }
}

// Вставка на конкретное место
void Tree::insertAt(int index, const string& value) {
    if (value == EMPTY) error("значение '#' занято под пустые ячейки");
    if (has(index)) error("ячейка " + to_string(index) + " уже занята");
    if (index > 0 && !has((index - 1) / 2)) {
        error("у ячейки " + to_string(index) + " нет родителя");
    }
    attach(index, value);
}

// O(n)
bool Tree::contains(const string& value) const {
    for (int i = 0; i < count(); i++) {
        if (has(i) && nodeAt(i)->value == value) return true;
    }
    return false;
}


bool Tree::isComplete() const {
    bool emptySeen = false;
    for (int i = 0; i < count(); i++) {
        if (!has(i)) {
            emptySeen = true;
        } else if (emptySeen) {
            return false;
        }
    }
    return true;
}


bool Tree::isFull() const {
    for (int i = 0; i < count(); i++) {
        if (has(i) && has(2 * i + 1) != has(2 * i + 2)) {
            return false;
        }
    }
    return true;
}


// Рисуем дерево
string Tree::drawUpright() const {
    if (!has(0)) return "(пусто)";

    int height = 0;                       // число уровней
    while ((1 << height) - 1 < count()) height++;

    int width = 1;                        // ширина самого длинного значения
    for (int i = 0; i < count(); i++)
        if (has(i) && (int)nodeAt(i)->value.size() > width) width = nodeAt(i)->value.size();
    int slot = width + 2;                 // ширина клетки чтобы все было видно
    int lineLen = (1 << (height - 1)) * slot;
    string out;
    for (int level = 0; level < height; level++) {
        int first = (1 << level) - 1;          // номер первого узла уровня
        int span = 1 << (height - 1 - level);  // сколько листьев под узлом
        string values(lineLen, ' ');
        string branches(lineLen, ' ');
        for (int j = 0; j < (1 << level); j++) {
            int i = first + j;
            if (!has(i)) continue;
            int center = (2 * j + 1) * span * slot / 2;
            const string& v = nodeAt(i)->value;
            values.replace(center - (int)v.size() / 2, v.size(), v);
            int step = span * slot / 4;        // ребенок в середине половины участка
            if (has(2 * i + 1)) branches[center - step] = '/';
            if (has(2 * i + 2)) branches[center + step] = '\\';
        }
        while (!values.empty() && values.back() == ' ') values.pop_back();
        while (!branches.empty() && branches.back() == ' ') branches.pop_back();
        out += values + "\n";
        if (level + 1 < height && !branches.empty()) out += branches + "\n";
    }
    return out;
}

string Tree::print() const {
    if (!has(0)) return "(пусто)";
    string out = root->value + " [0]\n";
    out += "\n" + drawUpright();
    return out + "По уровням: " + toText();
}


string Tree::toText() const {
    string result;
    for (int i = 0; i < count(); i++) {
        if (i > 0) result += ' ';
        result += has(i) ? nodeAt(i)->value : EMPTY;
    }
    return result;
}

void Tree::load(const vector<string>& items) {
    for (size_t i = 0; i < items.size(); i++) {
        if (items[i] != EMPTY) insertAt(int(i), items[i]);
    }
}

static void freeNode(TNode* node) {
    if (node == nullptr) return;
    freeNode(node->left);
    freeNode(node->right);
    delete node;
}

void Tree::clear() {
    freeNode(root);
    root = nullptr;
}


string Tree::command(const string& cmd, const vector<string>& args) {
    if (cmd == "TINSERT") {
        needArgs(args, 1, "TINSERT имя значение");
        insert(args[0]);
        return args[0];
    }
    if (cmd == "TDRAW") {
    needArgs(args, 0, "TDRAW имя");
    return drawUpright();
    }   
    if (cmd == "TINSERTAT") {
        needArgs(args, 2, "TINSERTAT имя индекс значение");
        insertAt(toIndex(args[0]), args[1]);
        return args[1];
    }
    if (cmd == "TGET") {
        needArgs(args, 1, "TGET имя значение");
        return contains(args[0]) ? "TRUE" : "FALSE";
    }
    if (cmd == "TISCOMPLETE") {
        needArgs(args, 0, "TISCOMPLETE имя");
        return isComplete() ? "TRUE" : "FALSE";
    }
    if (cmd == "TISFULL") {
        needArgs(args, 0, "TISFULL имя");
        return isFull() ? "TRUE" : "FALSE";
    }
    error("неизвестная команда " + cmd);
}
