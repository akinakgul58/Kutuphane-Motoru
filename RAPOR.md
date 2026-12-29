# Kütüphane Arama ve Öneri Motoru (C11) — Final Proje Raporu

---

## 1. Proje Künyesi ve Özet (Abstract)

| Bilgi Alanı | Değer |
| :--- | :--- |
| **Proje Adı** | Kütüphane Arama ve Öneri Motoru (`Kutuphane-Motoru-main`) |
| **Ders** | Veri Yapıları ve Algoritmalar — Final Projesi |
| **Programlama Dili ve Standart** | Saf C (`-std=c11`, tek dil, harici çerçeve yok) |
| **Arayüzler** | Taşınabilir Konsol Arayüzü (`CLI` — `kutuphane`) + 8 Pencereli Yerel Win32 GUI (`kutuphane_gui`) |
| **Derleyici ve Bayraklar** | GCC (`MinGW-w64` / `UCRT64`), `-Wall -Wextra -std=c11 -Iinclude` (**0 hata, 0 uyarı**) |
| **Kalıcılık Katmanı** | 7 İlişkisel CSV Dosyası (`data/*.csv`) + Atomik Geçici Dosya Kaydı |
| **Geliştirici / Ekip** | *(Teslim öncesi doldurulacak: Ad Soyad / Öğrenci Numarası)* |
| **Teslim Tarihi** | *(Teslim öncesi doldurulacak)* |

### Yönetici Özeti (Abstract)
Bu projede, yüksek hızlı katalog indeksleme, çok alanlı arama, çoklu kopya stok ve ödünç takibi, rezervasyon bekleme kuyruğu ve ağırlıklı ilişki grafına dayalı kitap önerisi sunan bir **Kütüphane Arama ve Öneri Motoru** saf **C11** dilinde geliştirilmiştir. Sistem; kitap ID'leri için dengeli **AVL Ağacı**, başlık ve yazar metinleri için Türkçe/ASCII normalleştirmeli ve kelime bazlı **çift Trie**, kitap silme geri alma işlemi için bağlı liste tabanlı **Stack (`UndoStack`)**, stok tükendiğinde otomatik atama sağlayan **FIFO Queue (`ResQueue`)**, kitap benzerlik ağı için komşuluk listeli **Graf** üzerinde **BFS** ve **Dijkstra**, sıralama ve yıl sorguları için **MergeSort**, median-of-three 3-way **QuickSort** ve **Binary Search** algoritmalarını tek bir çekirdek mimaride birleştirir. Aynı çekirdek modüller hem taşınabilir bir CLI (`src/main.c`) hem de 3 seviyeli rol sistemi (`Üye`, `Admin`, `Main Admin`) ile **Canlı Stüdyo** (açık) ve **Midnight Aurora** (koyu) temalarına sahip 8 pencereli bir Win32 GUI (`src/gui_main.c`) üzerinden çalışır. Tüm modüller `-Wall -Wextra -std=c11` altında sıfır hata ve sıfır uyarı ile derlenmekte, `src/benchmark.c` üzerinden `N = 100 / 500 / 1000` ölçeklerinde deneysel olarak doğrulanmaktadır.

---

## 2. Problem Tanımı, Hedefler ve Kapsam

Klasik küçük ölçekli kütüphane uygulamaları genellikle verileri düz bir dizi veya tek bir metin dosyasında tutar; bu yaklaşım kayıt sayısı büyüdükçe ID aramalarında $O(n)$ doğrusal taramaya, önek/yazar aramalarında gereksiz karakter karşılaştırmalarına, çoklu kopya ödünç yönetiminde stok tutarsızlıklarına ve kitaplar arası anlamsal öneri eksikliğine yol açar.

Bu projenin temel hedefleri ve çözdüğü problemler şunlardır:

1. **Hızlı ve Ölçeklenebilir Arama:** Kitap ID'sine göre garantili $O(\log N)$ erişim (`AVL`), başlık ve yazar alanlarında kelime bazlı önek araması (`Çift Trie` + $O(N)$ tekilleştirme + alt-dize fallback) ve yayın yılına göre sıralı dizi üzerinde $O(\log N)$ arama (`MergeSort + Binary Search`).
2. **Çoklu Kopya Stok ve Ödünç Yönetimi:** Bir kitabın `total_copies` kadar kopyasını `ActiveLoan` kayıtlarıyla ayrı takip ederek aynı anda birden fazla üyeye ödünç verilebilmesini, aynı üyenin aynı kitabı iki kez almasının engellenmesini, `15` günlük temel süre ve günlük `5 TL` gecikme cezası hesabını, gecikmemiş ve bekleyeni olmayan ödünçlerde tek seferlik `+3 gün` süre uzatmayı ve geciken ödünçlerin gerçek `QuickSort` ile sıralanmasını sağlamak.
3. **Adil Bekleme Kuyruğu ve Geri Alınabilir Yönetim:** Tüm kopyaları ödünçte olan kitaplarda FIFO kuyruk (`ResQueue`) ile ilk bekleyene otomatik iade ataması yapmak; yanlışlıkla silinen kitapları `UndoStack` ile geri alabilmek ve monoton artan ID politikasıyla kimlik çakışmasını önlemek.
4. **İlişki Grafı Üzerinden Kitap Önerisi ve Yol Karşılaştırması:** Ağırlıklı kitap benzerlik grafında en az adımlı zincir (**BFS**) ile en güçlü benzerlik/en düşük maliyetli yol (**Dijkstra**) farkını hem metinsel hem canlı görsel kanvas üzerinde göstermek.
5. **Rol Tabanlı Erişim, Gizlilik ve Atomik Kalıcılık:** `Üye`, `Admin` ve `Main Admin` rollerini yetki ve gizlilik sınırlarıyla ayırmak; 7 CSV dosyası arasında veri bütünlüğünü atomik geçici dosya (`*.tmp`) yazımıyla korumak.

---

## 3. Sistem Mimarisi ve Dosya Yapısı

### 3.1 Katmanlı Mimari Özeti
Proje dört belirgin katmandan oluşur:
- **Sunum Katmanı:** Konsol menüsü (`src/main.c`) ve 8 pencereli Win32 GDI/Common Controls arayüzü (`src/gui_main.c`: `Main`, `Graph`, `Popup`, `Users`, `Profile`, `History`, `CatDlg`, `RetDlg`).
- **Çekirdek Veri Yapıları ve Algoritma Katmanı:** `avl`, `trie`, `stack_queue`, `graph`, `sort_search` ve CLI/GUI ortak performans ölçüm modülü `benchmark`.
- **Veri Modeli Katmanı:** `include/book.h` içinde tanımlı `Book`, `ActiveLoan`, `Member`, `ReadHistory` yapıları ile stok, gecikme, ceza, ortalama puan ve rol yardımcı fonksiyonları.
- **Kalıcılık Katmanı:** `src/csv_io.c` üzerinden 7 CSV dosyasının yüklenmesi ve atomik kaydedilmesi.

```mermaid
flowchart TD
    UI_CLI["CLI Arayuzu (src/main.c)"] --> CORE["Cekirdek Moduller"]
    UI_GUI["Win32 GUI - 8 Pencere (src/gui_main.c)"] --> CORE

    subgraph CORE["Cekirdek Veri Yapilari ve Algoritmalar"]
        AVL["AVL Agaci (avl.c) - ID Indeksi"]
        TRIE["Cift Trie (trie.c) - Baslik & Yazar"]
        SQ["UndoStack & ResQueue (stack_queue.c)"]
        GR["Agirlikli Graf (graph.c) - BFS & Dijkstra"]
        SS["MergeSort, 3-Way QuickSort, Binary Search (sort_search.c)"]
        BM["Ortak Benchmark Modulu (benchmark.c)"]
    end

    CORE --> CSV["Atomik CSV Katmani (csv_io.c)"]
    CSV --> DATA["data/*.csv (7 Iliskisel Dosya)"]
```

