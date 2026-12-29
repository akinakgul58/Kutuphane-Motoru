#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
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
#define HISTORY_FILE "data/history.csv"
#define LOANS_FILE "data/loans.csv"
#define CATEGORIES_FILE "data/categories.csv"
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

static int read_int_strict(const char *prompt, int fallback) {
    char buf[64];
    printf("%s", prompt);
    read_line(buf, sizeof(buf));
    if (buf[0] == '\0') {
        return fallback;
    }
    char *end = NULL;
    long val = strtol(buf, &end, 10);
    if (end == buf) {
        return fallback;
    }
    while (*end != '\0') {
        if (!isspace((unsigned char)*end)) {
            return fallback;
        }
        end++;
    }
    return (int)val;
}

static int is_blank_str(const char *s) {
    if (s == NULL) {
        return 1;
    }
    for (size_t i = 0; s[i] != '\0'; i++) {
        if (!isspace((unsigned char)s[i])) {
            return 0;
        }
    }
    return 1;
}

static int has_invalid_csv_chars(const char *s) {
    if (s == NULL) {
        return 1;
    }
    for (size_t i = 0; s[i] != '\0'; i++) {
        if (s[i] == ',' || s[i] == '\r' || s[i] == '\n') {
            return 1;
        }
    }
    return 0;
}

static int read_confirm(const char *prompt) {
    char buf[16];
    printf("%s", prompt);
    read_line(buf, sizeof(buf));
    size_t i = 0;
    while (buf[i] != '\0' && isspace((unsigned char)buf[i])) {
        i++;
    }
    return (buf[i] == 'E' || buf[i] == 'e');
}

static int get_next_member_id(const Member *members, int count) {
    int max_id = 0;
    for (int i = 0; i < count; i++) {
        if (members[i].id > max_id) {
            max_id = members[i].id;
        }
    }
    return max_id + 1;
}

static int find_member_index_by_id(const Member *members, int count, int id) {
    for (int i = 0; i < count; i++) {
        if (members[i].id == id) {
            return i;
        }
    }
    return -1;
}

static int can_view_member_password(const Member *actor, const Member *target) {
    if (actor == NULL || target == NULL) {
        return 0;
    }
    if (actor->role == ROLE_MAIN_ADMIN) {
        return (target->role < ROLE_MAIN_ADMIN || target->id == actor->id);
    }
    if (actor->role == ROLE_ADMIN) {
        return (target->role == ROLE_MEMBER || target->id == actor->id);
    }
    return 0;
}

static int can_edit_member(const Member *actor, const Member *target) {
    return can_view_member_password(actor, target);
}

static int can_delete_member(const Member *actor, const Member *target) {
    if (actor == NULL || target == NULL) {
        return 0;
    }
    if (target->id == actor->id || target->role == ROLE_MAIN_ADMIN) {
        return 0;
    }
    if (actor->role == ROLE_MAIN_ADMIN) {
        return 1;
    }
    if (actor->role == ROLE_ADMIN) {
        return (target->role == ROLE_MEMBER);
    }
    return 0;
}

static void sync_book_summary_cli(Book *b, const ActiveLoan *loans, int loan_count) {
    if (b == NULL) {
        return;
    }
    if (b->total_copies <= 0) {
        b->total_copies = 1;
    }
    int borrowed = 0;
    const ActiveLoan *worst = NULL;
    for (int i = 0; i < loan_count; i++) {
        if (loans[i].book_id == b->id) {
            borrowed++;
            if (worst == NULL || loans[i].days_borrowed > worst->days_borrowed) {
                worst = &loans[i];
            }
        }
    }
    if (borrowed > b->total_copies) {
        b->total_copies = borrowed;
    }
    if (borrowed == 0) {
        b->is_on_shelf = 1;
        b->borrowed_by_id = -1;
        b->days_borrowed = 0;
        b->extended = 0;
    } else {
        b->is_on_shelf = (b->total_copies > borrowed) ? 1 : 0;
        b->borrowed_by_id = worst->member_id;
        b->days_borrowed = worst->days_borrowed;
        b->extended = worst->extended;
    }
}

static void sync_all_books_cli(AVLNode *root, const ActiveLoan *loans, int loan_count) {
    if (root == NULL) {
        return;
    }
    sync_all_books_cli(root->left, loans, loan_count);
    sync_book_summary_cli(&(root->data), loans, loan_count);
    sync_all_books_cli(root->right, loans, loan_count);
}

static void migrate_legacy_loans_cli(AVLNode *root, ActiveLoan *loans, int *loan_count) {
    if (root == NULL) {
        return;
    }
    migrate_legacy_loans_cli(root->left, loans, loan_count);
    Book *b = &(root->data);
    if (!b->is_on_shelf && b->borrowed_by_id >= 0 && *loan_count < MAX_LOANS) {
        if (loans_find_index(loans, *loan_count, b->id, b->borrowed_by_id) == -1) {
            loans[*loan_count].book_id = b->id;
            loans[*loan_count].member_id = b->borrowed_by_id;
            loans[*loan_count].days_borrowed = b->days_borrowed >= 0 ? b->days_borrowed : 0;
            loans[*loan_count].extended = b->extended ? 1 : 0;
            (*loan_count)++;
        }
    }
    migrate_legacy_loans_cli(root->right, loans, loan_count);
}

static int category_equals_nocase_cli(const char *a, const char *b) {
    unsigned char ka[MAX_CATEGORY * 2];
    unsigned char kb[MAX_CATEGORY * 2];
    size_t la = trie_normalize_key(a, ka, sizeof(ka));
    size_t lb = trie_normalize_key(b, kb, sizeof(kb));
    if (la != lb) {
        return 0;
    }
    return (la == 0 || memcmp(ka, kb, la) == 0);
}

static void trim_copy_cli(const char *src, char *dst, size_t dst_size) {
    if (dst == NULL || dst_size == 0) {
        return;
    }
    dst[0] = '\0';
    if (src == NULL) {
        return;
    }
    while (*src != '\0' && isspace((unsigned char)*src)) {
        src++;
    }
    strncpy(dst, src, dst_size - 1);
    dst[dst_size - 1] = '\0';
    size_t len = strlen(dst);
    while (len > 0 && isspace((unsigned char)dst[len - 1])) {
        dst[len - 1] = '\0';
        len--;
    }
}

static void count_member_books(const ActiveLoan *loans, int loan_count, int member_id, int *borrowed, int *overdue) {
    for (int i = 0; i < loan_count; i++) {
        if (loans[i].member_id == member_id) {
            (*borrowed)++;
            if (loan_overdue_days(&loans[i]) > 0) {
                (*overdue)++;
            }
        }
    }
}

static void count_member_fine(const ActiveLoan *loans, int loan_count, int member_id, int *total_fine) {
    for (int i = 0; i < loan_count; i++) {
        if (loans[i].member_id == member_id) {
            *total_fine += loan_fine_tl(&loans[i]);
        }
    }
}

static void format_today_date(char *buf, size_t size) {
    time_t now = time(NULL);
    struct tm *lt = localtime(&now);
    if (lt != NULL) {
        snprintf(buf, size, "%02d.%02d.%04d",
                 lt->tm_mday, lt->tm_mon + 1, lt->tm_year + 1900);
    } else {
        snprintf(buf, size, "01.01.2026");
    }
}

static const char *find_member_name_cli(const Member *members, int count, int member_id, const char *fallback) {
    for (int i = 0; i < count; i++) {
        if (members[i].id == member_id) {
            return members[i].username;
        }
    }
    return fallback != NULL ? fallback : "?";
}

static int count_member_history(const ReadHistory *history, int history_count, int member_id) {
    int total = 0;
    for (int i = 0; i < history_count; i++) {
        if (history[i].member_id == member_id) {
            total++;
        }
    }
    return total;
}

static void sync_history_username_cli(ReadHistory *history, int history_count,
                                      int member_id, const char *new_name) {
    int changed = 0;
    for (int i = 0; i < history_count; i++) {
        if (history[i].member_id == member_id) {
            strncpy(history[i].username, new_name, MAX_USERNAME - 1);
            history[i].username[MAX_USERNAME - 1] = '\0';
            changed = 1;
        }
    }
    if (changed) {
        csv_save_history(HISTORY_FILE, history, history_count);
    }
}

static void record_return_history_cli(ReadHistory *history, int *history_count,
                                      const Member *members, int member_count,
                                      const Book *b, const ActiveLoan *loan, const char *fallback_name) {
    if (history == NULL || history_count == NULL || b == NULL || loan == NULL || *history_count >= MAX_HISTORY) {
        return;
    }
    ReadHistory *h = &history[*history_count];
    h->member_id = loan->member_id;
    const char *uname = find_member_name_cli(members, member_count, loan->member_id, fallback_name);
    strncpy(h->username, uname, MAX_USERNAME - 1);
    h->username[MAX_USERNAME - 1] = '\0';
    h->book_id = b->id;
    strncpy(h->book_title, b->title, MAX_TITLE - 1);
    h->book_title[MAX_TITLE - 1] = '\0';
    strncpy(h->book_author, b->author, MAX_AUTHOR - 1);
    h->book_author[MAX_AUTHOR - 1] = '\0';
    h->days_held = loan->days_borrowed;
    format_today_date(h->return_date, sizeof(h->return_date));
    h->fine_paid = loan_fine_tl(loan);
    h->rating = 0;
    (*history_count)++;
    csv_save_history(HISTORY_FILE, history, *history_count);
}

