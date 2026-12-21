# Kütüphane Arama ve Öneri Motoru (C11)

Saf **C11** ile geliştirilmiş; dengeli arama ağacı (**AVL**), başlık + yazar kelime bazlı çift **Trie**, **Stack** (Undo), **FIFO Queue** (rezervasyon kuyruğu), ağırlıklı **Graf** (**BFS** & **Dijkstra**), **MergeSort**, 3-way **QuickSort** ve **Binary Search** yapıları üzerine kurulu kapsamlı bir kütüphane arama, ödünç yönetimi ve kitap öneri motorudur.

Aynı C11 çekirdek modülleri üzerinde iki ayrı arayüz sunar:
- **CLI (`kutuphane`):** Taşınabilir konsol menüsü (Linux/macOS/Windows).
- **Win32 GUI (`kutuphane_gui`):** 8 pencereli (`Main`, `Graph`, `Popup`, `Users`, `Profile`, `History`, `CatDlg`, `RetDlg`), yeniden boyutlandırılabilir, anlık değiştirilebilen iki renkli temalı (**Canlı Stüdyo** açık tema ve **Midnight Aurora** koyu tema) yerel Windows masaüstü uygulaması.

---

## Derleme ve Çalıştırma

### Gereksinimler
- `gcc` (C11 destekli — Windows'ta MinGW-w64 / MSYS2, Linux/macOS'ta GCC)
- `make` veya Windows'ta `mingw32-make`
- GUI hedefi yalnızca Windows (`gdi32`, `comctl32`, `m` kütüphaneleri) içindir.

### Makefile Hedefleri (`-Wall -Wextra -std=c11`)

```bash
# Hem CLI hem Win32 GUI hedeflerini derle (Windows / MinGW)
mingw32-make all

# Yalnızca CLI hedefini derle (Linux / macOS / Windows)
make cli

# Yalnızca Win32 GUI hedefini derle (Windows)
mingw32-make gui
```

**Derleme komutları (`Makefile` karşılığı):**
- **CLI:** `gcc -Wall -Wextra -std=c11 -Iinclude src/main.c src/avl.c src/trie.c src/stack_queue.c src/graph.c src/sort_search.c src/csv_io.c src/benchmark.c -o kutuphane`
- **GUI:** `gcc -Wall -Wextra -std=c11 -Iinclude src/gui_main.c src/avl.c src/trie.c src/stack_queue.c src/graph.c src/sort_search.c src/csv_io.c src/benchmark.c -o kutuphane_gui -lgdi32 -lcomctl32 -lm -mwindows`

### Çalıştırma
```bash
# CLI
./kutuphane          # Windows PowerShell: .\kutuphane.exe

# Win32 GUI (Windows)
.\kutuphane_gui.exe
```

> Uygulama `data/*.csv` dosyalarını göreceli yoldan okur; çalıştırılabilir dosyaları proje kök dizininden başlatın.

---

## Mimari ve Dosya Ağacı