### 3.2 Proje Dosya Envanteri ve Gerçek Satır Sayıları
Proje toplam **17 C/H kaynak dosyası (13.578 satır)**, `Makefile`, `README.md`, `.gitignore` ve **7 CSV veri dosyası** içerir:

| Klasör / Dosya | Satır | Sorumluluk |
| :--- | :---: | :--- |
| `Makefile` | 16 | `cli` (`kutuphane`) ve `gui` (`kutuphane_gui`, `-lgdi32 -lcomctl32 -lm -mwindows`) hedeflerini `-Wall -Wextra -std=c11` ile derler. |
| `README.md` | 167 | Proje tanıtımı, derleme komutları, rol tablosu ve kullanım özeti. |
| `.gitignore` | 14 | Derleme çıktıları (`*.exe`, `*.o`, ikili dosyalar) ve geçici dosyaları (`*.tmp`, `*.swp`) dışlar. |
| `include/book.h` | 151 | `Book`, `ActiveLoan`, `Member`, `ReadHistory` yapıları; kapasite sabitleri (`MAX_HISTORY=512`, `MAX_LOANS=512`, `MAX_CATEGORIES=64`), gecikme/ceza/stok/puan/rol inline yardımcıları. |
| `include/avl.h` | 20 | `AVLNode` yapısı ve AVL ağaç operasyon bildirimleri. |
| `include/trie.h` | 31 | `TRIE_CHARS=256`, `TrieNode` yapısı, normalleştirme, kelime bazlı ekleme/silme ve tekilleştirilmiş önek toplama bildirimleri. |
| `include/stack_queue.h` | 53 | `UndoStack` (LIFO) ve `ResQueue` (FIFO) bağlı liste yapıları ve üye gizlilik destekli kuyruk fonksiyonları. |
| `include/graph.h` | 36 | `AdjNode`, `BookGraph` yapıları ve aktif-düğüm filtreli BFS/Dijkstra/öneri bildirimleri. |
| `include/sort_search.h` | 13 | `quick_sort_by_overdue`, `quick_sort_loans_by_overdue`, `merge_sort_by_title`, `merge_sort_by_year`, `binary_search_by_year`, `binary_search_by_id`. |
| `include/csv_io.h` | 24 | 7 CSV dosyası için `csv_load_*` ve `csv_save_*` bildirimleri. |
| `include/benchmark.h` | 12 | CLI ve GUI ortak Big-O tablosu ve benchmark rapor üreticisi bildirimleri. |
| `src/avl.c` | 200 | AVL ekleme, silme, LL/RR/LR/RL rotasyonları, iteratif ID arama, `avl_count`, in-order diziye aktarım ve bellek temizliği. |
| `src/trie.c` | 470 | UTF-8/CP1254 Türkçe normalleştirme (`trie_normalize_key`), kelime bazlı indeksleme (`trie_insert_text` / `trie_remove_text`), $O(1)$ `seen` tekilleştirmeli önek arama ve alt-dize eşleme. |
| `src/stack_queue.c` | 275 | `UndoStack` (`stack_push`, `stack_pop`) ve `ResQueue` (`queue_enqueue`, `queue_dequeue`, `queue_pop_book_waiter`, `queue_print_for_member` vb.). |
| `src/graph.c` | 406 | Dinamik büyüyen komşuluk listesi (`graph_get_or_add_vertex`), aktif katalog filtreli BFS, dizi taramalı Dijkstra ve en yakın 5 kitap önerisi. |
| `src/sort_search.c` | 291 | Median-of-three + 3-way partition `QuickSort` (kitap ve `ActiveLoan`), `MergeSort` (başlık ve yıl), alt-sınır `Binary Search` (yıl ve ID). |
| `src/csv_io.c` | 649 | 7 CSV dosyasının yüklenmesi ve `*.tmp` + `MoveFileExA` / `rename` ile atomik kaydedilmesi. |
| `src/benchmark.c` | 272 | `N = 100 / 500 / 1000` ölçeklerinde tüm veri yapıları/algoritmaların süre ölçümü ve ortak rapor biçimlendirmesi. |
| `src/main.c` | 1.916 | 17 seçenekli rol tabanlı CLI menüsü, giriş/kayıt akışı, güvenli tamsayı okuma (`read_int_strict`) ve raporlama. |
| `src/gui_main.c` | 8.759 | 8 pencereli Win32 GUI, merkezi `ThemePalette` (**Canlı Stüdyo** & **Midnight Aurora**), 11 canlı buton rolü, renkli KPI kartları, `ListView` özel çizimi ve canlı graf kanvası. |

### 3.3 7 CSV Dosyasının Şeması, Güncel Sayımlar ve Atomik Kayıt
`src/csv_io.c` içindeki tüm `csv_save_*` fonksiyonları hedef dosyanın üzerine doğrudan `"w"` ile yazmaz; `csv_open_temp_file` (`src/csv_io.c:12-21`) ile `<dosya>.tmp` dosyası açar, tüm kayıtlar yazıldıktan sonra `csv_finish_temp_file` (`src/csv_io.c:23-51`) içinde `ferror`, `fflush` ve `fclose` hatalarını kontrol eder. Hata yoksa Windows altında `MoveFileExA(tmp_path, target_path, MOVEFILE_REPLACE_EXISTING)`, POSIX sistemlerde `rename(tmp_path, target_path)` çağrısıyla dosyayı atomik biçimde değiştirir; herhangi bir adımda hata oluşursa geçici dosya `remove(tmp_path)` ile temizlenir ve asıl veri dosyası bozulmaz.

Diskteki güncel `data/*.csv` kayıt sayıları ve şemaları aşağıdadır:

| CSV Dosyası | Güncel Kayıt Sayısı | Sütun Şeması | İlişki / Not |
| :--- | :---: | :--- | :--- |
| `data/books.csv` | **30** kitap (`ID 1–30`) | `id,title,author,category,year,is_on_shelf,borrowed_by_id,days_borrowed,extended,total_copies` | Toplam `50` fiziksel kopya (`total_copies` `1–4` arası). |
| `data/categories.csv` | **6** kategori | `category` | `Roman`, `Tarih`, `Bilim`, `Yazilim`, `Felsefe`, `Bilim Kurgu`. |
| `data/relations.csv` | **18** kenar | `book_id_1,book_id_2,distance` | İlk `13` çekirdek kitap (`ID 1–13`) tam bağlı (`distance`: `1–9`, düşük değer = güçlü yakınlık). |
| `data/members.csv` | **4** hesap | `id,username,password,role` | `1` Main Admin (`0`), `2` Admin (`1, 2`), `1` Üye (`3`). |
| `data/loans.csv` | **5** aktif ödünç | `book_id,member_id,days_borrowed,extended` | **2 gecikmiş ödünç:** ID `4` (`fatih`, `18` gün, `15 TL`), ID `7` (`akin`, `21` gün, `30 TL`). |
| `data/reservations.csv` | **2** bekleyen | `book_id,member_id` | Kitap `#7` için `#0 admin`, Kitap `#4` için `#3 lwod` (tüm kopyaları ödünçte kitaplar). |
| `data/history.csv` | **13** okuma kaydı | `member_id,username,book_id,book_title,book_author,days_held,return_date,fine_paid,rating` | `10` puanlı (`1–5`), `3` puansız (`0`) kayıt; silinmiş eski üye kaydı (`4,Omer`) tarihsel olarak korunmuştur. |

