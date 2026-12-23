#include"hash.h"

Hash::Hash() : buckets(nullptr), capacity(0), size(0) {}

Hash::~Hash() {
    clear();
}

int Hash::getCapacity() const {
    return capacity;
}


static int hashFunc(const string& key, int capacity) {
    unsigned long long h = 0;
    for (char c : key) {
        h = (h * 31 + (unsigned char)c) % (unsigned long long)capacity;
    }
    return (int)h;
}

void Hash::rehash() {
    int oldCap = capacity;
    HNode** oldBuckets = buckets;

    int newCap = (oldCap == 0) ? 8 : oldCap * 2;   // начальный размер 8
    HNode** newBuckets = new HNode*[newCap];
    for (int i = 0; i < newCap; i++) newBuckets[i] = nullptr;

    for (int i = 0; i < oldCap; i++) {
        HNode* cur = oldBuckets[i];
        while (cur != nullptr) {
            HNode* next = cur->next;
            int idx = hashFunc(cur->key, newCap);
            cur->next = newBuckets[idx];          // вставляем в голову цепочки
            newBuckets[idx] = cur;
            cur = next;
        }
    }

    delete[] oldBuckets;
    buckets = newBuckets;
    capacity = newCap;

}

HNode* Hash::findNode(const string& key) const {
    if(capacity == 0) return nullptr;
    
    int idx = hashFunc(key, capacity);
    HNode* cur = buckets[idx];
    while (cur != nullptr) {
        if (cur->key == key) return cur;
        cur = cur->next;
    }
    return nullptr;
}


void Hash::set(const string& key, const string& value) {
    if(key.empty()) error ("ключ не может быть пустым");

    if(capacity == 0) rehash();

    HNode* found = findNode(key);
    if( found != nullptr) {
        found->value = value;
        return;
    }

    if (size >= capacity) rehash();

    int idx = hashFunc(key, capacity);
    HNode* node = new HNode;
    node->key = key;
    node->value=value;
    node->next = buckets[idx];
    buckets[idx] = node;
    size++;



}

string Hash::get(const string& key) const {
    HNode* node = findNode(key);

    if(node == nullptr) error ("ключ " + key +" не найден");

    return node->value;

}

bool Hash::contains(const string& key) const {
    HNode* node = findNode(key);

    if(node == nullptr) return false;

    return true;

}           

string Hash::remove(const string& key) {
    if(capacity == 0) error ("ключ " + key +" не найден");

    int idx = hashFunc(key, capacity);

    HNode* cur = buckets[idx];

    HNode* prev = nullptr;
    
    while(cur != nullptr){
        if(cur->key == key) {
            string removed_value = cur->value;
            if (prev == nullptr) {
                buckets[idx] = cur-> next;
            } else {
                prev->next = cur->next;
            }
            delete cur;
            size--;
            return removed_value;
        }

        prev = cur;
        cur = cur->next;
    }

    error("ключ " + key +" не найден");

    
}  

int Hash::getSize() const {
    return size;
}                                 

// Для экрана: {a: 1, b: 2}
string Hash::print() const {
    string result = "{";
    bool first = true;
    for (int i = 0; i < capacity; i++) {
        HNode* cur = buckets[i];
        while (cur != nullptr) {
            if (!first) result += ", ";
            result += cur->key + ": " + cur->value;
            first = false;
            cur = cur->next;
        }
    }
    return result + "}";
}

string Hash::toText() const {
    string result;
    bool first = true;
    for (int i = 0; i < capacity; i++) {
        HNode* cur = buckets[i];
        while (cur != nullptr) {
            if (!first) result += ' ';
            result += cur->key + " " + cur->value;
            first = false;
            cur = cur->next;
        }
    }
    return result;
} // для файла:   a 1 b 2


void Hash::clear() {
    if (buckets != nullptr) {
        for (int i = 0; i < capacity; i++) {
            HNode* cur = buckets[i];
            while (cur != nullptr) {
                HNode* next = cur->next;
                delete cur;
                cur = next;
            }
        }
        delete[] buckets;
    }
    buckets = nullptr;
    capacity = 0;
    size = 0;
}       // освободить память

string Hash::command(const string& cmd, const vector<string>& args) {
    if (cmd == "HCREATE") {
        needArgs(args, 0, "HCREATE имя");
        return "OK - создали";
    }
    if (cmd == "HSET") {
        needArgs(args, 2, "HSET имя ключ значение");
        set(args[0], args[1]);
        return args[1];
    }
    if (cmd == "HGET") {
        needArgs(args, 1, "HGET имя ключ");
        return get(args[0]);
    }
    if (cmd == "HCONTAINS") {
        needArgs(args, 1, "HCONTAINS имя ключ");
        return contains(args[0]) ? "TRUE" : "FALSE";
    }
    if (cmd == "HDEL") {
        needArgs(args, 1, "HDEL имя ключ");
        return remove(args[0]);
    }
    if (cmd == "HSIZE") {
        needArgs(args, 0, "HSIZE имя");
        return to_string(getSize());
    }
    if (cmd == "HPRINT") {
        needArgs(args, 0, "HPRINT имя");
        return print();
    }
    if (cmd == "HTOTEXT") {
        needArgs(args, 0, "HTOTEXT имя");
        return toText();
    }
    error("неизвестная команда " + cmd);
}
