#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "book.h"
#include "avl.h"
#include "trie.h"
#include "stack_queue.h"
#include "graph.h"
#include "sort_search.h"
#include "csv_io.h"
#include "benchmark.h"

#define BOOKS_FILE "data/books.csv"
#define RELATIONS_FILE "data/relations.csv"
#define MEMBERS_FILE "data/members.csv"
#define RESERVATIONS_FILE "data/reservations.csv"
#define MAX_MEMBERS 100

static void read_line(char *buf, size_t size) {
    if (size > 0 && fgets(buf, (int)size, stdin) != NULL) {
        size_t len = strlen(buf);
        while (len > 0 && (buf[len - 1] == '\n' || buf[len - 1] == '\r')) {
            buf[len - 1] = '\0';
            len--;
        }
    } else if (size > 0) {
        buf[0] = '\0';
    }
}

static int read_int(const char *prompt) {
    char buf[64];
    printf("%s", prompt);
    read_line(buf, sizeof(buf));
    return (int)strtol(buf, NULL, 10);
}

static void print_table_header(void) {
    printf("\n%-4s | %-28s | %-20s | %-10s | %-4s | %s\n",
           "ID", "Kitap Adi", "Yazar", "Kategori", "Yil", "Durum");
    printf("-----------------------------------------------------------------------------------------------\n");
}

static int get_next_book_id(AVLNode *root) {
    if (root == NULL) {
        return 1;
    }
    AVLNode *curr = root;
    while (curr->right != NULL) {
        curr = curr->right;
    }
    return curr->data.id + 1;
}

static int auth_menu(Member *members, int *member_count, Member *active_member) {
    while (1) {
        printf("\n=== KUTUPHANE ARAMA VE ONERI MOTORU ===\n");
        printf("1. Oturum Ac\n");
        printf("2. Kayit Ol\n");
        printf("0. Programdan Cik\n");
        int choice = read_int("Seciminiz: ");

        if (choice == 0) {
            return 0;
        } else if (choice == 1) {
            char uname[MAX_USERNAME];
            char pass[MAX_USERNAME];
            printf("Kullanici Adi: ");
            read_line(uname, sizeof(uname));
            printf("Sifre: ");
            read_line(pass, sizeof(pass));

            for (int i = 0; i < *member_count; i++) {
                if (strcmp(members[i].username, uname) == 0 &&
                    strcmp(members[i].password, pass) == 0) {
                    *active_member = members[i];
                    return 1;
                }
            }
            printf("Hatali kullanici adi veya sifre!\n");
        } else if (choice == 2) {
            if (*member_count >= MAX_MEMBERS) {
                printf("Maksimum uye kapasitesine ulasildi.\n");
                continue;
            }
            char uname[MAX_USERNAME];
            char pass[MAX_USERNAME];
            printf("Yeni Kullanici Adi: ");
            read_line(uname, sizeof(uname));
            printf("Yeni Sifre: ");
            read_line(pass, sizeof(pass));

            if (uname[0] == '\0' || pass[0] == '\0') {
                printf("Kullanici adi veya sifre bos olamaz!\n");
                continue;
            }

            int exists = 0;
            for (int i = 0; i < *member_count; i++) {
                if (strcmp(members[i].username, uname) == 0) {
                    exists = 1;
                    break;
                }
            }
            if (exists) {
                printf("Bu kullanici adi zaten alinmis!\n");
                continue;
            }

            int new_id = (*member_count > 0) ? members[*member_count - 1].id + 1 : 1;
            members[*member_count].id = new_id;
            strncpy(members[*member_count].username, uname, MAX_USERNAME - 1);
            members[*member_count].username[MAX_USERNAME - 1] = '\0';
            strncpy(members[*member_count].password, pass, MAX_USERNAME - 1);
            members[*member_count].password[MAX_USERNAME - 1] = '\0';
            members[*member_count].is_admin = 0;
            (*member_count)++;

            csv_save_members(MEMBERS_FILE, members, *member_count);
            printf("Kayit basarili! Giris yapabilirsiniz.\n");
        }
    }
}