static void process_loan_return_cli(Book *b, int loan_idx, ActiveLoan *loans, int *loan_count,
                                    AVLNode *avl_root, ResQueue *res_queue,
                                    const Member *members, int member_count,
                                    const Member *active_member,
                                    ReadHistory *history, int *history_count) {
    if (b == NULL || loan_idx < 0 || loan_idx >= *loan_count) {
        return;
    }
    ActiveLoan closed = loans[loan_idx];
    int late = loan_overdue_days(&closed);
    int fine = loan_fine_tl(&closed);
    if (late > 0) {
        printf("DIKKAT: %d gun gecikme tespit edildi (Limit: %d gun). Gecikme cezasi: %d TL\n",
               late, loan_due_limit(&closed), fine);
    }

    record_return_history_cli(history, history_count, members, member_count, b, &closed, active_member->username);

    for (int i = loan_idx; i < *loan_count - 1; i++) {
        loans[i] = loans[i + 1];
    }
    (*loan_count)--;

    int assigned_member = -1;
    int next_member_id = -1;
    while (queue_pop_book_waiter(res_queue, b->id, &next_member_id)) {
        if (loans_find_index(loans, *loan_count, b->id, next_member_id) == -1 &&
            *loan_count < MAX_LOANS) {
            loans[*loan_count].book_id = b->id;
            loans[*loan_count].member_id = next_member_id;
            loans[*loan_count].days_borrowed = 0;
            loans[*loan_count].extended = 0;
            (*loan_count)++;
            assigned_member = next_member_id;
            break;
        }
    }

    sync_book_summary_cli(b, loans, *loan_count);
    csv_save_loans(LOANS_FILE, loans, *loan_count);
    csv_save_books(BOOKS_FILE, avl_root);
    csv_save_reservations(RESERVATIONS_FILE, res_queue);

    if (assigned_member != -1) {
        if (member_is_staff(active_member)) {
            printf("Kitap iade alindi, okuma gecmisine eklendi ve bekleme kuyrugundaki #%d - %s adina otomatik atandi!\n",
                   assigned_member, find_member_name_cli(members, member_count, assigned_member, "?"));
        } else {
            printf("Kitap iade alindi, okuma gecmisine eklendi ve bekleme kuyrugundaki siradaki uyeye otomatik atandi!\n");
        }
    } else {
        printf("'%s' basariyla iade edildi, okuma gecmisine eklendi ve rafa kaldirildi.\n", b->title);
    }
}

static void print_member_borrowed_books(AVLNode *root, const ActiveLoan *loans, int loan_count,
                                        int member_id, int *shown) {
    for (int i = 0; i < loan_count; i++) {
        if (loans[i].member_id != member_id) {
            continue;
        }
        const ActiveLoan *l = &loans[i];
        Book *b = avl_search(root, l->book_id);
        int limit = loan_due_limit(l);
        int late = loan_overdue_days(l);
        int fine = loan_fine_tl(l);
        if (late > 0) {
            printf("    - [ID:%d] %s - %s | Elde: %d gun | Limit: %d%s | Gecikme: %d gun | Ceza: %d TL\n",
                   l->book_id, b ? b->title : "Bilinmeyen Kitap", b ? b->author : "-",
                   l->days_borrowed, limit, l->extended ? " (+3)" : "", late, fine);
        } else {
            printf("    - [ID:%d] %s - %s | Elde: %d gun | Limit: %d%s | Normal (0 TL)\n",
                   l->book_id, b ? b->title : "Bilinmeyen Kitap", b ? b->author : "-",
                   l->days_borrowed, limit, l->extended ? " (+3)" : "");
        }
        (*shown)++;
    }
}

static void print_members_table(const Member *members, int member_count,
                                const Member *active_member,
                                const ActiveLoan *loans, int loan_count,
                                const ResQueue *res_queue) {
    printf("\n%-4s | %-18s | %-10s | %-16s | %-6s | %-8s | %-8s\n",
           "ID", "Kullanici Adi", "Rol", "Sifre", "Odunc", "Geciken", "Kuyruk");
    printf("-------------------------------------------------------------------------------------\n");
    for (int i = 0; i < member_count; i++) {
        int borrowed = 0;
        int overdue = 0;
        count_member_books(loans, loan_count, members[i].id, &borrowed, &overdue);
        int queued = queue_count_by_member(res_queue, members[i].id);
        const char *pass_view = can_view_member_password(active_member, &members[i])
                                ? members[i].password
                                : "***";
        printf("%-4d | %-18s | %-10s | %-16s | %-6d | %-8d | %-8d\n",
               members[i].id,
               members[i].username,
               role_label(members[i].role),
               pass_view,
               borrowed, overdue, queued);
    }
}

static void print_member_details(const Member *m, const Member *active_member,
                                 AVLNode *avl_root, const ActiveLoan *loans, int loan_count,
                                 const ResQueue *res_queue) {
    int borrowed = 0;
    int overdue = 0;
    count_member_books(loans, loan_count, m->id, &borrowed, &overdue);
    int queued = queue_count_by_member(res_queue, m->id);
    const char *pass_view = can_view_member_password(active_member, m)
                            ? m->password
                            : "***";

    printf("\n=== KULLANICI DETAYI ===\n");
    printf("ID: %d | Kullanici Adi: %s | Rol: %s | Sifre: %s\n",
           m->id, m->username, role_label(m->role), pass_view);
    printf("Ozet: %d odunc kitap (%d geciken), %d kuyruk rezervasyonu\n",
           borrowed, overdue, queued);

    printf("  Odunc Aldigi Kitaplar:\n");
    int shown = 0;
    print_member_borrowed_books(avl_root, loans, loan_count, m->id, &shown);
    if (shown == 0) {
        printf("    (Uzerinde odunc kitap bulunmamaktadir.)\n");
    }

    printf("  Bekleme Kuyrugundaki Rezervasyonlar:\n");
    int q_shown = 0;
    const QueueNode *curr = (res_queue != NULL) ? res_queue->front : NULL;
    int pos = 1;
    while (curr != NULL) {
        if (curr->data.member_id == m->id) {
            Book *bk = avl_search(avl_root, curr->data.book_id);
            printf("    - Kuyruk #%d -> [ID:%d] %s\n",
                   pos, curr->data.book_id, bk ? bk->title : "Bilinmeyen Kitap");
            q_shown++;
        }
        pos++;
        curr = curr->next;
    }
    if (q_shown == 0) {
        printf("    (Bekleme kuyrugunda kayit bulunmamaktadir.)\n");
    }
}