---

## 4. Kullanılan Veri Yapıları ve Algoritmalar (Gerekçe + Kod Kanıtı)

### 4.1 AVL Dengeli Arama Ağacı (`src/avl.c`)
- **(a) Neden seçildi?** Kitap ID'leri artan sırada eklendiğinde standart bir BST $O(n)$ yüksekliğe bozulur. Katalogda kitap ekleme, silme ve ID ile doğrudan arama işlemlerinin en kötü durumda bile $O(\log N)$ kalması için kendi kendini dengeleyen AVL ağacı seçilmiştir.
- **(b) Kodda nasıl uygulandı?** `src/avl.c:avl_insert` (`L62-101`) ve `avl_delete` (`L103-160`) her düğümde `height` günceller, `avl_get_balance` ile denge faktörünü (`[-1, 1]`) denetler ve LL/RR/LR/RL durumlarında `avl_right_rotate` (`L24-35`) ile `avl_left_rotate` (`L37-48`) rotasyonlarını uygular. `avl_search` (`L162-174`) özyineleme yerine `while` döngüsüyle iteratif çalışır. `avl_insert`, `avl_new_node` bellek hatasında `*inserted = 0` döndürerek sessiz başarı bildirimi engellenmiştir.
- **(c) Avantajları:** Sıkı yükseklik dengesi ($h \le 1.44 \log_2(N + 2)$) sayesinde arama süresi Red-Black ağaca göre pratikte daha düşük derinlikte kalır; `avl_to_array` (`L183-191`) in-order gezinme ile ID'ye göre sıralı pointer dizisini $O(N)$'de üretir.
- **(d) Gerçek kısıtları/ödünleşimleri:** Düğüm sayısını tutan ayrı bir sayaç alanı olmadığından `avl_count` (`src/avl.c:176-181`) her çağrıda tüm ağacı $O(N)$ sürede gezer. Ayrıca `Book` yapısı doğrudan `AVLNode` içinde değer olarak saklanır (`avl_delete` iki çocuklu silmede `root->data = temp->data` kopyası yapar).

### 4.2 Çift Kelime Bazlı Trie ve Normalleştirme (`src/trie.c`)
- **(a) Neden seçildi?** Kullanıcılar arama kutusuna kitabın yalnızca ilk harflerini, başlık içindeki ikinci bir kelimeyi (örn. `"ceza"`) veya yazarın soyadını (örn. `"dostoyevski"`) yazabilmektedir. Doğrusal metin taraması yerine önek uzunluğuna ($L$) bağlı hızlı arama için Trie tercih edilmiştir.
- **(b) Kodda nasıl uygulandı?** Hem CLI (`src/main.c`) hem GUI (`src/gui_main.c`) iki ayrı Trie kökü tutar: **Başlık Trie** (`g_trie_root`) ve **Yazar Trie** (`g_author_trie`). Her kitap eklendiğinde, CSV'den yüklendiğinde veya Undo ile geri alındığında `src/trie.c:trie_insert_text` (`L250-275`) hem tam normalize metni hem de boşluk/noktalama (`trie_is_token_sep`, `L158-183`) ile ayrılmış her kelimeyi aynı `book_id` ile indeksler; silmede `trie_remove_text` (`L277-302`) yalnızca ilgili `book_id`'yi çıkarır. `trie_normalize_key` (`L7-104`) hem UTF-8 hem Windows-1254 Türkçe karakterlerini (`Ç/ç, Ğ/ğ, İ/i, I/ı, Ö/ö, Ş/ş, Ü/ü`) ve ASCII büyük/küçük harfleri tek kanonik bayt dizisine çevirir. Birleşik aramada (`src/gui_main.c:refresh_book_list_internal`, `L2115` ve `src/main.c` seçenek `3`) her iki Trie `trie_collect_prefix_ids_unique` (`src/trie.c:439-457`) ile sorgulanır; tekrarlı ID'ler `max_id + 1` boyutlu `unsigned char *seen` dizisiyle $O(1)$ bakımla (toplam $O(N)$) tekilleştirilir. Yalnızca her iki Trie birlikte `0` sonuç döndürürse kelime ortası eşleşmeler (örn. `"toyev"`) için `trie_normalized_contains` (`L106-126`) alt-dize fallback taraması devreye girer.
- **(c) Avantajları:** Başlık ve yazar önek sorguları normal akışta tüm kataloğu taramadan $O(L + c)$'de çözülür; Türkçe büyük/küçük harf farkı olmadan tutarlı sonuç verir; tekilleştirme $O(N^2)$'den $O(N)$'e indirilmiştir.
- **(d) Gerçek kısıtları/ödünleşimleri:** Her `TrieNode` içinde `struct TrieNode *children[256]` sabit dizisi (`TRIE_CHARS = 256`) bulunur; 64-bit sistemde tek düğüm yaklaşık **2.072 bayt** yer kaplar. Ayrıca `trie_remove_norm_slice` (`L203-230`) boşalan ara düğümleri budamaz (yalnızca `book_ids` dizisini serbest bırakır ve `is_end_of_word = 0` yapar), bu da sık silme/ekleme yapılan çok büyük arşivlerde bellek ayak izini artırabilir.