int main(void) {
    AVLNode *avl_root = NULL;
    TrieNode *trie_root = trie_create_node();
    UndoStack undo_stack;
    ResQueue res_queue;
    BookGraph *graph = graph_create(32);

    stack_init(&undo_stack);
    queue_init(&res_queue);

    Member members[MAX_MEMBERS];
    int member_count = csv_load_members(MEMBERS_FILE, members, MAX_MEMBERS);
    int loaded_books = csv_load_books(BOOKS_FILE, &avl_root, trie_root);
    int loaded_rels = csv_load_relations(RELATIONS_FILE, graph);
    int loaded_res = csv_load_reservations(RESERVATIONS_FILE, &res_queue);

    printf("Sistem baslatildi: %d kitap, %d iliski kenari, %d uye, %d rezervasyon yuklendi.\n",
           loaded_books, loaded_rels, member_count, loaded_res);

    Member active_member;
    if (!auth_menu(members, &member_count, &active_member)) {
        stack_free(&undo_stack);
        queue_free(&res_queue);
        graph_free(graph);
        trie_free(trie_root);
        avl_free(avl_root);
        return 0;
    }

    int running = 1;
    while (running) {
        printf("\n====================================================================\n");
        printf("Aktif Kullanici: %s (%s)\n",
               active_member.username, active_member.is_admin ? "Admin" : "Uye");
        printf("====================================================================\n");
        printf("1.  Tum Kitaplari Listele (AVL In-Order)\n");
        printf("2.  ID ile Kitap Ara (AVL Tree - O(log n))\n");
        printf("3.  Baslik Oneki ile Otomatik Tamamlama (Trie)\n");
        printf("4.  Yayin Yilina Gore Ara (MergeSort + Binary Search)\n");
        printf("5.  Kitaplari Sirala (QuickSort Gecikme / MergeSort Alfabetik)\n");
        printf("6.  Kitap Odunc Al / Bekleme Sirasina Gir (FIFO Queue)\n");
        printf("7.  Kitap Iade Et (Kuyruktan Otomatik Atama)\n");
        printf("8.  Bekleme Kuyrugunu Goruntule (FIFO Queue)\n");
        printf("9.  Kitap Onerileri ve Iliski Zinciri (Graph BFS & Dijkstra)\n");
        if (active_member.is_admin) {
            printf("10. [Admin] Yeni Kitap Ekle (AVL + Trie)\n");
            printf("11. [Admin] Kitap Sil (Rafta Kontrolu + Undo Stack)\n");
            printf("12. [Admin] Son Silinen Kitabi Geri Al (Stack Pop - Undo)\n");
            printf("13. [Admin] Geciken Kitaplar ve Ceza Raporu (QuickSort)\n");
        }
        printf("14. Performans Testi ve Zaman/Uzay Karmasiklik Tablosu\n");
        printf("0.  Kaydet ve Cik\n");

        int choice = read_int("Seciminiz: ");

        if (choice == 0) {
            csv_save_books(BOOKS_FILE, avl_root);
            csv_save_relations(RELATIONS_FILE, graph);
            csv_save_members(MEMBERS_FILE, members, member_count);
            csv_save_reservations(RESERVATIONS_FILE, &res_queue);
            printf("Veriler CSV dosyalarina kaydedildi. Cikis yapiliyor...\n");
            running = 0;
        } else if (choice == 1) {
            print_table_header();
            avl_inorder_print(avl_root, active_member.id, active_member.is_admin);
        } else if (choice == 2) {
            int id = read_int("Aranacak Kitap ID: ");
            Book *b = avl_search(avl_root, id);
            if (b != NULL) {
                printf("Bulundu -> [ID:%d] %s | Yazar: %s | Kategori: %s | Yil: %d | Durum: %s\n",
                       b->id, b->title, b->author, b->category, b->year,
                       b->is_on_shelf ? "Mevcut" : "Odunc Alinmis");
            } else {
                printf("ID:%d ile kayitli kitap bulunamadi.\n", id);
            }
        } else if (choice == 3) {
            char prefix[MAX_TITLE];
            printf("Kitap adinin baslangic harflerini girin: ");
            read_line(prefix, sizeof(prefix));
            trie_search_prefix(trie_root, prefix, avl_root);
        } else if (choice == 4) {
            int n = avl_count(avl_root);
            if (n == 0) {
                printf("Kutuphanede kayitli kitap yok.\n");
                continue;
            }
            int target_year = read_int("Aranacak Yayin Yili: ");
            Book **arr = (Book **)malloc(sizeof(Book *) * (size_t)n);
            if (arr == NULL) {
                printf("Bellek ayrilamadi.\n");
                continue;
            }
            int idx = 0;
            avl_to_array(avl_root, arr, &idx);
            merge_sort_by_year(arr, 0, n - 1);

            int pos = binary_search_by_year(arr, n, target_year);
            if (pos == -1) {
                printf("%d yilina ait kitap bulunamadi.\n", target_year);
            } else {
                printf("%d yilinda yayinlanan kitaplar:\n", target_year);
                while (pos < n && arr[pos]->year == target_year) {
                    printf("  [ID:%d] %s - %s (%s)\n",
                           arr[pos]->id, arr[pos]->title, arr[pos]->author, arr[pos]->category);
                    pos++;
                }
            }
            free(arr);
        } else if (choice == 5) {
            int n = avl_count(avl_root);
            if (n == 0) {
                printf("Kutuphanede kayitli kitap yok.\n");
                continue;
            }
            printf("1. Odunc/Gecikme Suresine Gore Sirala (QuickSort - Azalan)\n");
            printf("2. Kitap Adina Gore Alfabetik Sirala (MergeSort - Artan)\n");
            int s_choice = read_int("Siralama turu: ");

            Book **arr = (Book **)malloc(sizeof(Book *) * (size_t)n);
            if (arr == NULL) {
                printf("Bellek ayrilamadi.\n");
                continue;
            }
            int idx = 0;
            avl_to_array(avl_root, arr, &idx);

            if (s_choice == 1) {
                quick_sort_by_overdue(arr, 0, n - 1);
            } else {
                merge_sort_by_title(arr, 0, n - 1);
            }

            print_table_header();
            for (int i = 0; i < n; i++) {
                Book *b = arr[i];
                printf("%-4d | %-28s | %-20s | %-10s | %-4d | %s (%d gun)\n",
                       b->id, b->title, b->author, b->category, b->year,
                       b->is_on_shelf ? "Mevcut" : "Odunc", b->days_borrowed);
            }
            free(arr);
        } else if (choice == 6) {
            int id = read_int("Odunc almak istediginiz Kitap ID: ");
            Book *b = avl_search(avl_root, id);
            if (b == NULL) {
                printf("Kitap bulunamadi.\n");
            } else if (b->is_on_shelf) {
                b->is_on_shelf = 0;
                b->borrowed_by_id = active_member.id;
                b->days_borrowed = 1;
                csv_save_books(BOOKS_FILE, avl_root);
                printf("'%s' uzerinize tanimlandi (Iade suresi: 15 gun).\n", b->title);
            } else if (b->borrowed_by_id == active_member.id) {
                printf("Bu kitap zaten sizde!\n");
            } else {
                if (queue_has_member_for_book(&res_queue, b->id, active_member.id)) {
                    printf("Bu kitap icin zaten bekleme kuyrugundasiniz.\n");
                } else {
                    queue_enqueue(&res_queue, b->id, active_member.id);
                    csv_save_reservations(RESERVATIONS_FILE, &res_queue);
                    printf("Kitap su an baska uyede. Bekleme kuyruguna (FIFO) eklendiniz!\n");
                }
            }
        } else if (choice == 7) {
            int id = read_int("Iade etmek istediginiz Kitap ID: ");
            Book *b = avl_search(avl_root, id);
            if (b == NULL) {
                printf("Kitap bulunamadi.\n");
            } else if (b->is_on_shelf || (b->borrowed_by_id != active_member.id && !active_member.is_admin)) {
                printf("Bu kitap size ait degil veya zaten rafta!\n");
            } else {
                if (b->days_borrowed > 15) {
                    printf("DIKKAT: %d gun gecikme tespit edildi. Gecikme cezasi: %d TL\n",
                           b->days_borrowed - 15, (b->days_borrowed - 15) * 5);
                }
                int next_member_id = -1;
                if (queue_pop_book_waiter(&res_queue, b->id, &next_member_id)) {
                    b->is_on_shelf = 0;
                    b->borrowed_by_id = next_member_id;
                    b->days_borrowed = 1;
                    printf("Kitap iade alindi ve bekleme kuyrugundaki Uye ID:%d adina otomatik atandi!\n",
                           next_member_id);
                } else {
                    b->is_on_shelf = 1;
                    b->borrowed_by_id = -1;
                    b->days_borrowed = 0;
                    printf("'%s' basariyla iade edildi ve rafa eklendi.\n", b->title);
                }
                csv_save_books(BOOKS_FILE, avl_root);
                csv_save_reservations(RESERVATIONS_FILE, &res_queue);
            }
        } else if (choice == 8) {
            queue_print(&res_queue);
        } else if (choice == 9) {
            printf("1. Bir Kitaba En Yakin Onerileri Getir (Dijkstra)\n");
            printf("2. Iki Kitap Arasi En Kisa Iliski Zincirini Bul (BFS vs Dijkstra)\n");
            int g_choice = read_int("Seciminiz: ");
            if (g_choice == 1) {
                int id = read_int("Referans Kitap ID: ");
                graph_print_recommendations(graph, id, avl_root);
            } else if (g_choice == 2) {
                int id1 = read_int("Baslangic Kitap ID: ");
                int id2 = read_int("Hedef Kitap ID: ");
                int path[256];
                int len = 0;

                int hops = graph_bfs_shortest_path(graph, id1, id2, path, &len);
                if (hops == -1) {
                    printf("Iki kitap arasinda baglanti bulunamadi.\n");
                } else {
                    printf("BFS En Az Adimli Yol (%d adim): ", hops);
                    for (int i = 0; i < len; i++) {
                        Book *b = avl_search(avl_root, path[i]);
                        printf("[%d: %s]%s", path[i], b ? b->title : "?", (i + 1 < len) ? " -> " : "\n");
                    }

                    int cost = graph_dijkstra_shortest_path(graph, id1, id2, path, &len);
                    printf("Dijkstra En Guclu Oneri Yolu (Toplam Maliyet: %d): ", cost);
                    for (int i = 0; i < len; i++) {
                        Book *b = avl_search(avl_root, path[i]);
                        printf("[%d: %s]%s", path[i], b ? b->title : "?", (i + 1 < len) ? " -> " : "\n");
                    }
                }
            }
        } else if (choice == 10 && active_member.is_admin) {
            Book b;
            b.id = get_next_book_id(avl_root);
            printf("Kitap Adi: ");
            read_line(b.title, sizeof(b.title));
            printf("Yazar: ");
            read_line(b.author, sizeof(b.author));
            printf("Kategori (Roman/Tarih/Bilim/Yazilim/Felsefe): ");
            read_line(b.category, sizeof(b.category));
            b.year = read_int("Yayin Yili: ");
            b.is_on_shelf = 1;
            b.borrowed_by_id = -1;
            b.days_borrowed = 0;

            int inserted = 0;
            avl_root = avl_insert(avl_root, b, &inserted);
            if (inserted) {
                trie_insert(trie_root, b.title, b.id);
                csv_save_books(BOOKS_FILE, avl_root);
                printf("Kitap eklendi (ID: %d).\n", b.id);
            }
        } else if (choice == 11 && active_member.is_admin) {
            int id = read_int("Silinecek Kitap ID: ");
            Book *target = avl_search(avl_root, id);
            if (target == NULL) {
                printf("Kitap bulunamadi.\n");
            } else if (!target->is_on_shelf) {
                printf("GUVENLIK IHLALI: Bu kitap su an bir uyede! Iade edilmeyen kitaplar silinemez.\n");
            } else {
                Book deleted_copy;
                int deleted = 0;
                char old_title[MAX_TITLE];
                strncpy(old_title, target->title, MAX_TITLE - 1);
                old_title[MAX_TITLE - 1] = '\0';

                avl_root = avl_delete(avl_root, id, &deleted_copy, &deleted);
                if (deleted) {
                    trie_remove(trie_root, old_title, deleted_copy.id);
                    stack_push(&undo_stack, deleted_copy);
                    csv_save_books(BOOKS_FILE, avl_root);
                    printf("'%s' silindi ve Undo yiginina (Stack) yedeklendi.\n", deleted_copy.title);
                }
            }
        } else if (choice == 12 && active_member.is_admin) {
            Book restored;
            if (stack_pop(&undo_stack, &restored)) {
                int inserted = 0;
                avl_root = avl_insert(avl_root, restored, &inserted);
                if (inserted) {
                    trie_insert(trie_root, restored.title, restored.id);
                    csv_save_books(BOOKS_FILE, avl_root);
                    printf("Undo basarili: '%s' (ID: %d) geri yuklendi!\n", restored.title, restored.id);
                }
            } else {
                printf("Geri alinacak silme islemi bulunamadi (Undo Stack bos).\n");
            }
        } else if (choice == 13 && active_member.is_admin) {
            int n = avl_count(avl_root);
            if (n == 0) {
                printf("Kayitli kitap yok.\n");
                continue;
            }
            Book **arr = (Book **)malloc(sizeof(Book *) * (size_t)n);
            if (arr == NULL) {
                printf("Bellek ayrilamadi.\n");
                continue;
            }
            int idx = 0;
            avl_to_array(avl_root, arr, &idx);
            quick_sort_by_overdue(arr, 0, n - 1);

            printf("\n=== GECIKEN KITAPLAR VE CEZA RAPORU (15 Gun Siniri, Gunluk 5 TL) ===\n");
            int overdue_count = 0;
            for (int i = 0; i < n; i++) {
                if (!arr[i]->is_on_shelf && arr[i]->days_borrowed > 15) {
                    int late_days = arr[i]->days_borrowed - 15;
                    printf("  [ID:%d] %s | Uye ID: %d | Gecikme: %d gun | Ceza: %d TL\n",
                           arr[i]->id, arr[i]->title, arr[i]->borrowed_by_id, late_days, late_days * 5);
                    overdue_count++;
                }
            }
            if (overdue_count == 0) {
                printf("  Geciken kitap bulunmamaktadir.\n");
            }
            free(arr);
        } else if (choice == 14) {
            print_complexity_table();
            run_performance_benchmarks();
        } else {
            printf("Gecersiz secim!\n");
        }
    }

    stack_free(&undo_stack);
    queue_free(&res_queue);
    graph_free(graph);
    trie_free(trie_root);
    avl_free(avl_root);
    return 0;
}