static void admin_user_management_menu(Member *members, int *member_count,
                                       Member *active_member, AVLNode *avl_root,
                                       const ActiveLoan *loans, int loan_count,
                                       ResQueue *res_queue,
                                       ReadHistory *history, int history_count) {
    if (!member_is_staff(active_member)) {
        printf("Yetkisiz erisim!\n");
        return;
    }

    int in_menu = 1;
    while (in_menu) {
        printf("\n=== [%s] KULLANICI YONETIMI ===\n", role_label(active_member->role));
        printf("1. Tum Kullanicilari Listele\n");
        printf("2. Kullanici Detayi Gor (Odunc & Rezervasyon)\n");
        printf("3. Yeni Kullanici Ekle\n");
        printf("4. Kullanici Duzenle (Ad / Rol / Sifre)\n");
        printf("5. Kullanici Sil\n");
        printf("0. Ana Menuye Don\n");

        int sub = read_int_strict("Seciminiz: ", -1);
        if (sub == 0) {
            in_menu = 0;
        } else if (sub == 1) {
            print_members_table(members, *member_count, active_member, loans, loan_count, res_queue);
        } else if (sub == 2) {
            print_members_table(members, *member_count, active_member, loans, loan_count, res_queue);
            int id = read_int_strict("Detayi gorulecek Kullanici ID: ", -1);
            int idx = find_member_index_by_id(members, *member_count, id);
            if (idx == -1) {
                printf("ID:%d ile kayitli kullanici bulunamadi.\n", id);
            } else {
                print_member_details(&members[idx], active_member, avl_root, loans, loan_count, res_queue);
            }
        } else if (sub == 3) {
            if (*member_count >= MAX_MEMBERS) {
                printf("Maksimum uye kapasitesine (%d) ulasildi.\n", MAX_MEMBERS);
                continue;
            }
            char uname[MAX_USERNAME];
            char pass[MAX_USERNAME];
            printf("Yeni Kullanici Adi: ");
            read_line(uname, sizeof(uname));
            printf("Yeni Sifre: ");
            read_line(pass, sizeof(pass));

            if (is_blank_str(uname) || pass[0] == '\0') {
                printf("HATA: Kullanici adi veya sifre bos birakilamaz!\n");
                continue;
            }
            if (has_invalid_csv_chars(uname) || has_invalid_csv_chars(pass)) {
                printf("HATA: Kullanici adi ve sifre virgul (,) veya satir sonu iceremez!\n");
                continue;
            }

            int duplicate = 0;
            for (int i = 0; i < *member_count; i++) {
                if (strcmp(members[i].username, uname) == 0) {
                    duplicate = 1;
                    break;
                }
            }
            if (duplicate) {
                printf("HATA: '%s' kullanici adi zaten kayitli!\n", uname);
                continue;
            }

            int role = ROLE_MEMBER;
            if (member_is_main_admin(active_member)) {
                role = read_int_strict("Rol (0 = Uye, 1 = Admin): ", -1);
                if (role == ROLE_MAIN_ADMIN) {
                    printf("YETKI ENGELI: Yeni Main Admin hesabi olusturulamaz!\n");
                    continue;
                }
                if (role != ROLE_MEMBER && role != ROLE_ADMIN) {
                    printf("HATA: Gecersiz rol secimi (0 veya 1 giriniz).\n");
                    continue;
                }
                if (role == ROLE_ADMIN) {
                    if (!read_confirm("ONAY: Bu hesaba Admin yetkisi vermek istediginize emin misiniz? (E/H): ")) {
                        printf("Islem iptal edildi.\n");
                        continue;
                    }
                }
            } else {
                printf("Rol: Uye (Admin hesaplari yalnizca Uye olusturabilir.)\n");
            }

            int new_id = get_next_member_id(members, *member_count);
            members[*member_count].id = new_id;
            strncpy(members[*member_count].username, uname, MAX_USERNAME - 1);
            members[*member_count].username[MAX_USERNAME - 1] = '\0';
            strncpy(members[*member_count].password, pass, MAX_USERNAME - 1);
            members[*member_count].password[MAX_USERNAME - 1] = '\0';
            members[*member_count].role = role;
            (*member_count)++;

            csv_save_members(MEMBERS_FILE, members, *member_count);
            printf("Kullanici eklendi: [ID:%d] %s (%s)\n",
                   new_id, uname, role_label(role));
        } else if (sub == 4) {
            print_members_table(members, *member_count, active_member, loans, loan_count, res_queue);
            int id = read_int_strict("Duzenlenecek Kullanici ID: ", -1);
            int idx = find_member_index_by_id(members, *member_count, id);
            if (idx == -1) {
                printf("ID:%d ile kayitli kullanici bulunamadi.\n", id);
                continue;
            }

            Member *target = &members[idx];
            if (!can_edit_member(active_member, target)) {
                if (!member_is_main_admin(active_member)) {
                    printf("YETKI ENGELI: Normal Admin hesaplari yalnizca Uye hesaplarini duzenleyebilir ve kendi sifresini degistirebilir!\n");
                } else {
                    printf("YETKI ENGELI: Baska bir Main Admin hesabi duzenlenemez!\n");
                }
                continue;
            }

            printf("Secili Hesap: [ID:%d] %s | Rol: %s | Mevcut Sifre: %s\n",
                   target->id, target->username, role_label(target->role), target->password);

            if (!member_is_main_admin(active_member) && target->id == active_member->id) {
                printf("Not: Kendi Admin hesabinizda yalnizca sifrenizi degistirebilirsiniz (kullanici adi ve rol kilitli).\n");
                char self_pass[MAX_USERNAME];
                printf("Yeni Sifre: ");
                read_line(self_pass, sizeof(self_pass));
                if (self_pass[0] == '\0') {
                    printf("HATA: Sifre bos birakilamaz!\n");
                    continue;
                }
                if (has_invalid_csv_chars(self_pass)) {
                    printf("HATA: Sifre virgul (,) veya satir sonu iceremez!\n");
                    continue;
                }
                strncpy(target->password, self_pass, MAX_USERNAME - 1);
                target->password[MAX_USERNAME - 1] = '\0';
                *active_member = *target;
                csv_save_members(MEMBERS_FILE, members, *member_count);
                printf("Kendi sifreniz basariyla guncellendi: [ID:%d] %s\n",
                       target->id, target->username);
                continue;
            }

            char new_uname[MAX_USERNAME];
            char new_pass[MAX_USERNAME];
            char role_buf[16] = "";

            printf("Yeni Kullanici Adi (degistirmemek icin bos birakin): ");
            read_line(new_uname, sizeof(new_uname));
            printf("Yeni Sifre (mevcut sifreyi korumak icin bos birakin): ");
            read_line(new_pass, sizeof(new_pass));

            int final_role = target->role;
            if (member_is_main_admin(active_member)) {
                if (target->id == active_member->id) {
                    printf("Rol: Main Admin (kendi Main Admin rolunuz degistirilemez.)\n");
                } else {
                    printf("Yeni Rol (0=Uye, 1=Admin, degistirmemek icin bos birakin): ");
                    read_line(role_buf, sizeof(role_buf));
                }
            } else {
                printf("Rol: Uye (Admin hesaplari rol yukseltemez.)\n");
            }

            char final_uname[MAX_USERNAME];
            strncpy(final_uname, target->username, MAX_USERNAME - 1);
            final_uname[MAX_USERNAME - 1] = '\0';

            if (new_uname[0] != '\0') {
                if (is_blank_str(new_uname) || has_invalid_csv_chars(new_uname)) {
                    printf("HATA: Gecersiz kullanici adi (bosluk/virgul/satir sonu olamaz).\n");
                    continue;
                }
                int duplicate = 0;
                for (int i = 0; i < *member_count; i++) {
                    if (i != idx && strcmp(members[i].username, new_uname) == 0) {
                        duplicate = 1;
                        break;
                    }
                }
                if (duplicate) {
                    printf("HATA: '%s' kullanici adi baska bir uyede kayitli!\n", new_uname);
                    continue;
                }
                strncpy(final_uname, new_uname, MAX_USERNAME - 1);
                final_uname[MAX_USERNAME - 1] = '\0';
            }

            if (new_pass[0] != '\0' && has_invalid_csv_chars(new_pass)) {
                printf("HATA: Sifre virgul (,) veya satir sonu iceremez!\n");
                continue;
            }

            if (role_buf[0] != '\0') {
                if (strcmp(role_buf, "0") == 0) {
                    final_role = ROLE_MEMBER;
                } else if (strcmp(role_buf, "1") == 0) {
                    final_role = ROLE_ADMIN;
                } else if (strcmp(role_buf, "2") == 0) {
                    printf("YETKI ENGELI: Yeni Main Admin atanamaz!\n");
                    continue;
                } else {
                    printf("HATA: Gecersiz rol degeri (0 veya 1 giriniz).\n");
                    continue;
                }
            }

            if (target->id == active_member->id && final_role != target->role) {
                printf("GUVENLIK ENGELI: Kendi Main Admin yetkinizi kaldiramazsiniz!\n");
                continue;
            }
            if (!member_is_main_admin(active_member) && final_role >= ROLE_ADMIN) {
                printf("YETKI ENGELI: Admin hesaplari Admin/Main Admin yetkisi veremez!\n");
                continue;
            }
            if (target->role == ROLE_MEMBER && final_role == ROLE_ADMIN) {
                if (!read_confirm("ONAY: Bu uyeyi Admin rolune yukseltmek istediginize emin misiniz? (E/H): ")) {
                    printf("Islem iptal edildi.\n");
                    continue;
                }
            }

            char old_uname[MAX_USERNAME];
            strncpy(old_uname, target->username, MAX_USERNAME - 1);
            old_uname[MAX_USERNAME - 1] = '\0';

            strncpy(target->username, final_uname, MAX_USERNAME - 1);
            target->username[MAX_USERNAME - 1] = '\0';
            if (new_pass[0] != '\0') {
                strncpy(target->password, new_pass, MAX_USERNAME - 1);
                target->password[MAX_USERNAME - 1] = '\0';
            }
            target->role = final_role;

            if (strcmp(old_uname, target->username) != 0) {
                sync_history_username_cli(history, history_count, target->id, target->username);
            }

            if (target->id == active_member->id) {
                *active_member = *target;
            }

            csv_save_members(MEMBERS_FILE, members, *member_count);
            printf("Kullanici guncellendi: [ID:%d] %s (%s)\n",
                   target->id, target->username, role_label(target->role));
        } else if (sub == 5) {
            print_members_table(members, *member_count, active_member, loans, loan_count, res_queue);
            int id = read_int_strict("Silinecek Kullanici ID: ", -1);
            int idx = find_member_index_by_id(members, *member_count, id);
            if (idx == -1) {
                printf("ID:%d ile kayitli kullanici bulunamadi.\n", id);
                continue;
            }

            Member target = members[idx];
            if (target.id == active_member->id) {
                printf("GUVENLIK ENGELI: Oturumu acik olan kendi hesabinizi silemezsiniz!\n");
                continue;
            }
            if (target.role == ROLE_MAIN_ADMIN) {
                printf("GUVENLIK ENGELI: Main Admin hesabi silinemez!\n");
                continue;
            }
            if (!can_delete_member(active_member, &target)) {
                printf("YETKI ENGELI: Normal Admin hesaplari yalnizca Uye hesaplarini silebilir (Admin/Main Admin silinemez)!\n");
                continue;
            }

            int borrowed = 0;
            int overdue = 0;
            count_member_books(loans, loan_count, target.id, &borrowed, &overdue);
            if (borrowed > 0) {
                printf("ENGEL: '%s' uzerinde iade edilmemis %d adet kitap (%d geciken) bulunuyor. Silinemez!\n",
                       target.username, borrowed, overdue);
                continue;
            }

            int res_count = queue_count_by_member(res_queue, target.id);
            if (res_count > 0) {
                printf("UYARI: '%s' icin bekleme kuyrugunda %d adet rezervasyon kaydi var.\n",
                       target.username, res_count);
                if (!read_confirm("Hesap silinirse bu rezervasyonlar da kuyruktan temizlenecek. Onayliyor musunuz? (E/H): ")) {
                    printf("Silme islemi iptal edildi.\n");
                    continue;
                }
                queue_remove_by_member(res_queue, target.id);
                csv_save_reservations(RESERVATIONS_FILE, res_queue);
            } else {
                printf("'%s' (ID:%d) hesabini silmek istediginize emin misiniz? ", target.username, target.id);
                if (!read_confirm("(E/H): ")) {
                    printf("Silme islemi iptal edildi.\n");
                    continue;
                }
            }

            for (int i = idx; i < *member_count - 1; i++) {
                members[i] = members[i + 1];
            }
            (*member_count)--;
            csv_save_members(MEMBERS_FILE, members, *member_count);
            printf("Kullanici '%s' (ID:%d) basariyla silindi.\n", target.username, target.id);
        } else {
            printf("Gecersiz secim!\n");
        }
    }
}

