// UI/main.cpp — интерфейс командной строки (главный файл программы)

// Запуск:  ./dbms --file file.data --query 'SPUSH mystack item'

// Формат файла — одна структура на строку:  ТИП имя аргументы
#include <cctype>
#include <fstream>
#include <map>
#include <sstream>

#include "../core/array.h"
#include "../core/dlist.h"
#include "../core/flist.h"
#include "../core/queue.h"
#include "../core/stack.h"
#include "../core/tree.h"
#include "../core/hash.h"   // HASH
#include "../core/storage.h"


// Все структуры хранятся по именам: имя - структура
map<string, Array> arrays;
map<string, FList> flists;
map<string, DList> dlists;
map<string, Stack> stacks;
map<string, Queue> queues;
map<string, Tree> trees;
map<string, Hash> hashes;   // HASH


vector<string> split(const string& line) {
    vector<string> words;
    istringstream in(line);
    string word;
    while (in >> word) words.push_back(word);
    return words;
}


string toUpper(string text) {
    for (char& c : text) c = char(toupper((unsigned char)c));
    return text;
}

// типа структура с таким именем
string typeOf(const string& name) {
    if (arrays.count(name)) return "ARRAY";
    if (flists.count(name)) return "FLIST";
    if (dlists.count(name)) return "DLIST";
    if (stacks.count(name)) return "STACK";
    if (queues.count(name)) return "QUEUE";
    if (trees.count(name)) return "TREE";
    if (hashes.count(name)) return "HASH";   // HASH
    return "";
}

// Работа с файлом

// Файл .bin — бинарный формат, иначе текстовый
bool isBinary(const string& fileName) {
    return fileName.size() > 4 && fileName.substr(fileName.size() - 4) == ".bin";
}

// Одна строка базы: w[0] — тип, w[1] — имя, дальше элементы
void loadRow(const vector<string>& w) {
    if (w.size() < 2) return;
    const string& type = w[0];
    const string& name = w[1];

    if (type == "ARRAY") {
        Array& a = arrays[name];  // [name] создаёт пустую структуру
        for (size_t i = 2; i < w.size(); i++) a.push(w[i]);
    } else if (type == "FLIST") {
        FList& f = flists[name];
        for (size_t i = 2; i < w.size(); i++) f.pushTail(w[i]);
    } else if (type == "DLIST") {
        DList& d = dlists[name];
        for (size_t i = 2; i < w.size(); i++) d.pushTail(w[i]);
    } else if (type == "STACK") {
        Stack& s = stacks[name];
        // стек записан от вершины ко дну, поэтому кладём с конца
        for (size_t i = w.size(); i > 2; i--) s.push(w[i - 1]);
    } else if (type == "QUEUE") {
        Queue& q = queues[name];
        for (size_t i = 2; i < w.size(); i++) q.push(w[i]);
    } else if (type == "TREE") {
        Tree& t = trees[name];
        t.load(vector<string>(w.begin() + 2, w.end()));
    } else if (type == "HASH") {   // HASH
        Hash& h = hashes[name];
        // пары ключ-значение идут подряд: key value key value ...
        for (size_t i = 2; i + 1 < w.size(); i += 2) {
            h.set(w[i], w[i + 1]);
        }
    }
}

void loadFile(const string& fileName) {
    if (isBinary(fileName)) {
        for (const vector<string>& row : readBinary(fileName)) loadRow(row);
        return;
    }
    ifstream file(fileName);
    string line;
    while (getline(file, line)) loadRow(split(line));
}

// строка в файл: "ТИП имя элементы"
string makeLine(const string& type, const string& name, const string& data) {
    if (data.empty()) return type + " " + name + "\n";
    return type + " " + name + " " + data + "\n";
}