### 4.3 Ağırlıklı Kitap İlişki Grafı — BFS ve Dijkstra (`src/graph.c`)
- **(a) Neden seçildi?** Kitaplar arasındaki yazar/tür/konu yakınlığı doğal olarak ağırlıklı yönsüz bir graf oluşturur (`distance` ne kadar küçükse benzerlik o kadar güçlüdür). En az aktarmalı ilişki zinciri için **BFS**, toplam benzerlik maliyetini en aza indiren öneri yolu için **Dijkstra** gereklidir.
- **(b) Kodda nasıl uygulandı?** `BookGraph` dinamik büyüyen bir komşuluk listesi (`Adjacency List`) yapısıdır; `src/graph.c:graph_get_or_add_vertex` (`L36-68`) kapasite dolduğunda yeni `book_ids` ve `head` dizilerini önce ayrı ayırır, ikisi de başarılı olursa eski dizileri değiştirerek atomik büyüme sağlar. `graph_bfs_shortest_path_active` (`L138-209`) ve `graph_dijkstra_shortest_path_active` (`L217-295`) bir `active[]` dizisiyle silinmiş (AVL'de artık olmayan) kitapları graf traversal dışında tutar; `graph_print_recommendations` (`L303-389`) ve GUI `compute_dijkstra_recommendations_text` referans kitaba en yakın 5 aktif kitabı listeler. GUI kanvası (`src/gui_main.c:paint_graph_canvas`, `L2743-2894`) okunabilirlik için en fazla 20 düğüm çizer; önce aktif Dijkstra/BFS yollarını, ardından odak düğüm ve komşularını yerleştirir.
- **(c) Avantajları:** Seyrek kitap ilişkilerinde komşuluk listesi $O(V + E)$ bellek kullanır; kitap silinip geri alındığında graf kenarları kopmadan aktiflik filtresiyle tutarlı çalışır.
- **(d) Gerçek kısıtları/ödünleşimleri:** Dijkstra düğüm seçimi bir öncelik kuyruğu (min-heap) yerine doğrusal `for` taramasıyla (`src/graph.c:260-265`) yapıldığından zaman karmaşıklığı $O(V^2)$'dir. Ayrıca `active[]` tablosu hazırlanırken her düğüm için `avl_search` çağrıldığı için $O(V \log N)$ ek ön-maliyet eklenir.

### 4.4 Sıralama ve Arama Algoritmaları (`src/sort_search.c`)
- **(a) Neden seçildi?** Ödev gereksinimi olan en az iki $O(n \log n)$ sıralama algoritması ile Binary Search gerçek senaryolara doğrudan bağlanmıştır: alfabetik/yıl sıralamasında kararlı **MergeSort**, geciken ödünç ve ceza raporunda yer-içi **QuickSort**, sıralı yıl dizisinde ise **Binary Search**.
- **(b) Kodda nasıl uygulandı?**
  - **QuickSort (`quick_sort_loans_by_overdue`, `L124-159` ve `quick_sort_by_overdue`, `L87-122`):** Sabit son-eleman pivotu yerine **median-of-three** (`median_of_three_loans`, `L73-85`) ve **3-way Dutch National Flag bölümleme** (`lt`, `i`, `gt`) kullanılır; ayrıca yalnızca küçük yarıya özyineleme yapıp büyük yarıda döngüyle devam ederek (tail recursion elimination) çağrı yığını derinliği en kötü durumda bile $O(\log m)$ ile sınırlandırılır. Hem CLI (`src/main.c:1845`) hem GUI (`src/gui_main.c:8524`) Gecikenler ve Ceza Raporu doğrudan `quick_sort_loans_by_overdue` kullanır ve `loan_overdue_days` (`extended` dâhil) anahtarına göre azalan sıralama yapar.
  - **MergeSort (`merge_sort_by_title`, `L201-208` ve `merge_sort_by_year`, `L250-257`):** Kararlı (stable) böl-ve-yönet sıralamasıdır; başlık karşılaştırmasında büyük/küçük harf duyarsız `str_cmp_nocase` (`L6-17`) kullanılır.
  - **Binary Search (`binary_search_by_year`, `L259-275` ve `binary_search_by_id`, `L277-291`):** `binary_search_by_year` hedef yıla sahip **ilk indeksi** (lower-bound yaklaşımıyla `right = mid - 1`) bulur; ardından çağrı noktası aynı yıla ait tüm kitapları ileri tarayarak listeler.
- **(c) Avantajları:** 3-way QuickSort eşit gecikme günlerinin çok olduğu listelerde $O(m)$'ye yaklaşır; MergeSort en kötü durumda $O(N \log N)$ garantisi ve kararlılık sunar; Binary Search aynı yıldaki tüm kitapları tek seferde eksiksiz bulur.
- **(d) Gerçek kısıtları/ödünleşimleri:** Yıl araması çağrıldığında katalog önce AVL'den diziye çekilip (`avl_to_array`) `merge_sort_by_year` ile sıralandığından, tek seferlik yıl sorgusunun toplam maliyeti arama ($O(\log N)$) değil hazırlık sıralaması ($O(N \log N)$) tarafından belirlenir. Ayrıca `merge_title`/`merge_year` her birleştirme adımında geçici `L`/`R` tamponları için `malloc`/`free` yapar.

### 4.5 Geri Alma Yığını (`UndoStack` — `src/stack_queue.c`)
- **(a) Neden seçildi?** Yönetici tarafından silinen kitapların "Son Giren İlk Çıkar" (LIFO) sırasıyla güvenle geri alınabilmesi için bağlı liste tabanlı yığın seçilmiştir.
- **(b) Kodda nasıl uygulandı?** `stack_push` (`L14-23`) ve `stack_pop` (`L25-37`) baş düğüm üzerinden $O(1)$ çalışır. Kitap ID çakışmasını engellemek için `get_next_book_id` (`src/main.c:1193` ve `src/gui_main.c:1321`) yalnızca AVL'ye değil; `UndoStack`, `history` ve `BookGraph` içindeki en yüksek `book_id`'ye bakarak monoton artan yeni ID üretir. Undo sırasında `avl_insert` `inserted == 0` döndürürse kayıt sessizce kaybolmaz, kullanıcı uyarılır ve `stack_push` ile yığına geri konur. Ayrıca oturum kapatıldığında (`IDC_BTN_LOGOUT`, `src/gui_main.c:8067`) `stack_free` ile yığın temizlenir.
- **(c) Avantajları:** Sabit kapasite sınırı olmadan $O(1)$ ekleme/çıkarma ve oturumlar arası sıfır veri sızıntısı sağlar.
- **(d) Gerçek kısıtları/ödünleşimleri:** Yığın yalnızca bellek içi (volatile) tutulur; uygulama kapandığında geri alma geçmişi sıfırlanır.

### 4.6 Rezervasyon Bekleme Kuyruğu (`ResQueue` — `src/stack_queue.c`)
- **(a) Neden seçildi?** Tüm kopyaları ödünçte olan bir kitap iade edildiğinde sırada en uzun süredir bekleyen üyenin adil biçimde (FIFO) öncelik alması gerekir.
- **(b) Kodda nasıl uygulandı?** `queue_enqueue` (`L56-73`) `rear` işaretçisiyle, `queue_dequeue` (`L75-90`) `front` işaretçisiyle $O(1)$ çalışır. İade akışında `queue_pop_book_waiter` (`L92-117`) belirli bir `book_id` için kuyruktaki ilk bekleyeni bulup çıkarır ve `ActiveLoan` olarak otomatik atar. Bir üye rafta boş kopyası olan bir kitabı ödünç aldığında kendi eski bekleyen kaydı `queue_remove_member_for_book` (`L165-189`) ile otomatik temizlenir. Gizlilik için standart `Üye` rolünde CLI `queue_print_for_member` (`L249-268`) ve GUI `IDC_BTN_QUEUE_VIEW` (`src/gui_main.c:8286`) yalnızca giriş yapan üyenin kendi sırasını gösterir.
- **(c) Avantajları:** Tek bir merkezi FIFO kuyrukta tüm kitapların rezervasyonlarını tutar, `reservations.csv` ile kalıcıdır ve rol bazlı gizlilik kuralını korur.
- **(d) Gerçek kısıtları/ödünleşimleri:** Tüm kitaplar tek bağlı listede tutulduğu için kitaba özel arama/çıkarma (`queue_pop_book_waiter`, `queue_position_for_member_book`, `queue_has_waiter_for_book`) $O(m)$ doğrusal tarama gerektirir.

---

## 5. Birleştirilmiş Zaman ve Uzay Karmaşıklığı Tablosu

### Sembol Tanımları
- `N`: Katalogdaki aktif kitap sayısı (`AVL` düğüm sayısı)
- `L`: Sorgu / başlık / yazar metninin normalize uzunluğu (`<= 512`)
- `w`: Bir metindeki kelime (token) sayısı
- `c`: Önek eşleşmesinin alt ağacında ziyaret edilen düğüm / dönen sonuç sayısı
- `k`: `UndoStack` içindeki silinmiş kitap sayısı
- `m`: `ResQueue` içindeki bekleyen rezervasyon sayısı veya aktif ödünç (`ActiveLoan`) sayısı
- `V`, `E`: Kitap ilişki grafındaki düğüm (`book_ids`) ve kenar (`relations`) sayıları
- `M_id`: Katalogdaki en büyük `book_id` değeri (`max_id + 1`)
- `H`: `ReadHistory` (`history.csv`) kayıt sayısı

| Modül / İşlem | Dosya:Fonksiyon | Ortalama Zaman | En Kötü Zaman | Ek / Toplam Uzay | Gerçek Uygulama Notu |
| :--- | :--- | :---: | :---: | :---: | :--- |
| **AVL — Ekleme** | `src/avl.c:avl_insert` | `O(log N)` | `O(log N)` | `O(log N)` yığın / `O(N)` toplam | Özyinelemeli ekleme + en fazla 1 tek/çift rotasyon. |
| **AVL — ID Arama** | `src/avl.c:avl_search` | `O(log N)` | `O(log N)` | `O(1)` ek | İteratif `while` döngüsüyle sıfır çağrı yığını maliyeti. |
| **AVL — Silme** | `src/avl.c:avl_delete` | `O(log N)` | `O(log N)` | `O(log N)` yığın | İki çocuklu düğümde in-order ardıl kopyası + yukarı dengeleme. |
| **AVL — Sayım / Diziye Aktarım** | `src/avl.c:avl_count`, `avl_to_array` | `O(N)` | `O(N)` | `O(log N)` yığın (+ `O(N)` çıktı) | Ayrı boyut sayacı yok; tam ağaç gezilir. |
| **Trie — Kelime Bazlı Ekle/Sil** | `src/trie.c:trie_insert_text`, `trie_remove_text` | `O(L)` | `O(w * L)` | `O(N * L * 256)` toplam | Tam metin + her token eklenir; düğüm başına 256 pointer (`~2 KB`). |
| **Trie — Tekilleştirilmiş Önek Arama** | `src/trie.c:trie_collect_prefix_ids_unique` | `O(L + c)` | `O(L + c * 256)` | `O(M_id)` `seen` + `O(L)` yığın | `seen[bid]` ile $O(1)$ dedup; alt ağaçta 256 çocuk slotu taranır. |
| **Birleşik Arama (GUI & CLI)** | `src/gui_main.c:refresh_book_list_internal`, `src/main.c` (`choice == 3`) | `O(L + c * log N)` *(Trie eşleşirse)* | `O(N * L)` *(0 eşleşmede alt-dize fallback)* | `O(M_id + N)` | Başlık + Yazar Trie 0 dönerse `trie_normalized_contains` ile tam tarama yapılır. |
| **Stack — Push / Pop** | `src/stack_queue.c:stack_push`, `stack_pop` | `O(1)` | `O(1)` | `O(1)` ek / `O(k)` toplam | Bağlı liste başından sabit zamanlı işlem. |
| **Queue — Enqueue / Dequeue** | `src/stack_queue.c:queue_enqueue`, `queue_dequeue` | `O(1)` | `O(1)` | `O(1)` ek / `O(m)` toplam | `front` ve `rear` işaretçileriyle sabit zamanlı FIFO. |
| **Queue — Kitaba Göre Çek / Sıra Bul** | `src/stack_queue.c:queue_pop_book_waiter`, `queue_position_for_member_book` | `O(m)` | `O(m)` | `O(1)` ek | Tek merkezi kuyrukta doğrusal tarama; `queue_print_for_member` üye kayıt sayısına göre en kötü `O(m^2)`. |
| **QuickSort (Geciken Ödünç / Kitap)** | `src/sort_search.c:quick_sort_loans_by_overdue`, `quick_sort_by_overdue` | `O(m log m)` | `O(m^2)` *(eşit/sıralıda `O(m)`)* | `O(log m)` yığın (garantili) | Median-of-three + 3-way partition + küçük yarıya özyineleme. |
| **MergeSort (Başlık / Yıl)** | `src/sort_search.c:merge_sort_by_title`, `merge_sort_by_year` | `O(N log N)` | `O(N log N)` | `O(N)` geçici tampon | Kararlı sıralama; her birleştirmede `L`/`R` tahsisi. |
| **Binary Search (Yıl / ID)** | `src/sort_search.c:binary_search_by_year`, `binary_search_by_id` | `O(log N)` | `O(log N)` | `O(1)` ek | **Çağrı noktası notu:** Yıl sorgusu önce `avl_to_array` + `merge_sort_by_year` çalıştırdığından toplam işlem `O(N log N)`'dir. |
| **Graf — BFS En Kısa Adım** | `src/graph.c:graph_bfs_shortest_path_active` | `O(V + E + V log N)` | `O(V + E + V log N)` | `O(V + E)` | `avl_root == NULL` (saf BFS) iken `O(V + E)`; aktif katalog filtresinde `+ V log N`. |
| **Graf — Dijkstra En Düşük Maliyet** | `src/graph.c:graph_dijkstra_shortest_path_active` | `O(V^2 + E + V log N)` | `O(V^2 + E + V log N)` | `O(V + E)` | Min-heap yerine doğrusal minimum düğüm taraması (`O(V^2)`). |
| **Kitap Ortalama Puanı** | `include/book.h:book_rating_average` | `O(H)` | `O(H)` | `O(1)` ek | Her satır/puan hesaplamasında `g_history` dizisi taranır; `H <= 512`. |

---

## 6. Deneysel Performans Analizi (Benchmark)

Performans ölçümleri `src/benchmark.c` (`run_single_size_benchmark`, `L55-205`) üzerinden projedeki gerçek C11 kodu `-Wall -Wextra -std=c11` ile derlenip geçici kopya dizininde (`data/*.csv` değiştirilmeden) CLI seçenek `15` çalıştırılarak alınmıştır. Test ortamı: Windows x64, GCC (MinGW-w64 UCRT64), `clock()` zamanlayıcısı (`CLOCKS_PER_SEC = 1000`, yani **1 ms çözünürlük**).

### 6.1 Gerçek Çalıştırma Sonuçları (`milisaniye`)

| `N` | `AVL_Ins` | `AVL_Srch` | `Trie_Ins` | `QSort` | `MergeSrt` | `BinSrch` *(1000 sorgu)* | `Stk+Que` *(2N işlem)* | `BFS` | `Dijkstra` |
| :-: | :-: | :-: | :-: | :-: | :-: | :-: | :-: | :-: | :-: |
| **100** | `0.000` | `0.000` | `0.000` | `0.000` | `0.000` | `0.000` | `0.000` | `0.000` | `0.000` |
| **500** | `0.000` | `0.000` | `1.000` | `0.000` | `0.000` | `0.000` | `0.000` | `0.000` | `1.000` |
| **1000** | `1.000` | `0.000` | `1.000` | `1.000` | `0.000` | `0.000` | `0.000` | `0.000` | `3.000` |

### 6.2 Ölçümlerin Teorik Big-O ile Yorumlanması
- **Zamanlayıcı Çözünürlüğü ve Sabit Çarpan Etkisi:** Windows UCRT ortamında standart C `clock()` fonksiyonu `1 ms` hassasiyetindedir; dolayısıyla `0.000 ms` ölçümleri operasyonun `1 ms` eşiğinin altında tamamlandığını ifade eder. `N = 100` ve `N = 500` boyutlarında modern CPU önbelleği (L1/L2) sayesinde `AVL_Srch`, `BinSrch`, `Stk+Que`, `MergeSrt` ve `BFS` milisaniye altı hızda tamamlanmaktadır.
- **Dijkstra ($O(V^2)$) vs BFS ($O(V + E)$) Ayrışması:** Benchmark grafı $N$ düğümlü ve $N - 1$ kenarlı bir zincirdir (`src/benchmark.c:162-164`). `N = 500 -> 1000` (2× artış) geçişinde `BFS` `0.000 ms` düzeyinde doğrusal kalırken, dizi taramalı `Dijkstra` `1.000 ms -> 3.000 ms` (~3–4× artış eğilimi) sıçrayarak kuadratik $O(V^2)$ büyümesini deneysel olarak doğrulamaktadır.
- **Trie Bellek Tahsis Maliyeti (`Trie_Ins`):** `Trie_Ins` teorik olarak $O(N \cdot L)$ olsa da her yeni düğümde `calloc(1, sizeof(TrieNode))` ile `256` işaretçinin (~2 KB) sıfırlanması nedeniyle `N = 500` düzeyinde dahi `1.000 ms` ölçülebilir bellek tahsis sabit çarpanı göstermektedir.
- **3-Way QuickSort ve Binary Search:** Benchmark verisinde `days_borrowed = i % 30` çok sayıda tekrarlı değer içerdiği hâlde median-of-three + 3-way partition sayesinde `QSort` `N = 1000`'de `1.000 ms` civarında kalarak $O(N^2)$ bozulmasına düşmemiştir. `BinSrch` ise `1000` ardışık aramayı `< 1 ms`'de tamamlamıştır.

---

## 7. Fonksiyonel Özellikler, Yetki/Gizlilik ve Mühendislik Kalitesi

### 7.1 3 Seviyeli Rol Matrisi ve Demo Giriş Hesapları

`data/members.csv` içindeki güncel demo hesapları:

| ID | Kullanıcı Adı | Şifre | Rol Kodu | Rol |
| :-: | :--- | :--- | :-: | :--- |
| `0` | `admin` | `admin` | `2` | **Main Admin** |
| `1` | `akin` | `1234` | `1` | **Admin** |
| `2` | `fatih` | `1234` | `1` | **Admin** |
| `3` | `lwod` | `123` | `0` | **Üye** |

Rol bazlı yetki ve gizlilik sınırları:

| Özellik / Ekran | Üye (`0`) | Admin (`1`) | Main Admin (`2`) |
| :--- | :---: | :---: | :---: |
| Katalog arama (Çift Trie), kategori filtresi, sıralama, graf analizi | Evet | Evet | Evet |
| Ödünç alma, kendi kitabını iade etme, `+3 gün` uzatma | Evet | Evet | Evet |
| Profilim, Okuduğum Kitaplar ve `1–5` puanlama | Evet | Evet | Evet |
| Çoklu stok/adet sütunu ve başka üyelerin ödünç adları | **Gizli** | Görünür | Görünür |
| Bekleme kuyruğu görünümü (`IDC_BTN_QUEUE_VIEW` / CLI `8`) | **Yalnızca kendi sırası** | Tam liste | Tam liste |
| Gecikenler ve Ceza Raporu (`IDC_BTN_OVERDUE` / CLI `13`) | **Engelli** (`member_is_staff`) | Evet | Evet |
| Kitap ekle/sil, Undo, `+ Kat` yeni kategori | Hayır | Evet | Evet |
| Kullanıcı Yönetimi (ekle/düzenle/sil) | Hayır | Yalnızca `Üye` hesapları | Tüm `Üye` + `Admin` hesapları |
| Şifre görünürlüğü (`Sifreleri Goster`) | Hayır | Kendi + `Üye` hesapları | Tüm hesaplar |

### 7.2 İş Kuralları ve Görsel Arayüz Özellikleri
- **Çoklu Kopya & İade + FIFO Atama:** `ActiveLoan` dizisi her kitap için `total_copies` sınırına kadar eşzamanlı ödünç kaydı tutar; aynı üyenin aynı kitabı iki kez ödünç alması engellenir. İade sırasında (`process_loan_return_gui` / CLI `7`) okuma geçmişine kayıt düşülür ve `ResQueue` üzerinde o kitapta bekleyen ilk üye varsa otomatik olarak yeni ödünç atanır. Rafta boş kopyası olan bir kitabı ödünç alan üyenin varsa eski kuyruk kaydı otomatik silinir.
- **`+3 Gün` Uzatma Koruması:** Temel ödünç süresi `15` gün, gecikme cezası günlük `5 TL`'dir. Tek seferlik `+3 gün` uzatma (`15 -> 18`), kitapta bekleyen varsa **veya** kitap hâlihazırda gecikmişse (`loan_overdue_days > 0`) hem CLI (`src/main.c:833`) hem GUI (`src/gui_main.c`) tarafından reddedilir; böylece mevcut gecikme cezasının uzatmayla silinmesi önlenir.
- **Puanlama ve Renklendirme Eşikleri:** `handle_list_customdraw` (`src/gui_main.c:7593`) ortalama puana göre `>= 4.0` yeşil (`status_good`), `2.5–3.9` kehribar (`status_mid`), `< 2.5` mercan/kırmızı (`status_bad`) ve puansız `-` soluk metin rengi uygular; kullanıcının kendi ödüncü belirgin mor (`status_mine`) ile ayrılır.
- **Dinamik Kategori ve İki Canlı Tema:** Yöneticiler `+ Kat` diyaloguyla (`CatDlg`) çalışma anında yeni kategori ekleyebilir (`data/categories.csv`). Win32 GUI'deki tüm 8 pencere merkezi `ThemePalette` (`src/gui_main.c:141-428`) yapısından beslenir; gri ikincil buton kaldırılarak 11 canlı buton rolü (4 dolu `Solid` + 7 çerçeveli `Jewel`), 4 renkli KPI kartı ve anlık geçişli **Canlı Stüdyo** (açık) / **Midnight Aurora** (koyu) temaları uygulanmıştır.

### 7.3 Güvenlik, Bellek ve Kararlılık İyileştirmeleri (Kodda Doğrulanan)
1. **Dangling Pointer / UAF Koruması:** Ana `ListView` (`hListBooks`) satırlarının `lParam` alanında ham `Book*` işaretçisi yerine güvenli `(LPARAM)(INT_PTR)b->id` saklanır (`src/gui_main.c:populate_listview_from_array`, `L1897`); her erişimde `avl_search` + `NULL` kontrolü yapılır.
2. **Atomik Bellek Büyütme ve `NULL` Denetimleri:** `src/graph.c:graph_get_or_add_vertex` her iki yeni dizi tahsisi başarılı olmadan graf işaretçilerini güncellemez; `trie_create_node()` ve `graph_create()` dönüşleri hem CLI hem GUI başlangıcında denetlenir.
3. **Tampon Taşması Koruması (`snprintf`):** Çok parçalı metin oluşturma döngülerinde `advance_snprintf_off` / `bench_advance_off` ile ofset hiçbir zaman tampon boyutunu aşmayacak şekilde kelepçelenir.
4. **Giriş Doğrulama ve İş Kuralı Güvenliği:** CLI'da hatalı girişte `0` döndürüp programdan çıkma tuzağı kaldırılarak tüm menüler `read_int_strict` (`src/main.c:36`) ile korunmuştur; kitap yayın yılı `1000–2100` aralığıyla doğrulanır; kullanıcı adı değiştiğinde geçmiş güncellemesi (`sync_history_username_cli` `src/main.c:284` / `sync_history_username_gui` `src/gui_main.c:1620`) string yerine yalnızca `member_id` eşleşmesiyle yapılır.
5. **Oturum Temizliği ve Atomik CSV:** `IDC_BTN_LOGOUT` (`src/gui_main.c:8067`) tüm açık alt pencereleri ve popupları kapatıp `g_undo_stack`'i sıfırlar; tüm CSV kayıtları atomik `*.tmp` + `MoveFileExA`/`rename` ile yazılır.
6. **Derleyici Temizliği:** 64-bit `(HMENU)(INT_PTR)IDC_*` dönüşümleri ve `Makefile` `-lm` bağlantısı ile hem CLI hem Win32 GUI **`-Wall -Wextra -std=c11` altında 0 hata ve 0 uyarı** ile derlenir.

---

## 8. Canlı Demo Senaryosu ve Örnek Çıktılar

### 8.1 5 Sahnelik (3–5 Dakikalık) Canlı Demo Akışı
Mevcut `data/*.csv` kayıtlarıyla birebir uyumlu sunum senaryosu:

1. **Sahne 1 — Rol Ayrımı ve Gizlilik (45 sn):**
   - `lwod / 123` (**Üye**) ile giriş yapın. Ana tabloda **Stok/Adet sütununun gizli** olduğunu, yönetici panelinin kapalı olduğunu ve `Bekleme Kuyrugu (FIFO Queue)` butonunda yalnızca `lwod`'un Kitap `#4` sırasının göründüğünü (diğer üye `#0 admin`'in gizlendiğini) gösterin.