static void profile_menu(Member *members, int member_count, Member *active_member,
                         AVLNode *avl_root, ActiveLoan *loans, int *loan_count,
                         ResQueue *res_queue,
                         BookGraph *graph, ReadHistory *history, int *history_count) {
    int in_prof = 1;
    while (in_prof) {
        int borrowed = 0;
        int overdue = 0;
        int total_fine = 0;
        count_member_books(loans, *loan_count, active_member->id, &borrowed, &overdue);
        count_member_fine(loans, *loan_count, active_member->id, &total_fine);
        int read_count = count_member_history(history, *history_count, active_member->id);
        int queued_count = queue_count_by_member(res_queue, active_member->id);

        printf("\n================================================================================\n");
        printf("PROFILIM | %s [%s] | Elimde: %d | Ceza: %d TL | Okunan: %d | Sirada: %d\n",
               active_member->username, role_label(active_member->role),
               borrowed, total_fine, read_count, queued_count);
        printf("================================================================================\n");
        printf("1. Elimdeki Kitaplar (Iade Et / +3 Gun Sure Uzat)\n");
        printf("2. Sirada Bekledigim Kitaplar (Sira Konumu / Siradan Cik)\n");
        printf("3. Okudugum Kitaplar (Listele / Puan Ver / Benzer / Tekrar Odunc Al)\n");
        printf("4. Sifremi Degistir\n");
        printf("0. Ana Menuye Don\n");

        int p_choice = read_int_strict("Seciminiz: ", -1);
        if (p_choice == 0) {
            in_prof = 0;
        } else if (p_choice == 1) {
            printf("\n--- ELIMDEKI KITAPLAR ---\n");
            int shown = 0;
            print_member_borrowed_books(avl_root, loans, *loan_count, active_member->id, &shown);
            if (shown == 0) {
                printf("  Uzerinizde odunc kitap bulunmamaktadir.\n");
                continue;
            }
            printf("\n1. Kitap Iade Et\n");
            printf("2. Sure Uzat (+3 Gun)\n");
            printf("0. Geri\n");
            int b_act = read_int_strict("Islem: ", -1);
            if (b_act == 1) {
                int id = read_int_strict("Iade edilecek Kitap ID: ", -1);
                Book *b = avl_search(avl_root, id);
                int lidx = loans_find_index(loans, *loan_count, id, active_member->id);
                if (b == NULL || lidx == -1) {
                    printf("HATA: Bu kitap su an elinizde degil.\n");
                } else {
                    process_loan_return_cli(b, lidx, loans, loan_count, avl_root, res_queue,
                                            members, member_count, active_member, history, history_count);
                }
            } else if (b_act == 2) {
                int id = read_int_strict("Suresi uzatilacak Kitap ID: ", -1);
                Book *b = avl_search(avl_root, id);
                int lidx = loans_find_index(loans, *loan_count, id, active_member->id);
                if (b == NULL || lidx == -1) {
                    printf("HATA: Bu kitap su an elinizde degil.\n");
                } else if (loan_overdue_days(&loans[lidx]) > 0) {
                    printf("ENGEL: '%s' iade suresi %d gun geciktigi icin sure uzatilamaz (Mevcut ceza: %d TL).\n",
                           b->title, loan_overdue_days(&loans[lidx]), loan_fine_tl(&loans[lidx]));
                } else if (loans[lidx].extended) {
                    printf("ENGEL: '%s' icin +3 gun sure uzatma hakki daha once kullanilmis (en fazla 1 kez).\n", b->title);
                } else if (queue_has_waiter_for_book(res_queue, b->id)) {
                    printf("ENGEL: '%s' icin bekleme kuyrugunda bekleyen uye oldugu icin sure uzatilamaz!\n", b->title);
                } else {
                    loans[lidx].extended = 1;
                    sync_book_summary_cli(b, loans, *loan_count);
                    csv_save_loans(LOANS_FILE, loans, *loan_count);
                    csv_save_books(BOOKS_FILE, avl_root);
                    printf("BASARILI: '%s' iade suresi +3 gun uzatildi (Yeni limit: %d gun).\n",
                           b->title, loan_due_limit(&loans[lidx]));
                }
            }
        } else if (p_choice == 2) {
            printf("\n--- SIRADA BEKLEDIGIM KITAPLAR ---\n");
            const QueueNode *curr = res_queue->front;
            int found = 0;
            while (curr != NULL) {
                if (curr->data.member_id == active_member->id) {
                    Book *bk = avl_search(avl_root, curr->data.book_id);
                    int pos = queue_position_for_member_book(res_queue, curr->data.book_id, active_member->id);
                    printf("  - [ID:%d] %s (%s) -> %d. sirada\n",
                           curr->data.book_id,
                           bk ? bk->title : "Bilinmeyen Kitap",
                           bk ? bk->author : "-",
                           pos);
                    found++;
                }
                curr = curr->next;
            }
            if (found == 0) {
                printf("  Bekleme kuyrugunda kaydiniz bulunmamaktadir.\n");
                continue;
            }
            if (read_confirm("\nBir kitabin sirasindan cikmak ister misiniz? (E/H): ")) {
                int id = read_int_strict("Siradan cikilacak Kitap ID: ", -1);
                if (queue_remove_member_for_book(res_queue, id, active_member->id)) {
                    csv_save_reservations(RESERVATIONS_FILE, res_queue);
                    printf("ID:%d kitabi icin bekleme sirasindan ciktiniz.\n", id);
                } else {
                    printf("Bu kitap icin bekleme kuyrugunda kaydiniz bulunamadi.\n");
                }
            }
        } else if (p_choice == 3) {
            int in_hist = 1;
            while (in_hist) {
                printf("\n--- OKUDUGUM KITAPLAR (%s) ---\n", active_member->username);
                int map_idx[MAX_HISTORY];
                int h_found = 0;
                printf("%-4s | %-4s | %-24s | %-18s | %-5s | %-10s | %-6s | %-5s\n",
                       "No", "ID", "Kitap Adi", "Yazar", "Sure", "Tarih", "Ceza", "Puan");
                printf("-------------------------------------------------------------------------------------------\n");
                for (int i = 0; i < *history_count; i++) {
                    if (history[i].member_id == active_member->id) {
                        char rate_buf[16];
                        if (history[i].rating >= 1 && history[i].rating <= 5) {
                            snprintf(rate_buf, sizeof(rate_buf), "%d/5", history[i].rating);
                        } else {
                            snprintf(rate_buf, sizeof(rate_buf), "-");
                        }
                        printf("%-4d | %-4d | %-24.24s | %-18.18s | %-5d | %-10s | %-4dTL | %-5s\n",
                               h_found + 1,
                               history[i].book_id,
                               history[i].book_title,
                               history[i].book_author,
                               history[i].days_held,
                               history[i].return_date,
                               history[i].fine_paid,
                               rate_buf);
                        map_idx[h_found++] = i;
                    }
                }
                if (h_found == 0) {
                    printf("  Henuz iade edilmis / okunmus kitap gecmisiniz bulunmamaktadir.\n");
                    break;
                }
                printf("\n1. Puan Ver (1-5)\n");
                printf("2. Benzer Kitaplari Gor (Dijkstra)\n");
                printf("3. Tekrar Odunc Al / Kuyruga Gir\n");
                printf("0. Profilime Don\n");
                int h_act = read_int_strict("Islem: ", -1);
                if (h_act == 0) {
                    in_hist = 0;
                } else if (h_act >= 1 && h_act <= 3) {
                    int no = read_int_strict("Listeden Kayit No secin: ", -1);
                    if (no < 1 || no > h_found) {
                        printf("Gecersiz kayit numarasi.\n");
                        continue;
                    }
                    ReadHistory *rec = &history[map_idx[no - 1]];
                    if (h_act == 1) {
                        int r = read_int_strict("Puaniniz (1-5): ", -1);
                        if (r < 1 || r > 5) {
                            printf("HATA: Puan 1 ile 5 arasinda olmalidir.\n");
                        } else {
                            rec->rating = r;
                            csv_save_history(HISTORY_FILE, history, *history_count);
                            printf("'%s' icin puaniniz %d/5 olarak kaydedildi.\n", rec->book_title, r);
                        }
                    } else if (h_act == 2) {
                        Book *bk = avl_search(avl_root, rec->book_id);
                        if (bk == NULL) {
                            printf("UYARI: '%s' (ID:%d) su an katalogda bulunmadigi icin benzer kitap onerisi gosterilemiyor.\n",
                                   rec->book_title, rec->book_id);
                        } else {
                            graph_print_recommendations(graph, rec->book_id, avl_root);
                        }
                    } else if (h_act == 3) {
                        Book *bk = avl_search(avl_root, rec->book_id);
                        if (bk == NULL) {
                            printf("UYARI: '%s' (ID:%d) kutuphane katalogundan silinmis, tekrar odunc alinamaz.\n",
                                   rec->book_title, rec->book_id);
                        } else if (loans_find_index(loans, *loan_count, bk->id, active_member->id) != -1) {
                            printf("Bu kitabin bir kopyasi su an zaten elinizde!\n");
                        } else if (book_available_copies(bk, loans, *loan_count) > 0) {
                            if (*loan_count >= MAX_LOANS) {
                                printf("Maksimum aktif odunc kapasitesine ulasildi.\n");
                            } else {
                                loans[*loan_count].book_id = bk->id;
                                loans[*loan_count].member_id = active_member->id;
                                loans[*loan_count].days_borrowed = 0;
                                loans[*loan_count].extended = 0;
                                (*loan_count)++;
                                if (queue_remove_member_for_book(res_queue, bk->id, active_member->id)) {
                                    csv_save_reservations(RESERVATIONS_FILE, res_queue);
                                }
                                sync_book_summary_cli(bk, loans, *loan_count);
                                csv_save_loans(LOANS_FILE, loans, *loan_count);
                                csv_save_books(BOOKS_FILE, avl_root);
                                printf("'%s' tekrar uzerinize tanimlandi (Iade suresi: 15 gun).\n", bk->title);
                            }
                        } else if (queue_has_member_for_book(res_queue, bk->id, active_member->id)) {
                            printf("Bu kitap icin zaten bekleme kuyrugundasiniz.\n");
                        } else {
                            if (read_confirm("Kitap su an odunc verilemiyor. Bekleme kuyruguna girmek ister misiniz? (E/H): ")) {
                                queue_enqueue(res_queue, bk->id, active_member->id);
                                csv_save_reservations(RESERVATIONS_FILE, res_queue);
                                printf("Bekleme kuyruguna (FIFO) eklendiniz!\n");
                            }
                        }
                    }
                } else {
                    printf("Gecersiz secim!\n");
                }
            }
        } else if (p_choice == 4) {
            char cur_pass[MAX_USERNAME];
            char new_pass[MAX_USERNAME];
            char new_pass2[MAX_USERNAME];
            printf("Mevcut Sifre: ");
            read_line(cur_pass, sizeof(cur_pass));
            printf("Yeni Sifre: ");
            read_line(new_pass, sizeof(new_pass));
            printf("Yeni Sifre (Tekrar): ");
            read_line(new_pass2, sizeof(new_pass2));

            if (strcmp(cur_pass, active_member->password) != 0) {
                printf("HATA: Mevcut sifreniz yanlis!\n");
                continue;
            }
            if (new_pass[0] == '\0') {
                printf("HATA: Yeni sifre bos olamaz!\n");
                continue;
            }
            if (strcmp(new_pass, new_pass2) != 0) {
                printf("HATA: Yeni sifreler birbiriyle eslesmiyor!\n");
                continue;
            }
            if (has_invalid_csv_chars(new_pass)) {
                printf("HATA: Sifre virgul (,) veya satir sonu iceremez!\n");
                continue;
            }

            int idx = find_member_index_by_id(members, member_count, active_member->id);
            if (idx != -1) {
                strncpy(members[idx].password, new_pass, MAX_USERNAME - 1);
                members[idx].password[MAX_USERNAME - 1] = '\0';
                *active_member = members[idx];
                csv_save_members(MEMBERS_FILE, members, member_count);
                printf("Sifreniz basariyla guncellendi ve kaydedildi.\n");
            }
        } else {
            printf("Gecersiz secim!\n");
        }
    }
}