string allToText() {
    string text;
    for (auto& it : arrays) text += makeLine("ARRAY", it.first, it.second.toText());
    for (auto& it : flists) text += makeLine("FLIST", it.first, it.second.toText());
    for (auto& it : dlists) text += makeLine("DLIST", it.first, it.second.toText());
    for (auto& it : stacks) text += makeLine("STACK", it.first, it.second.toText());
    for (auto& it : queues) text += makeLine("QUEUE", it.first, it.second.toText());
    for (auto& it : trees) text += makeLine("TREE", it.first, it.second.toText());
    for (auto& it : hashes) text += makeLine("HASH", it.first, it.second.toText());  // HASH
    return text;
}

void saveFile(const string& fileName) {
    if (isBinary(fileName)) {
        vector<vector<string>> rows;
        istringstream in(allToText());
        string line;
        while (getline(in, line)) rows.push_back(split(line));
        writeBinary(fileName, rows);
        return;
    }
    ofstream file(fileName);
    file << allToText();
}



// Выполнение команды

string runCommand(const string& query) {
    vector<string> words = split(query);
    if (words.size() < 2) error("запрос должен быть: КОМАНДА имя [аргументы]");

    string cmd = toUpper(words[0]);              // например SPUSH
    if (cmd == "ISMEMBER") cmd = "TGET";         // примере из методички
    string name = words[1];                      // имя
    vector<string> args(words.begin() + 2, words.end());  // аргументы
    string type = typeOf(name);                  // есть ли такая структура

    if (cmd == "PRINT") {
        needArgs(args, 0, "PRINT имя");
        if (type == "ARRAY") return arrays[name].print();
        if (type == "FLIST") return flists[name].print();
        if (type == "DLIST") return dlists[name].print();
        if (type == "STACK") return stacks[name].print();
        if (type == "QUEUE") return queues[name].print();
        if (type == "TREE") return trees[name].print();
        if (type == "HASH") return hashes[name].print();   // HASH
        error("структура " + name + " не найдена");
    }


    string cmdType;
    switch (cmd[0]) {
        case 'M': cmdType = "ARRAY"; break;
        case 'F': cmdType = "FLIST"; break;
        case 'L': cmdType = "DLIST"; break;
        case 'S': cmdType = "STACK"; break;
        case 'Q': cmdType = "QUEUE"; break;
        case 'T': cmdType = "TREE"; break;
        case 'H': cmdType = "HASH"; break;    // HASH
        default: error("неизвестная команда " + cmd);
    }

    if (type == "") {
        bool adds = cmd.find("PUSH") != string::npos ||
                    cmd.find("INSERT") != string::npos ||
                    cmd == "MCREATE" || cmd == "HCREATE" || cmd == "HSET";   // HASH
        if (!adds) error("структура - " + name + "- не найдена");
    } else if (type != cmdType) {
        error("имя - " + name + " имеет тип " + type + " команда " + cmd + " к нему не подходит");
    } else if (cmd == "MCREATE" || cmd == "HCREATE") {   // HASH
        error("структура - " + name + " - уже существует");
    }


    if (cmdType == "ARRAY") return arrays[name].command(cmd, args);
    if (cmdType == "FLIST") return flists[name].command(cmd, args);
    if (cmdType == "DLIST") return dlists[name].command(cmd, args);
    if (cmdType == "STACK") return stacks[name].command(cmd, args);
    if (cmdType == "QUEUE") return queues[name].command(cmd, args);
    if (cmdType == "TREE")  return trees[name].command(cmd, args);
    return hashes[name].command(cmd, args);   // HASH
}



int main(int argc, char* argv[]) {
    string fileName;
    string query;

    // Аргументы идут парами: --file имя_файла --query 'запрос'
    for (int i = 1; i + 1 < argc; i += 2) {
        string key = argv[i];
        if (key == "--file") fileName = argv[i + 1];
        if (key == "--query") query = argv[i + 1];
    }
    if (fileName.empty() || query.empty()) {
        cout << "Запуск: ./dbms --file file.data --query 'SPUSH mystack item'" << endl;
        return 1;
    }



    loadFile(fileName);
    string before = allToText();       // как было до команды
    string answer = runCommand(query);
    if (allToText() != before) {       // записываем файл, только если что-то изменилось
        saveFile(fileName);
    }
    cout << answer << endl;
    return 0;
}