```text
.
├── Makefile
├── README.md
├── .gitignore
├── include/
│   ├── book.h          # Book, ActiveLoan, Member, ReadHistory yapıları ve stok/ceza/puan yardımcıları
│   ├── avl.h           # AVL dengeli arama ağacı arayüzü (ID bazlı indeks)
│   ├── trie.h          # 256-bayt Trie, Türkçe/ASCII normalizasyon ve kelime bazlı indeksleme
│   ├── stack_queue.h   # Bağlı liste tabanlı UndoStack (LIFO) ve ResQueue (FIFO)
│   ├── graph.h         # Komşuluk listeli (Adjacency List) ağırlıklı kitap ilişki grafı
│   ├── sort_search.h   # MergeSort, median-of-three 3-way QuickSort ve Binary Search
│   ├── csv_io.h        # 7 CSV dosyası için yükleme ve atomik kaydetme arayüzleri
│   └── benchmark.h     # CLI ve GUI tarafından ortak kullanılan Big-O ve süre ölçüm modülü
├── src/
│   ├── main.c          # Rol tabanlı CLI menüsü
│   ├── gui_main.c      # 8 pencereli Win32 GUI (Canlı Stüdyo & Midnight Aurora temaları)
│   ├── avl.c           # AVL ekleme, arama, silme ve rotasyonlar
│   ├── trie.c          # Başlık/yazar kelime bazlı çift Trie + O(N) tekilleştirme + alt-dize arama
│   ├── stack_queue.c   # Kitap silme geri alma yığını ve rezervasyon bekleme kuyruğu
│   ├── graph.c         # Aktif katalog destekli BFS, Dijkstra en kısa yol ve en yakın 5 öneri
│   ├── sort_search.c   # MergeSort (başlık/yazar/yıl), 3-way QuickSort (gecikme), Binary Search (yıl)
│   ├── csv_io.c        # Geçici dosya (*.tmp) + MoveFileExA/rename ile atomik CSV kalıcılığı
│   └── benchmark.c     # 1000 / 5000 / 10000 kayıt ölçeğinde ortak performans karşılaştırması
└── data/
    ├── books.csv
    ├── categories.csv
    ├── relations.csv
    ├── members.csv
    ├── loans.csv
    ├── reservations.csv
    └── history.csv
```

---

## Demo Hesapları ve 3 Seviyeli Rol Sistemi

`data/members.csv` içinde hazır tanımlı 4 demo hesabı bulunur:

| ID | Kullanıcı Adı | Şifre | Rol Kodu | Rol |
| :-: | :--- | :--- | :-: | :--- |
| `0` | `admin` | `admin` | `2` | **Main Admin** |
| `1` | `akin` | `1234` | `1` | **Admin** |
| `2` | `fatih` | `1234` | `1` | **Admin** |
| `3` | `lwod` | `123` | `0` | **Üye** |

### Rol Yetki ve Gizlilik Sınırları

| Özellik / Erişim | Üye (`0`) | Admin (`1`) | Main Admin (`2`) |
| :--- | :---: | :---: | :---: |
| Katalog arama, filtreleme, sıralama, öneri grafı | Evet | Evet | Evet |
| Ödünç alma, kendi kitabını iade etme, `+3 gün` süre uzatma | Evet | Evet | Evet |
| Profilim, Okuduğum Kitaplar ve `1–5` puanlama | Evet | Evet | Evet |
| Bekleme kuyruğu görünümü | Yalnızca kendi sırası (diğer üyeler gizli) | Tam liste | Tam liste |
| Çoklu stok/adet bilgisi ve başka üyelerin adı | Gizli | Görünür | Görünür |
| Kitap ekleme/silme, Undo, kategori ekleme, Gecikenler Raporu | Hayır | Evet | Evet |
| Kullanıcı Yönetimi (Üye ekleme/düzenleme/silme) | Hayır | Yalnızca `Üye` hesapları | Tüm `Üye` + `Admin` hesapları |
| Şifre görünürlüğü (`Şifreleri Göster`) | Hayır | Yalnızca kendi + `Üye` hesapları | Tüm hesaplar |

- **Oturum Kapatma (Logout) Temizliği:** Çıkış yapıldığında tüm açık alt pencereler (`Users`, `Profile`, `History`, `Graph`, `Popup`, dialoglar) kapatılır ve `UndoStack` sıfırlanır; önceki yönetici oturumundan yeni oturuma pencere veya geri alma verisi sızmaz.

---

## 7 CSV Dosyası Şeması ve Güncel Veri Sayımları

Tüm kaydetme fonksiyonları (`csv_save_*`) doğrudan hedef dosyanın üzerine yazmak yerine önce `<dosya>.tmp` dosyasına yazar, `ferror`/`fflush`/`fclose` denetiminden sonra Windows'ta `MoveFileExA(..., MOVEFILE_REPLACE_EXISTING)` (POSIX'te `rename`) ile hedef dosyanın yerine taşır.