static void format_book_rating_cli(const ReadHistory *history, int history_count,
                                   int book_id, char *buf, size_t size) {
    int votes = 0;
    double avg = book_rating_average(history, history_count, book_id, &votes);
    if (votes > 0) {
        int tenths = (int)(avg * 10.0 + 0.5);
        if (tenths < 0) {
            tenths = 0;
        } else if (tenths > 50) {
            tenths = 50;
        }
        snprintf(buf, size, "%d.%d (%d)", tenths / 10, tenths % 10, votes);
    } else {
        snprintf(buf, size, "-");
    }
}

static void print_table_header(int is_admin) {
    if (is_admin) {
        printf("\n%-4s | %-24s | %-18s | %-10s | %-4s | %-8s | %-11s | %s\n",
               "ID", "Kitap Adi", "Yazar", "Kategori", "Yil", "Puan", "Stok(T/O/B)", "Durum / Odunc Alan");
        printf("------------------------------------------------------------------------------------------------------------------------\n");
    } else {
        printf("\n%-4s | %-28s | %-20s | %-10s | %-4s | %-9s | %s\n",
               "ID", "Kitap Adi", "Yazar", "Kategori", "Yil", "Puan", "Durum");
        printf("-----------------------------------------------------------------------------------------------------------\n");
    }
}

static int compute_path_edge_cost_cli(const BookGraph *g, const int *path, int len) {
    if (g == NULL || path == NULL || len < 2) {
        return 0;
    }
    int total = 0;
    for (int i = 0; i + 1 < len; i++) {
        int u = graph_find_vertex(g, path[i]);
        int v = graph_find_vertex(g, path[i + 1]);
        if (u == -1 || v == -1) {
            return -1;
        }
        AdjNode *adj = g->head[u];
        int found_edge = 0;
        while (adj != NULL) {
            if (adj->dest_index == v) {
                total += adj->weight;
                found_edge = 1;
                break;
            }
            adj = adj->next;
        }
        if (!found_edge) {
            return -1;
        }
    }
    return total;
}

static void advance_snprintf_off_cli(int *off, int w, size_t buf_size) {
    if (off == NULL || w <= 0 || *off < 0 || (size_t)(*off) >= buf_size) {
        return;
    }
    size_t rem = buf_size - (size_t)(*off);
    if ((size_t)w >= rem) {
        *off = (int)buf_size;
    } else {
        *off += w;
    }
}

static void print_book_row_cli(const Book *b, int current_member_id, int is_admin,
                               const Member *members, int member_count,
                               const ActiveLoan *loans, int loan_count,
                               const ReadHistory *history, int history_count) {
    char rate_buf[40];
    char status[144];
    format_book_rating_cli(history, history_count, b->id, rate_buf, sizeof(rate_buf));

    int borrowed_c = loans_count_for_book(loans, loan_count, b->id);
    int avail_c = book_available_copies(b, loans, loan_count);
    int my_idx = loans_find_index(loans, loan_count, b->id, current_member_id);

    if (is_admin) {
        char stock_buf[44];
        snprintf(stock_buf, sizeof(stock_buf), "%d / %d / %d", book_total_copies(b), borrowed_c, avail_c);
        if (borrowed_c == 0) {
            snprintf(status, sizeof(status), "Mevcut (Tumu Rafta)");
        } else if (borrowed_c == 1) {
            status[0] = '\0';
            for (int i = 0; i < loan_count; i++) {
                if (loans[i].book_id == b->id) {
                    const ActiveLoan *l = &loans[i];
                    const char *uname = find_member_name_cli(members, member_count, l->member_id, "?");
                    int late = loan_overdue_days(l);
                    if (late > 0) {
                        snprintf(status, sizeof(status), "#%d %s (Gecikti: %d TL)", l->member_id, uname, loan_fine_tl(l));
                    } else {
                        snprintf(status, sizeof(status), "#%d %s (%d/%dg%s)",
                                 l->member_id, uname, l->days_borrowed, loan_due_limit(l),
                                 l->extended ? "+3" : "");
                    }
                    break;
                }
            }
        } else {
            int off = 0;
            int listed = 0;
            int any_overdue = 0;
            status[0] = '\0';
            for (int i = 0; i < loan_count; i++) {
                if (loans[i].book_id != b->id) {
                    continue;
                }
                if (loan_overdue_days(&loans[i]) > 0) {
                    any_overdue = 1;
                }
                if (off >= 0 && (size_t)off + 16 < sizeof(status)) {
                    const char *uname = find_member_name_cli(members, member_count, loans[i].member_id, "?");
                    int w = snprintf(status + off, sizeof(status) - (size_t)off, "%s#%d %s",
                                     listed > 0 ? ", " : "", loans[i].member_id, uname);
                    advance_snprintf_off_cli(&off, w, sizeof(status));
                    listed++;
                }
            }
            if (any_overdue && off >= 0 && (size_t)off + 12 < sizeof(status)) {
                snprintf(status + off, sizeof(status) - (size_t)off, " [Gecikme!]");
            }
        }
        printf("%-4d | %-24.24s | %-18.18s | %-10.10s | %-4d | %-8s | %-11s | %s\n",
               b->id, b->title, b->author, b->category, b->year, rate_buf, stock_buf, status);
    } else {
        if (my_idx != -1) {
            const ActiveLoan *ml = &loans[my_idx];
            int late = loan_overdue_days(ml);
            if (late > 0) {
                snprintf(status, sizeof(status), "Sizde (%d gun gecikti - %d TL)", late, loan_fine_tl(ml));
            } else {
                snprintf(status, sizeof(status), "Sizde (%d/%d gun%s)",
                         ml->days_borrowed, loan_due_limit(ml), ml->extended ? " +3" : "");
            }
        } else if (avail_c > 0) {
            snprintf(status, sizeof(status), "Odunc Alinabilir");
        } else {
            snprintf(status, sizeof(status), "Oduncte / Siraya Gir");
        }
        printf("%-4d | %-28.28s | %-20.20s | %-10.10s | %-4d | %-9s | %s\n",
               b->id, b->title, b->author, b->category, b->year, rate_buf, status);
    }
}

static int avl_max_book_id_cli(AVLNode *root) {
    if (root == NULL) {
        return 0;
    }
    AVLNode *curr = root;
    while (curr->right != NULL) {
        curr = curr->right;
    }
    return curr->data.id;
}

static void index_avl_into_tries_cli(AVLNode *root, TrieNode *title_trie, TrieNode *author_trie) {
    if (root == NULL) {
        return;
    }
    index_avl_into_tries_cli(root->left, title_trie, author_trie);
    trie_insert_text(title_trie, root->data.title, root->data.id);
    trie_insert_text(author_trie, root->data.author, root->data.id);
    index_avl_into_tries_cli(root->right, title_trie, author_trie);
}

static int get_next_book_id(AVLNode *root, const UndoStack *undo_stack,
                            const ReadHistory *history, int history_count,
                            const BookGraph *graph) {
    int max_id = 0;
    if (root != NULL) {
        AVLNode *curr = root;
        while (curr->right != NULL) {
            curr = curr->right;
        }
        if (curr->data.id > max_id) {
            max_id = curr->data.id;
        }
    }
    if (undo_stack != NULL) {
        for (const StackNode *sn = undo_stack->top; sn != NULL; sn = sn->next) {
            if (sn->data.id > max_id) {
                max_id = sn->data.id;
            }
        }
    }
    if (history != NULL) {
        for (int i = 0; i < history_count; i++) {
            if (history[i].book_id > max_id) {
                max_id = history[i].book_id;
            }
        }
    }
    if (graph != NULL) {
        for (int i = 0; i < graph->num_vertices; i++) {
            if (graph->book_ids[i] > max_id) {
                max_id = graph->book_ids[i];
            }
        }
    }
    return max_id + 1;
}

