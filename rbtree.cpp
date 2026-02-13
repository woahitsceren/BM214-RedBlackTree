// rbtree.cpp - Red-Black Tree işlemleri
#include "rbtree.h"
#include <iostream>
#include <cstring>

#include <vector>
#include <algorithm>
#include <functional>

using namespace std;

// Bu fonksiyon, verilen x düğümüyle sağ çocuğu arasında SOLA dönüş yapar
// Yani x'in sağ çocuğu yukarı çıkar, x sola kayar
void RBTree::rotateLeft(RBTNode *x) {
    RBTNode *y = x->right;           // y: x'in sağ çocuğu
    x->right = y->left;              // x'in yeni sağ çocuğu, y'nin sol çocuğu olur

    // Eğer y'nin bir sol çocuğu varsa, artık onun ebeveyni x olur
    if (y->left != nullptr) {
        y->left->parent = x;
    }

    y->parent = x->parent;           // y'nin ebeveyni artık x'in eski ebeveyni olur

    // Eğer x kök düğümse, y yeni kök olur
    if (x->parent == nullptr) {
        root = y;
    } else if (x == x->parent->left) {  // x, ebeveyninin sol çocuğuyduysa
        x->parent->left = y;
    } else {                            // x, sağ çocuktaysa
        x->parent->right = y;
    }

    y->left = x;                     // x, y'nin sol çocuğu olur
    x->parent = y;                   // x'in ebeveyni artık y olur
}

// Bu fonksiyon, verilen y düğümüyle sol çocuğu arasında SAĞA dönüş yapar
// Yani y'nin sol çocuğu yukarı çıkar, y sağa kayar
void RBTree::rotateRight(RBTNode *y) {
    RBTNode *x = y->left;            // x: y'nin sol çocuğu
    y->left = x->right;              // y'nin yeni sol çocuğu, x'in sağ çocuğu olur

    // Eğer x'in bir sağ çocuğu varsa, artık onun ebeveyni y olur
    if (x->right != nullptr) {
        x->right->parent = y;
    }

    x->parent = y->parent;           // x'in yeni ebeveyni, y'nin eski ebeveyni olur

    // Eğer y kök düğümse, x yeni kök olur
    if (y->parent == nullptr) {
        root = x;
    } else if (y == y->parent->right) { // y sağ çocuktaysa
        y->parent->right = x;
    } else {                            // y sol çocuktaysa
        y->parent->left = x;
    }

    x->right = y;                    // y, x'in sağ çocuğu olur
    y->parent = x;                   // y'nin ebeveyni artık x olur
}


// Red-Black Tree'ye yeni düğüm ekleme fonksiyonu
void RBTree::insert(const char *name) {
    // Eğer aynı isimde bir düğüm varsa, geçersiz işlem
    if (search(name) != nullptr) {
        cout << "Invalid Operation" << endl;
        return;
    }

    // Yeni düğüm oluştur ve RED olarak başlat
    RBTNode *z = new RBTNode();
    strcpy(z->name, name);
    z->color = RED;
    z->left = z->right = z->parent = nullptr;

    RBTNode *y = nullptr; // y: z'nin ebeveyni olacak
    RBTNode *x = root;    // x: geçici kök üzerinden ağaçta gezinme

    // Binary Search Tree (BST) kuralına göre uygun yere yerleştirme
    while (x != nullptr) {
        y = x;
        if (strcmp(z->name, x->name) < 0) {
            x = x->left;
        } else {
            x = x->right;
        }
    }

    // Yeni düğümün ebeveyni y olarak atanır
    z->parent = y;
    if (y == nullptr) {
        root = z; // Ağaç boşsa, yeni düğüm kök olur
    } else if (strcmp(z->name, y->name) < 0) {
        y->left = z; // z, y'nin sol çocuğu olur
    } else {
        y->right = z; // z, y'nin sağ çocuğu olur
    }

    // Ekledikten sonra RBT kurallarını düzelt
    fixInsert(z);
}

// Yeni düğüm eklendikten sonra Red-Black kurallarını düzeltir
void RBTree::fixInsert(RBTNode *z) {
    // Ebeveyni kırmızı olduğu sürece düzeltmeler yapılır
    while (z->parent && z->parent->color == RED) {
        // Eğer ebeveyn sol çocuktaysa
        if (z->parent == z->parent->parent->left) {
            RBTNode *y = z->parent->parent->right; // amca düğüm

            // CASE 1: Amca kırmızı → sadece renk değiştirilir
            if (y && y->color == RED) {
                z->parent->color = BLACK;
                y->color = BLACK;
                z->parent->parent->color = RED;
                z = z->parent->parent; // yukarı çık
            } else {
                // CASE 2: Amca siyah ve z sağ çocuk → sola dön
                if (z == z->parent->right) {
                    z = z->parent;
                    rotateLeft(z);
                }
                // CASE 3: Amca siyah ve z sol çocuk → sağa dön
                z->parent->color = BLACK;
                z->parent->parent->color = RED;
                rotateRight(z->parent->parent);
            }
        } else {
            // Sağ taraf için aynı işlemlerin simetriği
            RBTNode *y = z->parent->parent->left; // amca düğüm

            if (y && y->color == RED) {
                z->parent->color = BLACK;
                y->color = BLACK;
                z->parent->parent->color = RED;
                z = z->parent->parent;
            } else {
                if (z == z->parent->left) {
                    z = z->parent;
                    rotateRight(z);
                }
                z->parent->color = BLACK;
                z->parent->parent->color = RED;
                rotateLeft(z->parent->parent);
            }
        }
    }
    root->color = BLACK; // Kök düğüm her zaman siyah olmalı
}

