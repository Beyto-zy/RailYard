# 🚂 Rail Yard

Tren manevra sahasının **komut tabanlı simülatörü ve hamle planlayıcısı**: geliş hattına karışık sırada giren vagonlar, yan hatlar ve döngü hattı üzerinden manevra ettirilerek çıkış hattında `1 .. n` sırasıyla birleştirilir.

C++ ile, hazır kapsayıcı (STL `stack`, `queue`, `vector` vb.) kullanmadan, tüm veri yapıları elle yazılarak geliştirildi.

## Veri yapıları

| Parça | Yapı |
|---|---|
| Yan hatlar | Dinamik olarak büyüyen dizi tabanlı yığın (LIFO) |
| Geliş ve döngü hattı | Dinamik dairesel dizi tabanlı kuyruk (FIFO) |
| Manevra sahası | Dinamik yan hat dizisi ile geliş ve döngü kuyrukları |
| Hamle listesi | Planlayıcının ürettiği hamleleri tutan dinamik dizi |

## Öne çıkanlar

- **Rule of Three:** Yığın, kuyruk ve saha yapıları kendi belleklerini yönetir; derin kopyalama (copy constructor ve copy assignment) destekler.
- **Dairesel kuyruk ve dinamik büyüme:** Eleman çıkarılırken kaydırma yapılmaz; diziler dolduğunda kapasite iki katına çıkar.
- **Manevra kuralları:** Hat geçerliliği, yasak yönler, boş kaynak, çıkış sırası ve hat kapasitesi öncelik sırasıyla denetlenir.
- **Otomatik planlayıcı:** Verilen bir tren dizilimini kurallara uygun hamlelerle sıraya dizen açgözlü (greedy) planlama algoritması.
- **Bellek güvenliği:** Her dinamik dizinin sahibi belli; saha yenilendiğinde veya program bittiğinde sızıntı yok.

## Derleme ve çalıştırma

```bash
make                         # Windows/MinGW: mingw32-make
./RailYard input.txt
./RailYard --plan league/main01.txt
```

`make` yoksa: `g++ -std=c++11 *.cpp -o RailYard`

Bellek sızıntısı kontrolü (Linux, valgrind): `make mem INPUT=input.txt`

## Örnek

Girdi dosyası her satırda bir komut içerir:

```
YARD 2 2 2
TRAIN 4 3 1 4 2
MOVE A S1
MOVE A D
MOVE A L
PRINT
MOVE A D
MOVE S1 D
MOVE L D
```

Çıktı:

```
Yard built: 2 siding(s) of capacity 2, loop capacity 2.
Train of 4 wagon(s) arrived.
Moved 3 from A to S1.
Moved 1 from A to D.
Moved 4 from A to L.
--- Yard: 1 of 4 departed, 3 move(s) ---
A: 2
S1: 3
S2:
L: 4
Moved 2 from A to D.
Moved 3 from S1 to D.
Moved 4 from L to D.
Train assembled in 6 move(s).
```

`A` geliş hattı, `S1..Sk` kör yan hatlar (dipten girişe), `L` döngü hattı, `D` çıkış hattı.