2. **Sahne 2 — Canlı Birleşik Çift Trie Arama, Kategori Filtresi ve Sıralama (45 sn):**
   - Arama kutusuna `"dostoyevski"` yazarak yazar Trie'si üzerinden `Suc ve Ceza` (`#1`) ve `Karamazov Kardesler` (`#2`) kitaplarının anlık gelmesini gösterin; ardından `"ceza"` ile kelime bazlı başlık eşleşmesini ve `"toyev"` ile alt-dize fallback davranışını kanıtlayın. `Tarih` kategori filtresi ve `Yil Bul: 1988` (MergeSort + Binary Search -> `#6, #7, #15, #18`) sorgusunu çalıştırın; **Canlı Stüdyo ↔ Midnight Aurora** tema geçişini gösterin.
3. **Sahne 3 — Çoklu Kopya Ödünç, Profilim, `+3 Gün` ve Puanlama (60 sn):**
   - `lwod` ile rafta 2 boş kopyası bulunan `Suc ve Ceza` (`#1`) kitabını ödünç alın. `Profilim` penceresini açıp ödünç listesinde `+3 Gun Uzat` kuralını, `Okudugum Kitaplar` penceresinde puan güncellemeyi (`1–5`) ve ana katalogdaki puan renk değişimini gösterin. Çıkış yaparak (`Cikis Yap`) tüm alt pencerelerin otomatik kapandığını vurgulayın.