// DFS (Depth-First Search) işlemini başlatır. Her düğüme keşif ve bitiş zamanları verir.
void RBTree::dfs() {
    time = 1;                  // DFS zamanı 1'den başlatılır
    dfsHelper(root);          // DFS zamanlarını düğümlere yazan yardımcı fonksiyon
    printDFSResults(root);    // DFS sonrası sonuçları ekrana bastırır
}

// DFS sırasıyla ağacı dolaşır ve her düğüme keşif (d) ve bitiş (f) zamanı verir
void RBTree::dfsHelper(RBTNode *node) {
    if (node == nullptr) return;              // Boş düğüm varsa çık
    node->discovery_time = time++;            // Düğüm ilk ziyaret edildiğinde keşif zamanı verilir
    dfsHelper(node->left);                    // Önce sol alt ağaç gezilir
    dfsHelper(node->right);                   // Sonra sağ alt ağaç gezilir
    node->finish_time = time++;               // Çocuklar gezildikten sonra bitiş zamanı verilir
}

void RBTree::printDFSResults(RBTNode* node) {
    if (node == nullptr) return;

    // Tüm düğümleri bir vektörde topla
    std::vector<RBTNode*> nodes;
    std::function<void(RBTNode*)> collect = [&](RBTNode* n) {
        if (!n) return;
        nodes.push_back(n);
        collect(n->left);
        collect(n->right);
    };
    collect(node);

    // Discovery time'a göre sırala
    std::sort(nodes.begin(), nodes.end(), [](RBTNode* a, RBTNode* b) {
        return a->discovery_time < b->discovery_time;
    });

    // Bastır
    for (RBTNode* n : nodes) {
        std::cout << n->name << " (" << (n->color == RED ? "RED" : "BLACK")
                  << "): d=" << n->discovery_time
                  << ", f=" << n->finish_time << std::endl;
    }
}

// Ağacı terminalde girintili bir şekilde bastırır
void RBTree::print_rbt() {
    printHelper(root, 0);  // printHelper fonksiyonu kullanılır, başlangıç derinlik 0
}

// Her düğüm için uygun sayıda girinti koyarak ismi ve rengini yazdırır
void RBTree::printHelper(RBTNode *node, int depth) {
    if (node == nullptr) return;
    for (int i = 0; i < depth; i++) cout << ". ";  // Derinlik kadar nokta bastır
    cout << node->name << " (" << (node->color == RED ? "RED" : "BLACK") << ")" << endl;
    printHelper(node->left, depth + 1);             // Sol alt ağacı bastır
    printHelper(node->right, depth + 1);            // Sağ alt ağacı bastır
}

// DFS zamanlarına göre düğüm arar (d: keşif, f: bitiş zamanı)
RBTNode* RBTree::query(int d, int f) {
    return queryHelper(root, d, f);  // kökten başlayarak yardımcı fonksiyonu çağır
}

// DFS zamanlarına göre uygun düğüm aranır (d == discovery, f == finish time)
RBTNode* RBTree::queryHelper(RBTNode* node, int d, int f) {
    if (node == nullptr) return nullptr;  // boşsa bulunamaz
    if (node->discovery_time == d && node->finish_time == f) return node;  // eşleşirse döndür

    RBTNode* left = queryHelper(node->left, d, f);  // önce sol tarafta ara
    if (left) return left;
    return queryHelper(node->right, d, f);          // sonra sağ tarafta ara
}

// İsme göre düğüm arar (BST mantığıyla çalışır)
RBTNode* RBTree::search(const char *name) {
    RBTNode* current = root;
    while (current != nullptr) {
        int cmp = strcmp(name, current->name);
        if (cmp == 0)
            return current;                 // eşleşirse bulundu
        else if (cmp < 0)
            current = current->left;       // istenen daha küçük → sola git
        else
            current = current->right;      // istenen daha büyük → sağa git
    }
    return nullptr; // bulunamadıysa null döner
}

// Verilen düğümün altındaki en küçük düğümü bulur (BST minimumu)
RBTNode* RBTree::treeMinimum(RBTNode* node) {
    while (node->left != nullptr)          // en sola kadar git
        node = node->left;
    return node;
}

