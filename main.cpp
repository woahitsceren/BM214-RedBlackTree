// main.cpp - Kullanıcı komutlarını işleyen program başlangıç noktası
#include "rbtree.h"
#include <iostream>
#include <fstream>
#include <string>

#include <cstring>

using namespace std;

// Kullanıcının girdiği komutları işleyen fonksiyon
void processCommand(RBTree& tree, const string& command) {
    cout << "Directive-----------------> " << command << endl;

    if (command == "dfs") {
        tree.dfs(); // DFS zamanlarını atar ve bastırır
    } 
    else if (command == "print-rbt") {
        tree.print_rbt(); // Ağacı girintili biçimde bastırır
    }
    else if (command.find("insert ") == 0) {
        string value = command.substr(7); // "insert " sonrası değeri al
        tree.insert(value.c_str()); // Ekleme işlemi
    }
    else if (command.find("delete ") == 0) {
        string value = command.substr(7); // "delete " sonrası değeri al
        tree.deleteNode(value.c_str()); // Silme işlemi
    }
    else if (command.find("query ") == 0) {
        int d, f;
        // Komuttan d ve f değerlerini ayıkla
        if (sscanf(command.c_str(), "query %d %d", &d, &f) == 2) {
            RBTNode* result = tree.query(d, f); // DFS zamanlarına göre sorgu
            if (result != nullptr) {
                cout << "Output: Node " << result->name 
                     << " (" << (result->color == RED ? "RED" : "BLACK") << ")" << endl;
            } else {
                cout << "Invalid Operation" << endl; // Eşleşme yoksa
            }
        } else {
            cout << "Invalid Operation" << endl; // Hatalı format
        }
    }
    else if (command == "quit") {
        exit(0); // Programdan çıkış
    }
    else {
        cout << "Invalid Operation" << endl; // Geçersiz komut
    }
}

// Programın başlangıç noktası
int main(int argc, char *argv[]) {
    if (argc != 2) { // Komut satırından dosya verilmemişse
        cerr << "Usage: " << argv[0] << " input.txt" << endl;
        return 1;
    }

    RBTree tree;
    ifstream input(argv[1]); // Dosyayı aç
    string line;

    // input.txt dosyasındaki her satırı ağaca ekle (başlangıç durumu)
    while (getline(input, line)) {
        if (!line.empty()) {
            tree.insert(line.c_str());
        }
    }

    // Kullanıcı komutlarını döngü içinde al ve işle
    string command;
    while (true) {
        getline(cin, command);
        processCommand(tree, command);
    }

    return 0;
}