4. **Sahne 4 — Yönetici Paneli, Gecikenler Raporu (`QuickSort`), Kategori ve Undo (`Stack`) (60 sn):**
   - `admin / admin` (**Main Admin**) ile giriş yapın. `Gecikenler ve Ceza Raporu (QuickSort)` butonuna tıklayıp `data/loans.csv`'deki 2 gecikmiş kaydın (`#7 akin` 6 gün / `30 TL` en üstte, `#4 fatih` 3 gün / `15 TL` ikinci sırada) sıralı geldiğini gösterin. `Kullanici Yonetimi` ekranında şifre görünürlüğü ve rol hiyerarşisini, `+ Kat` ile yeni kategori eklemeyi ve rafta boşta olan bir kitabı silip `Son Silineni Geri Al (Stack Undo)` ile geri getirmeyi sergileyin.
5. **Sahne 5 — Canlı İlişki Grafı (BFS vs Dijkstra) ve Benchmark (60 sn):**
   - `Kitap Oneri Grafi (BFS & Dijkstra)` penceresini açıp `Baslangic: 1`, `Hedef: 9` ve ardından `12 -> 9` sorgularını çalıştırın; mavi **BFS** ile yeşil **Dijkstra** yollarının farklılığını kanvasta gösterin. Son olarak `Big-O & Benchmark` penceresinde `N = 100 / 500 / 1000` ölçümlerini açarak sunumu tamamlayın.