static int auth_menu(Member *members, int *member_count, Member *active_member) {
    while (1) {
        printf("\n=== KUTUPHANE ARAMA VE ONERI MOTORU ===\n");
        printf("1. Oturum Ac\n");
        printf("2. Kayit Ol\n");
        printf("0. Programdan Cik\n");
        int choice = read_int_strict("Seciminiz: ", -1);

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

            if (is_blank_str(uname) || pass[0] == '\0') {
                printf("Kullanici adi veya sifre bos olamaz!\n");
                continue;
            }
            if (has_invalid_csv_chars(uname) || has_invalid_csv_chars(pass)) {
                printf("Kullanici adi ve sifre virgul (,) veya satir sonu iceremez!\n");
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

            int new_id = get_next_member_id(members, *member_count);
            members[*member_count].id = new_id;
            strncpy(members[*member_count].username, uname, MAX_USERNAME - 1);
            members[*member_count].username[MAX_USERNAME - 1] = '\0';
            strncpy(members[*member_count].password, pass, MAX_USERNAME - 1);
            members[*member_count].password[MAX_USERNAME - 1] = '\0';
            members[*member_count].role = ROLE_MEMBER;
            (*member_count)++;

            csv_save_members(MEMBERS_FILE, members, *member_count);
            printf("Kayit basarili! Giris yapabilirsiniz.\n");
        } else {
            printf("Gecersiz secim! Lutfen 0, 1 veya 2 giriniz.\n");
        }
    }
}