| Dosya | Güncel Kayıt | Sütun Şeması |
| :--- | :---: | :--- |
| `data/books.csv` | **50** kitap (`ID 1–50`) | `id,title,author,category,year,is_on_shelf,borrowed_by_id,days_borrowed,extended,total_copies` |
| `data/categories.csv` | **8** kategori | `category` (`Roman`, `Tarih`, `Bilim`, `Yazilim`, `Felsefe`, `Bilim Kurgu`, `Psikoloji`, `Dunya Klasikleri`) |
| `data/relations.csv` | **66** kenar (`50/50` bağlı) | `book_id_1,book_id_2,distance` (`distance`: `1–10`, düşük değer = güçlü benzerlik) |
| `data/members.csv` | **4** hesap | `id,username,password,role` |
| `data/loans.csv` | **5** aktif ödünç (`2` gecikmiş) | `book_id,member_id,days_borrowed,extended` |
| `data/reservations.csv` | **2** bekleyen | `book_id,member_id` (FIFO sıra) |
| `data/history.csv` | **45** okuma/puan kaydı | `member_id,username,book_id,book_title,book_author,days_held,return_date,fine_paid,rating` |

---

## Gerçek Zaman ve Uzay Karmaşıklığı Tablosu

Aşağıdaki tablo teorik genellemelere değil, doğrudan `src/` altındaki güncel C11 implementasyonlarına dayanır (`n`: kitap sayısı, `L`: sorgu/kelime uzunluğu, `m`: aktif ödünç/kuyruk boyutu, `V`: graf düğüm sayısı, `E`: graf kenar sayısı):

| Veri Yapısı / Algoritma | Operasyon | Zaman (Ortalama) | Zaman (En Kötü) | Ek / Toplam Uzay | Koddaki Konum |
| :--- | :--- | :---: | :---: | :---: | :--- |
| **AVL Tree** | Ekle / ID Ara / Sil | `O(log n)` | `O(log n)` | `O(n)` düğüm (`O(log n)` çağrı yığını) | `src/avl.c` |
| **Çift Trie (Başlık + Yazar)** | Kelime bazlı ekle / sil (`trie_insert_text`) | `O(L)` | `O(L)` | `O(N * L * 256)` (`TRIE_CHARS = 256`) | `src/trie.c` |
| **Birleşik Arama (Çift Trie + Dedup)** | Önek araması + `seen` dizisi tekilleştirme | `O(L + k)` *(Trie eşleşirse)* | `O(n * L)` *(0 eşleşmede alt-dize fallback)* | `O(max_id)` geçici `seen` | `src/gui_main.c`, `src/main.c` |
| **UndoStack (Bağlı Liste)** | `stack_push` / `stack_pop` | `O(1)` | `O(1)` | `O(k)` (`k` = silinen kitap) | `src/stack_queue.c` |
| **ResQueue (Bağlı Liste FIFO)** | `queue_enqueue` / `queue_dequeue` | `O(1)` | `O(1)` | `O(m)` (`m` = bekleyen kayıt) | `src/stack_queue.c` |
| **ResQueue (Kitaba Göre Çekme)** | `queue_pop_book_waiter` | `O(m)` | `O(m)` | `O(1)` ek | `src/stack_queue.c` |
| **MergeSort** | Başlık / Yazar / Yıl sıralama | `O(n log n)` | `O(n log n)` | `O(n)` geçici dizi | `src/sort_search.c` |
| **QuickSort (Median-of-Three + 3-Way)** | Geciken ödünç (`quick_sort_loans_by_overdue`) / kitap sıralama | `O(m log m)` | `O(m^2)` *(eşit/sıralı dizide 3-way ile `O(m)`)* | `O(log m)` özyineleme yığını | `src/sort_search.c` |
| **Binary Search** | Yıla göre arama (`binary_search_by_year`) | `O(log n)` | `O(log n)` | `O(1)` ek | `src/sort_search.c` |
| **Graf — BFS** | En az adımlı yol (`graph_bfs_shortest_path_active`) | `O(V + E)` | `O(V + E)` *(aktif AVL kontrolü ile `+ V log n`)* | `O(V + E)` | `src/graph.c` |
| **Graf — Dijkstra** | En düşük maliyetli yol (`graph_dijkstra_shortest_path_active`) | `O(V^2)` | `O(V^2)` *(dizi taramalı min seçim)* | `O(V + E)` | `src/graph.c` |