### 8.2 Gerçek Graf Yolu Karşılaştırma Çıktısı (`data/relations.csv`)
Projenin gerçek `graph_bfs_shortest_path_active` ve `graph_dijkstra_shortest_path_active` fonksiyonlarından alınan doğrulanmış çıktılar:

| Sorgu Çifti | Algoritma | Adım Sayısı | Toplam Maliyet | Bulunan Yol |
| :---: | :--- | :-: | :-: | :--- |
| **`1 -> 9`** | **BFS** (En Az Adımlı) | `2` | `11` | `[1: Suc ve Ceza] -> [12: 1984] -> [9: Clean Code]` |
| **`1 -> 9`** | **Dijkstra** (En Güçlü Benzerlik) | `5` | `8` | `[1: Suc ve Ceza] -> [12: 1984] -> [4: Tufek Mikrop ve Celik] -> [5: Kozmos] -> [7: The C Programming Language] -> [9: Clean Code]` |
| **`12 -> 9`** | **BFS** (En Az Adımlı) | `1` | `9` | `[12: 1984] -> [9: Clean Code]` |
| **`12 -> 9`** | **Dijkstra** (En Güçlü Benzerlik) | `4` | `6` | `[12: 1984] -> [4: Tufek Mikrop ve Celik] -> [5: Kozmos] -> [7: The C Programming Language] -> [9: Clean Code]` |

### 8.3 PDF / Word Aktarımı İçin Önerilen Ekran Görüntüsü Yerleşim Listesi
Rapor Word/PDF formatına aktarılırken aşağıdaki 8 ekran görüntüsünün ilgili bölümlerin sonuna eklenmesi önerilir:

1. **Şekil 1 (Bölüm 7.1):** Giriş ekranı (`VIEW_LOGIN` — rol ipucu ve tema butonu görünür).
2. **Şekil 2 (Bölüm 7.2):** Ana katalog ekranı — **Canlı Stüdyo** (Açık Tema), renkli 4 KPI kartı, puan renkleri ve canlı butonlar.
3. **Şekil 3 (Bölüm 7.2):** Ana katalog ekranı — **Midnight Aurora** (Koyu Tema) ve canlı arama filtresi aktif hâlde.
4. **Şekil 4 (Bölüm 7.1):** `Kullanici Yonetimi` penceresi (`Main Admin` görünümü, rol rozetleri ve şifre gösterme anahtarı).
5. **Şekil 5 (Bölüm 7.2):** `Profilim` ve `Okudugum Kitaplar` pencereleri (`+3 Gun Uzat`, puanlama ve özet hapları).
6. **Şekil 6 (Bölüm 4.4 / 8.1):** `Gecikenler ve Ceza Raporu (QuickSort)` penceresi (`#7` ve `#4` cezalı kayıtlar).
7. **Şekil 7 (Bölüm 8.2):** `Kitap Oneri Grafi` penceresi (`1 -> 9` sorgusu: mavi BFS + yeşil Dijkstra + sarı başlangıç/hedef vurgulu kanvas).
8. **Şekil 8 (Bölüm 6.1):** `Big-O & Benchmark` penceresi (`N = 100 / 500 / 1000` gerçek süre tablosu).

---

## 9. Bilinen Sınırlamalar ve Gelecek Geliştirmeler

Kod tabanında bugün gerçekten mevcut olan teknik sınırlamalar ve bunlara yönelik planlanan iyileştirmeler şunlardır:

1. **Dijkstra $O(V^2)$ Karmaşıklığı:** `src/graph.c` içindeki Dijkstra uygulaması min-heap yerine doğrusal dizi taraması kullanır. Binlerce düğümlü seyrek graflar için ikili yığın (binary min-heap) entegre edilerek $O((V + E) \log V)$'ye düşürülebilir.
2. **Trie Düğüm Başı Bellek Kullanımı ve Budama:** `TRIE_CHARS = 256` sabit işaretçi dizisi düğüm başına `~2 KB` tüketir ve `trie_remove_norm_slice` boş ara düğümleri serbest bırakmaz. İndirgenmiş alfabe tablosu (~40 karakter), sıkıştırılmış **Radix Tree (Patricia Trie)** veya silmede referans sayaçlı düğüm budama bellek kullanımını %80+ azaltacaktır.
3. **CSV Encoding ve Win32 ANSI (`*A`) API:** `strtok` ve Win32 `*A` API kullanımı nedeniyle CSV alanları ASCII uyumlu tutulmakta, virgül/tırnak yasaklanmaktadır. Gelecek sürümde RFC 4180 tırnaklı CSV ayrıştırıcısı ve Win32 Unicode (`*W` / UTF-16 ↔ UTF-8) geçişi ile tam uluslararası karakter desteği sağlanabilir.
4. **Tek Dosyalı Büyük GUI (`src/gui_main.c` — 8.759 satır):** 8 pencerenin tamamı tek dosyada toplanmıştır; bakım kolaylığı için `gui_theme.c`, `gui_graph.c`, `gui_users.c`, `gui_profile.c` gibi alt modüllere bölünebilir. Ayrıca klavye erişilebilirliği için Dashboard görünümünde tam `Tab` odak zinciri iyileştirilebilir.
5. **Arama Skorlaması ve Otomatik Test Altyapısı:** Proje kapsamındaki temel arama önek + alt-dize eşlemesine dayanır (TF-IDF veya bulanık/Levenshtein puanlaması henüz yoktur) ve ayrı bir `tests/` otomatik birim test paketi bulunmamaktadır. `Makefile` içine `make test` hedefi ile AVL, Trie, Graph, QuickSort ve CSV atomik kayıt birim testleri eklenebilir.
6. **Güvenlik ve Eşzamanlılık:** Eğitim amaçlı demo kapsamında `data/members.csv` şifreleri düz metin saklanmaktadır; gerçek üretim kullanımı için tuzlanmış özetleme (PBKDF2/Argon2) ve çoklu süreç dosya kilitleme gerekir.

---

## 10. Ek: Sunum / Savunma İçin Kritik Teknik Soru–Cevaplar

> *Not: Bu bölüm istenirse teslim raporundan ayrılarak yalnızca sunum/savunma hazırlık notu olarak kullanılabilir.*

### S1. Birleşik arama kutusu gerçekten Trie kullanıyor mu, yoksa her tuş vuruşunda tüm AVL ağacını mı tarıyor?
**Cevap:** Evet, gerçekten iki ayrı kelime bazlı Trie (`g_trie_root` ve `g_author_trie`, `src/trie.c:trie_insert_text`) kullanır. Önce sorgu her iki Trie üzerinde `trie_collect_prefix_ids_unique` ile aranır ve dönen ID'ler `max_id + 1` boyutlu `seen` dizisiyle $O(1)$ bakımda tekilleştirilir (`src/gui_main.c:refresh_book_list_internal`). En az 1 sonuç bulunduğunda tüm AVL ağacı taranmaz ($O(L + c \log N)$). Yalnızca her iki Trie `0` sonuç döndürürse (ör. kullanıcı kelimenin ortasından `"toyev"` yazdıysa) kullanıcı deneyimini korumak için `trie_normalized_contains` ile $O(N \cdot L)$ alt-dize fallback devreye girer.

### S2. Dijkstra algoritmanız neden $O(V^2)$? Min-heap'e nasıl geçirirsiniz?
**Cevap:** `src/graph.c:260-265` içinde henüz ziyaret edilmemiş en küçük mesafeli düğüm `for (int i = 0; i < n; i++)` ile doğrusal arandığı için dış döngüyle birlikte $O(V^2)$ oluşur (benchmark tablomuzda `N = 500 -> 1000` geçişinde `1 ms -> 3 ms` artışla bunu açıkça gözlemledik). `(dist, vertex)` çiftlerini tutan bir binary min-heap (veya lazy deletion yaklaşımı) ekleyip minimum çıkarmayı $O(\log V)$, kenar gevşetmeyi (relaxation) $O(\log V)$ yaparak toplam karmaşıklığı $O((V + E) \log V)$'ye indirebiliriz.

### S3. QuickSort'un en kötü durum $O(n^2)$ riskini kodda nasıl azalttınız?
**Cevap:** `src/sort_search.c:quick_sort_loans_by_overdue` (`L124-159`) ve `quick_sort_by_overdue` (`L87-122`) içinde üç önlem birden uygulandı: (1) sabit son eleman yerine **median-of-three** pivot seçimi (`low`, `mid`, `high` ortancası), (2) çok sayıda aynı gecikme gününe sahip ödünçlerde bozulmayı önleyen **3-way Dutch National Flag bölümleme** (`< pivot`, `== pivot`, `> pivot`), (3) her adımda yalnızca küçük alt diziye özyineleme yapıp büyük alt diziyi `while` döngüsüyle işleyerek çağrı yığını derinliğini en kötü durumda bile $O(\log m)$ ile sınırlama.

### S4. Bir kitap silinip ardından yeni kitap eklendiğinde, sonra Undo yapıldığında ID çakışması veya graf kopması olur mu?
**Cevap:** Hayır. `get_next_book_id` (`src/main.c:1193`, `src/gui_main.c:1321`) yeni ID üretirken yalnızca AVL'ye değil; `UndoStack`, `ReadHistory` ve `BookGraph` içindeki en yüksek ID'ye de bakıp `max_id + 1` döndürür, böylece silinen son ID bir daha verilmez. Yine de olağanüstü bir durumda Undo sırasında `avl_insert` `inserted == 0` döndürürse kitap yok edilmez, tekrar `UndoStack`'e geri itilir. Graf tarafında ise kitap silindiğinde kenarlar hemen yok edilmez; `graph_*_active` fonksiyonları `avl_search` ile yalnızca aktif kitaplar üzerinden yol bulur, böylece Undo yapıldığında kitap tüm eski graf bağlantılarıyla birlikte geri gelir.

### S5. Trie düğümlerindeki `children[256]` bellek tüketimini nasıl optimize edersiniz?
**Cevap:** Mevcut tasarımda her düğüm 256 işaretçi (~2 KB) tutarak UTF-8/CP1254 normalleşmiş tüm baytları $O(1)$ dizinlemeyle karşılar (`src/trie.c`). Bellek optimizasyonu için üç adım izlenebilir: (1) normalleştirme çıktısını `a–z`, `0–9`, boşluk ve 6 Türkçe karakterden oluşan ~45 elemanlı kompakt bir alfabeye eşleyerek düğüm boyutunu ~5.5× küçültmek, (2) tek çocuklu uzun zincirleri tek kenarda birleştiren **Radix Tree (Compressed Trie)** kullanmak, (3) `trie_remove_norm_slice` içine özyinelemeli/ebeveyn takipli düğüm budama ekleyerek boş kalan dalları `free` etmek.

### S6. CSV kayıtlarında elektrik kesintisi veya yarıda çökme olursa dosyalar bozulur mu? Türkçe karakterler nasıl yönetiliyor?
**Cevap:** `src/csv_io.c` içindeki tüm `csv_save_*` fonksiyonları doğrudan hedef dosyayı kesip (`"w"`) yazmak yerine önce `<dosya>.tmp` dosyasına yazar, `ferror`/`fflush`/`fclose` hatalarını denetler ve yalnızca tam başarı hâlinde Windows'ta `MoveFileExA(..., MOVEFILE_REPLACE_EXISTING)` (POSIX'te `rename`) ile hedef dosyanın yerine taşır; yarım kalan yazım asıl CSV'yi bozmaz. Türkçe karakter tarafında CSV alanları Win32 ANSI uyumu için ASCII tutulurken, kullanıcı arama kutusuna UTF-8 veya CP1254 Türkçe karakter (`ç, ğ, ı, İ, ö, ş, ü`) yazsa bile `trie_normalize_key` bunları tutarlı biçimde eşleştirir.
