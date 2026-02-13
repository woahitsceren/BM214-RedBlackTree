// rbtree.h
#ifndef RBTREE_H
#define RBTREE_H

// Kırmızı ve Siyah renkler
enum Color { RED, BLACK };

// Red-Black Tree düğüm yapısı
struct RBTNode {
    char name[50];                    // Düğüm ismi (string karakter dizisi)
    Color color;                     // Rengi: RED veya BLACK
    RBTNode *left, *right, *parent; // Sol, sağ ve ebeveyn göstergeleri
    int discovery_time;             // DFS keşif zamanı
    int finish_time;                // DFS bitiş zamanı
};

// Red-Black Tree sınıfı
class RBTree {
private:
    RBTNode *root; // Kök düğüm
    int time;      // DFS için zaman sayacı

    // Yardımcı fonksiyonlar
    void rotateLeft(RBTNode *x);           // Sol dönüş
    void rotateRight(RBTNode *y);          // Sağ dönüş
    void fixInsert(RBTNode *z);            // Eklemeden sonra dengeleme
    void transplant(RBTNode *u, RBTNode *v); // Alt ağaç değiştirme
    void fixDelete(RBTNode *x);            // Silmeden sonra dengeleme
    RBTNode* treeMinimum(RBTNode *node);   // Minimum değeri bulma (silmede kullanılır)
    void dfsHelper(RBTNode *node);         // DFS zaman atama
    void printHelper(RBTNode *node, int depth); // Ağaç yapısını bastırma
    void printDFSResults(RBTNode* node);   // DFS sonuçlarını bastırma
    RBTNode* queryHelper(RBTNode* node, int d, int f); // DFS zamanlarına göre düğüm bulma
    RBTNode* search(const char *name);     // İsme göre düğüm arama (silme için)

public:
    RBTree() : root(nullptr), time(1) {}   // Kurucu

    // Ana işlemler
    void insert(const char *name);         // Düğüm ekleme
    void deleteNode(const char *name);     // Düğüm silme
    void dfs();                            // DFS başlat
    RBTNode* query(int d, int f);          // DFS zamanlarına göre düğüm sorgulama
    void print_rbt();                      // Ağaç yapısını yazdır
};

#endif
