Name: Hülya Ceren Lüleci  
Student Number: 230206027

How to Compile and Run:
------------------------
1. Derleme:
   g++ rbtree.cpp main.cpp -o rbtree.exe

2. Çalıştırma:
   ./rbtree.exe input.txt

Files:
------
- rbtree.h      : Red-Black Tree düğüm yapısı ve sınıf tanımları (enum, struct, RBTree class).
- rbtree.cpp    : Red-Black Tree işlemleri (insert, delete, rotate, dfs, query, print).
- main.cpp      : Komutları işler: dfs, insert, delete, query, print-rbt, quit.
- input.txt     : Başlangıçta ağaca eklenecek düğümler. 
- README.txt    : Projenin açıklaması, çalıştırma talimatı ve detayları içerir.

Features:
---------
- Kırmızı-Siyah Ağaç kurallarına uygun ekleme ve silme.
- DFS ile her düğüme discovery/finish zamanı atanır.
- "query d f" komutuyla bu zamanlara göre düğüm bulunabilir.
- Ağaç yapısı girintili yazdırılır (print-rbt).
- Tüm komutlar kullanıcıdan canlı alınabilir.
- Başlangıç verileri input.txt dosyasından yüklenir.

Known Issues:
-------------
- Geçersiz işlemler (örneğin olmayan bir düğümü silme, yanlış sorgu) için "Invalid Operation" mesajı döner.