// u düğümünü v düğümüyle değiştirir (silmede kullanılır)
void RBTree::transplant(RBTNode* u, RBTNode* v) {
    if (u->parent == nullptr)
        root = v;                          // u kökse, root artık v olur
    else if (u == u->parent->left)
        u->parent->left = v;              // u sol çocuksa, yerine v geçer
    else
        u->parent->right = v;             // u sağ çocuksa, yerine v geçer

    if (v != nullptr)
        v->parent = u->parent;            // v'nin ebeveyni güncellenir
}

// Belirtilen isme sahip düğümü siler
void RBTree::deleteNode(const char *name) {
    RBTNode* z = search(name); // silinecek düğümü bul
    if (z == nullptr) {
        cout << "Invalid Operation" << endl;
        return; // yoksa geçersiz işlem
    }

    RBTNode* y = z;                          // y: silinecek ya da onun yerine geçecek düğüm
    RBTNode* x;                              // x: y'nin çocuğu (yerine geçecek)
    Color originalColor = y->color;          // y'nin orijinal rengi tutulur (fixDelete için)

    // Eğer z'nin sol çocuğu yoksa → sağ çocukla değiştir
    if (z->left == nullptr) {
        x = z->right;
        transplant(z, z->right);
    }
    // Eğer z'nin sağ çocuğu yoksa → sol çocukla değiştir
    else if (z->right == nullptr) {
        x = z->left;
        transplant(z, z->left);
    }
    // İki çocuğu varsa → sağ alt ağacın minimumunu bul
    else {
        y = treeMinimum(z->right);          // y: z'nin yerine geçecek minimum sağ alt düğüm
        originalColor = y->color;           // fixDelete için rengini sakla
        x = y->right;                        // y'nin sağ çocuğu (null olabilir)

        // Eğer y doğrudan z'nin çocuğuyduysa
        if (y->parent == z) {
            if (x != nullptr) x->parent = y;
        } else {
            transplant(y, y->right);        // y'yi sağ çocuğuyla değiştir
            y->right = z->right;            // y'nin sağına z'nin sağını ver
            if (y->right) y->right->parent = y;
        }

        transplant(z, y);                    // z'nin yerine y geçer
        y->left = z->left;                   // y'nin soluna z'nin solu atanır
        if (y->left) y->left->parent = y;
        y->color = z->color;                // y'nin rengi z ile aynı yapılır (RBT kuralı için)
    }

    delete z;                                // z bellekte silinir

    // Eğer silinen düğüm siyahsa → denge bozulmuş olabilir → düzelt
    if (originalColor == BLACK && x != nullptr)
        fixDelete(x);
}

// Silme sonrası oluşabilecek RBT bozulmalarını düzeltir
void RBTree::fixDelete(RBTNode *x) {
    while (x != root && x->color == BLACK) {
        // x sol çocuksa
        if (x == x->parent->left) {
            RBTNode *w = x->parent->right; // w: x'in kardeşi

            // CASE 1: w kırmızıysa → renk değiştir + sola dön
            if (w->color == RED) {
                w->color = BLACK;
                x->parent->color = RED;
                rotateLeft(x->parent);
                w = x->parent->right;
            }

            // CASE 2: w ve çocukları siyah → w kırmızı yapılır
            if ((w->left == nullptr || w->left->color == BLACK) &&
                (w->right == nullptr || w->right->color == BLACK)) {
                w->color = RED;
                x = x->parent;
            } else {
                // CASE 3: w'nin sağ çocuğu siyahsa → sağa dön
                if (w->right == nullptr || w->right->color == BLACK) {
                    if (w->left) w->left->color = BLACK;
                    w->color = RED;
                    rotateRight(w);
                    w = x->parent->right;
                }
                // CASE 4: w'nin sağ çocuğu kırmızıysa → renkleri ayarla ve sola dön
                w->color = x->parent->color;
                x->parent->color = BLACK;
                if (w->right) w->right->color = BLACK;
                rotateLeft(x->parent);
                x = root;
            }
        }
        // x sağ çocuksa → yukarıdaki işlemlerin simetriği yapılır
        else {
            RBTNode *w = x->parent->left;

            if (w->color == RED) {
                w->color = BLACK;
                x->parent->color = RED;
                rotateRight(x->parent);
                w = x->parent->left;
            }

            if ((w->right == nullptr || w->right->color == BLACK) &&
                (w->left == nullptr || w->left->color == BLACK)) {
                w->color = RED;
                x = x->parent;
            } else {
                if (w->left == nullptr || w->left->color == BLACK) {
                    if (w->right) w->right->color = BLACK;
                    w->color = RED;
                    rotateLeft(w);
                    w = x->parent->left;
                }
                w->color = x->parent->color;
                x->parent->color = BLACK;
                if (w->left) w->left->color = BLACK;
                rotateRight(x->parent);
                x = root;
            }
        }
    }
    if (x) x->color = BLACK; // En son x siyah yapılır (kök dahil)
}