---

## Öne Çıkan İş Kuralları ve Özellikler

- **Çoklu Kopya ve Ödünç Kuralları:** Her kitap `total_copies` kadar kopyaya sahiptir. Aynı üye aynı kitabı aynı anda iki kez ödünç alamaz. Temel süre `15` gün, gecikme cezası günlük `5 TL`'dir.
- **+3 Gün Süre Uzatma Koruması:** Uzatma tek seferliktir (`15 -> 18` gün); kitapta bekleyen varsa veya kitap zaten gecikmişse (`loan_overdue_days > 0`) uzatma engellenir.
- **FIFO Otomatik Atama:** Bir kopya iade edildiğinde o kitap için bekleme kuyruğunda bekleyen ilk üye otomatik olarak yeni ödünç sahibi yapılır; bir üye raftaki bir kitabı ödünç aldığında kendi eski kuyruk kaydı otomatik temizlenir.
- **Puanlama ve Renklendirme:** İade edilen kitaplar `history.csv` geçmişine eklenir ve `1–5` arası puanlanabilir. Ana katalogda puanlar ortalamaya göre yeşil (`>= 4.0`), kehribar (`2.5–3.9`), mercan/kırmızı (`< 2.5`) ve puansız (`-`) olarak renklendirilir.
- **Monoton Kitap ID ve Güvenli Undo:** Yeni kitap ID'si AVL, `UndoStack`, `history` ve `graph` içindeki en büyük ID'ye bakarak üretilir; silinen son ID tekrar dağıtılmaz ve Undo sırasında beklenmeyen bir çakışma olursa kayıt yığına geri alınır.
- **Ortak Benchmark Modülü:** Hem CLI hem GUI içindeki `Big-O & Benchmark` ekranı `src/benchmark.c` üzerinden `1000 / 5000 / 10000` kayıt için AVL, Trie, Stack+Queue, MergeSort, QuickSort, Binary Search, BFS ve Dijkstra sürelerini aynı formatta ölçer.
- **Canlı Graf Görselleştirme (BFS vs Dijkstra):** Örnek olarak `1 -> 9` sorgusunda BFS `2 adım / maliyet 11`, Dijkstra `5 adım / maliyet 8` üretir; `12 -> 9` sorgusunda BFS `1 adım / maliyet 9`, Dijkstra `4 adım / maliyet 6` üretir. GUI graf kanvası okunabilirlik için en fazla 20 düğüm gösterir ve önce aktif Dijkstra/BFS yollarını, ardından odak düğüm ile komşularını önceliklendirir.

---

## Bilinen Sınırlamalar

- **ASCII CSV Kuralı:** Win32 ANSI (`*A`) API ve `strtok` uyumluluğu için CSV alanlarında yalnızca ASCII karakter kullanılması beklenir; virgül (`,`), çift tırnak (`"`) ve satır sonu karakterleri kullanıcı girişlerinde engellenir.
- **Dijkstra Uygulaması:** `src/graph.c` içindeki Dijkstra algoritması binary/min-heap yerine doğrusal minimum tarama kullanır (`O(V^2)`). Mevcut katalog ölçeğinde milisaniye altında çalışır; çok büyük ve seyrek graflarda min-heap ile `O((V + E) log V)`'ye indirilebilir.
- **GUI Platform Bağımlılığı:** `kutuphane_gui` Win32 GDI/Common Controls üzerine kurulu olduğundan yalnızca Windows'ta derlenir; platform bağımsız kullanım için CLI (`kutuphane`) kullanılabilir.
- **Düz Metin Şifreler:** Eğitim/demo projesi kapsamında `data/members.csv` içindeki şifreler düz metin olarak saklanır; üretim ortamında kriptografik özetleme (hash + salt) gereklidir.