int main(void) {
    AVLNode *avl_root = NULL;
    TrieNode *trie_root = trie_create_node();
    TrieNode *author_trie = trie_create_node();
    UndoStack undo_stack;
    ResQueue res_queue;
    BookGraph *graph = graph_create(32);
    if (trie_root == NULL || author_trie == NULL || graph == NULL) {
        fprintf(stderr, "Kritik hata: Baslangic veri yapilari icin bellek ayrilamadi.\n");
        trie_free(trie_root);
        trie_free(author_trie);
        graph_free(graph);
        return 1;
    }

    stack_init(&undo_stack);
    queue_init(&res_queue);

    Member members[MAX_MEMBERS];
    ReadHistory history[MAX_HISTORY];
    ActiveLoan loans[MAX_LOANS];
    char categories[MAX_CATEGORIES][MAX_CATEGORY];
    int member_count = csv_load_members(MEMBERS_FILE, members, MAX_MEMBERS);
    int loaded_books = csv_load_books(BOOKS_FILE, &avl_root, trie_root);
    index_avl_into_tries_cli(avl_root, trie_root, author_trie);
    int loaded_rels = csv_load_relations(RELATIONS_FILE, graph);
    int loaded_res = csv_load_reservations(RESERVATIONS_FILE, &res_queue);
    int history_count = csv_load_history(HISTORY_FILE, history, MAX_HISTORY);
    int loans_existed = 0;
    int loan_count = csv_load_loans(LOANS_FILE, loans, MAX_LOANS, &loans_existed);
    if (!loans_existed) {
        migrate_legacy_loans_cli(avl_root, loans, &loan_count);
        csv_save_loans(LOANS_FILE, loans, loan_count);
    }
    sync_all_books_cli(avl_root, loans, loan_count);
    int category_count = csv_load_categories(CATEGORIES_FILE, categories, MAX_CATEGORIES, avl_root);

    printf("Sistem baslatildi: %d kitap, %d kategori, %d aktif odunc, %d iliski kenari, %d uye, %d rezervasyon, %d okuma gecmisi yuklendi.\n",
           loaded_books, category_count, loan_count, loaded_rels, member_count, loaded_res, history_count);

    Member active_member;
    if (!auth_menu(members, &member_count, &active_member)) {
        stack_free(&undo_stack);
        queue_free(&res_queue);
        graph_free(graph);
        trie_free(trie_root);
        trie_free(author_trie);
        avl_free(avl_root);
        return 0;
    }

    int running = 1;
    while (running) {
        printf("\n====================================================================\n");
        printf("Aktif Kullanici: %s (%s)\n",
               active_member.username, role_label(active_member.role));
        printf("====================================================================\n");
        printf("1.  Tum Kitaplari Listele (AVL In-Order)\n");
        printf("2.  ID ile Kitap Ara (AVL Tree - O(log n))\n");
        printf("3.  Ana Arama: Kitap Adi (Trie) / Yazar Ara\n");
        printf("4.  Yayin Yilina Gore Ara (MergeSort + Binary Search)\n");
        printf("5.  Kitaplari Sirala (QuickSort Gecikme / MergeSort Alfabetik)\n");
        printf("6.  Kitap Odunc Al / Bekleme Sirasina Gir (FIFO Queue)\n");
        printf("7.  Kitap Iade Et (Kuyruktan Otomatik Atama)\n");
        printf("8.  Bekleme Kuyrugunu Goruntule (FIFO Queue)\n");
        printf("9.  Kitap Onerileri ve Iliski Zinciri (Graph BFS & Dijkstra)\n");
        if (member_is_staff(&active_member)) {
            printf("10. [Admin] Yeni Kitap Ekle (AVL + Trie)\n");
            printf("11. [Admin] Kitap Sil (Rafta Kontrolu + Undo Stack)\n");
            printf("12. [Admin] Son Silinen Kitabi Geri Al (Stack Pop - Undo)\n");
            printf("13. [Admin] Geciken Kitaplar ve Ceza Raporu (QuickSort)\n");
            printf("14. [Admin] Kullanici Yonetimi (Listele/Ekle/Duzenle/Sil)\n");
        }
        printf("15. Performans Testi ve Zaman/Uzay Karmasiklik Tablosu\n");
        printf("16. Profilim (Elimdeki Kitaplar / Kuyruk / Okudugum Kitaplar / Sifre)\n");
        printf("17. Kategoriye Gore Kitaplari Filtrele\n");
        printf("0.  Kaydet ve Cik\n");

        int choice = read_int_strict("Seciminiz: ", -1);

        if (choice == 0) {
            csv_save_books(BOOKS_FILE, avl_root);
            csv_save_loans(LOANS_FILE, loans, loan_count);
            csv_save_categories(CATEGORIES_FILE, (const char (*)[MAX_CATEGORY])categories, category_count);
            csv_save_relations(RELATIONS_FILE, graph);
            csv_save_members(MEMBERS_FILE, members, member_count);
            csv_save_reservations(RESERVATIONS_FILE, &res_queue);
            csv_save_history(HISTORY_FILE, history, history_count);
            printf("Veriler CSV dosyalarina kaydedildi. Cikis yapiliyor...\n");
            running = 0;
        } else if (choice == 1) {
            int n = avl_count(avl_root);
            if (n == 0) {
                printf("Kutuphanede kayitli kitap yok.\n");
            } else {
                Book **arr = (Book **)malloc(sizeof(Book *) * (size_t)n);
                if (arr == NULL) {
                    printf("Bellek ayrilamadi.\n");
                    continue;
                }
                int idx = 0;
                avl_to_array(avl_root, arr, &idx);
                print_table_header(member_is_staff(&active_member));
                for (int i = 0; i < idx; i++) {
                    print_book_row_cli(arr[i], active_member.id, member_is_staff(&active_member),
                                       members, member_count, loans, loan_count, history, history_count);
                }
                free(arr);
            }
        } else if (choice == 2) {
            int id = read_int_strict("Aranacak Kitap ID: ", -1);
            if (id <= 0) {
                printf("HATA: Gecerli bir Kitap ID giriniz.\n");
                continue;
            }
            Book *b = avl_search(avl_root, id);
            if (b != NULL) {
                print_table_header(member_is_staff(&active_member));
                print_book_row_cli(b, active_member.id, member_is_staff(&active_member),
                                   members, member_count, loans, loan_count, history, history_count);
            } else {
                printf("ID:%d ile kayitli kitap bulunamadi.\n", id);
            }
        } else if (choice == 3) {
            char raw_query[MAX_TITLE];
            char query[MAX_TITLE];
            printf("Aranacak kitap adi veya yazar girin: ");
            read_line(raw_query, sizeof(raw_query));
            trim_copy_cli(raw_query, query, sizeof(query));
            if (query[0] == '\0') {
                printf("Arama metni bos olamaz.\n");
                continue;
            }
            int n = avl_count(avl_root);
            if (n == 0) {
                printf("Kutuphanede kayitli kitap yok.\n");
                continue;
            }
            int max_id = avl_max_book_id_cli(avl_root);
            int seen_size = (max_id >= 0) ? (max_id + 1) : 1;
            int *ids = (int *)malloc(sizeof(int) * (size_t)n);
            unsigned char *seen = (unsigned char *)calloc((size_t)seen_size, sizeof(unsigned char));
            Book **matches = (Book **)malloc(sizeof(Book *) * (size_t)n);
            if (ids == NULL || seen == NULL || matches == NULL) {
                free(ids);
                free(seen);
                free(matches);
                printf("Bellek ayrilamadi.\n");
                continue;
            }

            int found = 0;
            int trie_cnt = trie_collect_prefix_ids_unique(trie_root, query, ids, n, seen, seen_size);
            if (trie_cnt < n) {
                trie_cnt += trie_collect_prefix_ids_unique(author_trie, query, ids + trie_cnt, n - trie_cnt, seen, seen_size);
            }

            if (trie_cnt > 0) {
                for (int i = 0; i < trie_cnt && found < n; i++) {
                    Book *b = avl_search(avl_root, ids[i]);
                    if (b != NULL) {
                        matches[found++] = b;
                    }
                }
            } else {
                Book **all_books = (Book **)malloc(sizeof(Book *) * (size_t)n);
                if (all_books != NULL) {
                    int all_cnt = 0;
                    avl_to_array(avl_root, all_books, &all_cnt);
                    for (int i = 0; i < all_cnt && found < n; i++) {
                        Book *b = all_books[i];
                        if (trie_normalized_contains(b->title, query) ||
                            trie_normalized_contains(b->author, query)) {
                            matches[found++] = b;
                        }
                    }
                    free(all_books);
                }
            }

            if (found == 0) {
                printf("'%s' ile eslesen kitap veya yazar bulunamadi.\n", query);
            } else {
                printf("'%s' icin %d sonuc bulundu (%s):\n",
                       query, found,
                       (trie_cnt > 0) ? "Baslik + Yazar Trie onek eslesmesi" : "Alt-dize fallback eslesmesi");
                print_table_header(member_is_staff(&active_member));
                for (int i = 0; i < found; i++) {
                    print_book_row_cli(matches[i], active_member.id, member_is_staff(&active_member),
                                       members, member_count, loans, loan_count, history, history_count);
                }
            }
            free(ids);
            free(seen);
            free(matches);
        } else if (choice == 4) {
            int n = avl_count(avl_root);
            if (n == 0) {
                printf("Kutuphanede kayitli kitap yok.\n");
                continue;
            }
            int target_year = read_int_strict("Aranacak Yayin Yili: ", -1);
            if (target_year <= 0) {
                printf("HATA: Gecerli bir yayin yili giriniz.\n");
                continue;
            }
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
                    char rate_buf[40];
                    format_book_rating_cli(history, history_count, arr[pos]->id, rate_buf, sizeof(rate_buf));
                    printf("  [ID:%d] %s - %s (%s) | Puan: %s\n",
                           arr[pos]->id, arr[pos]->title, arr[pos]->author, arr[pos]->category, rate_buf);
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
            int s_choice = read_int_strict("Siralama turu: ", -1);
            if (s_choice != 1 && s_choice != 2) {
                printf("Gecersiz siralama secimi!\n");
                continue;
            }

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

            print_table_header(member_is_staff(&active_member));
            for (int i = 0; i < n; i++) {
                print_book_row_cli(arr[i], active_member.id, member_is_staff(&active_member),
                                   members, member_count, loans, loan_count, history, history_count);
            }
            free(arr);
        } else if (choice == 6) {
            int id = read_int_strict("Odunc almak istediginiz Kitap ID: ", -1);
            Book *b = (id > 0) ? avl_search(avl_root, id) : NULL;
            if (b == NULL) {
                printf("Kitap bulunamadi.\n");
            } else if (loans_find_index(loans, loan_count, b->id, active_member.id) != -1) {
                printf("Bu kitabin bir kopyasi su an zaten sizde! Ayni kitaptan ikinci kopya alinamaz.\n");
            } else if (book_available_copies(b, loans, loan_count) > 0) {
                if (loan_count >= MAX_LOANS) {
                    printf("Maksimum aktif odunc kapasitesine ulasildi.\n");
                } else {
                    loans[loan_count].book_id = b->id;
                    loans[loan_count].member_id = active_member.id;
                    loans[loan_count].days_borrowed = 0;
                    loans[loan_count].extended = 0;
                    loan_count++;
                    if (queue_remove_member_for_book(&res_queue, b->id, active_member.id)) {
                        csv_save_reservations(RESERVATIONS_FILE, &res_queue);
                    }
                    sync_book_summary_cli(b, loans, loan_count);
                    csv_save_loans(LOANS_FILE, loans, loan_count);
                    csv_save_books(BOOKS_FILE, avl_root);
                    printf("'%s' uzerinize tanimlandi (Iade suresi: 15 gun).\n", b->title);
                }
            } else {
                if (queue_has_member_for_book(&res_queue, b->id, active_member.id)) {
                    printf("Bu kitap icin zaten bekleme kuyrugundasiniz.\n");
                } else {
                    queue_enqueue(&res_queue, b->id, active_member.id);
                    csv_save_reservations(RESERVATIONS_FILE, &res_queue);
                    printf("Kitap su an odunc verilemiyor. Bekleme kuyruguna (FIFO) eklendiniz!\n");
                }
            }
        } else if (choice == 7) {
            int id = read_int_strict("Iade etmek istediginiz Kitap ID: ", -1);
            Book *b = (id > 0) ? avl_search(avl_root, id) : NULL;
            if (b == NULL) {
                printf("Kitap bulunamadi.\n");
            } else {
                int my_idx = loans_find_index(loans, loan_count, b->id, active_member.id);
                if (my_idx != -1) {
                    process_loan_return_cli(b, my_idx, loans, &loan_count, avl_root, &res_queue,
                                            members, member_count, &active_member, history, &history_count);
                } else if (!member_is_staff(&active_member)) {
                    printf("Bu kitap su an uzerinizde kayitli degil!\n");
                } else {
                    int b_loans = loans_count_for_book(loans, loan_count, b->id);
                    if (b_loans == 0) {
                        printf("Bu kitap icin aktif odunc kaydi bulunmamaktadir.\n");
                    } else if (b_loans == 1) {
                        int only_idx = -1;
                        for (int i = 0; i < loan_count; i++) {
                            if (loans[i].book_id == b->id) {
                                only_idx = i;
                                break;
                            }
                        }
                        if (only_idx != -1) {
                            process_loan_return_cli(b, only_idx, loans, &loan_count, avl_root, &res_queue,
                                                    members, member_count, &active_member, history, &history_count);
                        }
                    } else {
                        printf("Bu kitabin birden fazla kopyasi oduncte:\n");
                        for (int i = 0; i < loan_count; i++) {
                            if (loans[i].book_id == b->id) {
                                printf("  - Uye ID:%d (%s) | %d/%d gun\n",
                                       loans[i].member_id,
                                       find_member_name_cli(members, member_count, loans[i].member_id, "?"),
                                       loans[i].days_borrowed, loan_due_limit(&loans[i]));
                            }
                        }
                        int mid = read_int_strict("Iade alinacak Uye ID: ", -1);
                        int lidx = loans_find_index(loans, loan_count, b->id, mid);
                        if (lidx == -1) {
                            printf("Bu uye icin aktif odunc kaydi bulunamadi.\n");
                        } else {
                            process_loan_return_cli(b, lidx, loans, &loan_count, avl_root, &res_queue,
                                                    members, member_count, &active_member, history, &history_count);
                        }
                    }
                }
            }
        } else if (choice == 8) {
            if (member_is_staff(&active_member)) {
                queue_print(&res_queue);
            } else {
                queue_print_for_member(&res_queue, active_member.id);
            }
        } else if (choice == 9) {
            printf("1. Bir Kitaba En Yakin Onerileri Getir (Dijkstra)\n");
            printf("2. Iki Kitap Arasi En Kisa Iliski Zincirini Bul (BFS vs Dijkstra)\n");
            int g_choice = read_int_strict("Seciminiz: ", -1);
            if (g_choice == 1) {
                int id = read_int_strict("Referans Kitap ID: ", -1);
                graph_print_recommendations(graph, id, avl_root);
            } else if (g_choice == 2) {
                int id1 = read_int_strict("Baslangic Kitap ID: ", -1);
                int id2 = read_int_strict("Hedef Kitap ID: ", -1);
                if (avl_search(avl_root, id1) == NULL || avl_search(avl_root, id2) == NULL) {
                    printf("Baslangic veya hedef kitap su an katalogda bulunmamaktadir (silinmis veya kayitsiz).\n");
                    continue;
                }
                int path[256];
                int len = 0;

                int hops = graph_bfs_shortest_path_active(graph, avl_root, id1, id2, path, 256, &len);
                if (hops == -1) {
                    printf("Iki kitap arasinda aktif kitaplar uzerinden baglanti bulunamadi.\n");
                } else {
                    int bfs_cost = compute_path_edge_cost_cli(graph, path, len);
                    printf("BFS En Az Adimli Yol (%d adim, Maliyet: %d): ",
                           hops, bfs_cost >= 0 ? bfs_cost : 0);
                    for (int i = 0; i < len; i++) {
                        Book *b = avl_search(avl_root, path[i]);
                        if (b != NULL) {
                            printf("[%d: %s]%s", path[i], b->title, (i + 1 < len) ? " -> " : "\n");
                        }
                    }

                    int cost = graph_dijkstra_shortest_path_active(graph, avl_root, id1, id2, path, 256, &len);
                    if (cost != -1) {
                        printf("Dijkstra En Guclu Oneri Yolu (%d adim, Toplam Maliyet: %d): ",
                               len > 0 ? (len - 1) : 0, cost);
                        for (int i = 0; i < len; i++) {
                            Book *b = avl_search(avl_root, path[i]);
                            if (b != NULL) {
                                printf("[%d: %s]%s", path[i], b->title, (i + 1 < len) ? " -> " : "\n");
                            }
                        }
                    }
                }
            }
        } else if (choice == 10 && member_is_staff(&active_member)) {
            Book b;
            b.id = get_next_book_id(avl_root, &undo_stack, history, history_count, graph);
            printf("Kitap Adi: ");
            read_line(b.title, sizeof(b.title));
            printf("Yazar: ");
            read_line(b.author, sizeof(b.author));
            if (is_blank_str(b.title) || is_blank_str(b.author)) {
                printf("HATA: Kitap adi ve yazar bos olamaz!\n");
                continue;
            }
            if (has_invalid_csv_chars(b.title) || has_invalid_csv_chars(b.author)) {
                printf("HATA: Kitap adi ve yazar virgul (,) veya satir sonu iceremez!\n");
                continue;
            }

            printf("\nMevcut Kategoriler:\n");
            for (int i = 0; i < category_count; i++) {
                printf("  %d. %s\n", i + 1, categories[i]);
            }
            printf("  0. [+ Yeni Kategori Ekle]\n");
            int c_sel = read_int_strict("Kategori secimi (0 = Yeni): ", -1);
            if (c_sel == 0) {
                char raw_cat[MAX_CATEGORY];
                char clean_cat[MAX_CATEGORY];
                printf("Yeni Kategori Adi: ");
                read_line(raw_cat, sizeof(raw_cat));
                trim_copy_cli(raw_cat, clean_cat, sizeof(clean_cat));
                if (clean_cat[0] == '\0' || has_invalid_csv_chars(clean_cat)) {
                    printf("HATA: Gecersiz kategori adi (bos veya virgul iceremez)!\n");
                    continue;
                }
                int dup_idx = -1;
                for (int i = 0; i < category_count; i++) {
                    if (category_equals_nocase_cli(categories[i], clean_cat)) {
                        dup_idx = i;
                        break;
                    }
                }
                if (dup_idx != -1) {
                    printf("BILGI: '%s' kategorisi zaten kayitli, mevcut kategori secildi.\n", categories[dup_idx]);
                    strncpy(b.category, categories[dup_idx], MAX_CATEGORY - 1);
                    b.category[MAX_CATEGORY - 1] = '\0';
                } else {
                    if (category_count >= MAX_CATEGORIES) {
                        printf("HATA: Maksimum kategori kapasitesine ulasildi!\n");
                        continue;
                    }
                    strncpy(categories[category_count], clean_cat, MAX_CATEGORY - 1);
                    categories[category_count][MAX_CATEGORY - 1] = '\0';
                    category_count++;
                    csv_save_categories(CATEGORIES_FILE, (const char (*)[MAX_CATEGORY])categories, category_count);
                    strncpy(b.category, clean_cat, MAX_CATEGORY - 1);
                    b.category[MAX_CATEGORY - 1] = '\0';
                    printf("Yeni kategori eklendi ve kaydedildi: '%s'.\n", clean_cat);
                }
            } else if (c_sel >= 1 && c_sel <= category_count) {
                strncpy(b.category, categories[c_sel - 1], MAX_CATEGORY - 1);
                b.category[MAX_CATEGORY - 1] = '\0';
            } else {
                printf("HATA: Gecersiz kategori secimi!\n");
                continue;
            }

            int year = read_int_strict("Yayin Yili (1000-2100): ", -1);
            if (year < 1000 || year > 2100) {
                printf("HATA: Yayin yili 1000 ile 2100 arasinda gecerli bir tam sayi olmalidir!\n");
                continue;
            }
            b.year = year;
            int copies = read_int_strict("Adet (en az 1): ", -1);
            if (copies < 1 || copies > 999) {
                printf("HATA: Adet en az 1 (1-999 arasi) olmalidir!\n");
                continue;
            }
            b.is_on_shelf = 1;
            b.borrowed_by_id = -1;
            b.days_borrowed = 0;
            b.extended = 0;
            b.total_copies = copies;

            int inserted = 0;
            avl_root = avl_insert(avl_root, b, &inserted);
            if (inserted) {
                trie_insert_text(trie_root, b.title, b.id);
                trie_insert_text(author_trie, b.author, b.id);
                int added_edges = graph_auto_connect_book(graph, avl_root, &b);
                csv_save_books(BOOKS_FILE, avl_root);
                if (added_edges > 0) {
                    csv_save_relations(RELATIONS_FILE, graph);
                }
                printf("Kitap eklendi (ID: %d | Kategori: %s | Adet: %d | Graf Baglantisi: %d).\n",
                       b.id, b.category, b.total_copies, added_edges);
            }
        } else if (choice == 11 && member_is_staff(&active_member)) {
            int id = read_int_strict("Silinecek Kitap ID: ", -1);
            Book *target = (id > 0) ? avl_search(avl_root, id) : NULL;
            if (target == NULL) {
                printf("Kitap bulunamadi.\n");
            } else if (loans_count_for_book(loans, loan_count, target->id) > 0) {
                printf("GUVENLIK IHLALI: Bu kitabin %d adet kopyasi su an uyelerde! Tum kopyalar iade edilmeden silinemez.\n",
                       loans_count_for_book(loans, loan_count, target->id));
            } else {
                Book deleted_copy;
                int deleted = 0;
                char old_title[MAX_TITLE];
                strncpy(old_title, target->title, MAX_TITLE - 1);
                old_title[MAX_TITLE - 1] = '\0';

                avl_root = avl_delete(avl_root, id, &deleted_copy, &deleted);
                if (deleted) {
                    trie_remove_text(trie_root, old_title, deleted_copy.id);
                    trie_remove_text(author_trie, deleted_copy.author, deleted_copy.id);
                    stack_push(&undo_stack, deleted_copy);
                    csv_save_books(BOOKS_FILE, avl_root);
                    printf("'%s' silindi ve Undo yiginina (Stack) yedeklendi.\n", deleted_copy.title);
                }
            }
        } else if (choice == 12 && member_is_staff(&active_member)) {
            Book restored;
            if (stack_pop(&undo_stack, &restored)) {
                if (restored.total_copies <= 0) {
                    restored.total_copies = 1;
                }
                int inserted = 0;
                avl_root = avl_insert(avl_root, restored, &inserted);
                if (inserted) {
                    trie_insert_text(trie_root, restored.title, restored.id);
                    trie_insert_text(author_trie, restored.author, restored.id);
                    csv_save_books(BOOKS_FILE, avl_root);
                    printf("Undo basarili: '%s' (ID: %d) geri yuklendi!\n", restored.title, restored.id);
                } else {
                    stack_push(&undo_stack, restored);
                    printf("HATA: '%s' (ID: %d) geri yuklenemedi (ID cakismasi veya bellek hatasi). Kayit Undo yigininda korundu.\n",
                           restored.title, restored.id);
                }
            } else {
                printf("Geri alinacak silme islemi bulunamadi (Undo Stack bos).\n");
            }
        } else if (choice == 13 && member_is_staff(&active_member)) {
            printf("\n=== GECIKEN KITAPLAR VE CEZA RAPORU (15/18 Gun Siniri, Gunluk 5 TL) ===\n");
            ActiveLoan overdue_arr[MAX_LOANS];
            int overdue_count = 0;
            for (int i = 0; i < loan_count; i++) {
                if (loan_overdue_days(&loans[i]) > 0) {
                    overdue_arr[overdue_count++] = loans[i];
                }
            }
            if (overdue_count > 1) {
                quick_sort_loans_by_overdue(overdue_arr, 0, overdue_count - 1);
            }
            for (int i = 0; i < overdue_count; i++) {
                Book *bk = avl_search(avl_root, overdue_arr[i].book_id);
                int late_days = loan_overdue_days(&overdue_arr[i]);
                printf("  [ID:%d] %s | #%d - %s | Gecikme: %d gun | Ceza: %d TL\n",
                       overdue_arr[i].book_id, bk ? bk->title : "Bilinmeyen Kitap",
                       overdue_arr[i].member_id,
                       find_member_name_cli(members, member_count, overdue_arr[i].member_id, "?"),
                       late_days, loan_fine_tl(&overdue_arr[i]));
            }
            if (overdue_count == 0) {
                printf("  Geciken kitap bulunmamaktadir.\n");
            }
        } else if (choice == 14 && member_is_staff(&active_member)) {
            admin_user_management_menu(members, &member_count, &active_member, avl_root,
                                       loans, loan_count, &res_queue, history, history_count);
        } else if (choice == 15) {
            print_complexity_table();
            run_performance_benchmarks();
        } else if (choice == 16) {
            profile_menu(members, member_count, &active_member, avl_root, loans, &loan_count,
                         &res_queue, graph, history, &history_count);
        } else if (choice == 17) {
            printf("\n=== KATEGORIYE GORE FILTRELE ===\n");
            printf("  0. Tum Kategoriler\n");
            for (int i = 0; i < category_count; i++) {
                printf("  %d. %s\n", i + 1, categories[i]);
            }
            int f_sel = read_int_strict("Seciminiz: ", -1);
            if (f_sel < 0 || f_sel > category_count) {
                printf("Gecersiz kategori secimi.\n");
                continue;
            }
            int n = avl_count(avl_root);
            if (n == 0) {
                printf("Kutuphanede kayitli kitap yok.\n");
                continue;
            }
            Book **arr = (Book **)malloc(sizeof(Book *) * (size_t)n);
            if (arr == NULL) {
                printf("Bellek ayrilamadi.\n");
                continue;
            }
            int idx = 0;
            avl_to_array(avl_root, arr, &idx);
            int shown = 0;
            print_table_header(member_is_staff(&active_member));
            for (int i = 0; i < idx; i++) {
                if (f_sel == 0 || category_equals_nocase_cli(arr[i]->category, categories[f_sel - 1])) {
                    print_book_row_cli(arr[i], active_member.id, member_is_staff(&active_member),
                                       members, member_count, loans, loan_count, history, history_count);
                    shown++;
                }
            }
            if (shown == 0) {
                printf("Bu kategoride kayitli kitap bulunmamaktadir.\n");
            }
            free(arr);
        } else {
            printf("Gecersiz secim!\n");
        }
    }

    stack_free(&undo_stack);
    queue_free(&res_queue);
    graph_free(graph);
    trie_free(trie_root);
    trie_free(author_trie);
    avl_free(avl_root);
    return 0;
}