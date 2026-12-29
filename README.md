# Kütüphane Arama ve Öneri Motoru

![Dil](https://img.shields.io/badge/Dil-C11-blue)
![Arayüz](https://img.shields.io/badge/Aray%C3%BCz-CLI%20%2B%20Win32%20GUI-indigo)
![Derleme](https://img.shields.io/badge/Derleme-0%20Hata%20%7C%200%20Uyar%C4%B1-brightgreen)
![Veri](https://img.shields.io/badge/Kal%C4%B1c%C4%B1l%C4%B1k-7%20Atomik%20CSV-teal)

Saf **C11** ile harici bir uygulama çerçevesi kullanmadan geliştirilen **Kütüphane Arama ve Öneri Motoru**; kitap kataloğu indeksleme, kelime bazlı hızlı başlık/yazar arama, çoklu kopya stok ve ödünç yönetimi, FIFO bekleme kuyruğu, geri alınabilir kitap silme (`Undo`), ağırlıklı kitap ilişki grafı üzerinden **BFS** & **Dijkstra** öneri/yol bulma ve 3 seviyeli rol tabanlı erişim kontrolünü tek bir çekirdekte birleştirir. Aynı çekirdek modüller hem taşınabilir bir konsol arayüzü (**CLI — `kutuphane`**) hem de **Canlı Stüdyo** (açık) ve **Midnight Aurora** (koyu) temalarına sahip 8 pencereli yerel bir Windows masaüstü uygulaması (**Win32 GUI — `kutuphane_gui`**) üzerinden çalışır.

## İçindekiler

1. [Problem Tanımı, Hedefler ve Kapsam](#1-problem-tan%C4%B1m%C4%B1-hedefler-ve-kapsam)
2. [Öne Çıkan Özellikler](#2-%C3%B6ne-%C3%A7%C4%B1kan-%C3%B6zellikler)
3. [Sistem Mimarisi ve Dosya Yapısı](#3-sistem-mimarisi-ve-dosya-yap%C4%B1s%C4%B1)
4. [Kullanılan Veri Yapıları ve Algoritmalar](#4-kullan%C4%B1lan-veri-yap%C4%B1lar%C4%B1-ve-algoritmalar)
5. [Zaman ve Uzay Karmaşıklığı Tablosu](#5-zaman-ve-uzay-karma%C5%9F%C4%B1kl%C4%B1%C4%9F%C4%B1-tablosu)
6. [Deneysel Performans Analizi (Benchmark)](#6-deneysel-performans-analizi-benchmark)
7. [Yetki Sistemi ve Demo Hesapları](#7-yetki-sistemi-ve-demo-hesaplar%C4%B1)
8. [Veri Şeması (7 CSV Dosyası) ve Güncel İstatistikler](#8-veri-%C5%9Femas%C4%B1-7-csv-dosyas%C4%B1-ve-g%C3%BCncel-i%CC%87statistikler)
9. [Kurulum, Derleme ve Çalıştırma](#9-kurulum-derleme-ve-%C3%A7al%C4%B1%C5%9Ft%C4%B1rma)
10. [Örnek Kullanım, Canlı Demo Akışı ve Graf Çıktısı](#10-%C3%B6rnek-kullan%C4%B1m-canl%C4%B1-demo-ak%C4%B1%C5%9F%C4%B1-ve-graf-%C3%A7%C4%B1kt%C4%B1s%C4%B1)
11. [Güvenlik, Bellek Yönetimi ve Kararlılık Önlemleri](#11-g%C3%BCvenlik-bellek-y%C3%B6netimi-ve-kararl%C4%B1l%C4%B1k-%C3%B6nlemleri)
12. [Bilinen Sınırlamalar ve Gelecek Geliştirmeler](#12-bilinen-s%C4%B1n%C4%B1rlamalar-ve-gelecek-geli%C5%9Ftirmeler)
13. [Ekran Görüntüleri](#13-ekran-g%C3%B6r%C3%BCnt%C3%BCleri)
14. [Ders ve Proje Bilgisi](#14-ders-ve-proje-bilgisi)

---

## 1. Problem Tanımı, Hedefler ve Kapsam

Kütüphane katalogları büyüdükçe düz dizi taramaları hem ID bazlı erişimde hem metin aramalarında verimliliğini kaybeder; ayrıca çoklu kopya ödünç takibi, adil rezervasyon sırası, gecikme cezası raporlaması ve kitaplar arası ilişki/öneri kurma gereksinimleri birbiriyle tutarlı çalışan veri yapıları gerektirir.

Bu projenin temel hedefleri şunlardır:
- **Dengeli ve Hızlı Arama:** Kitap ID'lerine garantili `O(log N)` erişim (`AVL`), başlık ve yazar metinlerinde kelime bazlı önek araması (`Çift Trie` + `O(N)` tekilleştirme + alt-dize fallback) ve yayın yılına göre sıralı dizi üzerinde `O(log N)` arama (`MergeSort + Binary Search`).
- **Çoklu Kopya Stok ve Ödünç Yönetimi:** Her kitabın `total_copies` kadar kopyasını `ActiveLoan` kayıtlarıyla ayrı takip etmek, aynı üyenin aynı kitabı aynı anda iki kez almasını önlemek, `15` günlük temel süre / günlük `5 TL` gecikme cezası hesabını ve tek seferlik `+3 gün` uzatma kurallarını uygulamak.
- **FIFO Rezervasyon ve Geri Alınabilir Silme:** Tüm kopyaları ödünçte olan kitaplarda FIFO bekleme kuyruğu (`ResQueue`) ile iade anında otomatik atama yapmak; silinen kitapları `UndoStack` üzerinden güvenli biçimde geri almak.
- **Graf Tabanlı Öneri ve En Kısa Yol:** Ağırlıklı kitap benzerlik grafında en az adımlı zinciri (**BFS**) ve en güçlü benzerlik/en düşük maliyetli yolu (**Dijkstra**) hesaplayıp görselleştirmek; yeni eklenen kitapları otomatik olarak grafa bağlamak.
- **Rol Tabanlı Gizlilik ve Kalıcı CSV Mimarisi:** `Üye`, `Admin` ve `Main Admin` rollerini net yetki/gizlilik sınırlarıyla ayırmak ve 7 ilişkisel CSV dosyasını atomik yazımla korumak.

---

## 2. Öne Çıkan Özellikler

- **Çift Arayüz (Tek C11 Çekirdek):** Taşınabilir 17 seçenekli konsol menüsü (`src/main.c`) ve yeniden boyutlandırılabilir 8 pencereli Win32 GUI (`src/gui_main.c`: `Main`, `Graph`, `Popup`, `Users`, `Profile`, `History`, `CatDlg`, `RetDlg`).
- **İki Canlı Tema ve Merkezi Palet:** Tek bir `ThemePalette` yapısından yönetilen **Canlı Stüdyo** (açık) ve **Midnight Aurora** (koyu) temaları, 11 işlevsel buton rolü (4 dolu `Solid` + 7 canlı çerçeveli `Jewel`), 4 renkli KPI kartı ve tüm açık pencerelerde anlık tema geçişi (`toggle_theme`).
- **Birleşik Başlık + Yazar Arama ve Dinamik Kategori Filtresi:** Başlık ve yazar için iki ayrı kelime bazlı Trie, Türkçe UTF-8/CP1254 normalleştirme, kelime ortası sorgular için akıllı alt-dize fallback ve çalışma anında genişletilebilen dinamik kategori filtresi (`+ Kat`).
- **Çoklu Kopya Ödünç, İade, FIFO Atama ve `+3 Gün` Uzatma:** Çoklu kopyalı kitaplarda eşzamanlı ödünç alma, yönetici iade seçim diyalogu (`RetDlg`), iade anında kuyruktaki ilk üyeye otomatik atama ve gecikmiş veya bekleyeni olan ödünçlerde `+3 gün` uzatma koruması.
- **Okuma Geçmişi, Puanlama ve Renk Kodları:** İade edilen kitapların `history.csv`'ye kaydı, `Profilim` / `Okuduğum Kitaplar` ekranından `1–5` puanlama ve ana tabloda ortalama puana göre renk kodlaması (yeşil `>= 4.0`, kehribar `2.5–3.9`, mercan/kırmızı `< 2.5`, puansız `-`; kullanıcının kendi ödüncü belirgin mor `Sizde`).
- **Otomatik Graf Bağlantısı ve Çift Halkalı Canlı Graf Kanvası:** Yeni kitap eklendiğinde `graph_auto_connect_book` ile yazar/kategori/yıl yakınlığına göre `1–2` anlamlı kenarın otomatik oluşturulup `relations.csv`'ye kaydedilmesi; 17+ düğümde çift eşmerkezli eliptik yerleşim ve en üst katmanda çizilen BFS/Dijkstra yolları.
- **Gerçek QuickSort Gecikenler Raporu ve Ortak Benchmark:** Hem CLI hem GUI'de `quick_sort_loans_by_overdue` ile gecikme gününe göre sıralı ceza raporu ve `src/benchmark.c` üzerinden ortak Big-O & performans ölçüm ekranı.

---

## 3. Sistem Mimarisi ve Dosya Yapısı

### Katmanlı Mimari

```mermaid
flowchart TD
    UI_CLI["CLI Arayuzu (src/main.c)"] --> CORE["Cekirdek Moduller"]
    UI_GUI["Win32 GUI - 8 Pencere (src/gui_main.c)"] --> CORE

    subgraph CORE["Cekirdek Veri Yapilari ve Algoritmalar"]
        AVL["AVL Agaci (avl.c) - ID Indeksi"]
        TRIE["Cift Trie (trie.c) - Baslik & Yazar"]
        SQ["UndoStack & ResQueue (stack_queue.c)"]
        GR["Agirlikli Graf (graph.c) - BFS, Dijkstra & Auto-Connect"]
        SS["MergeSort, 3-Way QuickSort, Binary Search (sort_search.c)"]
        BM["Ortak Benchmark Modulu (benchmark.c)"]
    end

    CORE --> CSV["Atomik CSV Katmani (csv_io.c)"]
    CSV --> DATA["data/*.csv (7 Iliskisel Dosya)"]
```

### Dosya Envanteri ve Satır Sayıları

Proje toplam **17 C/H dosyası (13.803 satır)**, `Makefile`, `.gitignore` ve **7 CSV veri dosyası** içerir:

| Dosya | Satır | Sorumluluk |
| :--- | :---: | :--- |
| `Makefile` | 16 | `cli` (`kutuphane`) ve `gui` (`kutuphane_gui`, `-lgdi32 -lcomctl32 -lm -mwindows`) hedeflerini `-Wall -Wextra -std=c11` ile derler. |
| `.gitignore` | 14 | Derleme çıktıları (`*.exe`, `*.o`, ikililer) ve geçici dosyaları (`*.tmp`, `*.swp`) dışlar. |
| `include/book.h` | 151 | `Book`, `ActiveLoan`, `Member`, `ReadHistory` yapıları; kapasite sabitleri (`MAX_HISTORY=512`, `MAX_LOANS=512`, `MAX_CATEGORIES=64`), stok/ceza/puan/rol inline yardımcıları. |
| `include/avl.h` | 20 | `AVLNode` yapısı ve dengeli arama ağacı bildirimleri. |
| `include/trie.h` | 31 | `TRIE_CHARS=256`, `TrieNode` yapısı, normalleştirme, kelime bazlı indeksleme ve tekilleştirilmiş önek toplama bildirimleri. |
| `include/stack_queue.h` | 53 | Bağlı liste tabanlı `UndoStack` (LIFO) ve `ResQueue` (FIFO) yapıları ile gizlilik destekli kuyruk bildirimleri. |
| `include/graph.h` | 37 | `AdjNode`, `BookGraph`, aktif filtreli BFS/Dijkstra ve `graph_auto_connect_book` bildirimleri. |
| `include/sort_search.h` | 13 | `quick_sort_by_overdue`, `quick_sort_loans_by_overdue`, `merge_sort_by_title`, `merge_sort_by_year`, `binary_search_by_year`, `binary_search_by_id`. |
| `include/csv_io.h` | 24 | 7 CSV dosyası için yükleme ve atomik kaydetme fonksiyon bildirimleri. |
| `include/benchmark.h` | 12 | CLI ve GUI ortak karmaşıklık tablosu ve performans ölçüm bildirimleri. |
| `src/avl.c` | 200 | AVL ekleme, silme, LL/RR/LR/RL rotasyonları, iteratif ID arama, `avl_count`, `avl_to_array` ve bellek temizliği. |
| `src/trie.c` | 470 | UTF-8/CP1254 Türkçe normalleştirme (`trie_normalize_key`), kelime bazlı ekleme/silme (`trie_insert_text`/`trie_remove_text`), `seen` dizisiyle `O(N)` tekilleştirme ve alt-dize arama. |
| `src/stack_queue.c` | 275 | `UndoStack` (`stack_push`/`stack_pop`) ve `ResQueue` (`queue_enqueue`, `queue_dequeue`, `queue_pop_book_waiter`, `queue_print_for_member`). |
| `src/graph.c` | 533 | Dinamik komşuluk listesi, aktif katalog filtreli BFS ve dizi taramalı Dijkstra, en yakın 5 öneri ve `graph_auto_connect_book`. |
| `src/sort_search.c` | 291 | Median-of-three + 3-way `QuickSort` (`Book*` ve `ActiveLoan`), `MergeSort` (başlık/yıl) ve lower-bound `Binary Search`. |
| `src/csv_io.c` | 649 | 7 CSV dosyasının yüklenmesi ve `*.tmp` + `MoveFileExA`/`rename` ile atomik kaydedilmesi. |
| `src/benchmark.c` | 272 | `N = 100 / 500 / 1000` ölçeğinde ortak performans ölçümleri ve rapor biçimlendirmesi. |
| `src/main.c` | 1.921 | 17 seçenekli rol tabanlı CLI menüsü, giriş/kayıt akışı ve `read_int_strict` giriş doğrulaması. |
| `src/gui_main.c` | 8.851 | 8 pencereli Win32 GUI, merkezi `ThemePalette`, 11 canlı buton rolü, renkli KPI kartları, `ListView` özel çizimi ve çift halkalı dinamik graf kanvası. |
| `data/*.csv` | 7 dosya | `books.csv`, `categories.csv`, `relations.csv`, `members.csv`, `loans.csv`, `reservations.csv`, `history.csv`. |

---

## 4. Kullanılan Veri Yapıları ve Algoritmalar

### AVL Dengeli Arama Ağacı (`src/avl.c`)
- **Neden seçildi?** Artan `book_id` sırasıyla yapılan eklemelerde standart BST `O(N)` yüksekliğe bozulur; katalogda ID ile ekleme, arama ve silmenin en kötü durumda da `O(log N)` kalması için seçildi.
- **Kodda nasıl uygulandı?** `src/avl.c:avl_insert` ve `avl_delete` düğüm yüksekliklerini güncelleyip `avl_get_balance` denetimi sonrası LL/RR/LR/RL rotasyonlarını (`avl_right_rotate`, `avl_left_rotate`) uygular; `avl_search` iteratif `while` döngüsüyle çalışır. `avl_insert`, bellek tahsis hatasında `*inserted = 0` bırakır.
- **Avantajı:** Sıkı yükseklik dengesi ile düşük arama derinliği ve `avl_to_array` üzerinden `O(N)` sürede ID'ye göre sıralı çıktı üretimi.
- **Gerçek kısıtı:** Ayrı bir boyut sayacı tutulmadığından `avl_count` her çağrıda ağacı `O(N)` sürede dolaşır.

### Çift Kelime Bazlı Trie ve Türkçe Normalleştirme (`src/trie.c`)
- **Neden seçildi?** Hem başlık hem yazar alanında önek ve iç kelime aramalarını (`"dostoyevski"`, `"ceza"`) tüm kataloğu taramadan metin uzunluğuna (`L`) bağlı çözmek için seçildi.
- **Kodda nasıl uygulandı?** Hem CLI (`src/main.c`) hem GUI (`src/gui_main.c`) iki ayrı Trie tutar: **Başlık Trie** (`g_trie_root`) ve **Yazar Trie** (`g_author_trie`). `src/trie.c:trie_insert_text` tam normalize metni ve ayraçlarla (`trie_is_token_sep`) bölünmüş tüm kelimeleri aynı `book_id` ile ekler; `trie_remove_text` yalnızca ilgili ID'yi çıkarır. `trie_normalize_key` UTF-8 ve CP1254 Türkçe karakterleri (`ç, ğ, ı, İ, ö, ş, ü`) kanonikleştirir. Birleşik aramada (`src/gui_main.c:refresh_book_list_internal`, `src/main.c` seçenek `3`) iki Trie `trie_collect_prefix_ids_unique` ile sorgulanır ve `max_id + 1` boyutlu `seen` dizisiyle `O(1)` bakımda tekilleştirilir. Yalnızca iki Trie toplamda `0` sonuç dönerse kelime ortası eşleşmeler (örn. `"toyev"`) için `trie_normalized_contains` alt-dize fallback'i çalışır.
- **Avantajı:** Normal başlık/yazar sorguları `O(L + c)` hızında çözülür, tekrarlı sonuç kontrolü `O(N)`'dir ve Türkçe harf duyarlılığı tutarlıdır.
- **Gerçek kısıtı:** `TRIE_CHARS = 256` sabit işaretçi dizisi düğüm başına ~2 KB bellek tüketir ve `trie_remove_norm_slice` boşalan ara düğümleri budamaz.

### Ağırlıklı Kitap İlişki Grafı — BFS, Dijkstra ve Otomatik Bağlama (`src/graph.c`)
- **Neden seçildi?** Kitaplar arasındaki yazar/kategori/konu yakınlığı ağırlıklı yönsüz bir graf oluşturur (`distance` düştükçe benzerlik artar). En az aktarmalı zincir için **BFS**, en düşük toplam maliyetli öneri yolu için **Dijkstra** gerekir.
- **Kodda nasıl uygulandı?** `BookGraph` komşuluk listesi (`Adjacency List`) olarak uygulanır; `src/graph.c:graph_get_or_add_vertex` kapasite büyütürken `book_ids` ve `head` dizilerini atomik biçimde yeniler. `graph_bfs_shortest_path_active` ve `graph_dijkstra_shortest_path_active`, silinmiş kitapları `avl_search` tabanlı `active[]` filtresiyle dışlar; `graph_print_recommendations` en yakın 5 aktif kitabı listeler. Yeni kitap eklendiğinde `src/graph.c:graph_auto_connect_book` sırasıyla: (1) aynı yazardan en fazla 2 kitap (ağırlık `2`), (2) 2 bağlantıya tamamlanana kadar aynı kategoriden yayın yılı en yakın kitaplar (ağırlık `4`), (3) hiç eşleşme yoksa grafın kopmaması için yayın yılı en yakın aktif kitap (ağırlık `7`) kuralıyla yönsüz, self-loop ve duplicate içermeyen kenarlar ekler.
- **Avantajı:** Seyrek kitap ağında `O(V + E)` bellek kullanır; silinip Undo ile geri alınan kitaplar graf bağlantıları kopmadan tekrar aktif olur.
- **Gerçek kısıtı:** Dijkstra minimum düğüm seçimini öncelik kuyruğu yerine doğrusal dizi taramasıyla yaptığından `O(V^2)`'dir; aktif katalog filtresi ek `O(V log N)` ön-maliyet getirir.

### Sıralama ve Arama Algoritmaları (`src/sort_search.c`)
- **Neden seçildi?** Farklı rapor ve listeleme gereksinimleri için kararlı (`MergeSort`), yer-içi (`QuickSort`) sıralama ve sıralı veri üzerinde `Binary Search` doğrudan gerçek özelliklere bağlandı.
- **Kodda nasıl uygulandı?**
  - **QuickSort (`quick_sort_loans_by_overdue`, `quick_sort_by_overdue`):** **Median-of-three** pivot seçimi + **3-way Dutch National Flag** bölümleme + küçük yarıya özyineleme (tail recursion elimination) ile en kötü durumda bile `O(log m)` yığın derinliği sağlar. CLI (`src/main.c` seçenek `13`) ve GUI (`IDC_BTN_OVERDUE`) Gecikenler ve Ceza Raporu doğrudan `quick_sort_loans_by_overdue` (`loan_overdue_days` anahtarıyla azalan) çağırır.
  - **MergeSort (`merge_sort_by_title`, `merge_sort_by_year`):** Kararlı `O(N log N)` böl-ve-yönet sıralaması.
  - **Binary Search (`binary_search_by_year`, `binary_search_by_id`):** `binary_search_by_year` hedef yılın ilk indeksini (lower-bound) bulup aynı yıldaki tüm kitapları listeler.
- **Avantajı:** 3-way QuickSort eşit gecikme günlerinde `O(m)`'ye yaklaşır; MergeSort kararlı ve garantili `O(N log N)`'dir.
- **Gerçek kısıtı:** Yıl araması her çağrıda önce `avl_to_array` + `merge_sort_by_year` çalıştırdığı için tek sorgunun toplam maliyeti `O(N log N)`'dir.

### Geri Alma Yığını (`UndoStack`) ve Rezervasyon Kuyruğu (`ResQueue`) (`src/stack_queue.c`)
- **Neden seçildi?** Silinen kitapların LIFO sırasıyla geri alınması (`UndoStack`) ve tüm kopyaları ödünçte olan kitaplarda adil FIFO rezervasyon sırası (`ResQueue`) için seçildi.
- **Kodda nasıl uygulandı?** `stack_push`/`stack_pop` ve `queue_enqueue`/`queue_dequeue` bağlı liste üzerinden `O(1)` çalışır. İade anında `queue_pop_book_waiter` ilgili kitabın ilk bekleyenini çekip otomatik ödünç atar; raftaki kitabı alan üyenin varsa eski bekleyen kaydı `queue_remove_member_for_book` ile silinir. Standart `Üye` rolünde `queue_print_for_member` ve GUI `IDC_BTN_QUEUE_VIEW` yalnızca kendi kuyruk sırasını gösterir.
- **Avantajı:** Sabit kapasite limiti olmadan `O(1)` temel operasyonlar, monoton ID (`get_next_book_id`) ve başarısız `avl_insert` durumunda yığına geri koyma güvenliği.
- **Gerçek kısıtı:** `UndoStack` bellek içidir (program kapanınca sıfırlanır); `ResQueue` tek bağlı listede tutulduğundan kitaba özel arama/çıkarma `O(m)` doğrusal tarama gerektirir.

---

## 5. Zaman ve Uzay Karmaşıklığı Tablosu

**Değişken Tanımları:** `N`: aktif kitap sayısı (`AVL`), `L`: normalize sorgu/metin uzunluğu (`<= 512`), `w`: metindeki kelime sayısı, `c`: önek alt ağacında ziyaret edilen düğüm/sonuç sayısı, `k`: `UndoStack` boyutu, `m`: aktif ödünç veya `ResQueue` boyutu, `V`/`E`: graf düğüm/kenar sayısı, `A`: `max_id + 1` (aktif ID üst sınırı), `H`: `ReadHistory` kayıt sayısı (`<= 512`).

| Modül / İşlem | Dosya:Fonksiyon | Ortalama Zaman | En Kötü Zaman | Ek / Toplam Uzay | Uygulama Notu |
| :--- | :--- | :---: | :---: | :---: | :--- |
| **AVL — Ekle / Sil** | `src/avl.c:avl_insert`, `avl_delete` | `O(log N)` | `O(log N)` | `O(log N)` yığın / `O(N)` toplam | Her işlemde yükseklik ve denge rotasyonu. |
| **AVL — ID Ara** | `src/avl.c:avl_search` | `O(log N)` | `O(log N)` | `O(1)` ek | İteratif `while` döngüsü. |
| **AVL — Say / Diziye Aktar** | `src/avl.c:avl_count`, `avl_to_array` | `O(N)` | `O(N)` | `O(log N)` yığın (+ `O(N)` dizi) | Ayrı sayaç alanı tutulmaz. |
| **Trie — Kelime Bazlı Ekle/Sil** | `src/trie.c:trie_insert_text`, `trie_remove_text` | `O(L)` | `O(w * L)` | `O(N * L * 256)` toplam | Tam metin + her kelime indekslenir (`TRIE_CHARS=256`). |
| **Trie — Tekilleştirilmiş Önek** | `src/trie.c:trie_collect_prefix_ids_unique` | `O(L + c)` | `O(L + c * 256)` | `O(A)` `seen` + `O(L)` yığın | `seen[bid]` ile `O(1)` tekrar kontrolü. |
| **Birleşik Arama (GUI & CLI)** | `src/gui_main.c:refresh_book_list_internal`, `src/main.c` (`choice == 3`) | `O(L + c * log N)` *(Trie eşleşirse)* | `O(N * L)` *(0 eşleşmede fallback)* | `O(A + N)` | İki Trie 0 dönerse `trie_normalized_contains` tam taraması yapılır. |
| **Stack — Push / Pop** | `src/stack_queue.c:stack_push`, `stack_pop` | `O(1)` | `O(1)` | `O(1)` ek / `O(k)` toplam | Bağlı liste başından sabit zamanlı işlem. |
| **Queue — Enqueue / Dequeue** | `src/stack_queue.c:queue_enqueue`, `queue_dequeue` | `O(1)` | `O(1)` | `O(1)` ek / `O(m)` toplam | `front`/`rear` işaretçileriyle FIFO. |
| **Queue — Kitaba Göre Çek/Sıra** | `src/stack_queue.c:queue_pop_book_waiter`, `queue_position_for_member_book` | `O(m)` | `O(m)` | `O(1)` ek | `queue_print_for_member` üye kayıtlarına göre en kötü `O(m^2)`. |
| **QuickSort (3-Way + Median-of-3)** | `src/sort_search.c:quick_sort_loans_by_overdue`, `quick_sort_by_overdue` | `O(m log m)` | `O(m^2)` *(eşit/sıralıda `O(m)`)* | `O(log m)` yığın (garantili) | Geciken ödünçlerde `loan_overdue_days` azalan sıralama. |
| **MergeSort (Başlık / Yıl)** | `src/sort_search.c:merge_sort_by_title`, `merge_sort_by_year` | `O(N log N)` | `O(N log N)` | `O(N)` geçici tampon | Kararlı sıralama. |
| **Binary Search (Yıl / ID)** | `src/sort_search.c:binary_search_by_year`, `binary_search_by_id` | `O(log N)` | `O(log N)` | `O(1)` ek | **Çağrı noktası:** Yıl araması öncesi `MergeSort` nedeniyle toplam `O(N log N)`. |
| **Graf — BFS En Kısa Adım** | `src/graph.c:graph_bfs_shortest_path_active` | `O(V + E + V log N)` | `O(V + E + V log N)` | `O(V + E)` | Saf BFS (`avl_root==NULL`) `O(V + E)`; aktif filtrede `+ V log N`. |
| **Graf — Dijkstra En Kısa Yol** | `src/graph.c:graph_dijkstra_shortest_path_active` | `O(V^2 + E + V log N)` | `O(V^2 + E + V log N)` | `O(V + E)` | Dizi taramalı minimum düğüm seçimi. |
| **Graf — Otomatik Bağlama** | `src/graph.c:graph_auto_connect_book` | `O(N log N)` | `O(N log N)` | `O(N)` geçici dizi | Aktif kitaplar taranır, en fazla 2 kenar eklenir. |
| **Ortalama Puan Hesabı** | `include/book.h:book_rating_average` | `O(H)` | `O(H)` | `O(1)` ek | `history` dizisinde doğrusal tarama (`H <= 512`). |

---

## 6. Deneysel Performans Analizi (Benchmark)

Aşağıdaki tablo, güncel C11 kodunun `-Wall -Wextra -std=c11` ile derlenip geçici bir kopyada `src/benchmark.c` (CLI seçenek `15`) çalıştırılarak elde edilen **gerçek ölçüm** sonuçlarını göstermektedir (Windows x64, GCC MinGW-w64 UCRT64):

| `N` | `AVL_Ins` | `AVL_Srch` | `Trie_Ins` | `QSort` | `MergeSrt` | `BinSrch` *(1000 sorgu)* | `Stk+Que` *(2N işlem)* | `BFS` | `Dijkstra` |
| :-: | :-: | :-: | :-: | :-: | :-: | :-: | :-: | :-: | :-: |
| **100** | `0.000` | `0.000` | `0.000` | `0.000` | `0.000` | `0.000` | `0.000` | `0.000` | `0.000` |
| **500** | `0.000` | `0.000` | `0.000` | `0.000` | `0.000` | `1.000` | `0.000` | `0.000` | `1.000` |
| **1000** | `0.000` | `0.000` | `1.000` | `0.000` | `1.000` | `0.000` | `0.000` | `0.000` | `2.000` |

**Ölçüm Yorumu:**
- Windows UCRT ortamında standart C `clock()` zamanlayıcısı `CLOCKS_PER_SEC = 1000` (**1 ms çözünürlük**) ile çalıştığından `1 ms` altında tamamlanan işlemler `0.000 ms`, saat tik sınırına denk gelen kısa işlemler ise `1.000 ms` olarak gözlenir.
- `N` düğümlü zincir grafta `BFS` (`O(V + E)`) tüm boyutlarda `1 ms` altında kalırken, doğrusal minimum taramalı `Dijkstra` (`O(V^2)`) `N = 500 -> 1000` geçişinde en belirgin artış eğilimini (`1.000 ms -> 2.000 ms`) göstermektedir.
- `Trie_Ins` tarafındaki `1.000 ms` ölçümü düğüm başına `calloc(1, sizeof(TrieNode))` (~2 KB sıfırlama) bellek tahsis sabit çarpanından kaynaklanmakta; `AVL_Srch`, `QSort` (tekrarlı değerlerde 3-way partition) ve `Stk+Que` (`O(1)`) `N = 1000` ölçeğinde milisaniye altında kalmaktadır.

---

## 7. Yetki Sistemi ve Demo Hesapları

### Güncel Demo Giriş Hesapları (`data/members.csv`)

| ID | Kullanıcı Adı | Şifre | Rol Kodu | Rol |
| :-: | :--- | :--- | :-: | :--- |
| `0` | `admin` | `admin` | `2` | **Main Admin** |
| `1` | `akin` | `1234` | `1` | **Admin** |
| `2` | `fatih` | `1234` | `1` | **Admin** |
| `3` | `lwod` | `123` | `0` | **Üye** |

### 3 Seviyeli Rol ve Gizlilik Matrisi

| Özellik / Erişim | Üye (`0`) | Admin (`1`) | Main Admin (`2`) |
| :--- | :---: | :---: | :---: |
| Katalog arama (Çift Trie), kategori filtresi, sıralama, graf analizi | Evet | Evet | Evet |
| Ödünç alma, kendi kitabını iade etme, `+3 gün` süre uzatma | Evet | Evet | Evet |
| Profilim, Okuduğum Kitaplar ve `1–5` puanlama | Evet | Evet | Evet |
| Çoklu stok/adet sütunu ve başka üyelerin ödünç adları | **Gizli** | Görünür | Görünür |
| Bekleme kuyruğu görünümü (`IDC_BTN_QUEUE_VIEW` / CLI `8`) | **Yalnızca kendi sırası** | Tam liste | Tam liste |
| Gecikenler ve Ceza Raporu (`IDC_BTN_OVERDUE` / CLI `13`) | **Engelli** (`member_is_staff`) | Evet | Evet |
| Kitap ekle/sil, Undo, `+ Kat` yeni kategori | Hayır | Evet | Evet |
| Kullanıcı Yönetimi (ekle/düzenle/sil) | Hayır | Yalnızca `Üye` hesapları | Tüm `Üye` + `Admin` hesapları |
| Şifre görünürlüğü (`Sifreleri Goster`) | Hayır | Kendi + `Üye` hesapları | Tüm hesaplar |

---

## 8. Veri Şeması (7 CSV Dosyası) ve Güncel İstatistikler

Tüm `csv_save_*` fonksiyonları (`src/csv_io.c`) doğrudan hedef dosyayı kesip üzerine yazmak yerine önce `<dosya>.tmp` geçici dosyasını açar (`csv_open_temp_file`), yazım tamamlanınca `ferror`/`fflush`/`fclose` denetiminden geçirir ve Windows'ta `MoveFileExA(tmp_path, target_path, MOVEFILE_REPLACE_EXISTING)`, POSIX'te `rename` ile hedef dosyayı atomik olarak değiştirir. Win32 ANSI (`*A`) ve `strtok` uyumu için CSV alanları ASCII tutulur; kullanıcı girişlerinde `,`, `"` ve satır sonu karakterleri engellenir.

| Dosya | Güncel Kayıt | Sütun Şeması | Not |
| :--- | :---: | :--- | :--- |
| `data/books.csv` | **14** kitap (`ID 1–14`) | `id,title,author,category,year,is_on_shelf,borrowed_by_id,days_borrowed,extended,total_copies` | Toplam `22` fiziksel kopya (`1–3` kopya/kitap). |
| `data/categories.csv` | **6** kategori | `category` | `Roman`, `Tarih`, `Bilim`, `Yazilim`, `Felsefe`, `Bilim Kurgu`. |
| `data/members.csv` | **4** hesap | `id,username,password,role` | `1` Main Admin, `2` Admin, `1` Üye. |
| `data/loans.csv` | **8** aktif ödünç | `book_id,member_id,days_borrowed,extended` | **2 gecikmiş:** `#4` (`fatih`, `18` gün / `15 TL`), `#7` (`akin`, `21` gün / `30 TL`). |
| `data/reservations.csv` | **2** bekleyen | `book_id,member_id` | `#7` için `#0 admin`, `#4` için `#3 lwod` (tüm kopyaları ödünçte kitaplar). |
| `data/history.csv` | **13** okuma kaydı | `member_id,username,book_id,book_title,book_author,days_held,return_date,fine_paid,rating` | `10` puanlı (`1–5`), `3` puansız (`0`). |
| `data/relations.csv` | **22** kenar | `book_id_1,book_id_2,distance` | `14` aktif kitabın tamamı bağlı (`15` benzersiz düğüm; silinen `#15` aktif AVL filtresiyle otomatik dışlanır). |

---

## 9. Kurulum, Derleme ve Çalıştırma

### Gereksinimler
- **Derleyici:** GCC (`-std=c11` destekli — Windows'ta MinGW-w64 / MSYS2, Linux/macOS'ta GCC)
- **Derleme Aracı:** `make` veya Windows'ta `mingw32-make`
- **Platform:** CLI tüm platformlarda, Win32 GUI (`-lgdi32 -lcomctl32 -lm -mwindows`) yalnızca Windows'ta derlenir.

### Derleme (`-Wall -Wextra -std=c11`)

```bash
# Hem CLI hem Win32 GUI hedeflerini derle (Windows / MinGW)
mingw32-make all

# Yalnızca CLI hedefini derle (Linux / macOS / Windows)
make cli

# Yalnızca Win32 GUI hedefini derle (Windows)
mingw32-make gui
```

**Güncel derleme durumu:** Hem `kutuphane` (CLI) hem `kutuphane_gui` (Win32 GUI) hedefleri `-Wall -Wextra -std=c11 -Iinclude` altında **0 hata ve 0 uyarı** ile derlenir.

### Çalıştırma

```bash
# Proje kök dizininden (data/*.csv göreceli yolunu bulabilmesi için)
./kutuphane          # Windows PowerShell: .\kutuphane.exe
.\kutuphane_gui.exe  # Win32 GUI (Windows)
```

---

## 10. Örnek Kullanım, Canlı Demo Akışı ve Graf Çıktısı

### 5 Adımlı Canlı Demo Akışı
1. **Rol ve Gizlilik (`lwod / 123` — Üye):** Stok/adet sütununun gizlendiğini, yönetici panelinin kapalı olduğunu ve `Bekleme Kuyrugu (FIFO Queue)` ekranında yalnızca kendi Kitap `#4` sırasının göründüğünü inceleyin.
2. **Birleşik Arama, Filtre, Yıl Arama ve Tema:** Arama kutusuna `"dostoyevski"` (Yazar Trie -> `#1, #2`), `"ceza"` (Başlık kelime Trie -> `#1`) ve `"toyev"` (alt-dize fallback) yazın; `Yil Bul: 1988` (`MergeSort + Binary Search` -> `#6, #7, #14`) sorgusunu çalıştırın ve **Canlı Stüdyo ↔ Midnight Aurora** temasını değiştirin.
3. **Çoklu Kopya Ödünç, `+3 Gün` ve Puanlama:** `Profilim` penceresinde aktif ödünçleri, `+3 Gun Uzat` kuralını (gecikmiş veya bekleyeni olan kitapta engel) ve `Okudugum Kitaplar` üzerinden `1–5` puan güncellemeyi gösterin; çıkışta tüm alt pencerelerin otomatik kapandığını gözlemleyin.
4. **Yönetici Araçları (`admin / admin` — Main Admin):** `Gecikenler ve Ceza Raporu (QuickSort)` ile `#7` (`30 TL`) ve `#4` (`15 TL`) kayıtlarını, `Kullanici Yonetimi` rol/şifre kontrolünü, yeni kitap ekleme (otomatik graf bağlantısı) ve silip `Undo` ile geri almayı test edin.
5. **Canlı Graf (BFS vs Dijkstra) ve Benchmark:** `Kitap Oneri Grafi` penceresinde `1 -> 9` ve `12 -> 9` yollarını karşılaştırın, ardından `Big-O & Benchmark` penceresini açın.

### Gerçek Graf Yolu Karşılaştırması (`data/relations.csv`)

| Sorgu | Algoritma | Adım | Toplam Maliyet | Bulunan Yol |
| :---: | :--- | :-: | :-: | :--- |
| **`1 -> 9`** | **BFS** (En Az Adım) | `2` | `11` | `[1: Suc ve Ceza] -> [12: 1984] -> [9: Clean Code]` |
| **`1 -> 9`** | **Dijkstra** (En Düşük Maliyet) | `5` | `8` | `[1: Suc ve Ceza] -> [12: 1984] -> [4: Tufek Mikrop ve Celik] -> [5: Kozmos] -> [7: The C Programming Language] -> [9: Clean Code]` |
| **`12 -> 9`** | **BFS** (En Az Adım) | `1` | `9` | `[12: 1984] -> [9: Clean Code]` |
| **`12 -> 9`** | **Dijkstra** (En Düşük Maliyet) | `4` | `6` | `[12: 1984] -> [4: Tufek Mikrop ve Celik] -> [5: Kozmos] -> [7: The C Programming Language] -> [9: Clean Code]` |

---

## 11. Güvenlik, Bellek Yönetimi ve Kararlılık Önlemleri

- **Dangling Pointer / UAF Koruması:** Ana `ListView` (`hListBooks`) satırlarının `lParam` alanında ham `Book*` yerine güvenli `(LPARAM)(INT_PTR)b->id` saklanır (`populate_listview_from_array`) ve her erişimde `avl_search` + `NULL` kontrolü yapılır.
- **Atomik Bellek Büyütme ve `NULL` Kontrolleri:** `graph_get_or_add_vertex` iki yeni diziyi ayırmadan eski işaretçileri değiştirmez; `avl_insert`, `trie_create_node` ve `graph_create` başarısızlıkları denetlenir; GDI nesnelerinde (`HPEN`/`HBRUSH`) tema geçişleri dâhil `DeleteObject` temizliği uygulanır.
- **Tampon Taşması Koruması:** Çok parçalı metin oluşturmada `advance_snprintf_off` / `bench_advance_off` ile ofset tampon sınırına kelepçelenir.
- **Giriş ve İş Kuralı Doğrulaması:** CLI'da hatalı girişte çıkış tuzağını kaldıran `read_int_strict`, `1000–2100` yayın yılı doğrulaması, gecikmiş ödünçlerde `+3 gün` uzatma engeli ve `sync_history_username_*` içinde string yerine yalnızca `member_id` eşleştirmesi.
- **Monoton Kitap ID, Güvenli Undo ve Oturum Temizliği:** `get_next_book_id` AVL, `UndoStack`, `ReadHistory` ve `BookGraph` maksimumlarına bakarak çakışmasız ID üretir; başarısız Undo yığına geri alınır; çıkışta (`IDC_BTN_LOGOUT`) tüm açık alt pencereler kapatılır ve `g_undo_stack` sıfırlanır.
- **Kuyruk Gizliliği ve Sıfır Derleyici Uyarısı:** Standart `Üye` diğer üyelerin kuyruk/ödünç kimliklerini göremez; 64-bit `(HMENU)(INT_PTR)IDC_*` dönüşümleri ve `-lm` bağlantısıyla `-Wall -Wextra -std=c11` altında sıfır uyarı elde edilir.

---

## 12. Bilinen Sınırlamalar ve Gelecek Geliştirmeler

- **Dijkstra `O(V^2)` Uygulaması:** Öncelik kuyruğu (min-heap) yerine doğrusal minimum tarama kullanılır; büyük seyrek graflarda ikili min-heap ile `O((V + E) log V)`'ye indirilebilir.
- **Trie Bellek Ayak İzi ve Budama:** `TRIE_CHARS = 256` işaretçi dizisi düğüm başına ~2 KB tüketir ve silmede boş ara düğümler budanmaz; daraltılmış alfabe (~45 karakter), Radix Tree (Patricia Trie) ve referans sayaçlı budama ile bellek kullanımı düşürülebilir.
- **Benchmark Zamanlayıcı Hassasiyeti:** Standart `clock()` Windows UCRT'de `1 ms` çözünürlük sunar; mikrosaniye ölçümü için `QueryPerformanceCounter` (Windows) / `clock_gettime(CLOCK_MONOTONIC)` (POSIX) eklenebilir.
- **ASCII CSV ve Win32 ANSI (`*A`) API:** Tam UTF-8/Unicode desteği ve virgüllü alanlar için RFC 4180 tırnaklı CSV ayrıştırıcısı ile Win32 `*W` API geçişi yapılabilir.
- **Modüler GUI, Skorlamalı Arama ve Otomatik Testler:** `src/gui_main.c` (`8.851` satır) alt modüllere (`gui_theme.c`, `gui_graph.c`, `gui_users.c` vb.) bölünebilir; Dashboard görünümünde tam `Tab` klavye akışı, basit TF-IDF skorlamalı arama ve `tests/` altında otomatik birim test paketi eklenebilir.
- **Düz Metin Şifreler:** Eğitim/demo kapsamında `data/members.csv` şifreleri düz metindir; üretim ortamı için tuzlanmış kriptografik özetleme gerekir.

---

## 13. Ekran Görüntüleri

GitHub deposuna ekran görüntülerini eklemek için `docs/screenshots/` klasörüne aşağıdaki görselleri yerleştirip bağlantıları etkinleştirebilirsiniz:

| Ekran | Önerilen Dosya Adı | İçerik |
| :--- | :--- | :--- |
| **Giriş Ekranı** | `docs/screenshots/01-login.png` | Rol ipucu ve tema anahtarı ile `VIEW_LOGIN` ekranı |
| **Ana Ekran (Açık Tema)** | `docs/screenshots/02-main-light.png` | **Canlı Stüdyo** teması, 4 renkli KPI kartı, puan renkleri |
| **Ana Ekran (Koyu Tema)** | `docs/screenshots/03-main-dark.png` | **Midnight Aurora** teması ve canlı çift Trie araması |
| **Canlı Graf (BFS vs Dijkstra)** | `docs/screenshots/04-graph.png` | `1 -> 9` sorgusunda mavi BFS ve yeşil Dijkstra yolu |
| **Big-O & Benchmark** | `docs/screenshots/05-benchmark.png` | `N = 100 / 500 / 1000` ortak performans tablosu |
| **Gecikenler Raporu** | `docs/screenshots/06-overdue.png` | `QuickSort` ile sıralı cezalı ödünçler (`#7`, `#4`) |
| **Profilim & Geçmiş** | `docs/screenshots/07-profile.png` | Aktif ödünçler, `+3 Gün` uzatma ve `1–5` puanlama |

---

## 14. Ders, Ekip ve İş Bölümü

Bu proje, **Veri Yapıları ve Algoritmalar** dersi final teslimi kapsamında saf **C11** standartlarıyla 2 kişilik ekip tarafından geliştirilmiştir. Ayrıntılı akademik sunum ve savunma notları proje kök dizinindeki `RAPOR.md` dosyasında yer almaktadır.

### Ekip Üyeleri ve Görev Dağılımı

| Ad Soyad | Öğrenci No | Sorumlu Olduğu Modüller | Görev Alanı |
| :--- | :---: | :--- | :--- |
| **Akın Akgül** | `25120205018` | `avl.c`, `trie.c`, `stack_queue.c`, `sort_search.c` | AVL ağacı, çift Trie arama, Undo Stack, FIFO bekleme kuyruğu, MergeSort, 3-Way QuickSort, Binary Search ve iş kuralları |
| **Fatih Göktürk** | `25120205017` | `graph.c`, `csv_io.c`, `benchmark.c`, `gui_main.c` | Ağırlıklı graf (BFS, Dijkstra, otomatik bağlama), 7 CSV atomik kalıcılık, ortak benchmark modülü, Win32 GUI ve rol/tema ekranları |
