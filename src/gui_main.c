#ifndef _WIN32_WINNT
#define _WIN32_WINNT 0x0600
#endif

#include <windows.h>
#include <commctrl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <math.h>
#include <limits.h>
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
#define MAX_STYLED_BTNS 64
#define MAX_INPUT_BOXES 24
#define MAX_POPUPS 8
#define PI_VAL 3.14159265358979323846

#define VIEW_LOGIN     0
#define VIEW_REGISTER  1
#define VIEW_DASHBOARD 2

#define STATUS_INFO 0
#define STATUS_OK   1
#define STATUS_WARN 2
#define STATUS_ERR  3

#define IDC_LOGIN_USER          101
#define IDC_LOGIN_PASS          102
#define IDC_BTN_LOGIN           103
#define IDC_BTN_REGISTER        104
#define IDC_BTN_LOGIN_THEME     105
#define IDC_BTN_LOGIN_SHOW_PASS 106

#define IDC_REG_USER          111
#define IDC_REG_PASS          112
#define IDC_REG_PASS2         113
#define IDC_BTN_REG_SUBMIT    114
#define IDC_BTN_REG_BACK      115
#define IDC_BTN_REG_SHOW_PASS 116

#define IDC_BTN_LOGOUT      201
#define IDC_BTN_THEME       202
#define IDC_BTN_BENCHMARK   203
#define IDC_BTN_PROFILE     216
#define IDC_EDIT_TRIE       204
#define IDC_EDIT_AVL_ID     205
#define IDC_BTN_AVL_SEARCH  206
#define IDC_EDIT_YEAR       207
#define IDC_BTN_YEAR_SEARCH 208
#define IDC_COMBO_SORT      209
#define IDC_BTN_SHOW_ALL    210
#define IDC_LIST_BOOKS      211
#define IDC_BTN_BORROW      212
#define IDC_BTN_RETURN      213
#define IDC_BTN_QUEUE_VIEW  214
#define IDC_BTN_GRAPH_VIEW  215
#define IDC_COMBO_FILTER_CAT 217

#define IDC_EDIT_ADD_TITLE  301
#define IDC_EDIT_ADD_AUTHOR 302
#define IDC_COMBO_ADD_CAT   303
#define IDC_EDIT_ADD_YEAR   304
#define IDC_BTN_ADD_BOOK    305
#define IDC_BTN_DEL_BOOK    306
#define IDC_BTN_UNDO_DEL    307
#define IDC_BTN_OVERDUE     308
#define IDC_BTN_USERS       309
#define IDC_BTN_ADD_CAT     310
#define IDC_EDIT_ADD_COPIES 311

#define IDC_GRAPH_REF_ID    401
#define IDC_BTN_GRAPH_REC   402
#define IDC_GRAPH_SRC_ID    403
#define IDC_GRAPH_DST_ID    404
#define IDC_BTN_GRAPH_PATH  405
#define IDC_GRAPH_OUTPUT    406

#define IDC_USERS_LIST          501
#define IDC_USERS_DETAIL        502
#define IDC_USERS_EDIT_NAME     503
#define IDC_USERS_EDIT_PASS     504
#define IDC_BTN_USER_SHOW_PASS  505
#define IDC_USERS_COMBO_ROLE    506
#define IDC_BTN_USER_ADD        507
#define IDC_BTN_USER_SAVE       508
#define IDC_BTN_USER_DEL        509
#define IDC_BTN_USER_CLEAR      510
#define IDC_BTN_USER_TOGGLE_PASS 511

#define IDC_PROF_BORROWED_LIST  601
#define IDC_BTN_PROF_RETURN     602
#define IDC_BTN_PROF_EXTEND     603
#define IDC_BTN_PROF_HISTORY    604
#define IDC_PROF_QUEUE_LIST     605
#define IDC_BTN_PROF_LEAVE_Q    606
#define IDC_PROF_OLD_PASS       607
#define IDC_PROF_NEW_PASS       608
#define IDC_PROF_NEW_PASS2      609
#define IDC_BTN_PROF_SHOW_PASS  610
#define IDC_BTN_PROF_CHG_PASS   611

#define IDC_HIST_LIST           701
#define IDC_HIST_COMBO_RATE     702
#define IDC_BTN_HIST_RATE       703
#define IDC_BTN_HIST_SIMILAR    704
#define IDC_BTN_HIST_BORROW     705

#define IDC_CAT_DLG_EDIT        801
#define IDC_BTN_CAT_OK          802
#define IDC_BTN_CAT_CANCEL      803

#define IDC_RET_DLG_COMBO       811
#define IDC_BTN_RET_OK          812
#define IDC_BTN_RET_CANCEL      813

typedef LONG (WINAPI *RtlGetVersionFn)(POSVERSIONINFOW);
typedef HRESULT (WINAPI *DwmSetWindowAttributeFn)(HWND, DWORD, LPCVOID, DWORD);
typedef HRESULT (WINAPI *SetWindowThemeFn)(HWND, LPCWSTR, LPCWSTR);
typedef int (WINAPI *SetPreferredAppModeFn)(int);
typedef BOOL (WINAPI *AllowDarkModeForWindowFn)(HWND, BOOL);
typedef void (WINAPI *RefreshImmersiveColorPolicyStateFn)(void);

typedef enum {
    BTN_SOLID_INDIGO = 0,
    BTN_SOLID_EMERALD = 1,
    BTN_SOLID_VIOLET = 2,
    BTN_SOLID_OCEAN = 3,
    BTN_JEWEL_ROSE = 4,
    BTN_JEWEL_INDIGO = 5,
    BTN_JEWEL_AMBER = 6,
    BTN_JEWEL_TEAL = 7,
    BTN_JEWEL_VIOLET = 8,
    BTN_JEWEL_CYAN = 9,
    BTN_JEWEL_EMERALD = 10,
    BTN_ROLE_COUNT = 11
} BtnRole;

typedef struct {
    int ctrl_id;
    BtnRole role;
} BtnStyle;

typedef struct {
    COLORREF bg;
    COLORREF hover;
    COLORREF border;
    COLORREF fg;
} BtnColorSpec;

typedef struct {
    COLORREF bg;
    COLORREF border;
    COLORREF stripe;
    COLORREF label;
    COLORREF value;
} KpiStyle;

typedef struct {
    COLORREF bg;
    COLORREF nav_bg;
    COLORREF nav_accent;
    COLORREF card;
    COLORREF input;
    COLORREF zebra;
    COLORREF row_sel;
    COLORREF border;
    COLORREF header_bg;
    COLORREF header_fg;
    COLORREF status_bg;
    COLORREF status_fg;
    COLORREF shadow;
    COLORREF focus;
    COLORREF text_main;
    COLORREF text_muted;
    COLORREF disabled_bg;
    COLORREF disabled_fg;

    BtnColorSpec btn[BTN_ROLE_COUNT];

    KpiStyle kpi_indigo;
    KpiStyle kpi_emerald;
    KpiStyle kpi_amber;
    KpiStyle kpi_violet;
    KpiStyle kpi_rose;

    COLORREF status_good;
    COLORREF status_mid;
    COLORREF status_bad;
    COLORREF status_mine;
    COLORREF status_info;

    COLORREF tint_good_bg;
    COLORREF tint_mid_bg;
    COLORREF tint_bad_bg;
    COLORREF tint_mine_bg;
    COLORREF tint_info_bg;

    COLORREF graph_bg;
    COLORREF graph_node_fill;
    COLORREF graph_node_border;
    COLORREF graph_edge;
    COLORREF graph_bfs;
    COLORREF graph_dijkstra;
    COLORREF graph_endpoint;
    COLORREF graph_badge_fg;
} ThemePalette;

/* Koyu Tema: Midnight Aurora */
static const ThemePalette g_theme_dark = {
    RGB(19, 22, 42),      /* bg (#13162A) */
    RGB(27, 32, 64),      /* nav_bg (#1B2040) */
    RGB(129, 140, 248),   /* nav_accent (#818CF8) */
    RGB(27, 31, 59),      /* card (#1B1F3B) */
    RGB(23, 26, 48),      /* input (#171A30) */
    RGB(31, 36, 66),      /* zebra (#1F2442) */
    RGB(47, 58, 115),     /* row_sel (#2F3A73) */
    RGB(51, 58, 99),      /* border (#333A63) */
    RGB(36, 42, 82),      /* header_bg (#242A52) */
    RGB(199, 210, 254),   /* header_fg (#C7D2FE) */
    RGB(27, 32, 64),      /* status_bg (#1B2040) */
    RGB(224, 231, 255),   /* status_fg (#E0E7FF) */
    RGB(12, 14, 28),      /* shadow */
    RGB(129, 140, 248),   /* focus */
    RGB(238, 242, 255),   /* text_main (#EEF2FF) */
    RGB(158, 169, 212),   /* text_muted (#9EA9D4) */
    RGB(31, 36, 66),      /* disabled_bg */
    RGB(108, 118, 162),   /* disabled_fg */

    {
        /* BTN_SOLID_INDIGO */
        { RGB(91, 82, 240),  RGB(79, 70, 229),  RGB(129, 140, 248), RGB(255, 255, 255) },
        /* BTN_SOLID_EMERALD */
        { RGB(4, 120, 87),   RGB(5, 150, 105),  RGB(52, 211, 153),  RGB(255, 255, 255) },
        /* BTN_SOLID_VIOLET */
        { RGB(124, 58, 237), RGB(109, 40, 217), RGB(192, 132, 252), RGB(255, 255, 255) },
        /* BTN_SOLID_OCEAN */
        { RGB(14, 116, 144), RGB(8, 145, 178),  RGB(34, 211, 238),  RGB(255, 255, 255) },
        /* BTN_JEWEL_ROSE */
        { RGB(69, 26, 43),   RGB(92, 34, 57),   RGB(251, 113, 133), RGB(254, 205, 211) },
        /* BTN_JEWEL_INDIGO */
        { RGB(35, 41, 94),   RGB(47, 55, 120),  RGB(129, 140, 248), RGB(224, 231, 255) },
        /* BTN_JEWEL_AMBER */
        { RGB(66, 44, 19),   RGB(87, 59, 26),   RGB(251, 191, 36),  RGB(254, 243, 199) },
        /* BTN_JEWEL_TEAL */
        { RGB(19, 58, 62),   RGB(27, 77, 82),   RGB(45, 212, 191),  RGB(204, 251, 241) },
        /* BTN_JEWEL_VIOLET */
        { RGB(50, 31, 89),   RGB(66, 41, 115),  RGB(192, 132, 252), RGB(243, 232, 255) },
        /* BTN_JEWEL_CYAN */
        { RGB(18, 54, 77),   RGB(25, 72, 102),  RGB(56, 189, 248),  RGB(224, 242, 254) },
        /* BTN_JEWEL_EMERALD */
        { RGB(18, 59, 50),   RGB(24, 79, 67),   RGB(52, 211, 153),  RGB(209, 250, 229) }
    },

    /* kpi_indigo */
    { RGB(31, 37, 82),  RGB(67, 56, 202),  RGB(129, 140, 248), RGB(165, 180, 252), RGB(238, 242, 255) },
    /* kpi_emerald */
    { RGB(18, 51, 47),  RGB(5, 150, 105),  RGB(52, 211, 153),  RGB(110, 231, 183), RGB(236, 253, 245) },
    /* kpi_amber */
    { RGB(54, 38, 20),  RGB(180, 83, 9),   RGB(251, 191, 36),  RGB(252, 211, 77),  RGB(255, 251, 235) },
    /* kpi_violet */
    { RGB(43, 28, 74),  RGB(126, 34, 206), RGB(192, 132, 252), RGB(216, 180, 254), RGB(245, 243, 255) },
    /* kpi_rose */
    { RGB(69, 26, 43),  RGB(225, 29, 72),  RGB(251, 113, 133), RGB(254, 205, 211), RGB(255, 241, 242) },

    RGB(52, 211, 153),    /* status_good */
    RGB(251, 191, 36),    /* status_mid */
    RGB(251, 113, 133),   /* status_bad */
    RGB(192, 132, 252),   /* status_mine */
    RGB(56, 189, 248),    /* status_info */

    RGB(18, 51, 47),      /* tint_good_bg */
    RGB(54, 38, 20),      /* tint_mid_bg */
    RGB(69, 26, 43),      /* tint_bad_bg */
    RGB(43, 28, 74),      /* tint_mine_bg */
    RGB(18, 54, 77),      /* tint_info_bg */

    RGB(16, 19, 37),      /* graph_bg */
    RGB(35, 40, 77),      /* graph_node_fill */
    RGB(129, 140, 248),   /* graph_node_border */
    RGB(63, 72, 120),     /* graph_edge */
    RGB(56, 189, 248),    /* graph_bfs */
    RGB(52, 211, 153),    /* graph_dijkstra */
    RGB(251, 191, 36),    /* graph_endpoint */
    RGB(16, 19, 37)       /* graph_badge_fg */
};

/* Acik Tema: Canli Studiyo */
static const ThemePalette g_theme_light = {
    RGB(238, 241, 251),   /* bg (#EEF1FB) */
    RGB(224, 231, 255),   /* nav_bg (#E0E7FF) */
    RGB(79, 70, 229),     /* nav_accent (#4F46E5) */
    RGB(248, 249, 255),   /* card (#F8F9FF) */
    RGB(255, 255, 255),   /* input (#FFFFFF) */
    RGB(243, 246, 255),   /* zebra (#F3F6FF) */
    RGB(219, 234, 254),   /* row_sel (#DBEAFE) */
    RGB(199, 210, 254),   /* border (#C7D2FE) */
    RGB(224, 231, 255),   /* header_bg (#E0E7FF) */
    RGB(30, 27, 75),      /* header_fg (#1E1B4B) */
    RGB(224, 231, 255),   /* status_bg (#E0E7FF) */
    RGB(30, 27, 75),      /* status_fg (#1E1B4B) */
    RGB(214, 221, 247),   /* shadow */
    RGB(79, 70, 229),     /* focus */
    RGB(30, 27, 75),      /* text_main (#1E1B4B) */
    RGB(79, 86, 120),     /* text_muted (#4F5678) */
    RGB(233, 237, 250),   /* disabled_bg */
    RGB(139, 147, 184),   /* disabled_fg */

    {
        /* BTN_SOLID_INDIGO */
        { RGB(79, 70, 229),   RGB(67, 56, 202),   RGB(67, 56, 202),   RGB(255, 255, 255) },
        /* BTN_SOLID_EMERALD */
        { RGB(4, 120, 87),    RGB(6, 95, 70),     RGB(5, 150, 105),   RGB(255, 255, 255) },
        /* BTN_SOLID_VIOLET */
        { RGB(124, 58, 237),  RGB(109, 40, 217),  RGB(109, 40, 217),  RGB(255, 255, 255) },
        /* BTN_SOLID_OCEAN */
        { RGB(14, 116, 144),  RGB(21, 94, 117),   RGB(8, 145, 178),   RGB(255, 255, 255) },
        /* BTN_JEWEL_ROSE */
        { RGB(255, 221, 227), RGB(254, 198, 209), RGB(225, 29, 72),   RGB(159, 18, 57) },
        /* BTN_JEWEL_INDIGO */
        { RGB(224, 231, 255), RGB(199, 210, 254), RGB(99, 102, 241),  RGB(55, 48, 163) },
        /* BTN_JEWEL_AMBER */
        { RGB(254, 243, 199), RGB(253, 230, 138), RGB(245, 158, 11),  RGB(146, 64, 14) },
        /* BTN_JEWEL_TEAL */
        { RGB(204, 251, 241), RGB(153, 246, 228), RGB(20, 184, 166),  RGB(17, 94, 89) },
        /* BTN_JEWEL_VIOLET */
        { RGB(237, 233, 254), RGB(221, 214, 254), RGB(139, 92, 246),  RGB(91, 33, 182) },
        /* BTN_JEWEL_CYAN */
        { RGB(207, 250, 254), RGB(165, 243, 252), RGB(6, 182, 212),   RGB(21, 94, 117) },
        /* BTN_JEWEL_EMERALD */
        { RGB(209, 250, 229), RGB(167, 243, 208), RGB(16, 185, 129),  RGB(6, 95, 70) }
    },

    /* kpi_indigo */
    { RGB(238, 242, 255), RGB(199, 210, 254), RGB(79, 70, 229),   RGB(79, 70, 229),   RGB(49, 46, 129) },
    /* kpi_emerald */
    { RGB(236, 253, 245), RGB(167, 243, 208), RGB(5, 150, 105),   RGB(5, 150, 105),   RGB(6, 78, 59) },
    /* kpi_amber */
    { RGB(255, 251, 235), RGB(253, 230, 138), RGB(217, 119, 6),   RGB(217, 119, 6),   RGB(120, 53, 15) },
    /* kpi_violet */
    { RGB(245, 243, 255), RGB(221, 214, 254), RGB(124, 58, 237),  RGB(124, 58, 237),  RGB(76, 29, 149) },
    /* kpi_rose */
    { RGB(255, 241, 242), RGB(254, 205, 211), RGB(225, 29, 72),   RGB(190, 18, 60),   RGB(136, 19, 55) },

    RGB(4, 120, 87),      /* status_good */
    RGB(180, 83, 9),      /* status_mid */
    RGB(190, 18, 60),     /* status_bad */
    RGB(109, 40, 217),    /* status_mine */
    RGB(2, 132, 199),     /* status_info */

    RGB(236, 253, 245),   /* tint_good_bg */
    RGB(255, 251, 235),   /* tint_mid_bg */
    RGB(255, 228, 234),   /* tint_bad_bg */
    RGB(245, 243, 255),   /* tint_mine_bg */
    RGB(224, 242, 254),   /* tint_info_bg */

    RGB(245, 247, 255),   /* graph_bg */
    RGB(255, 255, 255),   /* graph_node_fill */
    RGB(79, 70, 229),     /* graph_node_border */
    RGB(148, 163, 184),   /* graph_edge */
    RGB(2, 132, 199),     /* graph_bfs */
    RGB(5, 150, 105),     /* graph_dijkstra */
    RGB(217, 119, 6),     /* graph_endpoint */
    RGB(255, 255, 255)    /* graph_badge_fg */
};

static const ThemePalette *get_theme(void);

static COLORREF shade_color(COLORREF c, int delta) {
    int r = (int)GetRValue(c) + delta;
    int g = (int)GetGValue(c) + delta;
    int b = (int)GetBValue(c) + delta;
    if (r < 0) r = 0; else if (r > 255) r = 255;
    if (g < 0) g = 0; else if (g > 255) g = 255;
    if (b < 0) b = 0; else if (b > 255) b = 255;
    return RGB(r, g, b);
}

typedef struct {
    HWND hwnd;
    int x;
    int y;
    int w;
    int h;
    int radius;
    int view;
    int admin_only;
    const char *cue;
} InputBox;

static AVLNode *g_avl_root = NULL;
static TrieNode *g_trie_root = NULL;
static TrieNode *g_author_trie = NULL;
static UndoStack g_undo_stack;
static ResQueue g_res_queue;
static BookGraph *g_graph = NULL;

static Member g_members[MAX_MEMBERS];
static int g_member_count = 0;
static ReadHistory g_history[MAX_HISTORY];
static int g_history_count = 0;
static ActiveLoan g_loans[MAX_LOANS];
static int g_loan_count = 0;
static char g_categories[MAX_CATEGORIES][MAX_CATEGORY];
static int g_category_count = 0;
static Member g_active_member;
static int g_current_view = VIEW_LOGIN;
static int g_dark_mode = 0;
static int g_list_staff_mode = 0;

static HFONT g_font_ui = NULL;
static HFONT g_font_bold = NULL;
static HFONT g_font_title = NULL;
static HFONT g_font_kpi = NULL;
static HFONT g_font_small = NULL;
static HFONT g_font_badge = NULL;
static HFONT g_font_mono = NULL;

static HBRUSH g_brush_bg = NULL;
static HBRUSH g_brush_card = NULL;
static HBRUSH g_brush_input = NULL;
static HIMAGELIST g_himl_row = NULL;

static HWND g_hwnd_main = NULL;
static HWND g_hwnd_graph = NULL;
static HWND g_hwnd_users = NULL;
static HWND g_hwnd_profile = NULL;
static HWND g_hwnd_history = NULL;
static HWND g_hwnd_cat_dlg = NULL;
static HWND g_hwnd_ret_dlg = NULL;
static HWND g_hwnd_list_hdr = NULL;
static HWND g_hwnd_users_hdr = NULL;
static HWND g_hwnd_prof_b_hdr = NULL;
static HWND g_hwnd_prof_q_hdr = NULL;
static HWND g_hwnd_hist_hdr = NULL;
static HWND g_hovered_btn = NULL;
static HWND g_hovered_combo = NULL;
static HWND g_popups[MAX_POPUPS];

static WNDPROC g_orig_edit_proc = NULL;
static WNDPROC g_orig_combo_proc = NULL;

static int g_ux_loaded = 0;
static DWORD g_win_build = 0;
static SetWindowThemeFn g_pSetWindowTheme = NULL;
static SetPreferredAppModeFn g_pSetPreferredAppMode = NULL;
static AllowDarkModeForWindowFn g_pAllowDarkModeForWindow = NULL;
static RefreshImmersiveColorPolicyStateFn g_pRefreshPolicy = NULL;

static BtnStyle g_btn_styles[MAX_STYLED_BTNS];
static int g_btn_style_count = 0;

static InputBox g_input_boxes[MAX_INPUT_BOXES];
static int g_input_box_count = 0;

static HWND g_login_controls[14];
static int g_login_ctrl_count = 0;

static HWND g_register_controls[16];
static int g_register_ctrl_count = 0;

static HWND g_dash_controls[40];
static int g_dash_ctrl_count = 0;

static HWND g_admin_controls[24];
static int g_admin_ctrl_count = 0;

static HWND hLoginTitle, hLoginSub, hLblUser, hEditUser, hLblPass, hEditPass, hBtnLoginShowPass, hBtnLogin, hBtnReg, hBtnLoginTheme, hLoginHint;
static HWND hRegTitle, hRegSub, hLblRegUser, hEditRegUser, hLblRegPass, hEditRegPass, hBtnRegShowPass, hLblRegPass2, hEditRegPass2, hBtnRegSubmit, hBtnRegBack, hRegHint;
static HWND hBtnLogout, hBtnTheme, hBtnBench, hBtnProfile;
static HWND hLblTrie, hEditTrie, hLblFilterCat, hComboFilterCat, hLblAvl, hEditAvl, hBtnAvl, hLblYear, hEditYear, hBtnYear, hLblSort, hComboSort, hBtnShowAll;
static HWND hListBooks;
static HWND hBtnBorrow, hBtnReturn, hBtnQueue, hBtnGraph;
static HWND hLblAdminHdr, hLblAddTitle, hEditAddTitle, hLblAddAuthor, hEditAddAuthor, hLblAddCat, hComboAddCat, hBtnAddCat, hLblAddYear, hEditAddYear, hLblAddCopies, hEditAddCopies;
static HWND hBtnAddBook, hBtnDelBook, hBtnUndoDel, hBtnOverdue, hBtnUsers;

static HWND hCatDlgEdit = NULL;
static char g_cat_dlg_msg[160] = "";
static HWND hRetDlgCombo = NULL;
static int g_ret_dlg_book_id = -1;
static int g_ret_dlg_members[64];
static int g_ret_dlg_count = 0;

static HWND hGraphRefId = NULL, hGraphSrcId = NULL, hGraphDstId = NULL, hGraphOutput = NULL;
static HWND hUsersList = NULL, hUsersDetail = NULL, hUsersEditName = NULL, hUsersEditPass = NULL;
static HWND hBtnUserShowPass = NULL, hUsersComboRole = NULL, hBtnUserTogglePass = NULL;
static HWND hUsersLblName = NULL, hUsersLblPass = NULL, hUsersLblRole = NULL;
static HWND hBtnUserAdd = NULL, hBtnUserSave = NULL, hBtnUserDel = NULL, hBtnUserClear = NULL;
static int g_users_selected_id = -1;
static int g_users_pass_visible = 0;
static int g_users_show_passwords = 0;
static int g_users_form_locked = 0;
static int g_users_populating = 0;
static char g_users_status_text[256] = "Tablodan bir kullanici secerek detaylarini gorun veya duzenleyin.";
static int g_users_status_kind = STATUS_INFO;

static HWND hProfBorrowedList = NULL, hProfQueueList = NULL;
static HWND hProfOldPass = NULL, hProfNewPass = NULL, hProfNewPass2 = NULL, hBtnProfShowPass = NULL;
static HWND hBtnProfHistory = NULL, hBtnProfReturn = NULL, hBtnProfExtend = NULL, hBtnProfLeaveQ = NULL;
static HWND hProfLblOld = NULL, hProfLblNew = NULL, hProfLblNew2 = NULL, hBtnProfChgPass = NULL;
static int g_prof_pass_visible = 0;
static char g_prof_status_text[256] = "Profil ozetiniz ve aktif islemleriniz asagida listelenmistir.";
static int g_prof_status_kind = STATUS_INFO;

static HWND hHistList = NULL, hHistComboRate = NULL;
static HWND hHistLblRate = NULL, hBtnHistRate = NULL, hBtnHistSimilar = NULL, hBtnHistBorrow = NULL;
static char g_hist_status_text[256] = "Okudugunuz kitaplari puanlayabilir, benzer onerileri gorebilir veya tekrar odunc alabilirsiniz.";
static int g_hist_status_kind = STATUS_INFO;

static void refresh_profile_window(void);
static void refresh_history_window(void);
static void layout_main_window(HWND hwnd, int w, int h);
static void paint_custom_status_bar(HDC hdc, int x, int y, int w, const char *text, int kind);
static int g_vis_path[64];
static int g_vis_path_len = 0;
static int g_vis_bfs_path[64];
static int g_vis_bfs_path_len = 0;
static int g_vis_focus_id = -1;

static const ThemePalette *get_theme(void) {
    return g_dark_mode ? &g_theme_dark : &g_theme_light;
}

static WPARAM g_pass_char = '*';
static int g_login_pass_visible = 0;
static int g_reg_pass_visible = 0;

static char g_status_text[320] = "Hazir.";
static int g_status_kind = STATUS_INFO;

static char g_login_msg[256] = "";
static int g_login_msg_kind = STATUS_ERR;

static char g_reg_msg[256] = "";
static int g_reg_msg_kind = STATUS_ERR;

static int g_sort_col = 0;
static int g_sort_asc = 1;
static int g_cmp_col = 0;
static int g_cmp_asc = 1;

static HFONT make_font(int height, int weight, const char *face, DWORD pitch_family) {
    return CreateFontA(
        height, 0, 0, 0, weight,
        FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        CLEARTYPE_QUALITY, pitch_family, face
    );
}

static int str_casecmp_ascii(const char *a, const char *b) {
    while (*a && *b) {
        int ca = tolower((unsigned char)*a);
        int cb = tolower((unsigned char)*b);
        if (ca != cb) {
            return ca - cb;
        }
        a++;
        b++;
    }
    return tolower((unsigned char)*a) - tolower((unsigned char)*b);
}

static void ensure_uxtheme_loaded(void) {
    if (g_ux_loaded) {
        return;
    }
    g_ux_loaded = 1;

    HMODULE hNt = GetModuleHandleA("ntdll.dll");
    if (hNt != NULL) {
        union {
            FARPROC fp;
            RtlGetVersionFn fn;
        } u;
        u.fp = GetProcAddress(hNt, "RtlGetVersion");
        if (u.fn != NULL) {
            OSVERSIONINFOW osvi;
            memset(&osvi, 0, sizeof(osvi));
            osvi.dwOSVersionInfoSize = sizeof(osvi);
            if (u.fn(&osvi) == 0) {
                g_win_build = osvi.dwBuildNumber;
            }
        }
    }

    HMODULE hUx = LoadLibraryA("uxtheme.dll");
    if (hUx != NULL) {
        union {
            FARPROC fp;
            SetWindowThemeFn fn;
        } u_theme;
        u_theme.fp = GetProcAddress(hUx, "SetWindowTheme");
        g_pSetWindowTheme = u_theme.fn;

        if (g_win_build >= 18362) {
            union {
                FARPROC fp;
                SetPreferredAppModeFn fn;
            } u_mode;
            u_mode.fp = GetProcAddress(hUx, MAKEINTRESOURCEA(135));
            g_pSetPreferredAppMode = u_mode.fn;

            union {
                FARPROC fp;
                AllowDarkModeForWindowFn fn;
            } u_win;
            u_win.fp = GetProcAddress(hUx, MAKEINTRESOURCEA(133));
            g_pAllowDarkModeForWindow = u_win.fn;

            union {
                FARPROC fp;
                RefreshImmersiveColorPolicyStateFn fn;
            } u_ref;
            u_ref.fp = GetProcAddress(hUx, MAKEINTRESOURCEA(104));
            g_pRefreshPolicy = u_ref.fn;
        }
    }
}

static void apply_app_dark_mode_policy(void) {
    ensure_uxtheme_loaded();
    if (g_pSetPreferredAppMode != NULL) {
        g_pSetPreferredAppMode(g_dark_mode ? 2 : 3);
    }
    if (g_pRefreshPolicy != NULL) {
        g_pRefreshPolicy();
    }
}

static void apply_dark_titlebar(HWND hwnd) {
    static HMODULE hDwm = NULL;
    static DwmSetWindowAttributeFn pDwmSet = NULL;
    static int loaded = 0;
    if (!loaded) {
        loaded = 1;
        hDwm = LoadLibraryA("dwmapi.dll");
        if (hDwm != NULL) {
            union {
                FARPROC fp;
                DwmSetWindowAttributeFn fn;
            } u;
            u.fp = GetProcAddress(hDwm, "DwmSetWindowAttribute");
            pDwmSet = u.fn;
        }
    }
    if (hwnd != NULL) {
        ensure_uxtheme_loaded();
        if (g_pAllowDarkModeForWindow != NULL) {
            g_pAllowDarkModeForWindow(hwnd, g_dark_mode ? TRUE : FALSE);
        }
        if (pDwmSet != NULL) {
            BOOL dark = g_dark_mode ? TRUE : FALSE;
            if (FAILED(pDwmSet(hwnd, 20, &dark, sizeof(dark)))) {
                pDwmSet(hwnd, 19, &dark, sizeof(dark));
            }
        }
        SetWindowPos(hwnd, NULL, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED);
    }
}

static void apply_scrollbar_theme(HWND hwnd) {
    if (hwnd == NULL || !IsWindow(hwnd)) {
        return;
    }
    ensure_uxtheme_loaded();
    if (g_pAllowDarkModeForWindow != NULL) {
        g_pAllowDarkModeForWindow(hwnd, g_dark_mode ? TRUE : FALSE);
    }
    if (g_pSetWindowTheme != NULL) {
        g_pSetWindowTheme(hwnd, g_dark_mode ? L"DarkMode_Explorer" : L"Explorer", NULL);
    }
    SendMessageA(hwnd, WM_THEMECHANGED, 0, 0);
}

static void refresh_window_tree(HWND hwnd) {
    if (hwnd == NULL || !IsWindow(hwnd)) {
        return;
    }
    RedrawWindow(hwnd, NULL, NULL,
                 RDW_INVALIDATE | RDW_ERASE | RDW_FRAME | RDW_ALLCHILDREN | RDW_UPDATENOW);
}

static void register_popup(HWND hwnd) {
    for (int i = 0; i < MAX_POPUPS; i++) {
        if (g_popups[i] == NULL || !IsWindow(g_popups[i])) {
            g_popups[i] = hwnd;
            return;
        }
    }
}

static void unregister_popup(HWND hwnd) {
    for (int i = 0; i < MAX_POPUPS; i++) {
        if (g_popups[i] == hwnd) {
            g_popups[i] = NULL;
        }
    }
}

static int is_popup_window(HWND hwnd) {
    for (int i = 0; i < MAX_POPUPS; i++) {
        if (g_popups[i] == hwnd && hwnd != NULL) {
            return 1;
        }
    }
    return 0;
}

static void apply_theme_to_popups(void) {
    for (int i = 0; i < MAX_POPUPS; i++) {
        HWND hp = g_popups[i];
        if (hp != NULL && IsWindow(hp)) {
            apply_dark_titlebar(hp);
            HWND hEdit = (HWND)GetWindowLongPtrA(hp, GWLP_USERDATA);
            if (hEdit != NULL && IsWindow(hEdit)) {
                apply_scrollbar_theme(hEdit);
            }
            refresh_window_tree(hp);
        }
    }
}

static void register_btn_style(int id, BtnRole role) {
    for (int i = 0; i < g_btn_style_count; i++) {
        if (g_btn_styles[i].ctrl_id == id) {
            g_btn_styles[i].role = role;
            return;
        }
    }
    if (g_btn_style_count < MAX_STYLED_BTNS) {
        g_btn_styles[g_btn_style_count].ctrl_id = id;
        g_btn_styles[g_btn_style_count].role = role;
        g_btn_style_count++;
    }
}

static const BtnStyle *find_btn_style(int id) {
    for (int i = 0; i < g_btn_style_count; i++) {
        if (g_btn_styles[i].ctrl_id == id) {
            return &g_btn_styles[i];
        }
    }
    return NULL;
}

static void register_input_box(HWND hwnd, int x, int y, int w, int h, int radius, int view, int admin_only, const char *cue) {
    if (g_input_box_count < MAX_INPUT_BOXES) {
        g_input_boxes[g_input_box_count].hwnd = hwnd;
        g_input_boxes[g_input_box_count].x = x;
        g_input_boxes[g_input_box_count].y = y;
        g_input_boxes[g_input_box_count].w = w;
        g_input_boxes[g_input_box_count].h = h;
        g_input_boxes[g_input_box_count].radius = radius;
        g_input_boxes[g_input_box_count].view = view;
        g_input_boxes[g_input_box_count].admin_only = admin_only;
        g_input_boxes[g_input_box_count].cue = cue;
        g_input_box_count++;
    }
}

static const InputBox *find_input_box_by_hwnd(HWND hwnd) {
    for (int i = 0; i < g_input_box_count; i++) {
        if (g_input_boxes[i].hwnd == hwnd) {
            return &g_input_boxes[i];
        }
    }
    return NULL;
}

static void set_min_track_size(HWND hwnd, LPARAM lParam, int min_client_w, int min_client_h) {
    LPMINMAXINFO mmi = (LPMINMAXINFO)lParam;
    if (mmi == NULL) {
        return;
    }
    RECT rc = {0, 0, min_client_w, min_client_h};
    DWORD style = (DWORD)GetWindowLongPtrA(hwnd, GWL_STYLE);
    DWORD ex_style = (DWORD)GetWindowLongPtrA(hwnd, GWL_EXSTYLE);
    if (style == 0) {
        style = WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN;
    }
    AdjustWindowRectEx(&rc, style, FALSE, ex_style);
    mmi->ptMinTrackSize.x = rc.right - rc.left;
    mmi->ptMinTrackSize.y = rc.bottom - rc.top;
}

static void move_input_box(HWND hEdit, int fx, int fy, int fw, int fh, int pad_right) {
    if (hEdit == NULL || !IsWindow(hEdit)) {
        return;
    }
    for (int i = 0; i < g_input_box_count; i++) {
        if (g_input_boxes[i].hwnd == hEdit) {
            g_input_boxes[i].x = fx;
            g_input_boxes[i].y = fy;
            g_input_boxes[i].w = fw;
            g_input_boxes[i].h = fh;
            break;
        }
    }
    int ey = fy + (fh - 20) / 2;
    int ew = fw - 20 - pad_right;
    if (ew < 16) {
        ew = 16;
    }
    MoveWindow(hEdit, fx + 10, ey, ew, 20, TRUE);
}

static void resize_listview_columns(HWND hList, const int *min_widths, const int *weights, int col_count) {
    if (hList == NULL || !IsWindow(hList) || col_count <= 0) {
        return;
    }
    RECT rc;
    GetClientRect(hList, &rc);
    int has_vscroll = (GetWindowLongPtrA(hList, GWL_STYLE) & WS_VSCROLL) != 0;
    int reserve = has_vscroll ? 4 : (GetSystemMetrics(SM_CXVSCROLL) + 4);
    int avail = (int)rc.right - reserve;

    int min_sum = 0;
    int weight_sum = 0;
    int last_flex = col_count - 1;
    for (int i = 0; i < col_count; i++) {
        min_sum += min_widths[i];
        weight_sum += weights[i];
        if (weights[i] > 0) {
            last_flex = i;
        }
    }

    int extra = avail - min_sum;
    if (extra < 0) {
        extra = 0;
    }

    int used_extra = 0;
    for (int i = 0; i < col_count; i++) {
        int col_w = min_widths[i];
        if (extra > 0 && weight_sum > 0 && weights[i] > 0) {
            int add;
            if (i == last_flex) {
                add = extra - used_extra;
            } else {
                add = (extra * weights[i]) / weight_sum;
                used_extra += add;
            }
            col_w += add;
        }
        ListView_SetColumnWidth(hList, i, col_w);
    }
    HWND hHdr = ListView_GetHeader(hList);
    if (hHdr != NULL && IsWindow(hHdr)) {
        InvalidateRect(hHdr, NULL, TRUE);
    }
}

static void resize_main_list_columns(void) {
    if (g_list_staff_mode) {
        static const int mins[8] = {42, 185, 130, 82, 48, 72, 118, 225};
        static const int weights[8] = {0, 32, 22, 10, 0, 0, 4, 32};
        resize_listview_columns(hListBooks, mins, weights, 8);
    } else {
        static const int mins[7] = {46, 210, 150, 90, 52, 82, 240};
        static const int weights[7] = {0, 36, 24, 12, 0, 0, 28};
        resize_listview_columns(hListBooks, mins, weights, 7);
    }
}

static void resize_users_list_columns(void) {
    static const int mins[7] = {42, 145, 96, 120, 110, 110, 140};
    static const int weights[7] = {0, 30, 12, 24, 10, 10, 14};
    resize_listview_columns(hUsersList, mins, weights, 7);
}

static void resize_prof_borrowed_columns(void) {
    static const int mins[7] = {44, 195, 145, 86, 118, 88, 94};
    static const int weights[7] = {0, 42, 32, 4, 10, 6, 6};
    resize_listview_columns(hProfBorrowedList, mins, weights, 7);
}

static void resize_prof_queue_columns(void) {
    static const int mins[4] = {42, 160, 115, 86};
    static const int weights[4] = {0, 50, 38, 12};
    resize_listview_columns(hProfQueueList, mins, weights, 4);
}

static void resize_hist_list_columns(void) {
    static const int mins[7] = {44, 185, 135, 86, 94, 88, 76};
    static const int weights[7] = {0, 44, 34, 6, 6, 6, 4};
    resize_listview_columns(hHistList, mins, weights, 7);
}

static void update_users_toggle_btn_style(void) {
    register_btn_style(IDC_BTN_USER_TOGGLE_PASS,
                       g_users_show_passwords ? BTN_SOLID_INDIGO : BTN_JEWEL_VIOLET);
}

static void update_subtle_btn_styles(void) {
    register_btn_style(IDC_BTN_LOGIN_SHOW_PASS, BTN_JEWEL_INDIGO);
    register_btn_style(IDC_BTN_REG_SHOW_PASS, BTN_JEWEL_INDIGO);
    register_btn_style(IDC_BTN_USER_SHOW_PASS, BTN_JEWEL_INDIGO);
    register_btn_style(IDC_BTN_PROF_SHOW_PASS, BTN_JEWEL_INDIGO);
    register_btn_style(IDC_BTN_SHOW_ALL, BTN_JEWEL_TEAL);
    register_btn_style(IDC_BTN_USER_CLEAR, BTN_JEWEL_TEAL);
    update_users_toggle_btn_style();
}

static void update_theme_resources(void) {
    const ThemePalette *t = get_theme();
    if (g_brush_bg != NULL) {
        DeleteObject(g_brush_bg);
    }
    if (g_brush_card != NULL) {
        DeleteObject(g_brush_card);
    }
    if (g_brush_input != NULL) {
        DeleteObject(g_brush_input);
    }
    g_brush_bg = CreateSolidBrush(t->bg);
    g_brush_card = CreateSolidBrush(t->card);
    g_brush_input = CreateSolidBrush(t->input);
    update_subtle_btn_styles();
}

static COLORREF get_input_bg_color(void) {
    return get_theme()->input;
}

static COLORREF get_card_bg_color(void) {
    return get_theme()->card;
}

static COLORREF get_bg_color(void) {
    return get_theme()->bg;
}

static void draw_round_card(HDC hdc, int x, int y, int w, int h, COLORREF fill, COLORREF border, int radius) {
    HBRUSH br = CreateSolidBrush(fill);
    HPEN pen = CreatePen(PS_SOLID, 1, border);
    HGDIOBJ old_br = SelectObject(hdc, br);
    HGDIOBJ old_pen = SelectObject(hdc, pen);
    RoundRect(hdc, x, y, x + w, y + h, radius, radius);
    SelectObject(hdc, old_br);
    SelectObject(hdc, old_pen);
    DeleteObject(br);
    DeleteObject(pen);
}

static void draw_elevated_card(HDC hdc, int x, int y, int w, int h, COLORREF fill, COLORREF border, int radius) {
    const ThemePalette *t = get_theme();
    if (!g_dark_mode) {
        draw_round_card(hdc, x, y + 1, w, h, t->shadow, t->shadow, radius);
    }
    draw_round_card(hdc, x, y, w, h, fill, border, radius);
}

static void draw_input_frame(HDC hdc, int x, int y, int w, int h, int radius, int focused, COLORREF focus_col) {
    const ThemePalette *t = get_theme();
    COLORREF fill = t->input;
    COLORREF bd = focused ? focus_col : t->border;

    draw_round_card(hdc, x, y, w, h, fill, bd, radius);

    if (focused) {
        HPEN pen = CreatePen(PS_SOLID, 1, bd);
        HGDIOBJ old_br = SelectObject(hdc, GetStockObject(NULL_BRUSH));
        HGDIOBJ old_pen = SelectObject(hdc, pen);
        int inner_r = (radius > 2) ? (radius - 2) : radius;
        RoundRect(hdc, x + 1, y + 1, x + w - 1, y + h - 1, inner_r, inner_r);
        SelectObject(hdc, old_br);
        SelectObject(hdc, old_pen);
        DeleteObject(pen);
    }
}

static LRESULT CALLBACK EditSubclassProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    LRESULT res = CallWindowProcA(g_orig_edit_proc, hwnd, msg, wParam, lParam);
    if (msg == WM_PAINT) {
        if (GetFocus() != hwnd && GetWindowTextLengthA(hwnd) == 0) {
            const InputBox *ib = find_input_box_by_hwnd(hwnd);
            if (ib != NULL && ib->cue != NULL && ib->cue[0] != '\0') {
                HDC hdc = GetDC(hwnd);
                if (hdc != NULL) {
                    const ThemePalette *t = get_theme();
                    RECT rc;
                    GetClientRect(hwnd, &rc);
                    HBRUSH bg_br = CreateSolidBrush(t->input);
                    FillRect(hdc, &rc, bg_br);
                    DeleteObject(bg_br);
                    SetBkMode(hdc, TRANSPARENT);
                    SetTextColor(hdc, t->text_muted);
                    HFONT f = (HFONT)SendMessageA(hwnd, WM_GETFONT, 0, 0);
                    HGDIOBJ old_f = SelectObject(hdc, f != NULL ? f : g_font_ui);
                    DrawTextA(hdc, ib->cue, -1, &rc, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
                    SelectObject(hdc, old_f);
                    ReleaseDC(hwnd, hdc);
                }
            }
        }
    } else if (msg == WM_SETFOCUS || msg == WM_KILLFOCUS) {
        InvalidateRect(hwnd, NULL, TRUE);
    }
    return res;
}

static LRESULT CALLBACK ComboSubclassProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_ERASEBKGND:
            return 1;
        case WM_NCPAINT:
            return 0;
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hwnd, &ps);
            RECT rc;
            GetClientRect(hwnd, &rc);
            const ThemePalette *t = get_theme();

            HBRUSH clear_br = CreateSolidBrush(t->card);
            FillRect(hdc, &rc, clear_br);
            DeleteObject(clear_br);

            int focused = (GetFocus() == hwnd) || (SendMessageA(hwnd, CB_GETDROPPEDSTATE, 0, 0) != 0);
            int hovered = (hwnd == g_hovered_combo);
            if (focused) {
                draw_input_frame(hdc, 0, 0, rc.right, rc.bottom, 8, 1, t->focus);
            } else if (hovered) {
                draw_round_card(hdc, 0, 0, rc.right, rc.bottom, t->input, t->nav_accent, 8);
            } else {
                draw_input_frame(hdc, 0, 0, rc.right, rc.bottom, 8, 0, t->focus);
            }

            int sel = (int)SendMessageA(hwnd, CB_GETCURSEL, 0, 0);
            char buf[128] = "";
            if (sel >= 0) {
                SendMessageA(hwnd, CB_GETLBTEXT, (WPARAM)sel, (LPARAM)buf);
            }

            RECT trc = {10, 0, rc.right - 28, rc.bottom};
            SetBkMode(hdc, TRANSPARENT);
            SetTextColor(hdc, IsWindowEnabled(hwnd) ? t->text_main : t->disabled_fg);
            HGDIOBJ old_f = SelectObject(hdc, g_font_ui);
            DrawTextA(hdc, buf, -1, &trc, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
            SelectObject(hdc, old_f);

            HPEN sep_pen = CreatePen(PS_SOLID, 1, t->border);
            HGDIOBJ old_p = SelectObject(hdc, sep_pen);
            MoveToEx(hdc, rc.right - 24, 6, NULL);
            LineTo(hdc, rc.right - 24, rc.bottom - 6);
            SelectObject(hdc, old_p);
            DeleteObject(sep_pen);

            int ax = rc.right - 12;
            int ay = rc.bottom / 2;
            COLORREF arrow_col = focused ? t->focus : t->text_muted;
            HPEN apen = CreatePen(PS_SOLID, 2, arrow_col);
            old_p = SelectObject(hdc, apen);
            MoveToEx(hdc, ax - 4, ay - 2, NULL);
            LineTo(hdc, ax, ay + 2);
            LineTo(hdc, ax + 5, ay - 3);
            SelectObject(hdc, old_p);
            DeleteObject(apen);

            EndPaint(hwnd, &ps);
            return 0;
        }
        case WM_MOUSEMOVE:
            if (g_hovered_combo != hwnd) {
                HWND prev = g_hovered_combo;
                g_hovered_combo = hwnd;
                if (prev != NULL && IsWindow(prev)) {
                    InvalidateRect(prev, NULL, FALSE);
                }
                InvalidateRect(hwnd, NULL, FALSE);
                TRACKMOUSEEVENT tme;
                tme.cbSize = sizeof(TRACKMOUSEEVENT);
                tme.dwFlags = TME_LEAVE;
                tme.hwndTrack = hwnd;
                tme.dwHoverTime = 0;
                TrackMouseEvent(&tme);
            }
            break;
        case WM_MOUSELEAVE:
            if (g_hovered_combo == hwnd) {
                g_hovered_combo = NULL;
                InvalidateRect(hwnd, NULL, FALSE);
            }
            break;
        case WM_SETFOCUS:
        case WM_KILLFOCUS:
        case CB_SETCURSEL:
        case WM_LBUTTONDOWN:
        case WM_KEYDOWN: {
            LRESULT res = CallWindowProcA(g_orig_combo_proc, hwnd, msg, wParam, lParam);
            InvalidateRect(hwnd, NULL, FALSE);
            return res;
        }
    }
    return CallWindowProcA(g_orig_combo_proc, hwnd, msg, wParam, lParam);
}

static void attach_edit_subclass(HWND hEdit) {
    if (hEdit == NULL) {
        return;
    }
    union {
        LONG_PTR lp;
        WNDPROC wp;
    } u;
    u.lp = SetWindowLongPtrA(hEdit, GWLP_WNDPROC, (LONG_PTR)EditSubclassProc);
    if (g_orig_edit_proc == NULL) {
        g_orig_edit_proc = u.wp;
    }
}

static void attach_combo_subclass(HWND hCombo) {
    if (hCombo == NULL) {
        return;
    }
    union {
        LONG_PTR lp;
        WNDPROC wp;
    } u;
    u.lp = SetWindowLongPtrA(hCombo, GWLP_WNDPROC, (LONG_PTR)ComboSubclassProc);
    if (g_orig_combo_proc == NULL) {
        g_orig_combo_proc = u.wp;
    }
    COMBOBOXINFO cbi;
    memset(&cbi, 0, sizeof(cbi));
    cbi.cbSize = sizeof(cbi);
    if (GetComboBoxInfo(hCombo, &cbi) && cbi.hwndList != NULL) {
        LONG_PTR ex = GetWindowLongPtrA(cbi.hwndList, GWL_EXSTYLE);
        SetWindowLongPtrA(cbi.hwndList, GWL_EXSTYLE, ex & ~(WS_EX_CLIENTEDGE | WS_EX_WINDOWEDGE));
        SetWindowPos(cbi.hwndList, NULL, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED);
        apply_scrollbar_theme(cbi.hwndList);
    }
}

static void apply_combo_theme(HWND hCombo) {
    if (hCombo == NULL || !IsWindow(hCombo)) {
        return;
    }
    COMBOBOXINFO cbi;
    memset(&cbi, 0, sizeof(cbi));
    cbi.cbSize = sizeof(cbi);
    if (GetComboBoxInfo(hCombo, &cbi) && cbi.hwndList != NULL) {
        apply_scrollbar_theme(cbi.hwndList);
        InvalidateRect(cbi.hwndList, NULL, TRUE);
    }
    InvalidateRect(hCombo, NULL, TRUE);
}

static void handle_draw_button(LPDRAWITEMSTRUCT dis, COLORREF parent_bg) {
    const ThemePalette *t = get_theme();
    const BtnStyle *st = find_btn_style((int)dis->CtlID);
    BtnRole role = (st != NULL && st->role >= 0 && st->role < BTN_ROLE_COUNT)
        ? st->role
        : BTN_JEWEL_INDIGO;

    const BtnColorSpec *sp = &t->btn[role];
    int is_solid = (role <= BTN_SOLID_OCEAN);
    COLORREF bg = sp->bg;
    COLORREF hover = sp->hover;
    COLORREF border = sp->border;
    COLORREF fg = sp->fg;

    int is_pressed = (dis->itemState & ODS_SELECTED) != 0;
    int is_focused = (dis->itemState & ODS_FOCUS) != 0;
    int is_disabled = (dis->itemState & ODS_DISABLED) != 0;
    int is_hovered = (dis->hwndItem == g_hovered_btn) && !is_disabled;

    COLORREF active_bg = bg;
    COLORREF active_bd = border;
    if (is_disabled) {
        active_bg = t->disabled_bg;
        active_bd = t->border;
        fg = t->disabled_fg;
    } else if (is_pressed) {
        active_bg = shade_color(bg, g_dark_mode ? -10 : -14);
        active_bd = border;
    } else if (is_hovered) {
        active_bg = hover;
        active_bd = border;
    }

    HBRUSH clear_br = CreateSolidBrush(parent_bg);
    FillRect(dis->hDC, &dis->rcItem, clear_br);
    DeleteObject(clear_br);

    RECT rc = dis->rcItem;
    int radius = ((rc.bottom - rc.top) <= 26) ? 8 : 10;
    draw_round_card(dis->hDC, rc.left, rc.top, rc.right - rc.left, rc.bottom - rc.top, active_bg, active_bd, radius);

    SetBkMode(dis->hDC, TRANSPARENT);
    if (is_focused) {
        COLORREF fcol = is_solid ? sp->fg : border;
        HPEN fpen = CreatePen(PS_DOT, 1, fcol);
        HGDIOBJ old_p = SelectObject(dis->hDC, fpen);
        HGDIOBJ old_b = SelectObject(dis->hDC, GetStockObject(NULL_BRUSH));
        RoundRect(dis->hDC, rc.left + 3, rc.top + 3, rc.right - 3, rc.bottom - 3, 6, 6);
        SelectObject(dis->hDC, old_b);
        SelectObject(dis->hDC, old_p);
        DeleteObject(fpen);
    }

    char text[128];
    GetWindowTextA(dis->hwndItem, text, sizeof(text));
    SetTextColor(dis->hDC, fg);
    DrawTextA(dis->hDC, text, -1, &rc, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
}

static void handle_draw_combobox(LPDRAWITEMSTRUCT dis) {
    if (dis->itemID == (UINT)-1) {
        return;
    }
    const ThemePalette *t = get_theme();
    int is_sel = (dis->itemState & ODS_SELECTED) != 0;
    int is_edit = (dis->itemState & ODS_COMBOBOXEDIT) != 0;

    COLORREF bg;
    COLORREF fg;
    if (is_sel && !is_edit) {
        bg = t->row_sel;
        fg = t->text_main;
    } else {
        bg = t->input;
        fg = t->text_main;
    }

    HBRUSH br = CreateSolidBrush(bg);
    FillRect(dis->hDC, &dis->rcItem, br);
    DeleteObject(br);

    char buf[128] = "";
    SendMessageA(dis->hwndItem, CB_GETLBTEXT, dis->itemID, (LPARAM)buf);

    RECT rc = dis->rcItem;
    rc.left += 10;
    SetBkMode(dis->hDC, TRANSPARENT);
    SetTextColor(dis->hDC, fg);
    HGDIOBJ old_f = SelectObject(dis->hDC, g_font_ui);
    DrawTextA(dis->hDC, buf, -1, &rc, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
    SelectObject(dis->hDC, old_f);
}

static void apply_list_theme(void) {
    if (hListBooks == NULL) {
        return;
    }
    const ThemePalette *t = get_theme();
    ListView_SetBkColor(hListBooks, t->input);
    ListView_SetTextBkColor(hListBooks, t->input);
    ListView_SetTextColor(hListBooks, t->text_main);
    apply_scrollbar_theme(hListBooks);
    InvalidateRect(hListBooks, NULL, TRUE);
    if (g_hwnd_list_hdr != NULL) {
        InvalidateRect(g_hwnd_list_hdr, NULL, TRUE);
    }
}

static void set_status_ex(const char *msg, int kind) {
    strncpy(g_status_text, msg, sizeof(g_status_text) - 1);
    g_status_text[sizeof(g_status_text) - 1] = '\0';
    g_status_kind = kind;
    if (g_hwnd_main != NULL && g_current_view == VIEW_DASHBOARD) {
        RECT crc;
        GetClientRect(g_hwnd_main, &crc);
        RECT rc = {0, crc.bottom - 46, crc.right, crc.bottom};
        InvalidateRect(g_hwnd_main, &rc, FALSE);
    }
}

static void set_status(const char *msg) {
    set_status_ex(msg, STATUS_INFO);
}

static void set_login_msg(const char *msg, int kind) {
    strncpy(g_login_msg, msg, sizeof(g_login_msg) - 1);
    g_login_msg[sizeof(g_login_msg) - 1] = '\0';
    g_login_msg_kind = kind;
    if (g_hwnd_main != NULL && g_current_view == VIEW_LOGIN) {
        InvalidateRect(g_hwnd_main, NULL, FALSE);
    }
}

static void set_reg_msg(const char *msg, int kind) {
    strncpy(g_reg_msg, msg, sizeof(g_reg_msg) - 1);
    g_reg_msg[sizeof(g_reg_msg) - 1] = '\0';
    g_reg_msg_kind = kind;
    if (g_hwnd_main != NULL && g_current_view == VIEW_REGISTER) {
        InvalidateRect(g_hwnd_main, NULL, FALSE);
    }
}

static void refresh_kpi_area(void) {
    if (g_hwnd_main != NULL && g_current_view == VIEW_DASHBOARD) {
        RECT crc;
        GetClientRect(g_hwnd_main, &crc);
        RECT rc = {0, 0, crc.right, 155};
        InvalidateRect(g_hwnd_main, &rc, FALSE);
    }
}

static int get_next_book_id(AVLNode *root) {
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
    for (const StackNode *sn = g_undo_stack.top; sn != NULL; sn = sn->next) {
        if (sn->data.id > max_id) {
            max_id = sn->data.id;
        }
    }
    for (int i = 0; i < g_history_count; i++) {
        if (g_history[i].book_id > max_id) {
            max_id = g_history[i].book_id;
        }
    }
    if (g_graph != NULL) {
        for (int i = 0; i < g_graph->num_vertices; i++) {
            if (g_graph->book_ids[i] > max_id) {
                max_id = g_graph->book_ids[i];
            }
        }
    }
    return max_id + 1;
}

static const char *find_member_name(int member_id) {
    for (int i = 0; i < g_member_count; i++) {
        if (g_members[i].id == member_id) {
            return g_members[i].username;
        }
    }
    return "?";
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

static int get_next_member_id(void) {
    int max_id = 0;
    for (int i = 0; i < g_member_count; i++) {
        if (g_members[i].id > max_id) {
            max_id = g_members[i].id;
        }
    }
    return max_id + 1;
}

static int find_member_index_by_id(int member_id) {
    for (int i = 0; i < g_member_count; i++) {
        if (g_members[i].id == member_id) {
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

static void sync_book_summary_from_loans(Book *b) {
    if (b == NULL) {
        return;
    }
    if (b->total_copies <= 0) {
        b->total_copies = 1;
    }
    int borrowed = 0;
    const ActiveLoan *worst = NULL;
    for (int i = 0; i < g_loan_count; i++) {
        if (g_loans[i].book_id == b->id) {
            borrowed++;
            if (worst == NULL || g_loans[i].days_borrowed > worst->days_borrowed) {
                worst = &g_loans[i];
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

static void sync_all_books_from_loans(AVLNode *root) {
    if (root == NULL) {
        return;
    }
    sync_all_books_from_loans(root->left);
    sync_book_summary_from_loans(&(root->data));
    sync_all_books_from_loans(root->right);
}

static void migrate_legacy_loans_from_avl(AVLNode *root) {
    if (root == NULL) {
        return;
    }
    migrate_legacy_loans_from_avl(root->left);
    Book *b = &(root->data);
    if (!b->is_on_shelf && b->borrowed_by_id >= 0 && g_loan_count < MAX_LOANS) {
        if (loans_find_index(g_loans, g_loan_count, b->id, b->borrowed_by_id) == -1) {
            g_loans[g_loan_count].book_id = b->id;
            g_loans[g_loan_count].member_id = b->borrowed_by_id;
            g_loans[g_loan_count].days_borrowed = b->days_borrowed >= 0 ? b->days_borrowed : 0;
            g_loans[g_loan_count].extended = b->extended ? 1 : 0;
            g_loan_count++;
        }
    }
    migrate_legacy_loans_from_avl(root->right);
}

static int category_equals_nocase(const char *a, const char *b) {
    unsigned char ka[MAX_CATEGORY * 2];
    unsigned char kb[MAX_CATEGORY * 2];
    size_t la = trie_normalize_key(a, ka, sizeof(ka));
    size_t lb = trie_normalize_key(b, kb, sizeof(kb));
    if (la != lb) {
        return 0;
    }
    return (la == 0 || memcmp(ka, kb, la) == 0);
}

static void trim_copy_str(const char *src, char *dst, size_t dst_size) {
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

static void populate_category_combos(const char *select_add_cat, int keep_filter_selection) {
    char prev_filter[MAX_CATEGORY] = "";
    if (keep_filter_selection && hComboFilterCat != NULL && IsWindow(hComboFilterCat)) {
        int fsel = (int)SendMessageA(hComboFilterCat, CB_GETCURSEL, 0, 0);
        if (fsel > 0) {
            SendMessageA(hComboFilterCat, CB_GETLBTEXT, (WPARAM)fsel, (LPARAM)prev_filter);
        }
    }

    char prev_add[MAX_CATEGORY] = "";
    if (select_add_cat != NULL && select_add_cat[0] != '\0') {
        strncpy(prev_add, select_add_cat, MAX_CATEGORY - 1);
        prev_add[MAX_CATEGORY - 1] = '\0';
    } else if (hComboAddCat != NULL && IsWindow(hComboAddCat)) {
        int asel = (int)SendMessageA(hComboAddCat, CB_GETCURSEL, 0, 0);
        if (asel >= 0) {
            SendMessageA(hComboAddCat, CB_GETLBTEXT, (WPARAM)asel, (LPARAM)prev_add);
        }
    }

    if (hComboFilterCat != NULL && IsWindow(hComboFilterCat)) {
        SendMessageA(hComboFilterCat, CB_RESETCONTENT, 0, 0);
        SendMessageA(hComboFilterCat, CB_ADDSTRING, 0, (LPARAM)"Tum Kategoriler");
        int new_fsel = 0;
        for (int i = 0; i < g_category_count; i++) {
            SendMessageA(hComboFilterCat, CB_ADDSTRING, 0, (LPARAM)g_categories[i]);
            if (prev_filter[0] != '\0' && category_equals_nocase(g_categories[i], prev_filter)) {
                new_fsel = i + 1;
            }
        }
        SendMessageA(hComboFilterCat, CB_SETCURSEL, (WPARAM)new_fsel, 0);
        InvalidateRect(hComboFilterCat, NULL, FALSE);
    }

    if (hComboAddCat != NULL && IsWindow(hComboAddCat)) {
        SendMessageA(hComboAddCat, CB_RESETCONTENT, 0, 0);
        int new_asel = 0;
        for (int i = 0; i < g_category_count; i++) {
            SendMessageA(hComboAddCat, CB_ADDSTRING, 0, (LPARAM)g_categories[i]);
            if (prev_add[0] != '\0' && category_equals_nocase(g_categories[i], prev_add)) {
                new_asel = i;
            }
        }
        if (g_category_count > 0) {
            SendMessageA(hComboAddCat, CB_SETCURSEL, (WPARAM)new_asel, 0);
        }
        InvalidateRect(hComboAddCat, NULL, FALSE);
    }
}

static void count_member_books(AVLNode *root, int member_id, int *borrowed, int *overdue) {
    (void)root;
    for (int i = 0; i < g_loan_count; i++) {
        if (g_loans[i].member_id == member_id) {
            (*borrowed)++;
            if (loan_overdue_days(&g_loans[i]) > 0) {
                (*overdue)++;
            }
        }
    }
}

static void count_member_fine(AVLNode *root, int member_id, int *total_fine) {
    (void)root;
    for (int i = 0; i < g_loan_count; i++) {
        if (g_loans[i].member_id == member_id) {
            *total_fine += loan_fine_tl(&g_loans[i]);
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

static int count_member_history(int member_id) {
    int total = 0;
    for (int i = 0; i < g_history_count; i++) {
        if (g_history[i].member_id == member_id) {
            total++;
        }
    }
    return total;
}

static void sync_history_username_gui(int member_id, const char *new_name) {
    int changed = 0;
    for (int i = 0; i < g_history_count; i++) {
        if (g_history[i].member_id == member_id) {
            strncpy(g_history[i].username, new_name, MAX_USERNAME - 1);
            g_history[i].username[MAX_USERNAME - 1] = '\0';
            changed = 1;
        }
    }
    if (changed) {
        csv_save_history(HISTORY_FILE, g_history, g_history_count);
    }
}

static void record_return_history_gui(const Book *b, const ActiveLoan *loan) {
    if (b == NULL || loan == NULL || g_history_count >= MAX_HISTORY) {
        return;
    }
    ReadHistory *h = &g_history[g_history_count];
    h->member_id = loan->member_id;
    const char *uname = find_member_name(loan->member_id);
    if (strcmp(uname, "?") == 0) {
        uname = g_active_member.username;
    }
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
    g_history_count++;
    csv_save_history(HISTORY_FILE, g_history, g_history_count);
}

static void advance_snprintf_off(int *off, int w, size_t buf_size) {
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

static int init_snprintf_off(int w, size_t buf_size) {
    if (w < 0) {
        return 0;
    }
    if ((size_t)w >= buf_size) {
        return (int)buf_size;
    }
    return w;
}

static void append_member_borrowed_books(AVLNode *root, int member_id, char *out, size_t out_size, int *off, int *shown) {
    if (*off < 0 || (size_t)(*off) >= out_size) {
        return;
    }
    for (int i = 0; i < g_loan_count && *off >= 0 && (size_t)(*off) < out_size; i++) {
        if (g_loans[i].member_id != member_id) {
            continue;
        }
        Book *b = avl_search(root, g_loans[i].book_id);
        const char *title = (b != NULL) ? b->title : "Bilinmeyen Kitap";
        int late = loan_overdue_days(&g_loans[i]);
        int limit = loan_due_limit(&g_loans[i]);
        int w;
        if (late > 0) {
            w = snprintf(out + *off, out_size - (size_t)(*off),
                         "  - [ID:%d] %s\r\n    (%d/%d gun | %d gun GECIKTI - Ceza: %d TL)\r\n",
                         g_loans[i].book_id, title, g_loans[i].days_borrowed, limit, late, loan_fine_tl(&g_loans[i]));
        } else {
            w = snprintf(out + *off, out_size - (size_t)(*off),
                         "  - [ID:%d] %s (%d/%d gun%s | Normal)\r\n",
                         g_loans[i].book_id, title, g_loans[i].days_borrowed, limit,
                         g_loans[i].extended ? " +3" : "");
        }
        advance_snprintf_off(off, w, out_size);
        (*shown)++;
    }
}

static void compute_library_stats(int *total, int *on_shelf, int *borrowed, int *overdue) {
    *total = 0;
    *on_shelf = 0;
    *borrowed = 0;
    *overdue = 0;
    int n = avl_count(g_avl_root);
    if (n <= 0) {
        return;
    }
    Book **arr = (Book **)malloc(sizeof(Book *) * (size_t)n);
    if (arr == NULL) {
        return;
    }
    int idx = 0;
    avl_to_array(g_avl_root, arr, &idx);
    *total = idx;
    if (member_is_staff(&g_active_member)) {
        for (int i = 0; i < idx; i++) {
            *on_shelf += book_available_copies(arr[i], g_loans, g_loan_count);
        }
        *borrowed = g_loan_count;
        for (int i = 0; i < g_loan_count; i++) {
            if (loan_overdue_days(&g_loans[i]) > 0) {
                (*overdue)++;
            }
        }
    } else {
        for (int i = 0; i < idx; i++) {
            if (book_available_copies(arr[i], g_loans, g_loan_count) > 0) {
                (*on_shelf)++;
            }
        }
        count_member_books(g_avl_root, g_active_member.id, borrowed, overdue);
    }
    free(arr);
}

static void format_book_status(const Book *b, char *buf, size_t size) {
    int borrowed_cnt = loans_count_for_book(g_loans, g_loan_count, b->id);
    int avail_cnt = book_available_copies(b, g_loans, g_loan_count);
    int my_idx = loans_find_index(g_loans, g_loan_count, b->id, g_active_member.id);

    if (member_is_staff(&g_active_member)) {
        if (borrowed_cnt == 0) {
            snprintf(buf, size, "Mevcut (Tumu Rafta)");
            return;
        }
        if (borrowed_cnt == 1) {
            for (int i = 0; i < g_loan_count; i++) {
                if (g_loans[i].book_id == b->id) {
                    const ActiveLoan *l = &g_loans[i];
                    const char *uname = find_member_name(l->member_id);
                    int late = loan_overdue_days(l);
                    if (l->member_id == g_active_member.id) {
                        if (late > 0) {
                            snprintf(buf, size, "Sizde (#%d %s | -%d TL)", l->member_id, uname, loan_fine_tl(l));
                        } else {
                            snprintf(buf, size, "Sizde (#%d %s | %d/%dg%s)",
                                     l->member_id, uname, l->days_borrowed, loan_due_limit(l),
                                     l->extended ? "+3" : "");
                        }
                    } else {
                        if (late > 0) {
                            snprintf(buf, size, "#%d %s (Gecikti: %d TL)", l->member_id, uname, loan_fine_tl(l));
                        } else {
                            snprintf(buf, size, "#%d %s (%d/%dg%s)",
                                     l->member_id, uname, l->days_borrowed, loan_due_limit(l),
                                     l->extended ? "+3" : "");
                        }
                    }
                    return;
                }
            }
        }
        int off = 0;
        int any_overdue = 0;
        int listed = 0;
        buf[0] = '\0';
        for (int i = 0; i < g_loan_count; i++) {
            if (g_loans[i].book_id != b->id) {
                continue;
            }
            if (loan_overdue_days(&g_loans[i]) > 0) {
                any_overdue = 1;
            }
            if (off >= 0 && (size_t)off + 16 < size) {
                const char *uname = find_member_name(g_loans[i].member_id);
                int w = snprintf(buf + off, size - (size_t)off, "%s#%d %s",
                                 listed > 0 ? ", " : "", g_loans[i].member_id, uname);
                advance_snprintf_off(&off, w, size);
                listed++;
            }
        }
        if (any_overdue && off >= 0 && (size_t)off + 12 < size) {
            snprintf(buf + off, size - (size_t)off, " [Gecikme!]");
        }
        return;
    }

    if (my_idx != -1) {
        const ActiveLoan *ml = &g_loans[my_idx];
        int late = loan_overdue_days(ml);
        if (late > 0) {
            snprintf(buf, size, "Sizde (%d gun gecikti - %d TL)", late, loan_fine_tl(ml));
        } else {
            snprintf(buf, size, "Sizde (%d/%d gun%s)",
                     ml->days_borrowed, loan_due_limit(ml), ml->extended ? " +3" : "");
        }
    } else if (avail_cnt > 0) {
        snprintf(buf, size, "Odunc Alinabilir");
    } else {
        snprintf(buf, size, "Oduncte / Siraya Gir");
    }
}

static void format_book_rating(int book_id, char *buf, size_t size) {
    int votes = 0;
    double avg = book_rating_average(g_history, g_history_count, book_id, &votes);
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

static void configure_book_list_columns(int staff_mode) {
    if (hListBooks == NULL || !IsWindow(hListBooks)) {
        return;
    }
    g_list_staff_mode = staff_mode ? 1 : 0;
    SendMessageA(hListBooks, WM_SETREDRAW, FALSE, 0);
    ListView_DeleteAllItems(hListBooks);
    while (SendMessageA(hListBooks, LVM_DELETECOLUMN, 0, 0)) {
    }

    LVCOLUMNA col;
    memset(&col, 0, sizeof(col));
    col.mask = LVCF_TEXT | LVCF_WIDTH | LVCF_SUBITEM;

    if (g_list_staff_mode) {
        col.pszText = "ID"; col.cx = 42; col.iSubItem = 0;
        SendMessageA(hListBooks, LVM_INSERTCOLUMNA, 0, (LPARAM)&col);
        col.pszText = "Kitap Adi"; col.cx = 214; col.iSubItem = 1;
        SendMessageA(hListBooks, LVM_INSERTCOLUMNA, 1, (LPARAM)&col);
        col.pszText = "Yazar"; col.cx = 148; col.iSubItem = 2;
        SendMessageA(hListBooks, LVM_INSERTCOLUMNA, 2, (LPARAM)&col);
        col.pszText = "Kategori"; col.cx = 84; col.iSubItem = 3;
        SendMessageA(hListBooks, LVM_INSERTCOLUMNA, 3, (LPARAM)&col);
        col.pszText = "Yil"; col.cx = 48; col.iSubItem = 4;
        SendMessageA(hListBooks, LVM_INSERTCOLUMNA, 4, (LPARAM)&col);
        col.pszText = "Puan"; col.cx = 74; col.iSubItem = 5;
        SendMessageA(hListBooks, LVM_INSERTCOLUMNA, 5, (LPARAM)&col);
        col.pszText = "Stok (Top/Odn/Bos)"; col.cx = 122; col.iSubItem = 6;
        SendMessageA(hListBooks, LVM_INSERTCOLUMNA, 6, (LPARAM)&col);
        col.pszText = "Durum ve Odunc Alan"; col.cx = 256; col.iSubItem = 7;
        SendMessageA(hListBooks, LVM_INSERTCOLUMNA, 7, (LPARAM)&col);
    } else {
        col.pszText = "ID"; col.cx = 48; col.iSubItem = 0;
        SendMessageA(hListBooks, LVM_INSERTCOLUMNA, 0, (LPARAM)&col);
        col.pszText = "Kitap Adi"; col.cx = 246; col.iSubItem = 1;
        SendMessageA(hListBooks, LVM_INSERTCOLUMNA, 1, (LPARAM)&col);
        col.pszText = "Yazar"; col.cx = 174; col.iSubItem = 2;
        SendMessageA(hListBooks, LVM_INSERTCOLUMNA, 2, (LPARAM)&col);
        col.pszText = "Kategori"; col.cx = 94; col.iSubItem = 3;
        SendMessageA(hListBooks, LVM_INSERTCOLUMNA, 3, (LPARAM)&col);
        col.pszText = "Yil"; col.cx = 54; col.iSubItem = 4;
        SendMessageA(hListBooks, LVM_INSERTCOLUMNA, 4, (LPARAM)&col);
        col.pszText = "Puan"; col.cx = 86; col.iSubItem = 5;
        SendMessageA(hListBooks, LVM_INSERTCOLUMNA, 5, (LPARAM)&col);
        col.pszText = "Durum"; col.cx = 286; col.iSubItem = 6;
        SendMessageA(hListBooks, LVM_INSERTCOLUMNA, 6, (LPARAM)&col);
    }

    g_hwnd_list_hdr = ListView_GetHeader(hListBooks);
    resize_main_list_columns();
    SendMessageA(hListBooks, WM_SETREDRAW, TRUE, 0);
    InvalidateRect(hListBooks, NULL, TRUE);
    if (g_hwnd_list_hdr != NULL) {
        InvalidateRect(g_hwnd_list_hdr, NULL, TRUE);
    }
}

static void populate_listview_from_array(Book **arr, int count) {
    SendMessageA(hListBooks, WM_SETREDRAW, FALSE, 0);
    ListView_DeleteAllItems(hListBooks);
    for (int i = 0; i < count; i++) {
        Book *b = arr[i];
        char id_str[16];
        char year_str[16];
        char rating_str[40];
        char stock_str[44];
        char status_str[144];

        snprintf(id_str, sizeof(id_str), "%d", b->id);
        snprintf(year_str, sizeof(year_str), "%d", b->year);
        format_book_rating(b->id, rating_str, sizeof(rating_str));
        format_book_status(b, status_str, sizeof(status_str));

        LVITEMA item;
        memset(&item, 0, sizeof(item));
        item.mask = LVIF_TEXT | LVIF_PARAM;
        item.iItem = i;
        item.iSubItem = 0;
        item.pszText = id_str;
        item.lParam = (LPARAM)(INT_PTR)b->id;

        int row = (int)SendMessageA(hListBooks, LVM_INSERTITEMA, 0, (LPARAM)&item);
        ListView_SetItemText(hListBooks, row, 1, b->title);
        ListView_SetItemText(hListBooks, row, 2, b->author);
        ListView_SetItemText(hListBooks, row, 3, b->category);
        ListView_SetItemText(hListBooks, row, 4, year_str);
        ListView_SetItemText(hListBooks, row, 5, rating_str);
        if (g_list_staff_mode) {
            int total_c = book_total_copies(b);
            int borrowed_c = loans_count_for_book(g_loans, g_loan_count, b->id);
            int avail_c = book_available_copies(b, g_loans, g_loan_count);
            snprintf(stock_str, sizeof(stock_str), "%d / %d / %d", total_c, borrowed_c, avail_c);
            ListView_SetItemText(hListBooks, row, 6, stock_str);
            ListView_SetItemText(hListBooks, row, 7, status_str);
        } else {
            ListView_SetItemText(hListBooks, row, 6, status_str);
        }
    }
    SendMessageA(hListBooks, WM_SETREDRAW, TRUE, 0);
    InvalidateRect(hListBooks, NULL, TRUE);
}

static int compare_book_ptr(const void *pa, const void *pb) {
    const Book *a = *(const Book *const *)pa;
    const Book *b = *(const Book *const *)pb;
    if (g_cmp_col == 0) {
        return (a->id > b->id) - (a->id < b->id);
    } else if (g_cmp_col == 2) {
        return str_casecmp_ascii(a->author, b->author);
    } else if (g_cmp_col == 3) {
        return str_casecmp_ascii(a->category, b->category);
    } else if (g_cmp_col == 5) {
        int va = 0;
        int vb = 0;
        double avga = book_rating_average(g_history, g_history_count, a->id, &va);
        double avgb = book_rating_average(g_history, g_history_count, b->id, &vb);
        if (va == 0 && vb == 0) {
            return (a->id > b->id) - (a->id < b->id);
        }
        if (va == 0) {
            return 1;
        }
        if (vb == 0) {
            return -1;
        }
        double diff = avga - avgb;
        int cmp = (diff < -1e-6) ? -1 : ((diff > 1e-6) ? 1 : 0);
        if (cmp == 0) {
            cmp = (va > vb) - (va < vb);
        }
        if (cmp != 0) {
            return g_cmp_asc ? cmp : -cmp;
        }
        return (a->id > b->id) - (a->id < b->id);
    } else if (g_cmp_col == 6 && g_list_staff_mode) {
        int av_a = book_available_copies(a, g_loans, g_loan_count);
        int av_b = book_available_copies(b, g_loans, g_loan_count);
        if (av_a != av_b) {
            return (av_a > av_b) - (av_a < av_b);
        }
        int tot_a = book_total_copies(a);
        int tot_b = book_total_copies(b);
        if (tot_a != tot_b) {
            return (tot_a > tot_b) - (tot_a < tot_b);
        }
        return (a->id > b->id) - (a->id < b->id);
    }
    return 0;
}

static void reverse_book_array(Book **arr, int count) {
    for (int i = 0; i < count / 2; i++) {
        Book *tmp = arr[i];
        arr[i] = arr[count - 1 - i];
        arr[count - 1 - i] = tmp;
    }
}

static void sort_book_array_by_col(Book **arr, int count, int col, int asc) {
    if (count <= 1) {
        return;
    }
    int status_col = g_list_staff_mode ? 7 : 6;
    if (col == 1) {
        merge_sort_by_title(arr, 0, count - 1);
        if (!asc) {
            reverse_book_array(arr, count);
        }
    } else if (col == 4) {
        merge_sort_by_year(arr, 0, count - 1);
        if (!asc) {
            reverse_book_array(arr, count);
        }
    } else if (col == 5) {
        g_cmp_col = 5;
        g_cmp_asc = asc;
        qsort(arr, (size_t)count, sizeof(Book *), compare_book_ptr);
    } else if (col == status_col) {
        quick_sort_by_overdue(arr, 0, count - 1);
        if (asc) {
            reverse_book_array(arr, count);
        }
    } else {
        g_cmp_col = col;
        g_cmp_asc = 1;
        qsort(arr, (size_t)count, sizeof(Book *), compare_book_ptr);
        if (!asc) {
            reverse_book_array(arr, count);
        }
    }
}

static void sort_displayed_books_by_col(int col) {
    int max_cols = g_list_staff_mode ? 8 : 7;
    int status_col = g_list_staff_mode ? 7 : 6;
    if (col < 0 || col >= max_cols) {
        return;
    }
    if (g_sort_col == col) {
        g_sort_asc = !g_sort_asc;
    } else {
        g_sort_col = col;
        g_sort_asc = (col == 5 || col == status_col || (g_list_staff_mode && col == 6)) ? 0 : 1;
    }

    int count = ListView_GetItemCount(hListBooks);
    if (count > 1) {
        Book **arr = (Book **)malloc(sizeof(Book *) * (size_t)count);
        if (arr != NULL) {
            int valid = 0;
            for (int i = 0; i < count; i++) {
                LVITEMA item;
                memset(&item, 0, sizeof(item));
                item.mask = LVIF_PARAM;
                item.iItem = i;
                if (SendMessageA(hListBooks, LVM_GETITEMA, 0, (LPARAM)&item)) {
                    int book_id = (int)(INT_PTR)item.lParam;
                    Book *bk = avl_search(g_avl_root, book_id);
                    if (bk != NULL) {
                        arr[valid++] = bk;
                    }
                }
            }
            sort_book_array_by_col(arr, valid, g_sort_col, g_sort_asc);
            populate_listview_from_array(arr, valid);
            free(arr);
        }
    }

    if (col == 0) {
        SendMessageA(hComboSort, CB_SETCURSEL, 0, 0);
    } else if (col == 1) {
        SendMessageA(hComboSort, CB_SETCURSEL, 1, 0);
    } else if (col == status_col) {
        SendMessageA(hComboSort, CB_SETCURSEL, 2, 0);
    } else if (col == 4) {
        SendMessageA(hComboSort, CB_SETCURSEL, 3, 0);
    } else if (col == 5) {
        SendMessageA(hComboSort, CB_SETCURSEL, 4, 0);
    }

    if (g_hwnd_list_hdr != NULL) {
        InvalidateRect(g_hwnd_list_hdr, NULL, TRUE);
    }

    const char *staff_names[8] = {"ID", "Kitap Adi", "Yazar", "Kategori", "Yayin Yili", "Puan", "Stok", "Durum/Odunc"};
    const char *member_names[7] = {"ID", "Kitap Adi", "Yazar", "Kategori", "Yayin Yili", "Puan", "Durum"};
    char msg[160];
    snprintf(msg, sizeof(msg), "Tablo '%s' sutununa gore %s siralandi.",
             g_list_staff_mode ? staff_names[col] : member_names[col],
             g_sort_asc ? "artan" : "azalan");
    set_status_ex(msg, STATUS_INFO);
}

static int avl_max_book_id_gui(AVLNode *root) {
    if (root == NULL) {
        return 0;
    }
    AVLNode *curr = root;
    while (curr->right != NULL) {
        curr = curr->right;
    }
    return curr->data.id;
}

static void index_avl_into_tries_gui(AVLNode *root, TrieNode *title_trie, TrieNode *author_trie) {
    if (root == NULL) {
        return;
    }
    index_avl_into_tries_gui(root->left, title_trie, author_trie);
    trie_insert_text(title_trie, root->data.title, root->data.id);
    trie_insert_text(author_trie, root->data.author, root->data.id);
    index_avl_into_tries_gui(root->right, title_trie, author_trie);
}

static void refresh_book_list_internal(int update_status) {
    char raw_query[MAX_TITLE] = "";
    char query[MAX_TITLE] = "";
    if (hEditTrie != NULL && IsWindow(hEditTrie)) {
        GetWindowTextA(hEditTrie, raw_query, sizeof(raw_query));
        trim_copy_str(raw_query, query, sizeof(query));
    }

    char filter_cat[MAX_CATEGORY] = "";
    int has_cat_filter = 0;
    if (hComboFilterCat != NULL && IsWindow(hComboFilterCat)) {
        int fsel = (int)SendMessageA(hComboFilterCat, CB_GETCURSEL, 0, 0);
        if (fsel > 0) {
            SendMessageA(hComboFilterCat, CB_GETLBTEXT, (WPARAM)fsel, (LPARAM)filter_cat);
            if (filter_cat[0] != '\0') {
                has_cat_filter = 1;
            }
        }
    }

    int n = avl_count(g_avl_root);
    if (n <= 0) {
        ListView_DeleteAllItems(hListBooks);
        refresh_kpi_area();
        return;
    }

    int has_query = (query[0] != '\0');
    if (!has_query && !has_cat_filter) {
        Book **arr = (Book **)malloc(sizeof(Book *) * (size_t)n);
        if (arr == NULL) {
            return;
        }
        int idx = 0;
        avl_to_array(g_avl_root, arr, &idx);

        sort_book_array_by_col(arr, idx, g_sort_col, g_sort_asc);
        populate_listview_from_array(arr, idx);
        free(arr);
        if (g_hwnd_list_hdr != NULL) {
            InvalidateRect(g_hwnd_list_hdr, NULL, TRUE);
        }
        refresh_kpi_area();
        if (update_status) {
            set_status("Tum kitaplar listelendi.");
        }
        return;
    }

    Book **matches = (Book **)malloc(sizeof(Book *) * (size_t)n);
    if (matches == NULL) {
        return;
    }

    int found = 0;
    if (has_query) {
        int max_id = avl_max_book_id_gui(g_avl_root);
        int seen_size = (max_id >= 0) ? (max_id + 1) : 1;
        int *ids = (int *)malloc(sizeof(int) * (size_t)n);
        unsigned char *seen = (unsigned char *)calloc((size_t)seen_size, sizeof(unsigned char));
        if (ids == NULL || seen == NULL) {
            free(ids);
            free(seen);
            free(matches);
            return;
        }

        int trie_cnt = trie_collect_prefix_ids_unique(g_trie_root, query, ids, n, seen, seen_size);
        if (trie_cnt < n) {
            trie_cnt += trie_collect_prefix_ids_unique(g_author_trie, query, ids + trie_cnt, n - trie_cnt, seen, seen_size);
        }

        if (trie_cnt > 0) {
            for (int i = 0; i < trie_cnt && found < n; i++) {
                Book *b = avl_search(g_avl_root, ids[i]);
                if (b != NULL &&
                    (!has_cat_filter || category_equals_nocase(b->category, filter_cat))) {
                    matches[found++] = b;
                }
            }
        } else {
            Book **all_books = (Book **)malloc(sizeof(Book *) * (size_t)n);
            if (all_books != NULL) {
                int all_cnt = 0;
                avl_to_array(g_avl_root, all_books, &all_cnt);
                for (int i = 0; i < all_cnt && found < n; i++) {
                    Book *b = all_books[i];
                    if ((!has_cat_filter || category_equals_nocase(b->category, filter_cat)) &&
                        (trie_normalized_contains(b->title, query) ||
                         trie_normalized_contains(b->author, query))) {
                        matches[found++] = b;
                    }
                }
                free(all_books);
            }
        }
        free(ids);
        free(seen);
    } else {
        Book **all_books = (Book **)malloc(sizeof(Book *) * (size_t)n);
        if (all_books != NULL) {
            int all_cnt = 0;
            avl_to_array(g_avl_root, all_books, &all_cnt);
            for (int i = 0; i < all_cnt && found < n; i++) {
                Book *b = all_books[i];
                if (category_equals_nocase(b->category, filter_cat)) {
                    matches[found++] = b;
                }
            }
            free(all_books);
        }
    }

    sort_book_array_by_col(matches, found, g_sort_col, g_sort_asc);
    populate_listview_from_array(matches, found);
    free(matches);

    if (g_hwnd_list_hdr != NULL) {
        InvalidateRect(g_hwnd_list_hdr, NULL, TRUE);
    }
    refresh_kpi_area();

    if (update_status) {
        char msg[288];
        if (has_query && has_cat_filter) {
            if (found == 0) {
                snprintf(msg, sizeof(msg), "Filtre [%s] + Arama '%s': Eslesen kitap bulunamadi.", filter_cat, query);
                set_status_ex(msg, STATUS_WARN);
            } else {
                snprintf(msg, sizeof(msg), "Filtre [%s] + Arama '%s': %d sonuc bulundu.", filter_cat, query, found);
                set_status_ex(msg, STATUS_OK);
            }
        } else if (has_cat_filter) {
            if (found == 0) {
                snprintf(msg, sizeof(msg), "Kategori Filtresi [%s]: Bu kategoride kayitli kitap bulunamadi.", filter_cat);
                set_status_ex(msg, STATUS_WARN);
            } else {
                snprintf(msg, sizeof(msg), "Kategori Filtresi [%s]: %d kitap listelendi.", filter_cat, found);
                set_status_ex(msg, STATUS_OK);
            }
        } else {
            if (found == 0) {
                snprintf(msg, sizeof(msg), "Ana Arama (Trie + Yazar): '%s' ile eslesen kitap veya yazar bulunamadi.", query);
                set_status_ex(msg, STATUS_WARN);
            } else {
                snprintf(msg, sizeof(msg), "Ana Arama (Trie + Yazar): '%s' icin %d sonuc bulundu.", query, found);
                set_status_ex(msg, STATUS_OK);
            }
        }
    }
}

static void refresh_book_list(void) {
    refresh_book_list_internal(0);
}

static void handle_trie_live_search(void) {
    refresh_book_list_internal(1);
}

static Book *get_selected_book(void) {
    int sel = ListView_GetNextItem(hListBooks, -1, LVNI_SELECTED);
    if (sel == -1) {
        return NULL;
    }
    LVITEMA item;
    memset(&item, 0, sizeof(item));
    item.mask = LVIF_PARAM;
    item.iItem = sel;
    if (SendMessageA(hListBooks, LVM_GETITEMA, 0, (LPARAM)&item)) {
        int book_id = (int)(INT_PTR)item.lParam;
        return avl_search(g_avl_root, book_id);
    }
    return NULL;
}

static void reset_password_visibility(void) {
    g_login_pass_visible = 0;
    g_reg_pass_visible = 0;
    if (hEditPass != NULL) {
        SendMessageA(hEditPass, EM_SETPASSWORDCHAR, g_pass_char, 0);
        InvalidateRect(hEditPass, NULL, TRUE);
    }
    if (hBtnLoginShowPass != NULL) {
        SetWindowTextA(hBtnLoginShowPass, "Goster");
    }
    if (hEditRegPass != NULL) {
        SendMessageA(hEditRegPass, EM_SETPASSWORDCHAR, g_pass_char, 0);
        InvalidateRect(hEditRegPass, NULL, TRUE);
    }
    if (hEditRegPass2 != NULL) {
        SendMessageA(hEditRegPass2, EM_SETPASSWORDCHAR, g_pass_char, 0);
        InvalidateRect(hEditRegPass2, NULL, TRUE);
    }
    if (hBtnRegShowPass != NULL) {
        SetWindowTextA(hBtnRegShowPass, "Goster");
    }
}

static void switch_view(int view) {
    g_current_view = view;
    int show_login = (view == VIEW_LOGIN) ? SW_SHOW : SW_HIDE;
    int show_reg = (view == VIEW_REGISTER) ? SW_SHOW : SW_HIDE;
    int show_dash = (view == VIEW_DASHBOARD) ? SW_SHOW : SW_HIDE;
    int show_admin = (view == VIEW_DASHBOARD && member_is_staff(&g_active_member)) ? SW_SHOW : SW_HIDE;
    int show_auth_theme = (view == VIEW_LOGIN || view == VIEW_REGISTER) ? SW_SHOW : SW_HIDE;

    for (int i = 0; i < g_login_ctrl_count; i++) {
        ShowWindow(g_login_controls[i], show_login);
    }
    for (int i = 0; i < g_register_ctrl_count; i++) {
        ShowWindow(g_register_controls[i], show_reg);
    }
    for (int i = 0; i < g_dash_ctrl_count; i++) {
        ShowWindow(g_dash_controls[i], show_dash);
    }
    for (int i = 0; i < g_admin_ctrl_count; i++) {
        ShowWindow(g_admin_controls[i], show_admin);
    }
    ShowWindow(hBtnLoginTheme, show_auth_theme);

    if (view == VIEW_DASHBOARD) {
        g_sort_col = 0;
        g_sort_asc = 1;
        configure_book_list_columns(member_is_staff(&g_active_member));
        populate_category_combos(NULL, 0);
        SetWindowTextA(hEditTrie, "");
        SendMessageA(hComboSort, CB_SETCURSEL, 0, 0);
        refresh_book_list();
        set_status_ex("Hazir. Tablodan bir kitap secerek odunc alma, iade veya oneri islemi yapabilirsiniz.", STATUS_INFO);
    } else if (view == VIEW_LOGIN) {
        SetFocus(hEditUser);
        SendMessageA(hEditUser, EM_SETSEL, 0, -1);
    } else if (view == VIEW_REGISTER) {
        g_reg_msg[0] = '\0';
        SetFocus(hEditRegUser);
    }
    if (g_hwnd_main != NULL && IsWindow(g_hwnd_main)) {
        RECT crc;
        GetClientRect(g_hwnd_main, &crc);
        layout_main_window(g_hwnd_main, crc.right, crc.bottom);
    }
    refresh_window_tree(g_hwnd_main);
}

static int is_auth_edit(HWND h) {
    return h == hEditUser || h == hEditPass ||
           h == hEditRegUser || h == hEditRegPass || h == hEditRegPass2;
}

static int handle_global_key(const MSG *msg) {
    if (msg->message == WM_KEYDOWN && msg->wParam == VK_ESCAPE) {
        HWND top = GetActiveWindow();
        if (top != NULL && top != g_hwnd_main) {
            if (top == g_hwnd_graph || top == g_hwnd_users ||
                top == g_hwnd_profile || top == g_hwnd_history ||
                top == g_hwnd_cat_dlg || top == g_hwnd_ret_dlg || is_popup_window(top)) {
                PostMessageA(top, WM_CLOSE, 0, 0);
                return 1;
            }
        }
    }
    if (msg->message == WM_KEYDOWN && msg->wParam == VK_RETURN &&
        g_hwnd_cat_dlg != NULL && IsWindow(g_hwnd_cat_dlg) &&
        (msg->hwnd == g_hwnd_cat_dlg || IsChild(g_hwnd_cat_dlg, msg->hwnd))) {
        PostMessageA(g_hwnd_cat_dlg, WM_COMMAND, MAKEWPARAM(IDC_BTN_CAT_OK, BN_CLICKED), 0);
        return 1;
    }

    if (g_current_view != VIEW_LOGIN && g_current_view != VIEW_REGISTER) {
        return 0;
    }
    if (msg->message != WM_KEYDOWN) {
        return 0;
    }
    if (msg->hwnd != g_hwnd_main && !IsChild(g_hwnd_main, msg->hwnd)) {
        return 0;
    }

    if (msg->wParam == VK_TAB) {
        HWND tab_list[6];
        int count = 0;
        if (g_current_view == VIEW_LOGIN) {
            tab_list[count++] = hEditUser;
            tab_list[count++] = hEditPass;
            tab_list[count++] = hBtnLogin;
            tab_list[count++] = hBtnReg;
            tab_list[count++] = hBtnLoginTheme;
        } else {
            tab_list[count++] = hEditRegUser;
            tab_list[count++] = hEditRegPass;
            tab_list[count++] = hEditRegPass2;
            tab_list[count++] = hBtnRegSubmit;
            tab_list[count++] = hBtnRegBack;
            tab_list[count++] = hBtnLoginTheme;
        }

        HWND cur = GetFocus();
        int idx = -1;
        for (int i = 0; i < count; i++) {
            if (tab_list[i] == cur) {
                idx = i;
                break;
            }
        }
        int step = (GetKeyState(VK_SHIFT) & 0x8000) ? -1 : 1;
        int next_idx = (idx == -1) ? (step > 0 ? 0 : count - 1) : ((idx + step + count) % count);
        HWND next = tab_list[next_idx];
        SetFocus(next);
        if (is_auth_edit(next)) {
            SendMessageA(next, EM_SETSEL, 0, -1);
        }
        return 1;
    }

    if (msg->wParam == VK_RETURN) {
        if ((msg->lParam & 0x40000000) != 0) {
            return 1;
        }
        HWND cur = GetFocus();
        if (g_current_view == VIEW_LOGIN) {
            if (cur == hBtnReg) {
                PostMessageA(g_hwnd_main, WM_COMMAND, MAKEWPARAM(IDC_BTN_REGISTER, BN_CLICKED), (LPARAM)hBtnReg);
            } else if (cur == hBtnLoginTheme) {
                PostMessageA(g_hwnd_main, WM_COMMAND, MAKEWPARAM(IDC_BTN_LOGIN_THEME, BN_CLICKED), (LPARAM)hBtnLoginTheme);
            } else if (cur == hBtnLoginShowPass) {
                PostMessageA(g_hwnd_main, WM_COMMAND, MAKEWPARAM(IDC_BTN_LOGIN_SHOW_PASS, BN_CLICKED), (LPARAM)hBtnLoginShowPass);
            } else {
                PostMessageA(g_hwnd_main, WM_COMMAND, MAKEWPARAM(IDC_BTN_LOGIN, BN_CLICKED), (LPARAM)hBtnLogin);
            }
        } else {
            if (cur == hBtnRegBack) {
                PostMessageA(g_hwnd_main, WM_COMMAND, MAKEWPARAM(IDC_BTN_REG_BACK, BN_CLICKED), (LPARAM)hBtnRegBack);
            } else if (cur == hBtnLoginTheme) {
                PostMessageA(g_hwnd_main, WM_COMMAND, MAKEWPARAM(IDC_BTN_LOGIN_THEME, BN_CLICKED), (LPARAM)hBtnLoginTheme);
            } else if (cur == hBtnRegShowPass) {
                PostMessageA(g_hwnd_main, WM_COMMAND, MAKEWPARAM(IDC_BTN_REG_SHOW_PASS, BN_CLICKED), (LPARAM)hBtnRegShowPass);
            } else {
                PostMessageA(g_hwnd_main, WM_COMMAND, MAKEWPARAM(IDC_BTN_REG_SUBMIT, BN_CLICKED), (LPARAM)hBtnRegSubmit);
            }
        }
        return 1;
    }

    return 0;
}

static LRESULT CALLBACK PopupWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_GETMINMAXINFO:
            set_min_track_size(hwnd, lParam, 520, 320);
            return 0;
        case WM_SIZE:
            if (wParam != SIZE_MINIMIZED) {
                int w = (int)LOWORD(lParam);
                int h = (int)HIWORD(lParam);
                HWND hEdit = (HWND)GetWindowLongPtrA(hwnd, GWLP_USERDATA);
                if (hEdit != NULL && IsWindow(hEdit)) {
                    int ew = (w - 48 > 100) ? (w - 48) : 100;
                    int eh = (h - 48 > 100) ? (h - 48) : 100;
                    MoveWindow(hEdit, 24, 24, ew, eh, TRUE);
                }
                refresh_window_tree(hwnd);
            }
            return 0;
        case WM_EXITSIZEMOVE:
            refresh_window_tree(hwnd);
            return 0;
        case WM_ERASEBKGND:
            return 1;
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC hdc_screen = BeginPaint(hwnd, &ps);
            RECT rc;
            GetClientRect(hwnd, &rc);

            HDC mem_dc = CreateCompatibleDC(hdc_screen);
            HBITMAP mem_bmp = (mem_dc != NULL) ? CreateCompatibleBitmap(hdc_screen, rc.right, rc.bottom) : NULL;
            HDC hdc = (mem_dc != NULL && mem_bmp != NULL) ? mem_dc : hdc_screen;
            HGDIOBJ old_bmp = (hdc == mem_dc) ? SelectObject(mem_dc, mem_bmp) : NULL;

            FillRect(hdc, &rc, g_brush_bg);
            const ThemePalette *t = get_theme();
            draw_elevated_card(hdc, 14, 14, rc.right - 28, rc.bottom - 28, t->card, t->border, 12);

            if (hdc == mem_dc) {
                BitBlt(hdc_screen, 0, 0, rc.right, rc.bottom, mem_dc, 0, 0, SRCCOPY);
                SelectObject(mem_dc, old_bmp);
            }
            if (mem_bmp != NULL) {
                DeleteObject(mem_bmp);
            }
            if (mem_dc != NULL) {
                DeleteDC(mem_dc);
            }
            EndPaint(hwnd, &ps);
            return 0;
        }
        case WM_CTLCOLORSTATIC: {
            HDC hdc = (HDC)wParam;
            const ThemePalette *t = get_theme();
            SetTextColor(hdc, t->text_main);
            SetBkColor(hdc, t->card);
            return (LRESULT)g_brush_card;
        }
        case WM_CLOSE:
            unregister_popup(hwnd);
            DestroyWindow(hwnd);
            return 0;
    }
    return DefWindowProcA(hwnd, msg, wParam, lParam);
}

static void show_text_dialog(const char *title, const char *content) {
    DWORD style = WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN | WS_VISIBLE;
    RECT wrc = {0, 0, 764, 470};
    AdjustWindowRectEx(&wrc, style, FALSE, 0);

    HWND hDlg = CreateWindowExA(
        0, "KutuphanePopupClass", title,
        style,
        CW_USEDEFAULT, CW_USEDEFAULT,
        wrc.right - wrc.left, wrc.bottom - wrc.top,
        g_hwnd_main, NULL, GetModuleHandleA(NULL), NULL);
    if (hDlg == NULL) {
        return;
    }

    RECT crc;
    GetClientRect(hDlg, &crc);
    HWND hEdit = CreateWindowExA(
        0, "EDIT", content,
        WS_CHILD | WS_VISIBLE | WS_VSCROLL | WS_HSCROLL | ES_MULTILINE | ES_READONLY | ES_AUTOVSCROLL,
        24, 24, crc.right - 48, crc.bottom - 48, hDlg, NULL, GetModuleHandleA(NULL), NULL);
    SendMessageA(hEdit, WM_SETFONT, (WPARAM)g_font_mono, TRUE);
    SetWindowLongPtrA(hDlg, GWLP_USERDATA, (LONG_PTR)hEdit);
    register_popup(hDlg);
    apply_dark_titlebar(hDlg);
    apply_scrollbar_theme(hEdit);
    refresh_window_tree(hDlg);
}

static void build_and_show_benchmarks(void) {
    char report[8192];
    benchmark_format_full_report(report, sizeof(report), 1);
    show_text_dialog("Performans Benchmark ve Big-O Analizi", report);
}

static int compute_path_edge_cost(const BookGraph *g, const int *path, int len) {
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

static void compute_dijkstra_recommendations_text(int start_book_id, char *out, size_t out_size) {
    Book *ref = avl_search(g_avl_root, start_book_id);
    if (ref == NULL) {
        snprintf(out, out_size,
                 "ID:%d su an kutuphane katalogunda bulunmamaktadir (silinmis veya kayitsiz).",
                 start_book_id);
        return;
    }
    int start = graph_find_vertex(g_graph, start_book_id);
    if (start == -1) {
        snprintf(out, out_size, "ID:%d icin graf uzerinde iliski kaydi bulunamadi.", start_book_id);
        return;
    }
    int n = g_graph->num_vertices;
    int *dist = (int *)malloc(sizeof(int) * (size_t)n);
    int *visited = (int *)calloc((size_t)n, sizeof(int));
    int *active = (int *)malloc(sizeof(int) * (size_t)n);
    int *printed = (int *)calloc((size_t)n, sizeof(int));
    if (dist == NULL || visited == NULL || active == NULL || printed == NULL) {
        free(dist);
        free(visited);
        free(active);
        free(printed);
        return;
    }
    for (int i = 0; i < n; i++) {
        dist[i] = INT_MAX;
        active[i] = (avl_search(g_avl_root, g_graph->book_ids[i]) != NULL) ? 1 : 0;
    }
    dist[start] = 0;

    for (int count = 0; count < n; count++) {
        int u = -1;
        int min_dist = INT_MAX;
        for (int i = 0; i < n; i++) {
            if (!visited[i] && active[i] && dist[i] < min_dist) {
                min_dist = dist[i];
                u = i;
            }
        }
        if (u == -1) {
            break;
        }
        visited[u] = 1;
        AdjNode *adj = g_graph->head[u];
        while (adj != NULL) {
            int v = adj->dest_index;
            if (!visited[v] && active[v] &&
                adj->weight >= 0 && dist[u] <= INT_MAX - adj->weight &&
                dist[u] + adj->weight < dist[v]) {
                dist[v] = dist[u] + adj->weight;
            }
            adj = adj->next;
        }
    }

    int off = init_snprintf_off(snprintf(out, out_size,
        "Referans Kitap: [ID:%d] %s\r\n"
        "Dijkstra En Yakin Oneriler (Dusuk maliyet = Guclu benzerlik):\r\n"
        "----------------------------------------------------------\r\n",
        start_book_id, ref->title), out_size);

    int shown = 0;
    while (shown < 6) {
        int best = -1;
        int best_cost = INT_MAX;
        for (int i = 0; i < n; i++) {
            if (i != start && active[i] && !printed[i] && dist[i] < best_cost) {
                best_cost = dist[i];
                best = i;
            }
        }
        if (best == -1) {
            break;
        }
        printed[best] = 1;
        Book *b = avl_search(g_avl_root, g_graph->book_ids[best]);
        if (b != NULL && off >= 0 && (size_t)off < out_size) {
            int w = snprintf(out + off, out_size - (size_t)off,
                " [Maliyet: %d] ID:%d | %s (%s)\r\n",
                dist[best], b->id, b->title, b->category);
            advance_snprintf_off(&off, w, out_size);
            shown++;
        }
    }
    if (shown == 0 && off >= 0 && (size_t)off < out_size) {
        snprintf(out + off, out_size - (size_t)off, " Baglantili baska aktif kitap bulunamadi.\r\n");
    }

    free(dist);
    free(visited);
    free(active);
    free(printed);
}

static int is_edge_on_vis_path(int id1, int id2) {
    for (int i = 0; i + 1 < g_vis_path_len; i++) {
        if ((g_vis_path[i] == id1 && g_vis_path[i + 1] == id2) ||
            (g_vis_path[i] == id2 && g_vis_path[i + 1] == id1)) {
            return 1;
        }
    }
    return 0;
}

static int is_edge_on_bfs_path(int id1, int id2) {
    for (int i = 0; i + 1 < g_vis_bfs_path_len; i++) {
        if ((g_vis_bfs_path[i] == id1 && g_vis_bfs_path[i + 1] == id2) ||
            (g_vis_bfs_path[i] == id2 && g_vis_bfs_path[i + 1] == id1)) {
            return 1;
        }
    }
    return 0;
}

static int is_node_on_vis_path(int book_id) {
    for (int i = 0; i < g_vis_path_len; i++) {
        if (g_vis_path[i] == book_id) {
            return 1;
        }
    }
    return 0;
}

static int is_node_on_bfs_path(int book_id) {
    for (int i = 0; i < g_vis_bfs_path_len; i++) {
        if (g_vis_bfs_path[i] == book_id) {
            return 1;
        }
    }
    return 0;
}

static int is_path_endpoint(int book_id) {
    if (g_vis_path_len > 0 && (g_vis_path[0] == book_id || g_vis_path[g_vis_path_len - 1] == book_id)) {
        return 1;
    }
    if (g_vis_bfs_path_len > 0 && (g_vis_bfs_path[0] == book_id || g_vis_bfs_path[g_vis_bfs_path_len - 1] == book_id)) {
        return 1;
    }
    return 0;
}

static int find_canvas_slot(const int *slot_vertices, int count, int vertex_index) {
    for (int i = 0; i < count; i++) {
        if (slot_vertices[i] == vertex_index) {
            return i;
        }
    }
    return -1;
}

static void paint_graph_canvas(HDC hdc, int client_w, int client_h) {
    int panel_x = 465;
    int panel_y = 18;
    int panel_w = client_w - panel_x - 18;
    int panel_h = client_h - 36;
    if (panel_w < 220) {
        panel_w = 220;
    }
    if (panel_h < 220) {
        panel_h = 220;
    }

    const ThemePalette *t = get_theme();
    COLORREF card_bg = t->graph_bg;
    COLORREF card_bd = t->border;
    COLORREF txt_main = t->text_main;
    COLORREF txt_sub = t->text_muted;

    draw_elevated_card(hdc, panel_x, panel_y, panel_w, panel_h, card_bg, card_bd, 14);

    SetBkMode(hdc, TRANSPARENT);
    HGDIOBJ old_font = SelectObject(hdc, g_font_bold);
    SetTextColor(hdc, txt_main);
    RECT hdr_rc = {panel_x + 16, panel_y + 12, panel_x + panel_w - 16, panel_y + 34};
    DrawTextA(hdc, "CANLI KITAP ILISKI GRAFI (Adjacency List)", -1, &hdr_rc, DT_LEFT | DT_SINGLELINE | DT_END_ELLIPSIS);

    SelectObject(hdc, g_font_small);
    SetTextColor(hdc, txt_sub);
    RECT sub_rc = {panel_x + 16, panel_y + 34, panel_x + panel_w - 16, panel_y + 52};
    DrawTextA(hdc, "Mavi: BFS  |  Yesil: Dijkstra  |  Sari: Baslangic/Hedef", -1, &sub_rc, DT_LEFT | DT_SINGLELINE | DT_END_ELLIPSIS);

    if (g_graph == NULL || g_graph->num_vertices == 0) {
        SelectObject(hdc, old_font);
        return;
    }

    int max_cap = g_graph->num_vertices;
    if (max_cap < 128) {
        max_cap = 128;
    }
    int *slot_vertices = (int *)malloc(sizeof(int) * (size_t)max_cap);
    POINT *pts = (POINT *)malloc(sizeof(POINT) * (size_t)max_cap);
    if (slot_vertices == NULL || pts == NULL) {
        free(slot_vertices);
        free(pts);
        SelectObject(hdc, old_font);
        return;
    }

    int count = 0;
    for (int i = 0; i < g_graph->num_vertices; i++) {
        if (avl_search(g_avl_root, g_graph->book_ids[i]) != NULL) {
            slot_vertices[count++] = i;
        }
    }
    if (count == 0) {
        free(slot_vertices);
        free(pts);
        SelectObject(hdc, old_font);
        return;
    }

    /* Baslikta toplam aktif dugum ve kenar bilgisini goster */
    {
        char hdr_info[96];
        snprintf(hdr_info, sizeof(hdr_info),
                 "CANLI KITAP ILISKI GRAFI (%d Aktif Dugum)", count);
        HBRUSH hbr = CreateSolidBrush(card_bg);
        FillRect(hdc, &hdr_rc, hbr);
        DeleteObject(hbr);
        SelectObject(hdc, g_font_bold);
        SetTextColor(hdc, txt_main);
        DrawTextA(hdc, hdr_info, -1, &hdr_rc, DT_LEFT | DT_SINGLELINE | DT_END_ELLIPSIS);
        SelectObject(hdc, g_font_small);
    }

    int footer_h = 24;
    int graph_top = panel_y + 56;
    int graph_h = panel_h - 62 - footer_h;
    if (graph_h < 140) {
        graph_h = 140;
    }
    int cx = panel_x + panel_w / 2;
    int cy = graph_top + graph_h / 2;

    int node_r = (count <= 16) ? 17 : ((count <= 36) ? 14 : 11);
    int rx = (panel_w - 36) / 2 - node_r;
    int ry = (graph_h - 16) / 2 - node_r;
    if (rx < 60) {
        rx = 60;
    }
    if (ry < 54) {
        ry = 54;
    }

    if (count <= 16) {
        for (int s = 0; s < count; s++) {
            double angle = -PI_VAL / 2.0 + (2.0 * PI_VAL * (double)s) / (double)count;
            pts[s].x = cx + (int)(cos(angle) * (double)rx);
            pts[s].y = cy + (int)(sin(angle) * (double)ry);
        }
    } else {
        /* 17+ dugumde cift esmerkezli eliptik halka: ic halka + acisal kaydirilmis dis halka */
        int inner_n = count / 3;
        if (inner_n < 8) {
            inner_n = 8;
        }
        if (inner_n > 14) {
            inner_n = 14;
        }
        if (inner_n >= count) {
            inner_n = count / 2;
        }
        int outer_n = count - inner_n;
        double rx_in = (double)rx * 0.54;
        double ry_in = (double)ry * 0.54;
        for (int s = 0; s < inner_n; s++) {
            double angle = -PI_VAL / 2.0 + (2.0 * PI_VAL * (double)s) / (double)inner_n;
            pts[s].x = cx + (int)(cos(angle) * rx_in);
            pts[s].y = cy + (int)(sin(angle) * ry_in);
        }
        double outer_offset = PI_VAL / (double)outer_n;
        for (int s = 0; s < outer_n; s++) {
            double angle = -PI_VAL / 2.0 + outer_offset + (2.0 * PI_VAL * (double)s) / (double)outer_n;
            pts[inner_n + s].x = cx + (int)(cos(angle) * (double)rx);
            pts[inner_n + s].y = cy + (int)(sin(angle) * (double)ry);
        }
    }

    int show_all_weights = (count <= 18);

    /* Katman 1: Normal (vurgusuz) kenarlar */
    SelectObject(hdc, g_font_small);
    HPEN normal_pen = CreatePen(PS_SOLID, 1, t->graph_edge);
    HGDIOBJ old_norm_pen = SelectObject(hdc, normal_pen);
    for (int s1 = 0; s1 < count; s1++) {
        int u = slot_vertices[s1];
        int id1 = g_graph->book_ids[u];
        AdjNode *adj = g_graph->head[u];
        while (adj != NULL) {
            int s2 = find_canvas_slot(slot_vertices, count, adj->dest_index);
            if (s2 != -1 && s1 < s2) {
                int id2 = g_graph->book_ids[adj->dest_index];
                if (!is_edge_on_vis_path(id1, id2) && !is_edge_on_bfs_path(id1, id2)) {
                    MoveToEx(hdc, pts[s1].x, pts[s1].y, NULL);
                    LineTo(hdc, pts[s2].x, pts[s2].y);
                }
            }
            adj = adj->next;
        }
    }
    SelectObject(hdc, old_norm_pen);
    DeleteObject(normal_pen);

    if (show_all_weights) {
        for (int s1 = 0; s1 < count; s1++) {
            int u = slot_vertices[s1];
            int id1 = g_graph->book_ids[u];
            AdjNode *adj = g_graph->head[u];
            while (adj != NULL) {
                int s2 = find_canvas_slot(slot_vertices, count, adj->dest_index);
                if (s2 != -1 && s1 < s2) {
                    int id2 = g_graph->book_ids[adj->dest_index];
                    if (!is_edge_on_vis_path(id1, id2) && !is_edge_on_bfs_path(id1, id2)) {
                        int mx = (pts[s1].x + pts[s2].x) / 2;
                        int my = (pts[s1].y + pts[s2].y) / 2;
                        draw_round_card(hdc, mx - 9, my - 8, 18, 16,
                                        t->graph_node_fill, t->graph_node_border, 5);
                        char wbuf[16];
                        snprintf(wbuf, sizeof(wbuf), "%d", adj->weight);
                        SetTextColor(hdc, txt_main);
                        RECT wrc = {mx - 9, my - 8, mx + 9, my + 8};
                        DrawTextA(hdc, wbuf, -1, &wrc, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
                    }
                }
                adj = adj->next;
            }
        }
    }

    /* Katman 2: Vurgulanan BFS ve Dijkstra yol kenarlari (en ustte) */
    for (int pass = 0; pass < 2; pass++) {
        for (int s1 = 0; s1 < count; s1++) {
            int u = slot_vertices[s1];
            int id1 = g_graph->book_ids[u];
            AdjNode *adj = g_graph->head[u];
            while (adj != NULL) {
                int s2 = find_canvas_slot(slot_vertices, count, adj->dest_index);
                if (s2 != -1 && s1 < s2) {
                    int id2 = g_graph->book_ids[adj->dest_index];
                    int on_dijkstra = is_edge_on_vis_path(id1, id2);
                    int on_bfs = is_edge_on_bfs_path(id1, id2);
                    /* pass 0 = yalnizca BFS, pass 1 = Dijkstra (en ust katman) */
                    int draw_now = (pass == 0) ? (on_bfs && !on_dijkstra) : on_dijkstra;
                    if (draw_now) {
                        COLORREF edge_col = on_dijkstra ? t->graph_dijkstra : t->graph_bfs;
                        HPEN edge_pen = CreatePen(PS_SOLID, 3, edge_col);
                        HGDIOBJ old_p = SelectObject(hdc, edge_pen);
                        MoveToEx(hdc, pts[s1].x, pts[s1].y, NULL);
                        LineTo(hdc, pts[s2].x, pts[s2].y);
                        SelectObject(hdc, old_p);
                        DeleteObject(edge_pen);

                        int mx = (pts[s1].x + pts[s2].x) / 2;
                        int my = (pts[s1].y + pts[s2].y) / 2;
                        draw_round_card(hdc, mx - 10, my - 9, 20, 18, edge_col, edge_col, 6);
                        char wbuf[16];
                        snprintf(wbuf, sizeof(wbuf), "%d", adj->weight);
                        SetTextColor(hdc, t->graph_badge_fg);
                        RECT wrc = {mx - 10, my - 9, mx + 10, my + 9};
                        DrawTextA(hdc, wbuf, -1, &wrc, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
                    }
                }
                adj = adj->next;
            }
        }
    }

    /* Katman 3: Dugumler (once normal dugumler, sonra yol/odak dugumleri ustte) */
    SelectObject(hdc, (count <= 24) ? g_font_bold : g_font_small);
    for (int pass = 0; pass < 2; pass++) {
        for (int s = 0; s < count; s++) {
            int bid = g_graph->book_ids[slot_vertices[s]];
            int on_dijkstra = is_node_on_vis_path(bid);
            int on_bfs = is_node_on_bfs_path(bid);
            int is_end = is_path_endpoint(bid) || (bid == g_vis_focus_id);
            int is_highlighted = is_end || on_dijkstra || on_bfs;
            if ((pass == 0 && is_highlighted) || (pass == 1 && !is_highlighted)) {
                continue;
            }

            COLORREF node_fill = t->graph_node_fill;
            COLORREF node_border = t->graph_node_border;
            COLORREF node_txt = t->text_main;
            int r = is_highlighted ? (node_r + 2) : node_r;

            if (is_end) {
                node_fill = t->graph_endpoint;
                node_border = t->graph_endpoint;
                node_txt = t->graph_badge_fg;
            } else if (on_dijkstra) {
                node_fill = t->graph_dijkstra;
                node_border = t->graph_dijkstra;
                node_txt = t->graph_badge_fg;
            } else if (on_bfs) {
                node_fill = t->graph_bfs;
                node_border = t->graph_bfs;
                node_txt = t->graph_badge_fg;
            }

            HBRUSH nbr = CreateSolidBrush(node_fill);
            HPEN npen = CreatePen(PS_SOLID, is_highlighted ? 2 : 1, node_border);
            HGDIOBJ ob = SelectObject(hdc, nbr);
            HGDIOBJ op = SelectObject(hdc, npen);
            Ellipse(hdc, pts[s].x - r, pts[s].y - r, pts[s].x + r, pts[s].y + r);
            SelectObject(hdc, ob);
            SelectObject(hdc, op);
            DeleteObject(nbr);
            DeleteObject(npen);

            char idbuf[16];
            snprintf(idbuf, sizeof(idbuf), "%d", bid);
            SetTextColor(hdc, node_txt);
            RECT nrc = {pts[s].x - r, pts[s].y - r, pts[s].x + r, pts[s].y + r};
            DrawTextA(hdc, idbuf, -1, &nrc, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
        }
    }

    /* Alt bilgi seridi: secili / baslangic / hedef kitap adi */
    char foot_buf[320] = "";
    if (g_vis_path_len >= 2) {
        Book *b_src = avl_search(g_avl_root, g_vis_path[0]);
        Book *b_dst = avl_search(g_avl_root, g_vis_path[g_vis_path_len - 1]);
        snprintf(foot_buf, sizeof(foot_buf), "Aktif Yol: [#%d %s] -> [#%d %s]",
                 g_vis_path[0], b_src ? b_src->title : "?",
                 g_vis_path[g_vis_path_len - 1], b_dst ? b_dst->title : "?");
    } else if (g_vis_focus_id > 0) {
        Book *b_foc = avl_search(g_avl_root, g_vis_focus_id);
        if (b_foc != NULL) {
            snprintf(foot_buf, sizeof(foot_buf), "Odak Kitap: [#%d %s] (%s)",
                     b_foc->id, b_foc->title, b_foc->author);
        }
    }
    if (foot_buf[0] != '\0') {
        SelectObject(hdc, g_font_small);
        SetTextColor(hdc, txt_main);
        RECT foot_rc = {panel_x + 14, panel_y + panel_h - footer_h - 2, panel_x + panel_w - 14, panel_y + panel_h - 4};
        DrawTextA(hdc, foot_buf, -1, &foot_rc, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
    }

    free(slot_vertices);
    free(pts);
    SelectObject(hdc, old_font);
}

static int is_styled_button(HWND h) {
    if (h == NULL) {
        return 0;
    }
    int id = GetDlgCtrlID(h);
    return find_btn_style(id) != NULL;
}

static LRESULT CALLBACK GraphWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_GETMINMAXINFO:
            set_min_track_size(hwnd, lParam, 860, 460);
            return 0;
        case WM_SIZE:
            if (wParam != SIZE_MINIMIZED) {
                int h = (int)HIWORD(lParam);
                if (hGraphOutput != NULL && IsWindow(hGraphOutput)) {
                    int out_h = h - 164;
                    if (out_h < 120) {
                        out_h = 120;
                    }
                    MoveWindow(hGraphOutput, 38, 124, 388, out_h, TRUE);
                }
                refresh_window_tree(hwnd);
            }
            return 0;
        case WM_EXITSIZEMOVE:
            refresh_window_tree(hwnd);
            return 0;
        case WM_ERASEBKGND:
            return 1;
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC hdc_screen = BeginPaint(hwnd, &ps);
            RECT rc;
            GetClientRect(hwnd, &rc);

            HDC mem_dc = CreateCompatibleDC(hdc_screen);
            HBITMAP mem_bmp = (mem_dc != NULL) ? CreateCompatibleBitmap(hdc_screen, rc.right, rc.bottom) : NULL;
            HDC hdc = (mem_dc != NULL && mem_bmp != NULL) ? mem_dc : hdc_screen;
            HGDIOBJ old_bmp = (hdc == mem_dc) ? SelectObject(mem_dc, mem_bmp) : NULL;

            FillRect(hdc, &rc, g_brush_bg);
            const ThemePalette *t = get_theme();
            COLORREF card_bg = t->card;
            COLORREF card_bd = t->border;
            COLORREF focus_col = t->focus;
            HWND focused = GetFocus();

            int left_h = rc.bottom - 36;
            if (left_h < 200) {
                left_h = 200;
            }
            int out_frame_h = rc.bottom - 152;
            if (out_frame_h < 120) {
                out_frame_h = 120;
            }

            draw_elevated_card(hdc, 18, 18, 430, left_h, card_bg, card_bd, 14);
            draw_input_frame(hdc, 162, 34, 65, 30, 8, focused == hGraphRefId, focus_col);
            draw_input_frame(hdc, 106, 75, 54, 30, 8, focused == hGraphSrcId, focus_col);
            draw_input_frame(hdc, 218, 75, 54, 30, 8, focused == hGraphDstId, focus_col);
            draw_input_frame(hdc, 32, 118, 400, out_frame_h, 10, 0, focus_col);
            paint_graph_canvas(hdc, rc.right, rc.bottom);

            if (hdc == mem_dc) {
                BitBlt(hdc_screen, 0, 0, rc.right, rc.bottom, mem_dc, 0, 0, SRCCOPY);
                SelectObject(mem_dc, old_bmp);
            }
            if (mem_bmp != NULL) {
                DeleteObject(mem_bmp);
            }
            if (mem_dc != NULL) {
                DeleteDC(mem_dc);
            }
            EndPaint(hwnd, &ps);
            return 0;
        }
        case WM_SETCURSOR: {
            HWND hTarget = (HWND)wParam;
            if (hTarget != g_hovered_btn && (hTarget == hwnd || IsChild(hwnd, hTarget))) {
                HWND prev = g_hovered_btn;
                g_hovered_btn = is_styled_button(hTarget) ? hTarget : NULL;
                if (prev != NULL && IsWindow(prev)) {
                    InvalidateRect(prev, NULL, FALSE);
                }
                if (g_hovered_btn != NULL) {
                    InvalidateRect(g_hovered_btn, NULL, FALSE);
                    TRACKMOUSEEVENT tme;
                    tme.cbSize = sizeof(TRACKMOUSEEVENT);
                    tme.dwFlags = TME_LEAVE;
                    tme.hwndTrack = hwnd;
                    tme.dwHoverTime = 0;
                    TrackMouseEvent(&tme);
                }
            }
            if (is_styled_button(hTarget)) {
                SetCursor(LoadCursorA(NULL, IDC_HAND));
                return TRUE;
            }
            break;
        }
        case WM_MOUSELEAVE:
            if (g_hovered_btn != NULL) {
                HWND prev = g_hovered_btn;
                g_hovered_btn = NULL;
                if (IsWindow(prev)) {
                    InvalidateRect(prev, NULL, FALSE);
                }
            }
            return 0;
        case WM_DRAWITEM: {
            LPDRAWITEMSTRUCT dis = (LPDRAWITEMSTRUCT)lParam;
            if (dis->CtlType == ODT_BUTTON) {
                handle_draw_button(dis, get_card_bg_color());
                return TRUE;
            }
            break;
        }
        case WM_CTLCOLORSTATIC: {
            HDC hdc = (HDC)wParam;
            HWND hCtrl = (HWND)lParam;
            const ThemePalette *t = get_theme();
            SetTextColor(hdc, t->text_main);
            if (hCtrl == hGraphOutput) {
                SetBkColor(hdc, t->input);
                return (LRESULT)g_brush_input;
            }
            SetBkColor(hdc, t->card);
            return (LRESULT)g_brush_card;
        }
        case WM_CTLCOLOREDIT: {
            HDC hdc = (HDC)wParam;
            const ThemePalette *t = get_theme();
            SetTextColor(hdc, t->text_main);
            SetBkColor(hdc, t->input);
            return (LRESULT)g_brush_input;
        }
        case WM_COMMAND: {
            int id = LOWORD(wParam);
            int code = HIWORD(wParam);
            if ((code == EN_SETFOCUS || code == EN_KILLFOCUS) &&
                (id == IDC_GRAPH_REF_ID || id == IDC_GRAPH_SRC_ID || id == IDC_GRAPH_DST_ID)) {
                RECT rc = {96, 30, 280, 112};
                InvalidateRect(hwnd, &rc, FALSE);
                InvalidateRect((HWND)lParam, NULL, TRUE);
                return 0;
            }
            if (id == IDC_BTN_GRAPH_REC) {
                char buf[32];
                GetWindowTextA(hGraphRefId, buf, sizeof(buf));
                int ref_id = atoi(buf);
                g_vis_focus_id = ref_id;
                g_vis_path_len = 0;
                g_vis_bfs_path_len = 0;
                char out[2048];
                compute_dijkstra_recommendations_text(ref_id, out, sizeof(out));
                SetWindowTextA(hGraphOutput, out);
                InvalidateRect(hwnd, NULL, FALSE);
            } else if (id == IDC_BTN_GRAPH_PATH) {
                char b1[32], b2[32];
                GetWindowTextA(hGraphSrcId, b1, sizeof(b1));
                GetWindowTextA(hGraphDstId, b2, sizeof(b2));
                int id1 = atoi(b1);
                int id2 = atoi(b2);
                g_vis_focus_id = id1;

                int path[64];
                int len = 0;
                char out[2048];
                if (avl_search(g_avl_root, id1) == NULL || avl_search(g_avl_root, id2) == NULL) {
                    g_vis_path_len = 0;
                    g_vis_bfs_path_len = 0;
                    snprintf(out, sizeof(out),
                             "Baslangic (ID:%d) veya hedef (ID:%d) kitap su an katalogda bulunmamaktadir (silinmis veya kayitsiz).",
                             id1, id2);
                } else {
                    int hops = graph_bfs_shortest_path_active(g_graph, g_avl_root, id1, id2, path, 64, &len);
                    if (hops == -1) {
                        g_vis_path_len = 0;
                        g_vis_bfs_path_len = 0;
                        snprintf(out, sizeof(out), "ID:%d ile ID:%d arasinda aktif kitaplar uzerinden baglanti bulunamadi.", id1, id2);
                    } else {
                        g_vis_bfs_path_len = len < 64 ? len : 64;
                        for (int i = 0; i < g_vis_bfs_path_len; i++) {
                            g_vis_bfs_path[i] = path[i];
                        }
                        int bfs_cost = compute_path_edge_cost(g_graph, path, len);
                        int off = init_snprintf_off(snprintf(out, sizeof(out),
                            "1) BFS En Az Adimli Zincir (%d adim, Maliyet: %d):\r\n   ",
                            hops, bfs_cost >= 0 ? bfs_cost : 0), sizeof(out));
                        for (int i = 0; i < len; i++) {
                            Book *bk = avl_search(g_avl_root, path[i]);
                            if (bk != NULL && off >= 0 && (size_t)off < sizeof(out)) {
                                int w = snprintf(out + off, sizeof(out) - (size_t)off,
                                    "[%d: %s]%s", path[i], bk->title, (i + 1 < len) ? " -> " : "\r\n\r\n");
                                advance_snprintf_off(&off, w, sizeof(out));
                            }
                        }
                        int cost = graph_dijkstra_shortest_path_active(g_graph, g_avl_root, id1, id2, path, 64, &len);
                        if (cost != -1) {
                            if (off >= 0 && (size_t)off < sizeof(out)) {
                                int w = snprintf(out + off, sizeof(out) - (size_t)off,
                                    "2) Dijkstra En Guclu Oneri Yolu (%d adim, Maliyet: %d):\r\n   ",
                                    len > 0 ? (len - 1) : 0, cost);
                                advance_snprintf_off(&off, w, sizeof(out));
                            }
                            for (int i = 0; i < len; i++) {
                                Book *bk = avl_search(g_avl_root, path[i]);
                                if (bk != NULL && off >= 0 && (size_t)off < sizeof(out)) {
                                    int w = snprintf(out + off, sizeof(out) - (size_t)off,
                                        "[%d: %s]%s", path[i], bk->title, (i + 1 < len) ? " -> " : "\r\n");
                                    advance_snprintf_off(&off, w, sizeof(out));
                                }
                            }
                            g_vis_path_len = len < 64 ? len : 64;
                            for (int i = 0; i < g_vis_path_len; i++) {
                                g_vis_path[i] = path[i];
                            }
                        } else {
                            g_vis_path_len = 0;
                        }
                    }
                }
                SetWindowTextA(hGraphOutput, out);
                InvalidateRect(hwnd, NULL, FALSE);
            }
            break;
        }
        case WM_CLOSE:
            if (g_hovered_btn != NULL && IsChild(hwnd, g_hovered_btn)) {
                g_hovered_btn = NULL;
            }
            g_hwnd_graph = NULL;
            hGraphRefId = NULL;
            hGraphSrcId = NULL;
            hGraphDstId = NULL;
            hGraphOutput = NULL;
            DestroyWindow(hwnd);
            return 0;
    }
    return DefWindowProcA(hwnd, msg, wParam, lParam);
}

static void open_graph_window_for_book(int ref_book_id) {
    if (ref_book_id <= 0) {
        ref_book_id = 1;
    }
    char def_id[16];
    snprintf(def_id, sizeof(def_id), "%d", ref_book_id);

    if (g_hwnd_graph != NULL && IsWindow(g_hwnd_graph)) {
        g_vis_focus_id = ref_book_id;
        g_vis_path_len = 0;
        g_vis_bfs_path_len = 0;
        SetWindowTextA(hGraphRefId, def_id);
        SetWindowTextA(hGraphSrcId, def_id);
        char out[2048];
        compute_dijkstra_recommendations_text(ref_book_id, out, sizeof(out));
        SetWindowTextA(hGraphOutput, out);
        InvalidateRect(g_hwnd_graph, NULL, FALSE);
        SetForegroundWindow(g_hwnd_graph);
        return;
    }
    HINSTANCE hInst = GetModuleHandleA(NULL);
    DWORD style = WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN | WS_VISIBLE;
    RECT wrc = {0, 0, 948, 508};
    AdjustWindowRectEx(&wrc, style, FALSE, 0);

    g_hwnd_graph = CreateWindowExA(
        0, "KutuphaneGraphClass",
        "Kitap Oneri ve Iliski Grafi (BFS & Dijkstra Analiz Penceresi)",
        style,
        CW_USEDEFAULT, CW_USEDEFAULT,
        wrc.right - wrc.left, wrc.bottom - wrc.top,
        g_hwnd_main, NULL, hInst, NULL);
    if (g_hwnd_graph == NULL) {
        return;
    }

    g_vis_focus_id = ref_book_id;
    g_vis_path_len = 0;
    g_vis_bfs_path_len = 0;

    HWND c1 = CreateWindowExA(0, "STATIC", "Referans Kitap ID:", WS_CHILD | WS_VISIBLE, 34, 40, 125, 20, g_hwnd_graph, NULL, hInst, NULL);
    hGraphRefId = CreateWindowExA(0, "EDIT", def_id, WS_CHILD | WS_VISIBLE | ES_NUMBER, 170, 40, 49, 19, g_hwnd_graph, (HMENU)(INT_PTR)IDC_GRAPH_REF_ID, hInst, NULL);
    HWND b1 = CreateWindowExA(0, "BUTTON", "Dijkstra Onerileri", WS_CHILD | WS_VISIBLE | BS_OWNERDRAW, 238, 34, 192, 30, g_hwnd_graph, (HMENU)(INT_PTR)IDC_BTN_GRAPH_REC, hInst, NULL);

    HWND c2 = CreateWindowExA(0, "STATIC", "Baslangic:", WS_CHILD | WS_VISIBLE, 34, 81, 70, 20, g_hwnd_graph, NULL, hInst, NULL);
    hGraphSrcId = CreateWindowExA(0, "EDIT", def_id, WS_CHILD | WS_VISIBLE | ES_NUMBER, 114, 81, 38, 19, g_hwnd_graph, (HMENU)(INT_PTR)IDC_GRAPH_SRC_ID, hInst, NULL);
    HWND c3 = CreateWindowExA(0, "STATIC", "Hedef:", WS_CHILD | WS_VISIBLE, 170, 81, 46, 20, g_hwnd_graph, NULL, hInst, NULL);
    hGraphDstId = CreateWindowExA(0, "EDIT", "9", WS_CHILD | WS_VISIBLE | ES_NUMBER, 226, 81, 38, 19, g_hwnd_graph, (HMENU)(INT_PTR)IDC_GRAPH_DST_ID, hInst, NULL);
    HWND b2 = CreateWindowExA(0, "BUTTON", "BFS / Dijkstra Yol", WS_CHILD | WS_VISIBLE | BS_OWNERDRAW, 282, 75, 148, 30, g_hwnd_graph, (HMENU)(INT_PTR)IDC_BTN_GRAPH_PATH, hInst, NULL);

    RECT crc;
    GetClientRect(g_hwnd_graph, &crc);
    int out_h = crc.bottom - 164;
    if (out_h < 120) {
        out_h = 120;
    }

    char init_out[2048];
    compute_dijkstra_recommendations_text(ref_book_id, init_out, sizeof(init_out));
    hGraphOutput = CreateWindowExA(
        0, "EDIT", init_out,
        WS_CHILD | WS_VISIBLE | WS_VSCROLL | ES_MULTILINE | ES_READONLY | ES_AUTOVSCROLL,
        38, 124, 388, out_h, g_hwnd_graph, (HMENU)(INT_PTR)IDC_GRAPH_OUTPUT, hInst, NULL);

    SendMessageA(c1, WM_SETFONT, (WPARAM)g_font_ui, TRUE);
    SendMessageA(hGraphRefId, WM_SETFONT, (WPARAM)g_font_bold, TRUE);
    SendMessageA(b1, WM_SETFONT, (WPARAM)g_font_bold, TRUE);
    SendMessageA(c2, WM_SETFONT, (WPARAM)g_font_ui, TRUE);
    SendMessageA(hGraphSrcId, WM_SETFONT, (WPARAM)g_font_bold, TRUE);
    SendMessageA(c3, WM_SETFONT, (WPARAM)g_font_ui, TRUE);
    SendMessageA(hGraphDstId, WM_SETFONT, (WPARAM)g_font_bold, TRUE);
    SendMessageA(b2, WM_SETFONT, (WPARAM)g_font_bold, TRUE);
    SendMessageA(hGraphOutput, WM_SETFONT, (WPARAM)g_font_mono, TRUE);

    apply_dark_titlebar(g_hwnd_graph);
    apply_scrollbar_theme(hGraphOutput);
    refresh_window_tree(g_hwnd_graph);
}

static void open_graph_window(void) {
    Book *sel = get_selected_book();
    open_graph_window_for_book(sel != NULL ? sel->id : 1);
}

static void set_users_status(const char *msg, int kind) {
    strncpy(g_users_status_text, msg, sizeof(g_users_status_text) - 1);
    g_users_status_text[sizeof(g_users_status_text) - 1] = '\0';
    g_users_status_kind = kind;
    if (g_hwnd_users != NULL && IsWindow(g_hwnd_users)) {
        RECT crc;
        GetClientRect(g_hwnd_users, &crc);
        RECT rc = {0, crc.bottom - 48, crc.right, crc.bottom};
        InvalidateRect(g_hwnd_users, &rc, FALSE);
    }
}

static void apply_users_list_theme(void) {
    if (hUsersList == NULL || !IsWindow(hUsersList)) {
        return;
    }
    const ThemePalette *t = get_theme();
    ListView_SetBkColor(hUsersList, t->input);
    ListView_SetTextBkColor(hUsersList, t->input);
    ListView_SetTextColor(hUsersList, t->text_main);
    apply_scrollbar_theme(hUsersList);
    InvalidateRect(hUsersList, NULL, TRUE);
    if (g_hwnd_users_hdr != NULL && IsWindow(g_hwnd_users_hdr)) {
        InvalidateRect(g_hwnd_users_hdr, NULL, TRUE);
    }
}

static void reset_users_password_visibility(void) {
    g_users_pass_visible = 0;
    if (hUsersEditPass != NULL && IsWindow(hUsersEditPass)) {
        SendMessageA(hUsersEditPass, EM_SETPASSWORDCHAR, g_pass_char, 0);
        InvalidateRect(hUsersEditPass, NULL, TRUE);
    }
    if (hBtnUserShowPass != NULL && IsWindow(hBtnUserShowPass)) {
        SetWindowTextA(hBtnUserShowPass, "Goster");
    }
}

static void update_users_detail_panel(int member_id) {
    if (hUsersDetail == NULL || !IsWindow(hUsersDetail)) {
        return;
    }
    int idx = find_member_index_by_id(member_id);
    if (idx == -1) {
        SetWindowTextA(hUsersDetail, "Detaylarini gormek icin yukaridaki listeden bir kullanici secin.");
        return;
    }

    const Member *m = &g_members[idx];
    int borrowed = 0;
    int overdue = 0;
    count_member_books(g_avl_root, m->id, &borrowed, &overdue);
    int queued = queue_count_by_member(&g_res_queue, m->id);
    const char *pass_view = (g_users_show_passwords && can_view_member_password(&g_active_member, m))
                            ? m->password
                            : "******";

    char buf[4096];
    int off = init_snprintf_off(snprintf(buf, sizeof(buf),
        "KULLANICI: %s (ID:%d)  |  ROL: %s\r\n"
        "Sifre: %s  |  %d Odunc | %d Geciken | %d Kuyruk\r\n"
        "-----------------------------------------------------\r\n"
        "ODUNC ALDIGI KITAPLAR:\r\n",
        m->username, m->id, role_label(m->role),
        pass_view, borrowed, overdue, queued), sizeof(buf));

    int shown = 0;
    append_member_borrowed_books(g_avl_root, m->id, buf, sizeof(buf), &off, &shown);
    if (shown == 0 && off >= 0 && (size_t)off < sizeof(buf)) {
        int w = snprintf(buf + off, sizeof(buf) - (size_t)off,
                         "  (Uzerinde iade edilmemis kitap yok.)\r\n");
        advance_snprintf_off(&off, w, sizeof(buf));
    }

    if (off >= 0 && (size_t)off < sizeof(buf)) {
        int w = snprintf(buf + off, sizeof(buf) - (size_t)off,
                         "\r\nBEKLEME KUYRUGUNDAKI REZERVASYONLAR:\r\n");
        advance_snprintf_off(&off, w, sizeof(buf));
    }

    int q_shown = 0;
    const QueueNode *curr = g_res_queue.front;
    int pos = 1;
    while (curr != NULL && off >= 0 && (size_t)off < sizeof(buf)) {
        if (curr->data.member_id == m->id) {
            Book *bk = avl_search(g_avl_root, curr->data.book_id);
            int w = snprintf(buf + off, sizeof(buf) - (size_t)off,
                             "  - Sira #%d -> [ID:%d] %s\r\n",
                             pos, curr->data.book_id, bk ? bk->title : "Bilinmeyen Kitap");
            advance_snprintf_off(&off, w, sizeof(buf));
            q_shown++;
        }
        pos++;
        curr = curr->next;
    }
    if (q_shown == 0 && off >= 0 && (size_t)off < sizeof(buf)) {
        snprintf(buf + off, sizeof(buf) - (size_t)off,
                 "  (Bekleme kuyrugunda kayit yok.)\r\n");
    }

    SetWindowTextA(hUsersDetail, buf);
}

static void set_users_role_combo_options(int include_admin, int include_main_admin, int selected_role) {
    if (hUsersComboRole == NULL || !IsWindow(hUsersComboRole)) {
        return;
    }
    SendMessageA(hUsersComboRole, CB_RESETCONTENT, 0, 0);
    SendMessageA(hUsersComboRole, CB_ADDSTRING, 0, (LPARAM)"Uye (Standart)");
    int max_idx = 0;
    if (include_admin) {
        SendMessageA(hUsersComboRole, CB_ADDSTRING, 0, (LPARAM)"Admin (Yonetici)");
        max_idx = 1;
    }
    if (include_main_admin) {
        SendMessageA(hUsersComboRole, CB_ADDSTRING, 0, (LPARAM)"Main Admin (Ana Yonetici)");
        max_idx = 2;
    }
    int sel = selected_role;
    if (sel < 0) {
        sel = 0;
    } else if (sel > max_idx) {
        sel = max_idx;
    }
    SendMessageA(hUsersComboRole, CB_SETCURSEL, (WPARAM)sel, 0);
    InvalidateRect(hUsersComboRole, NULL, FALSE);
}

static void load_user_into_form(int member_id) {
    if (hUsersEditName == NULL || hUsersEditPass == NULL || hUsersComboRole == NULL) {
        return;
    }
    reset_users_password_visibility();
    int idx = find_member_index_by_id(member_id);
    if (idx == -1) {
        g_users_form_locked = 0;
        EnableWindow(hUsersEditName, TRUE);
        EnableWindow(hUsersEditPass, TRUE);
        if (hBtnUserShowPass != NULL) {
            EnableWindow(hBtnUserShowPass, TRUE);
        }
        EnableWindow(hUsersComboRole, TRUE);
        SetWindowTextA(hUsersEditName, "");
        SetWindowTextA(hUsersEditPass, "");
        set_users_role_combo_options(member_is_main_admin(&g_active_member), 0, ROLE_MEMBER);
    } else {
        const Member *m = &g_members[idx];
        int can_edit = can_edit_member(&g_active_member, m);
        int can_see_pw = can_view_member_password(&g_active_member, m);
        int is_admin_self = (!member_is_main_admin(&g_active_member) &&
                             g_active_member.role == ROLE_ADMIN &&
                             m->id == g_active_member.id);

        if (is_admin_self) {
            g_users_form_locked = 2;
            SetWindowTextA(hUsersEditName, m->username);
            SetWindowTextA(hUsersEditPass, m->password);
            EnableWindow(hUsersEditName, FALSE);
            EnableWindow(hUsersEditPass, TRUE);
            if (hBtnUserShowPass != NULL) {
                EnableWindow(hBtnUserShowPass, TRUE);
            }
            set_users_role_combo_options(1, 0, ROLE_ADMIN);
            EnableWindow(hUsersComboRole, FALSE);
        } else if (can_edit) {
            g_users_form_locked = 0;
            EnableWindow(hUsersEditName, TRUE);
            EnableWindow(hUsersEditPass, TRUE);
            if (hBtnUserShowPass != NULL) {
                EnableWindow(hBtnUserShowPass, TRUE);
            }
            SetWindowTextA(hUsersEditName, m->username);
            SetWindowTextA(hUsersEditPass, can_see_pw ? m->password : "");

            if (member_is_main_admin(&g_active_member)) {
                if (m->id == g_active_member.id) {
                    set_users_role_combo_options(1, 1, ROLE_MAIN_ADMIN);
                    EnableWindow(hUsersComboRole, FALSE);
                } else {
                    set_users_role_combo_options(1, 0, m->role);
                    EnableWindow(hUsersComboRole, TRUE);
                }
            } else {
                set_users_role_combo_options(0, 0, ROLE_MEMBER);
                EnableWindow(hUsersComboRole, TRUE);
            }
        } else {
            g_users_form_locked = 1;
            SetWindowTextA(hUsersEditName, m->username);
            SetWindowTextA(hUsersEditPass, "");
            EnableWindow(hUsersEditName, FALSE);
            EnableWindow(hUsersEditPass, FALSE);
            if (hBtnUserShowPass != NULL) {
                EnableWindow(hBtnUserShowPass, FALSE);
            }
            set_users_role_combo_options(1, 1, m->role);
            EnableWindow(hUsersComboRole, FALSE);
        }
    }

    InvalidateRect(hUsersEditName, NULL, TRUE);
    InvalidateRect(hUsersEditPass, NULL, TRUE);
    if (hBtnUserShowPass != NULL) {
        InvalidateRect(hBtnUserShowPass, NULL, TRUE);
    }
    InvalidateRect(hUsersComboRole, NULL, TRUE);
    if (g_hwnd_users != NULL && IsWindow(g_hwnd_users)) {
        InvalidateRect(g_hwnd_users, NULL, FALSE);
    }
}

static void populate_users_listview(int select_member_id, int reload_form) {
    if (hUsersList == NULL || !IsWindow(hUsersList)) {
        return;
    }
    g_users_populating = 1;
    SendMessageA(hUsersList, WM_SETREDRAW, FALSE, 0);
    ListView_DeleteAllItems(hUsersList);

    int select_row = -1;
    for (int i = 0; i < g_member_count; i++) {
        const Member *m = &g_members[i];
        int borrowed = 0;
        int overdue = 0;
        count_member_books(g_avl_root, m->id, &borrowed, &overdue);
        int queued = queue_count_by_member(&g_res_queue, m->id);

        char id_str[16];
        char name_str[MAX_USERNAME];
        char role_str[16];
        char pass_str[MAX_USERNAME];
        char borrow_str[24];
        char overdue_str[24];
        char queue_str[28];

        snprintf(id_str, sizeof(id_str), "%d", m->id);
        strncpy(name_str, m->username, sizeof(name_str) - 1);
        name_str[sizeof(name_str) - 1] = '\0';
        snprintf(role_str, sizeof(role_str), "%s", role_label(m->role));
        if (g_users_show_passwords && can_view_member_password(&g_active_member, m)) {
            strncpy(pass_str, m->password, sizeof(pass_str) - 1);
            pass_str[sizeof(pass_str) - 1] = '\0';
        } else {
            snprintf(pass_str, sizeof(pass_str), "******");
        }
        snprintf(borrow_str, sizeof(borrow_str), "%d kitap", borrowed);
        if (overdue > 0) {
            snprintf(overdue_str, sizeof(overdue_str), "%d geciken", overdue);
        } else {
            snprintf(overdue_str, sizeof(overdue_str), "0");
        }
        snprintf(queue_str, sizeof(queue_str), "%d rezervasyon", queued);

        LVITEMA item;
        memset(&item, 0, sizeof(item));
        item.mask = LVIF_TEXT | LVIF_PARAM;
        item.iItem = i;
        item.iSubItem = 0;
        item.pszText = id_str;
        item.lParam = (LPARAM)(INT_PTR)m->id;

        int row = (int)SendMessageA(hUsersList, LVM_INSERTITEMA, 0, (LPARAM)&item);
        ListView_SetItemText(hUsersList, row, 1, name_str);
        ListView_SetItemText(hUsersList, row, 2, role_str);
        ListView_SetItemText(hUsersList, row, 3, pass_str);
        ListView_SetItemText(hUsersList, row, 4, borrow_str);
        ListView_SetItemText(hUsersList, row, 5, overdue_str);
        ListView_SetItemText(hUsersList, row, 6, queue_str);

        if (m->id == select_member_id) {
            select_row = row;
        }
    }

    if (select_row == -1 && g_member_count > 0) {
        select_row = 0;
        g_users_selected_id = g_members[0].id;
    } else if (select_row >= 0) {
        g_users_selected_id = select_member_id;
    } else {
        g_users_selected_id = -1;
    }

    if (select_row >= 0) {
        ListView_SetItemState(hUsersList, select_row, LVIS_SELECTED | LVIS_FOCUSED, LVIS_SELECTED | LVIS_FOCUSED);
    }

    SendMessageA(hUsersList, WM_SETREDRAW, TRUE, 0);
    InvalidateRect(hUsersList, NULL, TRUE);
    g_users_populating = 0;

    update_users_detail_panel(g_users_selected_id);
    if (reload_form) {
        load_user_into_form(g_users_selected_id);
    }
}

static void refresh_users_window(void) {
    if (g_hwnd_users == NULL || !IsWindow(g_hwnd_users)) {
        return;
    }
    populate_users_listview(g_users_selected_id, 1);
    InvalidateRect(g_hwnd_users, NULL, FALSE);
}

static LRESULT handle_users_header_customdraw(LPNMCUSTOMDRAW nmcd) {
    const ThemePalette *t = get_theme();
    COLORREF hdr_bg = t->header_bg;
    COLORREF hdr_sep = t->border;
    COLORREF hdr_fg = t->header_fg;

    if (nmcd->dwDrawStage == CDDS_PREPAINT) {
        RECT full_rc;
        GetClientRect(g_hwnd_users_hdr, &full_rc);
        HBRUSH br = CreateSolidBrush(hdr_bg);
        FillRect(nmcd->hdc, &full_rc, br);
        DeleteObject(br);
        HPEN pen = CreatePen(PS_SOLID, 1, hdr_sep);
        HGDIOBJ old_p = SelectObject(nmcd->hdc, pen);
        MoveToEx(nmcd->hdc, full_rc.left, full_rc.bottom - 1, NULL);
        LineTo(nmcd->hdc, full_rc.right, full_rc.bottom - 1);
        SelectObject(nmcd->hdc, old_p);
        DeleteObject(pen);
        return CDRF_NOTIFYITEMDRAW | CDRF_NOTIFYPOSTPAINT;
    }
    if (nmcd->dwDrawStage == CDDS_POSTPAINT) {
        RECT full_rc;
        GetClientRect(g_hwnd_users_hdr, &full_rc);
        int cnt = (int)SendMessageA(g_hwnd_users_hdr, HDM_GETITEMCOUNT, 0, 0);
        int fill_left = 0;
        if (cnt > 0) {
            RECT last_rc;
            if (SendMessageA(g_hwnd_users_hdr, HDM_GETITEMRECT, (WPARAM)(cnt - 1), (LPARAM)&last_rc)) {
                fill_left = last_rc.right;
            }
        }
        if (fill_left < full_rc.right) {
            RECT tail_rc = {fill_left, full_rc.top, full_rc.right, full_rc.bottom};
            HBRUSH br = CreateSolidBrush(hdr_bg);
            FillRect(nmcd->hdc, &tail_rc, br);
            DeleteObject(br);
            HPEN pen = CreatePen(PS_SOLID, 1, hdr_sep);
            HGDIOBJ old_p = SelectObject(nmcd->hdc, pen);
            MoveToEx(nmcd->hdc, tail_rc.left, tail_rc.bottom - 1, NULL);
            LineTo(nmcd->hdc, tail_rc.right, tail_rc.bottom - 1);
            SelectObject(nmcd->hdc, old_p);
            DeleteObject(pen);
        }
        return CDRF_DODEFAULT;
    }
    if (nmcd->dwDrawStage == CDDS_ITEMPREPAINT) {
        HBRUSH br = CreateSolidBrush(hdr_bg);
        FillRect(nmcd->hdc, &nmcd->rc, br);
        DeleteObject(br);

        HPEN pen = CreatePen(PS_SOLID, 1, hdr_sep);
        HGDIOBJ old_p = SelectObject(nmcd->hdc, pen);
        MoveToEx(nmcd->hdc, nmcd->rc.left, nmcd->rc.bottom - 1, NULL);
        LineTo(nmcd->hdc, nmcd->rc.right, nmcd->rc.bottom - 1);
        MoveToEx(nmcd->hdc, nmcd->rc.right - 1, nmcd->rc.top + 4, NULL);
        LineTo(nmcd->hdc, nmcd->rc.right - 1, nmcd->rc.bottom - 4);
        SelectObject(nmcd->hdc, old_p);
        DeleteObject(pen);

        char htext[64] = "";
        HDITEMA hdi;
        memset(&hdi, 0, sizeof(hdi));
        hdi.mask = HDI_TEXT;
        hdi.pszText = htext;
        hdi.cchTextMax = sizeof(htext);
        SendMessageA(g_hwnd_users_hdr, HDM_GETITEMA, (WPARAM)nmcd->dwItemSpec, (LPARAM)&hdi);

        RECT trc = nmcd->rc;
        trc.left += 8;
        trc.right -= 4;
        SetBkMode(nmcd->hdc, TRANSPARENT);
        SetTextColor(nmcd->hdc, hdr_fg);
        HGDIOBJ old_f = SelectObject(nmcd->hdc, g_font_badge);
        DrawTextA(nmcd->hdc, htext, -1, &trc, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
        SelectObject(nmcd->hdc, old_f);
        return CDRF_SKIPDEFAULT;
    }
    return CDRF_DODEFAULT;
}

static LRESULT handle_users_list_customdraw(LPNMLVCUSTOMDRAW lplvcd) {
    if (lplvcd->nmcd.dwDrawStage == CDDS_PREPAINT) {
        return CDRF_NOTIFYITEMDRAW;
    }
    if (lplvcd->nmcd.dwDrawStage == CDDS_ITEMPREPAINT) {
        return CDRF_NOTIFYSUBITEMDRAW;
    }
    if (lplvcd->nmcd.dwDrawStage == (CDDS_ITEMPREPAINT | CDDS_SUBITEM)) {
        const ThemePalette *t = get_theme();
        int row = (int)lplvcd->nmcd.dwItemSpec;
        int col = lplvcd->iSubItem;
        int member_id = (int)(INT_PTR)lplvcd->nmcd.lItemlParam;
        int idx = find_member_index_by_id(member_id);
        int is_sel = (ListView_GetItemState(hUsersList, row, LVIS_SELECTED) & LVIS_SELECTED) != 0;

        COLORREF zebra_bg = (row % 2 == 0) ? t->input : t->zebra;
        COLORREF text_fg = t->text_main;
        COLORREF muted_fg = t->text_muted;

        if (col == 2 && idx != -1) {
            if (g_members[idx].role == ROLE_MAIN_ADMIN) {
                lplvcd->clrTextBk = t->tint_mid_bg;
                lplvcd->clrText = t->status_mid;
            } else if (g_members[idx].role == ROLE_ADMIN) {
                lplvcd->clrTextBk = t->tint_info_bg;
                lplvcd->clrText = t->status_info;
            } else {
                lplvcd->clrTextBk = t->tint_good_bg;
                lplvcd->clrText = t->status_good;
            }
            SelectObject(lplvcd->nmcd.hdc, g_font_badge);
        } else if (col == 3 && idx != -1) {
            int revealed = g_users_show_passwords && can_view_member_password(&g_active_member, &g_members[idx]);
            if (is_sel) {
                lplvcd->clrTextBk = t->row_sel;
                lplvcd->clrText = revealed ? text_fg : muted_fg;
            } else {
                lplvcd->clrTextBk = zebra_bg;
                lplvcd->clrText = revealed ? text_fg : muted_fg;
            }
            SelectObject(lplvcd->nmcd.hdc, g_font_mono);
        } else if (col == 5 && idx != -1) {
            int borrowed = 0;
            int overdue = 0;
            count_member_books(g_avl_root, member_id, &borrowed, &overdue);
            if (overdue > 0) {
                lplvcd->clrTextBk = t->tint_bad_bg;
                lplvcd->clrText = t->status_bad;
                SelectObject(lplvcd->nmcd.hdc, g_font_badge);
            } else {
                lplvcd->clrTextBk = is_sel ? t->row_sel : zebra_bg;
                lplvcd->clrText = muted_fg;
                SelectObject(lplvcd->nmcd.hdc, g_font_ui);
            }
        } else {
            if (is_sel) {
                lplvcd->clrTextBk = t->row_sel;
                lplvcd->clrText = text_fg;
            } else {
                lplvcd->clrTextBk = zebra_bg;
                lplvcd->clrText = (col == 0) ? muted_fg : text_fg;
            }
            SelectObject(lplvcd->nmcd.hdc, (col == 1) ? g_font_bold : g_font_ui);
        }
        return CDRF_NEWFONT;
    }
    return CDRF_DODEFAULT;
}

static void paint_users_status_bar(HDC hdc, int client_w, int client_h) {
    int bar_y = client_h - 42;
    int bar_w = client_w - 36;
    if (bar_w < 100) {
        bar_w = 100;
    }
    paint_custom_status_bar(hdc, 18, bar_y, bar_w, g_users_status_text, g_users_status_kind);
}

static void layout_users_window(HWND hwnd, int w, int h) {
    if (hwnd == NULL || w <= 0 || h <= 0 || hUsersList == NULL) {
        return;
    }
    int full_w = w - 36;
    int status_y = h - 42;
    int bot_h = 276;
    int bot_y = status_y - 12 - bot_h;
    int top_y = 16;
    int top_h = bot_y - 14 - top_y;
    if (top_h < 140) {
        top_h = 140;
    }

    int left_w = (full_w - 16) / 2;
    if (left_w < 430) {
        left_w = 430;
    } else if (left_w > 520) {
        left_w = 520;
    }
    int right_x = 18 + left_w + 16;
    int right_w = (w - 18) - right_x;
    int inp_w = left_w - 150;
    if (inp_w < 180) {
        inp_w = 180;
    }

    MoveWindow(hBtnUserTogglePass, w - 18 - 10 - 178, 21, 178, 24, TRUE);
    MoveWindow(hUsersList, 28, 50, full_w - 20, top_h - 46, TRUE);
    resize_users_list_columns();

    MoveWindow(hUsersLblName, 34, bot_y + 60, 110, 20, TRUE);
    MoveWindow(hUsersEditName, 160, bot_y + 60, inp_w - 20, 20, TRUE);

    MoveWindow(hUsersLblPass, 34, bot_y + 102, 110, 20, TRUE);
    MoveWindow(hUsersEditPass, 160, bot_y + 102, inp_w - 82, 20, TRUE);
    MoveWindow(hBtnUserShowPass, 150 + inp_w - 64, bot_y + 100, 58, 24, TRUE);

    MoveWindow(hUsersLblRole, 34, bot_y + 144, 110, 20, TRUE);
    MoveWindow(hUsersComboRole, 150, bot_y + 138, inp_w, 160, TRUE);

    int btn_w = (left_w - 32 - 12) / 2;
    int bx2 = 34 + btn_w + 12;
    int btn_w2 = (18 + left_w - 16) - bx2;
    MoveWindow(hBtnUserAdd, 34, bot_y + 184, btn_w, 34, TRUE);
    MoveWindow(hBtnUserSave, bx2, bot_y + 184, btn_w2, 34, TRUE);
    MoveWindow(hBtnUserDel, 34, bot_y + 228, btn_w, 34, TRUE);
    MoveWindow(hBtnUserClear, bx2, bot_y + 228, btn_w2, 34, TRUE);

    MoveWindow(hUsersDetail, right_x + 22, bot_y + 44, right_w - 44, bot_h - 64, TRUE);
}

static LRESULT CALLBACK UsersWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_GETMINMAXINFO:
            set_min_track_size(hwnd, lParam, 860, 550);
            return 0;
        case WM_SIZE:
            if (wParam != SIZE_MINIMIZED) {
                layout_users_window(hwnd, (int)LOWORD(lParam), (int)HIWORD(lParam));
                refresh_window_tree(hwnd);
            }
            return 0;
        case WM_EXITSIZEMOVE:
            refresh_window_tree(hwnd);
            return 0;
        case WM_ERASEBKGND:
            return 1;
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC hdc_screen = BeginPaint(hwnd, &ps);
            RECT rc;
            GetClientRect(hwnd, &rc);
            int w = rc.right;
            int h = rc.bottom;

            HDC mem_dc = CreateCompatibleDC(hdc_screen);
            HBITMAP mem_bmp = (mem_dc != NULL) ? CreateCompatibleBitmap(hdc_screen, w, h) : NULL;
            HDC hdc = (mem_dc != NULL && mem_bmp != NULL) ? mem_dc : hdc_screen;
            HGDIOBJ old_bmp = (hdc == mem_dc) ? SelectObject(mem_dc, mem_bmp) : NULL;

            FillRect(hdc, &rc, g_brush_bg);
            const ThemePalette *t = get_theme();
            COLORREF card_bg = t->card;
            COLORREF card_bd = t->border;
            COLORREF txt_sub = t->text_muted;
            COLORREF focus_col = t->focus;
            HWND focused = GetFocus();

            int full_w = w - 36;
            int status_y = h - 42;
            int bot_h = 276;
            int bot_y = status_y - 12 - bot_h;
            int top_y = 16;
            int top_h = bot_y - 14 - top_y;
            if (top_h < 140) {
                top_h = 140;
            }
            int left_w = (full_w - 16) / 2;
            if (left_w < 430) {
                left_w = 430;
            } else if (left_w > 520) {
                left_w = 520;
            }
            int right_x = 18 + left_w + 16;
            int right_w = (w - 18) - right_x;
            int inp_w = left_w - 150;
            if (inp_w < 180) {
                inp_w = 180;
            }

            draw_elevated_card(hdc, 18, top_y, full_w, top_h, card_bg, card_bd, 14);
            draw_elevated_card(hdc, 18, bot_y, left_w, bot_h, card_bg, card_bd, 14);
            draw_elevated_card(hdc, right_x, bot_y, right_w, bot_h, card_bg, card_bd, 14);

            SetBkMode(hdc, TRANSPARENT);
            HGDIOBJ old_f = SelectObject(hdc, g_font_bold);
            SetTextColor(hdc, t->text_main);

            char top_hdr[128];
            snprintf(top_hdr, sizeof(top_hdr),
                     "KAYITLI KULLANICI HESAPLARI (%d / %d)  -  Oturum Yetkisi: %s",
                     g_member_count, MAX_MEMBERS, role_label(g_active_member.role));
            RECT r_top = {32, 26, w - 18 - 10 - 178 - 12, 46};
            DrawTextA(hdc, top_hdr, -1, &r_top, DT_LEFT | DT_SINGLELINE | DT_END_ELLIPSIS);

            RECT r_form = {34, bot_y + 10, 18 + left_w - 12, bot_y + 30};
            DrawTextA(hdc, "HESAP EKLE / DUZENLE / SIL", -1, &r_form, DT_LEFT | DT_SINGLELINE | DT_END_ELLIPSIS);

            RECT r_det = {right_x + 16, bot_y + 10, right_x + right_w - 14, bot_y + 30};
            DrawTextA(hdc, "SECILI KULLANICI OZETI (ODUNC & KUYRUK)", -1, &r_det, DT_LEFT | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);

            SelectObject(hdc, g_font_small);
            SetTextColor(hdc, txt_sub);
            char sel_sub[128];
            int sidx = find_member_index_by_id(g_users_selected_id);
            if (sidx != -1 && g_users_form_locked == 1) {
                snprintf(sel_sub, sizeof(sel_sub),
                         "Secili: ID:%d (%s)  |  Yetki disi (Yeni hesap icin 'Formu Temizle')",
                         g_members[sidx].id, g_members[sidx].username);
            } else if (sidx != -1 && g_users_form_locked == 2) {
                snprintf(sel_sub, sizeof(sel_sub),
                         "Secili: ID:%d (%s)  |  Kendi hesabiniz: Yalnizca sifre degistirilebilir",
                         g_members[sidx].id, g_members[sidx].username);
            } else if (sidx != -1) {
                snprintf(sel_sub, sizeof(sel_sub),
                         "Secili: ID:%d (%s)  |  Sifre bos birakilirsa mevcut sifre korunur",
                         g_members[sidx].id, g_members[sidx].username);
            } else {
                snprintf(sel_sub, sizeof(sel_sub), "Yeni hesap ekleyin veya listeden bir kullanici secin");
            }
            RECT r_sub = {34, bot_y + 30, 18 + left_w - 12, bot_y + 48};
            DrawTextA(hdc, sel_sub, -1, &r_sub, DT_LEFT | DT_SINGLELINE | DT_END_ELLIPSIS);
            SelectObject(hdc, old_f);

            draw_input_frame(hdc, 150, bot_y + 54, inp_w, 32, 8, focused == hUsersEditName, focus_col);
            draw_input_frame(hdc, 150, bot_y + 96, inp_w, 32, 8, focused == hUsersEditPass, focus_col);
            draw_input_frame(hdc, right_x + 14, bot_y + 38, right_w - 28, bot_h - 52, 10, 0, focus_col);

            paint_users_status_bar(hdc, w, h);

            if (hdc == mem_dc) {
                BitBlt(hdc_screen, 0, 0, rc.right, rc.bottom, mem_dc, 0, 0, SRCCOPY);
                SelectObject(mem_dc, old_bmp);
            }
            if (mem_bmp != NULL) {
                DeleteObject(mem_bmp);
            }
            if (mem_dc != NULL) {
                DeleteDC(mem_dc);
            }
            EndPaint(hwnd, &ps);
            return 0;
        }
        case WM_MEASUREITEM: {
            LPMEASUREITEMSTRUCT mis = (LPMEASUREITEMSTRUCT)lParam;
            if (mis->CtlType == ODT_COMBOBOX) {
                mis->itemHeight = 24;
                return TRUE;
            }
            break;
        }
        case WM_SETCURSOR: {
            HWND hTarget = (HWND)wParam;
            if (hTarget != g_hovered_btn && (hTarget == hwnd || IsChild(hwnd, hTarget))) {
                HWND prev = g_hovered_btn;
                g_hovered_btn = is_styled_button(hTarget) ? hTarget : NULL;
                if (prev != NULL && IsWindow(prev)) {
                    InvalidateRect(prev, NULL, FALSE);
                }
                if (g_hovered_btn != NULL) {
                    InvalidateRect(g_hovered_btn, NULL, FALSE);
                    TRACKMOUSEEVENT tme;
                    tme.cbSize = sizeof(TRACKMOUSEEVENT);
                    tme.dwFlags = TME_LEAVE;
                    tme.hwndTrack = hwnd;
                    tme.dwHoverTime = 0;
                    TrackMouseEvent(&tme);
                }
            }
            if (is_styled_button(hTarget)) {
                SetCursor(LoadCursorA(NULL, IDC_HAND));
                return TRUE;
            }
            break;
        }
        case WM_MOUSELEAVE:
            if (g_hovered_btn != NULL) {
                HWND prev = g_hovered_btn;
                g_hovered_btn = NULL;
                if (IsWindow(prev)) {
                    InvalidateRect(prev, NULL, FALSE);
                }
            }
            return 0;
        case WM_DRAWITEM: {
            LPDRAWITEMSTRUCT dis = (LPDRAWITEMSTRUCT)lParam;
            if (dis->CtlType == ODT_COMBOBOX) {
                handle_draw_combobox(dis);
                return TRUE;
            }
            if (dis->CtlType == ODT_BUTTON) {
                COLORREF pcol = ((int)dis->CtlID == IDC_BTN_USER_SHOW_PASS)
                                ? get_input_bg_color()
                                : get_card_bg_color();
                handle_draw_button(dis, pcol);
                return TRUE;
            }
            break;
        }
        case WM_CTLCOLORSTATIC: {
            HDC hdc = (HDC)wParam;
            HWND hCtrl = (HWND)lParam;
            const ThemePalette *t = get_theme();
            if (hCtrl == hUsersDetail) {
                SetTextColor(hdc, t->text_main);
                SetBkColor(hdc, t->input);
                return (LRESULT)g_brush_input;
            }
            if (hCtrl == hUsersEditName || hCtrl == hUsersEditPass) {
                SetTextColor(hdc, t->disabled_fg);
                SetBkColor(hdc, t->input);
                return (LRESULT)g_brush_input;
            }
            SetTextColor(hdc, t->text_main);
            SetBkColor(hdc, t->card);
            return (LRESULT)g_brush_card;
        }
        case WM_CTLCOLOREDIT: {
            HDC hdc = (HDC)wParam;
            const ThemePalette *t = get_theme();
            SetTextColor(hdc, t->text_main);
            SetBkColor(hdc, t->input);
            return (LRESULT)g_brush_input;
        }
        case WM_CTLCOLORLISTBOX: {
            HDC hdc = (HDC)wParam;
            const ThemePalette *t = get_theme();
            SetTextColor(hdc, t->text_main);
            SetBkColor(hdc, t->input);
            return (LRESULT)g_brush_input;
        }
        case WM_NOTIFY: {
            LPNMHDR nmhdr = (LPNMHDR)lParam;
            if (nmhdr->hwndFrom == g_hwnd_users_hdr && nmhdr->code == NM_CUSTOMDRAW) {
                return handle_users_header_customdraw((LPNMCUSTOMDRAW)lParam);
            }
            if (nmhdr->idFrom == IDC_USERS_LIST) {
                if (nmhdr->code == NM_CUSTOMDRAW) {
                    return handle_users_list_customdraw((LPNMLVCUSTOMDRAW)lParam);
                }
                if (nmhdr->code == LVN_ITEMCHANGED && !g_users_populating) {
                    LPNMLISTVIEW pnmv = (LPNMLISTVIEW)lParam;
                    if ((pnmv->uChanged & LVIF_STATE) != 0 && (pnmv->uNewState & LVIS_SELECTED) != 0) {
                        LVITEMA item;
                        memset(&item, 0, sizeof(item));
                        item.mask = LVIF_PARAM;
                        item.iItem = pnmv->iItem;
                        if (SendMessageA(hUsersList, LVM_GETITEMA, 0, (LPARAM)&item)) {
                            g_users_selected_id = (int)(INT_PTR)item.lParam;
                            update_users_detail_panel(g_users_selected_id);
                            load_user_into_form(g_users_selected_id);
                        }
                    }
                    return 0;
                }
            }
            break;
        }
        case WM_COMMAND: {
            int id = LOWORD(wParam);
            int code = HIWORD(wParam);

            if (id == IDC_USERS_COMBO_ROLE &&
                (code == CBN_DROPDOWN || code == CBN_CLOSEUP || code == CBN_SELCHANGE)) {
                InvalidateRect(hUsersComboRole, NULL, FALSE);
                return 0;
            }
            if ((code == EN_SETFOCUS || code == EN_KILLFOCUS) &&
                (id == IDC_USERS_EDIT_NAME || id == IDC_USERS_EDIT_PASS)) {
                InvalidateRect(hwnd, NULL, FALSE);
                InvalidateRect((HWND)lParam, NULL, TRUE);
                return 0;
            }

            switch (id) {
                case IDC_BTN_USER_TOGGLE_PASS:
                    g_users_show_passwords = !g_users_show_passwords;
                    update_users_toggle_btn_style();
                    if (hBtnUserTogglePass != NULL && IsWindow(hBtnUserTogglePass)) {
                        SetWindowTextA(hBtnUserTogglePass,
                                       g_users_show_passwords ? "[X] Sifreleri Goster" : "[ ] Sifreleri Goster");
                        InvalidateRect(hBtnUserTogglePass, NULL, FALSE);
                    }
                    populate_users_listview(g_users_selected_id, 0);
                    set_users_status(
                        g_users_show_passwords
                            ? "Yetkiniz dahilindeki hesaplarin sifreleri gosteriliyor (yetki disi hesaplar gizli)."
                            : "Tablodaki tum sifreler gizlendi.",
                        STATUS_INFO);
                    break;

                case IDC_BTN_USER_SHOW_PASS:
                    if (g_users_form_locked == 1) {
                        break;
                    }
                    g_users_pass_visible = !g_users_pass_visible;
                    SendMessageA(hUsersEditPass, EM_SETPASSWORDCHAR, g_users_pass_visible ? 0 : g_pass_char, 0);
                    SetWindowTextA(hBtnUserShowPass, g_users_pass_visible ? "Gizle" : "Goster");
                    InvalidateRect(hUsersEditPass, NULL, TRUE);
                    break;

                case IDC_BTN_USER_CLEAR:
                    g_users_form_locked = 0;
                    reset_users_password_visibility();
                    EnableWindow(hUsersEditName, TRUE);
                    EnableWindow(hUsersEditPass, TRUE);
                    if (hBtnUserShowPass != NULL) {
                        EnableWindow(hBtnUserShowPass, TRUE);
                    }
                    EnableWindow(hUsersComboRole, TRUE);
                    SetWindowTextA(hUsersEditName, "");
                    SetWindowTextA(hUsersEditPass, "");
                    set_users_role_combo_options(member_is_main_admin(&g_active_member), 0, ROLE_MEMBER);
                    InvalidateRect(hUsersEditName, NULL, TRUE);
                    InvalidateRect(hUsersEditPass, NULL, TRUE);
                    if (hBtnUserShowPass != NULL) {
                        InvalidateRect(hBtnUserShowPass, NULL, TRUE);
                    }
                    InvalidateRect(hwnd, NULL, FALSE);
                    SetFocus(hUsersEditName);
                    set_users_status("Form temizlendi. Yeni hesap bilgilerini girip 'Yeni Hesap Ekle'ye basin.", STATUS_INFO);
                    break;

                case IDC_BTN_USER_ADD: {
                    if (!member_is_staff(&g_active_member)) {
                        break;
                    }
                    if (g_users_form_locked) {
                        set_users_status("Yeni hesap eklemek icin once 'Formu Temizle' butonuna tiklayin.", STATUS_WARN);
                        break;
                    }
                    if (g_member_count >= MAX_MEMBERS) {
                        set_users_status("Maksimum uye kapasitesine ulasildi!", STATUS_ERR);
                        MessageBoxA(hwnd, "Maksimum uye kapasitesine ulasildi. Yeni hesap eklenemiyor.", "Kapasite Dolu", MB_OK | MB_ICONERROR);
                        break;
                    }

                    char uname[MAX_USERNAME];
                    char pass[MAX_USERNAME];
                    GetWindowTextA(hUsersEditName, uname, sizeof(uname));
                    GetWindowTextA(hUsersEditPass, pass, sizeof(pass));
                    int role_sel = (int)SendMessageA(hUsersComboRole, CB_GETCURSEL, 0, 0);
                    int new_role = (role_sel == 1) ? ROLE_ADMIN : ((role_sel == 2) ? ROLE_MAIN_ADMIN : ROLE_MEMBER);

                    if (new_role == ROLE_MAIN_ADMIN) {
                        set_users_status("YETKI ENGELI: Yeni Main Admin hesabi olusturulamaz.", STATUS_ERR);
                        MessageBoxA(hwnd, "Sistemde yeni Main Admin hesabi olusturulamaz.", "Yetki Engeli", MB_OK | MB_ICONERROR);
                        break;
                    }
                    if (!member_is_main_admin(&g_active_member) && new_role >= ROLE_ADMIN) {
                        set_users_status("YETKI ENGELI: Admin hesaplari yalnizca Uye olusturabilir.", STATUS_ERR);
                        MessageBoxA(hwnd, "Normal Admin hesaplari yalnizca Uye hesabi ekleyebilir; Admin/Main Admin yetkisi veremez.", "Yetki Engeli", MB_OK | MB_ICONERROR);
                        break;
                    }

                    if (is_blank_str(uname) || pass[0] == '\0') {
                        set_users_status("Yeni hesap icin kullanici adi ve sifre bos birakilamaz.", STATUS_WARN);
                        SetFocus(is_blank_str(uname) ? hUsersEditName : hUsersEditPass);
                        break;
                    }
                    if (has_invalid_csv_chars(uname) || has_invalid_csv_chars(pass)) {
                        set_users_status("Kullanici adi ve sifre virgul (,) veya satir sonu iceremez.", STATUS_ERR);
                        break;
                    }

                    int duplicate = 0;
                    for (int i = 0; i < g_member_count; i++) {
                        if (strcmp(g_members[i].username, uname) == 0) {
                            duplicate = 1;
                            break;
                        }
                    }
                    if (duplicate) {
                        set_users_status("Bu kullanici adi zaten kayitli. Farkli bir ad secin.", STATUS_ERR);
                        SetFocus(hUsersEditName);
                        SendMessageA(hUsersEditName, EM_SETSEL, 0, -1);
                        break;
                    }

                    if (new_role == ROLE_ADMIN) {
                        int ans = MessageBoxA(
                            hwnd,
                            "Bu yeni hesaba Admin yetkisi vermek istediginize emin misiniz?\n\nAdmin hesaplar kitap yonetimi ve Uye hesaplari yonetimi yapabilir.",
                            "Admin Yetkisi Onayi",
                            MB_YESNO | MB_ICONQUESTION | MB_DEFBUTTON2);
                        if (ans != IDYES) {
                            set_users_status("Admin hesap ekleme islemi iptal edildi.", STATUS_INFO);
                            break;
                        }
                    }

                    int new_id = get_next_member_id();
                    g_members[g_member_count].id = new_id;
                    strncpy(g_members[g_member_count].username, uname, MAX_USERNAME - 1);
                    g_members[g_member_count].username[MAX_USERNAME - 1] = '\0';
                    strncpy(g_members[g_member_count].password, pass, MAX_USERNAME - 1);
                    g_members[g_member_count].password[MAX_USERNAME - 1] = '\0';
                    g_members[g_member_count].role = new_role;
                    g_member_count++;

                    csv_save_members(MEMBERS_FILE, g_members, g_member_count);
                    populate_users_listview(new_id, 1);
                    refresh_kpi_area();
                    InvalidateRect(hwnd, NULL, FALSE);

                    char msg[192];
                    snprintf(msg, sizeof(msg), "Yeni hesap eklendi: [ID:%d] %s (%s).",
                             new_id, uname, role_label(new_role));
                    set_users_status(msg, STATUS_OK);
                    set_status_ex(msg, STATUS_OK);
                    break;
                }

                case IDC_BTN_USER_SAVE: {
                    if (!member_is_staff(&g_active_member)) {
                        break;
                    }
                    int idx = find_member_index_by_id(g_users_selected_id);
                    if (idx == -1) {
                        set_users_status("Duzenlemek icin once tablodan bir kullanici secin.", STATUS_WARN);
                        break;
                    }

                    Member *target = &g_members[idx];
                    if (!can_edit_member(&g_active_member, target)) {
                        set_users_status("YETKI ENGELI: Bu hesabi duzenleme yetkiniz yok.", STATUS_ERR);
                        MessageBoxA(
                            hwnd,
                            member_is_main_admin(&g_active_member)
                                ? "Baska bir Main Admin hesabini duzenleyemezsiniz."
                                : "Admin hesaplari yalnizca Uye hesaplarini duzenleyebilir ve kendi sifresini degistirebilir.\nBaska Admin veya Main Admin hesaplarinda degisiklik yapamazsiniz.",
                            "Yetkisiz Islem",
                            MB_OK | MB_ICONERROR);
                        break;
                    }

                    char uname[MAX_USERNAME];
                    char pass[MAX_USERNAME];
                    GetWindowTextA(hUsersEditName, uname, sizeof(uname));
                    GetWindowTextA(hUsersEditPass, pass, sizeof(pass));

                    if (!member_is_main_admin(&g_active_member) && target->id == g_active_member.id) {
                        if (pass[0] == '\0') {
                            set_users_status("Kendi sifrenizi guncellemek icin sifre alani bos birakilamaz.", STATUS_WARN);
                            SetFocus(hUsersEditPass);
                            break;
                        }
                        if (has_invalid_csv_chars(pass)) {
                            set_users_status("Sifre virgul (,) veya satir sonu iceremez.", STATUS_ERR);
                            SetFocus(hUsersEditPass);
                            break;
                        }
                        strncpy(target->password, pass, MAX_USERNAME - 1);
                        target->password[MAX_USERNAME - 1] = '\0';
                        g_active_member = *target;
                        csv_save_members(MEMBERS_FILE, g_members, g_member_count);
                        populate_users_listview(target->id, 1);
                        InvalidateRect(hwnd, NULL, FALSE);

                        char msg[192];
                        snprintf(msg, sizeof(msg), "Kendi sifreniz basariyla guncellendi: [ID:%d] %s.",
                                 target->id, target->username);
                        set_users_status(msg, STATUS_OK);
                        set_status_ex(msg, STATUS_OK);
                        break;
                    }

                    int role_sel = (int)SendMessageA(hUsersComboRole, CB_GETCURSEL, 0, 0);
                    int new_role = target->role;
                    if (member_is_main_admin(&g_active_member)) {
                        if (target->id == g_active_member.id) {
                            new_role = ROLE_MAIN_ADMIN;
                        } else if (role_sel == 0) {
                            new_role = ROLE_MEMBER;
                        } else if (role_sel == 1) {
                            new_role = ROLE_ADMIN;
                        } else {
                            new_role = ROLE_MAIN_ADMIN;
                        }
                    } else {
                        new_role = (role_sel == 0) ? ROLE_MEMBER : ROLE_ADMIN;
                    }

                    if (is_blank_str(uname)) {
                        set_users_status("Kullanici adi bos birakilamaz.", STATUS_WARN);
                        SetFocus(hUsersEditName);
                        break;
                    }
                    if (has_invalid_csv_chars(uname) || (pass[0] != '\0' && has_invalid_csv_chars(pass))) {
                        set_users_status("Kullanici adi ve sifre virgul (,) veya satir sonu iceremez.", STATUS_ERR);
                        break;
                    }

                    int duplicate = 0;
                    for (int i = 0; i < g_member_count; i++) {
                        if (i != idx && strcmp(g_members[i].username, uname) == 0) {
                            duplicate = 1;
                            break;
                        }
                    }
                    if (duplicate) {
                        set_users_status("Bu kullanici adi baska bir uyede kayitli.", STATUS_ERR);
                        SetFocus(hUsersEditName);
                        SendMessageA(hUsersEditName, EM_SETSEL, 0, -1);
                        break;
                    }

                    if (target->id == g_active_member.id && new_role != target->role) {
                        set_users_status("GUVENLIK: Kendi Main Admin yetkinizi dusuremezsiniz!", STATUS_ERR);
                        MessageBoxA(hwnd, "Oturumu acik olan kendi Main Admin yetkinizi kaldiramazsiniz.", "Yetki Engeli", MB_OK | MB_ICONERROR);
                        break;
                    }
                    if (target->id != g_active_member.id && new_role == ROLE_MAIN_ADMIN) {
                        set_users_status("YETKI ENGELI: Yeni Main Admin atanamaz.", STATUS_ERR);
                        MessageBoxA(hwnd, "Baska bir hesaba Main Admin rolunu atayamazsiniz.", "Yetki Engeli", MB_OK | MB_ICONERROR);
                        break;
                    }
                    if (!member_is_main_admin(&g_active_member) && new_role >= ROLE_ADMIN) {
                        set_users_status("YETKI ENGELI: Admin hesaplari Admin/Main Admin yetkisi veremez.", STATUS_ERR);
                        MessageBoxA(hwnd, "Normal Admin hesaplari baska bir kullaniciya Admin veya Main Admin yetkisi veremez.", "Yetki Engeli", MB_OK | MB_ICONERROR);
                        break;
                    }
                    if (target->role == ROLE_MEMBER && new_role == ROLE_ADMIN) {
                        int ans = MessageBoxA(
                            hwnd,
                            "Secili standart uyeyi Admin rolune yukseltmek istediginize emin misiniz?",
                            "Admin Yetkisi Onayi",
                            MB_YESNO | MB_ICONQUESTION | MB_DEFBUTTON2);
                        if (ans != IDYES) {
                            set_users_status("Admin yukseltme islemi iptal edildi.", STATUS_INFO);
                            SendMessageA(hUsersComboRole, CB_SETCURSEL, 0, 0);
                            InvalidateRect(hUsersComboRole, NULL, FALSE);
                            break;
                        }
                    }

                    int pass_changed = (pass[0] != '\0' && strcmp(target->password, pass) != 0);
                    char old_uname[MAX_USERNAME];
                    strncpy(old_uname, target->username, MAX_USERNAME - 1);
                    old_uname[MAX_USERNAME - 1] = '\0';

                    strncpy(target->username, uname, MAX_USERNAME - 1);
                    target->username[MAX_USERNAME - 1] = '\0';
                    if (pass[0] != '\0') {
                        strncpy(target->password, pass, MAX_USERNAME - 1);
                        target->password[MAX_USERNAME - 1] = '\0';
                    }
                    target->role = new_role;

                    if (strcmp(old_uname, target->username) != 0) {
                        sync_history_username_gui(target->id, target->username);
                    }

                    if (target->id == g_active_member.id) {
                        g_active_member = *target;
                        refresh_window_tree(g_hwnd_main);
                        refresh_profile_window();
                        refresh_history_window();
                    }

                    csv_save_members(MEMBERS_FILE, g_members, g_member_count);
                    populate_users_listview(target->id, 1);
                    refresh_book_list();
                    InvalidateRect(hwnd, NULL, FALSE);

                    char msg[192];
                    snprintf(msg, sizeof(msg), "Hesap guncellendi: [ID:%d] %s (%s)%s.",
                             target->id, target->username, role_label(target->role),
                             pass_changed ? " - Sifre degistirildi" : "");
                    set_users_status(msg, STATUS_OK);
                    set_status_ex(msg, STATUS_OK);
                    break;
                }

                case IDC_BTN_USER_DEL: {
                    if (!member_is_staff(&g_active_member)) {
                        break;
                    }
                    int idx = find_member_index_by_id(g_users_selected_id);
                    if (idx == -1) {
                        set_users_status("Silmek icin once tablodan bir kullanici secin.", STATUS_WARN);
                        break;
                    }

                    Member target = g_members[idx];
                    if (target.id == g_active_member.id) {
                        set_users_status("GUVENLIK: Oturumu acik olan kendi hesabinizi silemezsiniz!", STATUS_ERR);
                        MessageBoxA(hwnd, "Oturumu acik olan kendi hesabinizi silemezsiniz.", "Silme Engellendi", MB_OK | MB_ICONERROR);
                        break;
                    }
                    if (target.role == ROLE_MAIN_ADMIN) {
                        set_users_status("GUVENLIK: Main Admin hesabi silinemez!", STATUS_ERR);
                        MessageBoxA(hwnd, "Main Admin hesabi koruma altindadir ve silinemez.", "Silme Engellendi", MB_OK | MB_ICONERROR);
                        break;
                    }
                    if (!can_delete_member(&g_active_member, &target)) {
                        set_users_status("YETKI ENGELI: Normal Admin hesaplari yalnizca Uye hesaplarini silebilir.", STATUS_ERR);
                        MessageBoxA(hwnd, "Admin hesaplari yalnizca Uye hesaplarini silebilir.\nAdmin ve Main Admin hesaplarini silemezsiniz.", "Yetkisiz Islem", MB_OK | MB_ICONERROR);
                        break;
                    }

                    int borrowed = 0;
                    int overdue = 0;
                    count_member_books(g_avl_root, target.id, &borrowed, &overdue);
                    if (borrowed > 0) {
                        char err[256];
                        snprintf(err, sizeof(err),
                                 "'%s' uzerinde iade edilmemis %d adet kitap (%d geciken) bulunuyor.\nKitaplar iade edilmeden hesap silinemez.",
                                 target.username, borrowed, overdue);
                        set_users_status("ENGEL: Uzerinde odunc kitap bulunan kullanici silinemez.", STATUS_ERR);
                        MessageBoxA(hwnd, err, "Odunc Kitap Engeli", MB_OK | MB_ICONERROR);
                        break;
                    }

                    int res_count = queue_count_by_member(&g_res_queue, target.id);
                    if (res_count > 0) {
                        char warn[320];
                        snprintf(warn, sizeof(warn),
                                 "'%s' (ID:%d) kullanicisinin bekleme kuyrugunda %d adet rezervasyonu var.\n\nHesap silinirse bu rezervasyon kayitlari da kuyruktan temizlenecek. Devam edilsin mi?",
                                 target.username, target.id, res_count);
                        int ans = MessageBoxA(hwnd, warn, "Kuyruk Rezervasyonu Uyarisi", MB_YESNO | MB_ICONWARNING | MB_DEFBUTTON2);
                        if (ans != IDYES) {
                            set_users_status("Kullanici silme islemi iptal edildi.", STATUS_INFO);
                            break;
                        }
                        queue_remove_by_member(&g_res_queue, target.id);
                        csv_save_reservations(RESERVATIONS_FILE, &g_res_queue);
                    } else {
                        char conf[256];
                        snprintf(conf, sizeof(conf),
                                 "'%s' (ID:%d) kullanici hesabini kalici olarak silmek istediginize emin misiniz?",
                                 target.username, target.id);
                        int ans = MessageBoxA(hwnd, conf, "Kullanici Silme Onayi", MB_YESNO | MB_ICONQUESTION | MB_DEFBUTTON2);
                        if (ans != IDYES) {
                            set_users_status("Kullanici silme islemi iptal edildi.", STATUS_INFO);
                            break;
                        }
                    }

                    for (int i = idx; i < g_member_count - 1; i++) {
                        g_members[i] = g_members[i + 1];
                    }
                    g_member_count--;
                    csv_save_members(MEMBERS_FILE, g_members, g_member_count);

                    populate_users_listview(-1, 1);
                    refresh_book_list();
                    refresh_profile_window();
                    InvalidateRect(hwnd, NULL, FALSE);

                    char msg[192];
                    if (res_count > 0) {
                        snprintf(msg, sizeof(msg), "'%s' silindi ve %d kuyruk rezervasyonu temizlendi.", target.username, res_count);
                    } else {
                        snprintf(msg, sizeof(msg), "'%s' (ID:%d) hesabi basariyla silindi.", target.username, target.id);
                    }
                    set_users_status(msg, STATUS_WARN);
                    set_status_ex(msg, STATUS_WARN);
                    break;
                }
            }
            return 0;
        }
        case WM_CLOSE:
            if (g_hovered_btn != NULL && IsChild(hwnd, g_hovered_btn)) {
                g_hovered_btn = NULL;
            }
            if (g_hovered_combo == hUsersComboRole) {
                g_hovered_combo = NULL;
            }
            g_hwnd_users = NULL;
            g_hwnd_users_hdr = NULL;
            hUsersList = NULL;
            hUsersDetail = NULL;
            hUsersEditName = NULL;
            hUsersEditPass = NULL;
            hBtnUserShowPass = NULL;
            hUsersComboRole = NULL;
            hBtnUserTogglePass = NULL;
            hUsersLblName = NULL;
            hUsersLblPass = NULL;
            hUsersLblRole = NULL;
            hBtnUserAdd = NULL;
            hBtnUserSave = NULL;
            hBtnUserDel = NULL;
            hBtnUserClear = NULL;
            g_users_pass_visible = 0;
            g_users_show_passwords = 0;
            g_users_form_locked = 0;
            g_users_selected_id = -1;
            DestroyWindow(hwnd);
            return 0;
    }
    return DefWindowProcA(hwnd, msg, wParam, lParam);
}

static void open_users_window(void) {
    if (!member_is_staff(&g_active_member)) {
        return;
    }
    if (g_hwnd_users != NULL && IsWindow(g_hwnd_users)) {
        SetForegroundWindow(g_hwnd_users);
        refresh_users_window();
        return;
    }

    HINSTANCE hInst = GetModuleHandleA(NULL);
    DWORD style = WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN | WS_VISIBLE;
    DWORD ex_style = WS_EX_CONTROLPARENT;
    RECT wrc = {0, 0, 960, 610};
    AdjustWindowRectEx(&wrc, style, FALSE, ex_style);

    char win_title[96];
    snprintf(win_title, sizeof(win_title), "Kullanici Yonetimi (%s)", role_label(g_active_member.role));

    g_hwnd_users = CreateWindowExA(
        ex_style, "KutuphaneUsersClass",
        win_title,
        style,
        CW_USEDEFAULT, CW_USEDEFAULT,
        wrc.right - wrc.left, wrc.bottom - wrc.top,
        g_hwnd_main, NULL, hInst, NULL);
    if (g_hwnd_users == NULL) {
        return;
    }

    g_users_show_passwords = 0;
    g_users_form_locked = 0;
    update_users_toggle_btn_style();

    hBtnUserTogglePass = CreateWindowExA(
        0, "BUTTON", "[ ] Sifreleri Goster",
        WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_OWNERDRAW,
        754, 21, 178, 24, g_hwnd_users, (HMENU)(INT_PTR)IDC_BTN_USER_TOGGLE_PASS, hInst, NULL);
    SendMessageA(hBtnUserTogglePass, WM_SETFONT, (WPARAM)g_font_small, TRUE);

    hUsersList = CreateWindowExA(
        0, WC_LISTVIEWA, "",
        WS_CHILD | WS_VISIBLE | WS_TABSTOP | LVS_REPORT | LVS_SINGLESEL | LVS_SHOWSELALWAYS,
        28, 50, 904, 204, g_hwnd_users, (HMENU)(INT_PTR)IDC_USERS_LIST, hInst, NULL);
    SendMessageA(hUsersList, WM_SETFONT, (WPARAM)g_font_ui, TRUE);
    ListView_SetExtendedListViewStyle(hUsersList, LVS_EX_FULLROWSELECT | LVS_EX_DOUBLEBUFFER);
    g_hwnd_users_hdr = ListView_GetHeader(hUsersList);
    if (g_himl_row != NULL) {
        ListView_SetImageList(hUsersList, g_himl_row, LVSIL_SMALL);
    }

    LVCOLUMNA col;
    memset(&col, 0, sizeof(col));
    col.mask = LVCF_TEXT | LVCF_WIDTH | LVCF_SUBITEM;

    col.pszText = "ID"; col.cx = 44; col.iSubItem = 0;
    SendMessageA(hUsersList, LVM_INSERTCOLUMNA, 0, (LPARAM)&col);
    col.pszText = "Kullanici Adi"; col.cx = 166; col.iSubItem = 1;
    SendMessageA(hUsersList, LVM_INSERTCOLUMNA, 1, (LPARAM)&col);
    col.pszText = "Rol"; col.cx = 104; col.iSubItem = 2;
    SendMessageA(hUsersList, LVM_INSERTCOLUMNA, 2, (LPARAM)&col);
    col.pszText = "Sifre"; col.cx = 138; col.iSubItem = 3;
    SendMessageA(hUsersList, LVM_INSERTCOLUMNA, 3, (LPARAM)&col);
    col.pszText = "Odunc Kitap"; col.cx = 134; col.iSubItem = 4;
    SendMessageA(hUsersList, LVM_INSERTCOLUMNA, 4, (LPARAM)&col);
    col.pszText = "Geciken Kitap"; col.cx = 134; col.iSubItem = 5;
    SendMessageA(hUsersList, LVM_INSERTCOLUMNA, 5, (LPARAM)&col);
    col.pszText = "Kuyruk Rezervasyon"; col.cx = 162; col.iSubItem = 6;
    SendMessageA(hUsersList, LVM_INSERTCOLUMNA, 6, (LPARAM)&col);

    hUsersLblName = CreateWindowExA(0, "STATIC", "Kullanici Adi:", WS_CHILD | WS_VISIBLE, 34, 340, 110, 20, g_hwnd_users, NULL, hInst, NULL);
    hUsersEditName = CreateWindowExA(0, "EDIT", "", WS_CHILD | WS_VISIBLE | WS_TABSTOP | ES_AUTOHSCROLL, 160, 340, 282, 20, g_hwnd_users, (HMENU)(INT_PTR)IDC_USERS_EDIT_NAME, hInst, NULL);
    SendMessageA(hUsersEditName, EM_SETLIMITTEXT, MAX_USERNAME - 1, 0);

    hUsersLblPass = CreateWindowExA(0, "STATIC", "Sifre:", WS_CHILD | WS_VISIBLE, 34, 382, 110, 20, g_hwnd_users, NULL, hInst, NULL);
    hUsersEditPass = CreateWindowExA(0, "EDIT", "", WS_CHILD | WS_VISIBLE | WS_TABSTOP | ES_PASSWORD | ES_AUTOHSCROLL, 160, 382, 220, 20, g_hwnd_users, (HMENU)(INT_PTR)IDC_USERS_EDIT_PASS, hInst, NULL);
    SendMessageA(hUsersEditPass, EM_SETLIMITTEXT, MAX_USERNAME - 1, 0);
    SendMessageA(hUsersEditPass, EM_SETPASSWORDCHAR, g_pass_char, 0);

    hBtnUserShowPass = CreateWindowExA(0, "BUTTON", "Goster", WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_OWNERDRAW, 388, 380, 58, 24, g_hwnd_users, (HMENU)(INT_PTR)IDC_BTN_USER_SHOW_PASS, hInst, NULL);

    hUsersLblRole = CreateWindowExA(0, "STATIC", "Hesap Rolu:", WS_CHILD | WS_VISIBLE, 34, 424, 110, 20, g_hwnd_users, NULL, hInst, NULL);
    hUsersComboRole = CreateWindowExA(0, "COMBOBOX", "", WS_CHILD | WS_VISIBLE | WS_TABSTOP | CBS_DROPDOWNLIST | CBS_OWNERDRAWFIXED | CBS_HASSTRINGS | WS_VSCROLL, 150, 418, 302, 160, g_hwnd_users, (HMENU)(INT_PTR)IDC_USERS_COMBO_ROLE, hInst, NULL);
    SendMessageA(hUsersComboRole, CB_SETITEMHEIGHT, (WPARAM)-1, 24);
    attach_combo_subclass(hUsersComboRole);
    set_users_role_combo_options(member_is_main_admin(&g_active_member), 0, ROLE_MEMBER);

    hBtnUserAdd = CreateWindowExA(0, "BUTTON", "Yeni Hesap Ekle", WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_OWNERDRAW, 34, 464, 202, 34, g_hwnd_users, (HMENU)(INT_PTR)IDC_BTN_USER_ADD, hInst, NULL);
    hBtnUserSave = CreateWindowExA(0, "BUTTON", "Secili Hesabi Guncelle", WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_OWNERDRAW, 248, 464, 204, 34, g_hwnd_users, (HMENU)(INT_PTR)IDC_BTN_USER_SAVE, hInst, NULL);
    hBtnUserDel = CreateWindowExA(0, "BUTTON", "Secili Hesabi Sil", WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_OWNERDRAW, 34, 508, 202, 34, g_hwnd_users, (HMENU)(INT_PTR)IDC_BTN_USER_DEL, hInst, NULL);
    hBtnUserClear = CreateWindowExA(0, "BUTTON", "Formu Temizle", WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_OWNERDRAW, 248, 508, 204, 34, g_hwnd_users, (HMENU)(INT_PTR)IDC_BTN_USER_CLEAR, hInst, NULL);

    hUsersDetail = CreateWindowExA(
        0, "EDIT", "",
        WS_CHILD | WS_VISIBLE | WS_VSCROLL | ES_MULTILINE | ES_READONLY | ES_AUTOVSCROLL,
        508, 324, 412, 212, g_hwnd_users, (HMENU)(INT_PTR)IDC_USERS_DETAIL, hInst, NULL);

    SendMessageA(hUsersLblName, WM_SETFONT, (WPARAM)g_font_bold, TRUE);
    SendMessageA(hUsersEditName, WM_SETFONT, (WPARAM)g_font_ui, TRUE);
    SendMessageA(hUsersLblPass, WM_SETFONT, (WPARAM)g_font_bold, TRUE);
    SendMessageA(hUsersEditPass, WM_SETFONT, (WPARAM)g_font_ui, TRUE);
    SendMessageA(hBtnUserShowPass, WM_SETFONT, (WPARAM)g_font_small, TRUE);
    SendMessageA(hUsersLblRole, WM_SETFONT, (WPARAM)g_font_bold, TRUE);
    SendMessageA(hUsersComboRole, WM_SETFONT, (WPARAM)g_font_ui, TRUE);
    SendMessageA(hBtnUserAdd, WM_SETFONT, (WPARAM)g_font_bold, TRUE);
    SendMessageA(hBtnUserSave, WM_SETFONT, (WPARAM)g_font_bold, TRUE);
    SendMessageA(hBtnUserDel, WM_SETFONT, (WPARAM)g_font_bold, TRUE);
    SendMessageA(hBtnUserClear, WM_SETFONT, (WPARAM)g_font_bold, TRUE);
    SendMessageA(hUsersDetail, WM_SETFONT, (WPARAM)g_font_mono, TRUE);

    RECT crc;
    GetClientRect(g_hwnd_users, &crc);
    layout_users_window(g_hwnd_users, crc.right, crc.bottom);

    g_users_pass_visible = 0;
    set_users_status(
        member_is_main_admin(&g_active_member)
            ? "Main Admin yetkisi: Tum Uye ve Admin hesaplarini yonetebilir ve sifrelerini gorebilirsiniz."
            : "Admin yetkisi: Uye hesaplarini yonetebilir, kendi sifrenizi gorup degistirebilirsiniz.",
        STATUS_INFO);
    populate_users_listview(g_active_member.id, 1);

    apply_dark_titlebar(g_hwnd_users);
    apply_users_list_theme();
    apply_combo_theme(hUsersComboRole);
    apply_scrollbar_theme(hUsersDetail);
    refresh_window_tree(g_hwnd_users);
    SetFocus(hUsersList);
}

static LRESULT handle_generic_header_customdraw(HWND hHdr, LPNMCUSTOMDRAW nmcd) {
    const ThemePalette *t = get_theme();
    COLORREF hdr_bg = t->header_bg;
    COLORREF hdr_sep = t->border;
    COLORREF hdr_fg = t->header_fg;

    if (nmcd->dwDrawStage == CDDS_PREPAINT) {
        RECT full_rc;
        GetClientRect(hHdr, &full_rc);
        HBRUSH br = CreateSolidBrush(hdr_bg);
        FillRect(nmcd->hdc, &full_rc, br);
        DeleteObject(br);
        HPEN pen = CreatePen(PS_SOLID, 1, hdr_sep);
        HGDIOBJ old_p = SelectObject(nmcd->hdc, pen);
        MoveToEx(nmcd->hdc, full_rc.left, full_rc.bottom - 1, NULL);
        LineTo(nmcd->hdc, full_rc.right, full_rc.bottom - 1);
        SelectObject(nmcd->hdc, old_p);
        DeleteObject(pen);
        return CDRF_NOTIFYITEMDRAW | CDRF_NOTIFYPOSTPAINT;
    }
    if (nmcd->dwDrawStage == CDDS_POSTPAINT) {
        RECT full_rc;
        GetClientRect(hHdr, &full_rc);
        int cnt = (int)SendMessageA(hHdr, HDM_GETITEMCOUNT, 0, 0);
        int fill_left = 0;
        if (cnt > 0) {
            RECT last_rc;
            if (SendMessageA(hHdr, HDM_GETITEMRECT, (WPARAM)(cnt - 1), (LPARAM)&last_rc)) {
                fill_left = last_rc.right;
            }
        }
        if (fill_left < full_rc.right) {
            RECT tail_rc = {fill_left, full_rc.top, full_rc.right, full_rc.bottom};
            HBRUSH br = CreateSolidBrush(hdr_bg);
            FillRect(nmcd->hdc, &tail_rc, br);
            DeleteObject(br);
            HPEN pen = CreatePen(PS_SOLID, 1, hdr_sep);
            HGDIOBJ old_p = SelectObject(nmcd->hdc, pen);
            MoveToEx(nmcd->hdc, tail_rc.left, tail_rc.bottom - 1, NULL);
            LineTo(nmcd->hdc, tail_rc.right, tail_rc.bottom - 1);
            SelectObject(nmcd->hdc, old_p);
            DeleteObject(pen);
        }
        return CDRF_DODEFAULT;
    }
    if (nmcd->dwDrawStage == CDDS_ITEMPREPAINT) {
        HBRUSH br = CreateSolidBrush(hdr_bg);
        FillRect(nmcd->hdc, &nmcd->rc, br);
        DeleteObject(br);

        HPEN pen = CreatePen(PS_SOLID, 1, hdr_sep);
        HGDIOBJ old_p = SelectObject(nmcd->hdc, pen);
        MoveToEx(nmcd->hdc, nmcd->rc.left, nmcd->rc.bottom - 1, NULL);
        LineTo(nmcd->hdc, nmcd->rc.right, nmcd->rc.bottom - 1);
        MoveToEx(nmcd->hdc, nmcd->rc.right - 1, nmcd->rc.top + 4, NULL);
        LineTo(nmcd->hdc, nmcd->rc.right - 1, nmcd->rc.bottom - 4);
        SelectObject(nmcd->hdc, old_p);
        DeleteObject(pen);

        char htext[64] = "";
        HDITEMA hdi;
        memset(&hdi, 0, sizeof(hdi));
        hdi.mask = HDI_TEXT;
        hdi.pszText = htext;
        hdi.cchTextMax = sizeof(htext);
        SendMessageA(hHdr, HDM_GETITEMA, (WPARAM)nmcd->dwItemSpec, (LPARAM)&hdi);

        RECT trc = nmcd->rc;
        trc.left += 8;
        trc.right -= 4;
        SetBkMode(nmcd->hdc, TRANSPARENT);
        SetTextColor(nmcd->hdc, hdr_fg);
        HGDIOBJ old_f = SelectObject(nmcd->hdc, g_font_badge);
        DrawTextA(nmcd->hdc, htext, -1, &trc, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
        SelectObject(nmcd->hdc, old_f);
        return CDRF_SKIPDEFAULT;
    }
    return CDRF_DODEFAULT;
}

static void apply_generic_listview_theme(HWND hList, HWND hHdr) {
    if (hList == NULL || !IsWindow(hList)) {
        return;
    }
    const ThemePalette *t = get_theme();
    ListView_SetBkColor(hList, t->input);
    ListView_SetTextBkColor(hList, t->input);
    ListView_SetTextColor(hList, t->text_main);
    apply_scrollbar_theme(hList);
    InvalidateRect(hList, NULL, TRUE);
    if (hHdr != NULL && IsWindow(hHdr)) {
        InvalidateRect(hHdr, NULL, TRUE);
    }
}

static void paint_custom_status_bar(HDC hdc, int x, int y, int w, const char *text, int kind) {
    const ThemePalette *t = get_theme();
    COLORREF bg = t->status_bg;
    COLORREF bd = t->border;
    COLORREF accent;
    COLORREF fg;
    if (kind == STATUS_OK) {
        accent = t->status_good;
        fg = t->status_good;
    } else if (kind == STATUS_WARN) {
        accent = t->status_mid;
        fg = t->status_mid;
    } else if (kind == STATUS_ERR) {
        accent = t->status_bad;
        fg = t->status_bad;
    } else {
        accent = t->nav_accent;
        fg = t->status_fg;
    }

    draw_elevated_card(hdc, x, y, w, 28, bg, bd, 8);
    draw_round_card(hdc, x + 6, y + 6, 4, 16, accent, accent, 3);
    SetBkMode(hdc, TRANSPARENT);
    SetTextColor(hdc, fg);
    HGDIOBJ old_f = SelectObject(hdc, g_font_badge);
    RECT rc = {x + 18, y, x + w - 10, y + 28};
    DrawTextA(hdc, text, -1, &rc, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
    SelectObject(hdc, old_f);
}

static void process_loan_return_gui(HWND parent_hwnd, Book *b, int loan_idx, char *status_out, size_t status_size) {
    if (b == NULL || loan_idx < 0 || loan_idx >= g_loan_count) {
        return;
    }
    ActiveLoan closed = g_loans[loan_idx];
    char info[256] = "";
    int late = loan_overdue_days(&closed);
    int fine = loan_fine_tl(&closed);
    if (late > 0) {
        snprintf(info, sizeof(info),
                 "DIKKAT: %d gun gecikme tespit edildi (Limit: %d gun)!\nGecikme Cezasi: %d TL\n\n",
                 late, loan_due_limit(&closed), fine);
    }

    record_return_history_gui(b, &closed);

    for (int i = loan_idx; i < g_loan_count - 1; i++) {
        g_loans[i] = g_loans[i + 1];
    }
    g_loan_count--;

    int assigned_member = -1;
    int next_member_id = -1;
    while (queue_pop_book_waiter(&g_res_queue, b->id, &next_member_id)) {
        if (loans_find_index(g_loans, g_loan_count, b->id, next_member_id) == -1 &&
            g_loan_count < MAX_LOANS) {
            g_loans[g_loan_count].book_id = b->id;
            g_loans[g_loan_count].member_id = next_member_id;
            g_loans[g_loan_count].days_borrowed = 0;
            g_loans[g_loan_count].extended = 0;
            g_loan_count++;
            assigned_member = next_member_id;
            break;
        }
    }

    sync_book_summary_from_loans(b);
    csv_save_loans(LOANS_FILE, g_loans, g_loan_count);
    csv_save_books(BOOKS_FILE, g_avl_root);
    csv_save_reservations(RESERVATIONS_FILE, &g_res_queue);

    if (assigned_member != -1) {
        char full_msg[512];
        if (member_is_staff(&g_active_member)) {
            snprintf(full_msg, sizeof(full_msg),
                     "%sKitap iade alindi, okuma gecmisine eklendi ve bekleme kuyrugundaki #%d - %s adina otomatik atandi!",
                     info, assigned_member, find_member_name(assigned_member));
        } else {
            snprintf(full_msg, sizeof(full_msg),
                     "%sKitap iade alindi, okuma gecmisine eklendi ve bekleme kuyrugundaki siradaki uyeye otomatik atandi!",
                     info);
        }
        MessageBoxA(parent_hwnd, full_msg, "Iade ve Otomatik Atama", MB_OK | MB_ICONINFORMATION);
        if (status_out != NULL && status_size > 0) {
            snprintf(status_out, status_size, "Kitap iade edildi, gecmise eklendi ve siradaki uyeye atandi.");
        }
    } else {
        char full_msg[512];
        snprintf(full_msg, sizeof(full_msg),
                 "%s'%s' basariyla iade edildi, okuma gecmisine eklendi ve rafa kaldirildi.",
                 info, b->title);
        MessageBoxA(parent_hwnd, full_msg, "Iade Basarili", MB_OK | MB_ICONINFORMATION);
        if (status_out != NULL && status_size > 0) {
            snprintf(status_out, status_size, "'%s' iade edildi ve okuma gecmisine eklendi.", b->title);
        }
    }

    refresh_book_list();
    refresh_users_window();
    refresh_profile_window();
    refresh_history_window();
}

static void set_hist_status(const char *msg, int kind) {
    strncpy(g_hist_status_text, msg, sizeof(g_hist_status_text) - 1);
    g_hist_status_text[sizeof(g_hist_status_text) - 1] = '\0';
    g_hist_status_kind = kind;
    if (g_hwnd_history != NULL && IsWindow(g_hwnd_history)) {
        RECT crc;
        GetClientRect(g_hwnd_history, &crc);
        RECT rc = {0, crc.bottom - 46, crc.right, crc.bottom};
        InvalidateRect(g_hwnd_history, &rc, FALSE);
    }
}

static int get_selected_history_index(void) {
    if (hHistList == NULL || !IsWindow(hHistList)) {
        return -1;
    }
    int sel = ListView_GetNextItem(hHistList, -1, LVNI_SELECTED);
    if (sel == -1) {
        return -1;
    }
    LVITEMA item;
    memset(&item, 0, sizeof(item));
    item.mask = LVIF_PARAM;
    item.iItem = sel;
    if (SendMessageA(hHistList, LVM_GETITEMA, 0, (LPARAM)&item)) {
        int hidx = (int)(INT_PTR)item.lParam;
        if (hidx >= 0 && hidx < g_history_count) {
            return hidx;
        }
    }
    return -1;
}

static void populate_history_listview(int keep_hist_idx) {
    if (hHistList == NULL || !IsWindow(hHistList)) {
        return;
    }
    SendMessageA(hHistList, WM_SETREDRAW, FALSE, 0);
    ListView_DeleteAllItems(hHistList);

    int row_idx = 0;
    int select_row = -1;
    for (int i = g_history_count - 1; i >= 0; i--) {
        const ReadHistory *h = &g_history[i];
        if (h->member_id != g_active_member.id) {
            continue;
        }
        char id_str[16];
        char title_str[MAX_TITLE];
        char author_str[MAX_AUTHOR];
        char days_str[20];
        char date_str[MAX_DATE];
        char fine_str[24];
        char rate_str[16];

        snprintf(id_str, sizeof(id_str), "%d", h->book_id);
        strncpy(title_str, h->book_title, sizeof(title_str) - 1);
        title_str[sizeof(title_str) - 1] = '\0';
        strncpy(author_str, h->book_author, sizeof(author_str) - 1);
        author_str[sizeof(author_str) - 1] = '\0';
        snprintf(days_str, sizeof(days_str), "%d gun", h->days_held);
        strncpy(date_str, h->return_date, sizeof(date_str) - 1);
        date_str[sizeof(date_str) - 1] = '\0';
        snprintf(fine_str, sizeof(fine_str), "%d TL", h->fine_paid);
        if (h->rating >= 1 && h->rating <= 5) {
            snprintf(rate_str, sizeof(rate_str), "%d / 5", h->rating);
        } else {
            snprintf(rate_str, sizeof(rate_str), "-");
        }

        LVITEMA item;
        memset(&item, 0, sizeof(item));
        item.mask = LVIF_TEXT | LVIF_PARAM;
        item.iItem = row_idx;
        item.iSubItem = 0;
        item.pszText = id_str;
        item.lParam = (LPARAM)(INT_PTR)i;

        int row = (int)SendMessageA(hHistList, LVM_INSERTITEMA, 0, (LPARAM)&item);
        ListView_SetItemText(hHistList, row, 1, title_str);
        ListView_SetItemText(hHistList, row, 2, author_str);
        ListView_SetItemText(hHistList, row, 3, days_str);
        ListView_SetItemText(hHistList, row, 4, date_str);
        ListView_SetItemText(hHistList, row, 5, fine_str);
        ListView_SetItemText(hHistList, row, 6, rate_str);

        if (i == keep_hist_idx) {
            select_row = row;
        }
        row_idx++;
    }

    if (select_row == -1 && row_idx > 0) {
        select_row = 0;
    }
    if (select_row >= 0) {
        ListView_SetItemState(hHistList, select_row, LVIS_SELECTED | LVIS_FOCUSED, LVIS_SELECTED | LVIS_FOCUSED);
    }

    SendMessageA(hHistList, WM_SETREDRAW, TRUE, 0);
    InvalidateRect(hHistList, NULL, TRUE);

    int sel_idx = get_selected_history_index();
    if (hHistComboRate != NULL && IsWindow(hHistComboRate)) {
        int rsel = 4;
        if (sel_idx != -1 && g_history[sel_idx].rating >= 1 && g_history[sel_idx].rating <= 5) {
            rsel = g_history[sel_idx].rating - 1;
        }
        SendMessageA(hHistComboRate, CB_SETCURSEL, (WPARAM)rsel, 0);
        InvalidateRect(hHistComboRate, NULL, FALSE);
    }
}

static void refresh_history_window(void) {
    if (g_hwnd_history == NULL || !IsWindow(g_hwnd_history)) {
        return;
    }
    int cur = get_selected_history_index();
    populate_history_listview(cur);
    InvalidateRect(g_hwnd_history, NULL, FALSE);
}

static LRESULT handle_hist_list_customdraw(LPNMLVCUSTOMDRAW lplvcd) {
    if (lplvcd->nmcd.dwDrawStage == CDDS_PREPAINT) {
        return CDRF_NOTIFYITEMDRAW;
    }
    if (lplvcd->nmcd.dwDrawStage == CDDS_ITEMPREPAINT) {
        return CDRF_NOTIFYSUBITEMDRAW;
    }
    if (lplvcd->nmcd.dwDrawStage == (CDDS_ITEMPREPAINT | CDDS_SUBITEM)) {
        const ThemePalette *t = get_theme();
        int row = (int)lplvcd->nmcd.dwItemSpec;
        int col = lplvcd->iSubItem;
        int hidx = (int)(INT_PTR)lplvcd->nmcd.lItemlParam;
        int is_sel = (ListView_GetItemState(hHistList, row, LVIS_SELECTED) & LVIS_SELECTED) != 0;

        COLORREF zebra_bg = (row % 2 == 0) ? t->input : t->zebra;
        COLORREF text_fg = t->text_main;
        COLORREF muted_fg = t->text_muted;

        if (col == 5 && hidx >= 0 && hidx < g_history_count && g_history[hidx].fine_paid > 0) {
            lplvcd->clrTextBk = t->tint_bad_bg;
            lplvcd->clrText = t->status_bad;
            SelectObject(lplvcd->nmcd.hdc, g_font_badge);
        } else if (col == 6 && hidx >= 0 && hidx < g_history_count && g_history[hidx].rating >= 1) {
            int r = g_history[hidx].rating;
            if (r >= 4) {
                lplvcd->clrTextBk = t->tint_good_bg;
                lplvcd->clrText = t->status_good;
            } else if (r >= 3) {
                lplvcd->clrTextBk = t->tint_mid_bg;
                lplvcd->clrText = t->status_mid;
            } else {
                lplvcd->clrTextBk = t->tint_bad_bg;
                lplvcd->clrText = t->status_bad;
            }
            SelectObject(lplvcd->nmcd.hdc, g_font_badge);
        } else {
            if (is_sel) {
                lplvcd->clrTextBk = t->row_sel;
                lplvcd->clrText = text_fg;
            } else {
                lplvcd->clrTextBk = zebra_bg;
                lplvcd->clrText = (col == 0 || col == 4 || col == 6) ? muted_fg : text_fg;
            }
            SelectObject(lplvcd->nmcd.hdc, (col == 1) ? g_font_bold : g_font_ui);
        }
        return CDRF_NEWFONT;
    }
    return CDRF_DODEFAULT;
}

static void layout_history_window(HWND hwnd, int w, int h) {
    if (hwnd == NULL || w <= 0 || h <= 0 || hHistList == NULL) {
        return;
    }
    int full_w = w - 36;
    int status_y = h - 40;
    int act_h = 84;
    int act_y = status_y - 12 - act_h;
    int top_y = 16;
    int top_h = act_y - 14 - top_y;
    if (top_h < 140) {
        top_h = 140;
    }

    MoveWindow(hHistList, 28, 52, full_w - 20, top_h - 48, TRUE);
    resize_hist_list_columns();

    int ry = act_y + 36;
    MoveWindow(hHistLblRate, 32, ry + 6, 46, 20, TRUE);
    MoveWindow(hHistComboRate, 82, ry, 142, 160, TRUE);

    int rem = (w - 32) - 236 - 24;
    if (rem < 360) {
        rem = 360;
    }
    int bw1 = (rem * 24) / 100;
    int bw2 = (rem * 34) / 100;
    int bw3 = rem - bw1 - bw2;
    int bx = 236;
    MoveWindow(hBtnHistRate, bx, ry, bw1, 32, TRUE);
    bx += bw1 + 12;
    MoveWindow(hBtnHistSimilar, bx, ry, bw2, 32, TRUE);
    bx += bw2 + 12;
    MoveWindow(hBtnHistBorrow, bx, ry, bw3, 32, TRUE);
}

static LRESULT CALLBACK HistoryWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_GETMINMAXINFO:
            set_min_track_size(hwnd, lParam, 760, 420);
            return 0;
        case WM_SIZE:
            if (wParam != SIZE_MINIMIZED) {
                layout_history_window(hwnd, (int)LOWORD(lParam), (int)HIWORD(lParam));
                refresh_window_tree(hwnd);
            }
            return 0;
        case WM_EXITSIZEMOVE:
            refresh_window_tree(hwnd);
            return 0;
        case WM_ERASEBKGND:
            return 1;
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC hdc_screen = BeginPaint(hwnd, &ps);
            RECT rc;
            GetClientRect(hwnd, &rc);
            int w = rc.right;
            int h = rc.bottom;

            HDC mem_dc = CreateCompatibleDC(hdc_screen);
            HBITMAP mem_bmp = (mem_dc != NULL) ? CreateCompatibleBitmap(hdc_screen, w, h) : NULL;
            HDC hdc = (mem_dc != NULL && mem_bmp != NULL) ? mem_dc : hdc_screen;
            HGDIOBJ old_bmp = (hdc == mem_dc) ? SelectObject(mem_dc, mem_bmp) : NULL;

            FillRect(hdc, &rc, g_brush_bg);
            const ThemePalette *t = get_theme();
            COLORREF card_bg = t->card;
            COLORREF card_bd = t->border;

            int full_w = w - 36;
            int status_y = h - 40;
            int act_h = 84;
            int act_y = status_y - 12 - act_h;
            int top_y = 16;
            int top_h = act_y - 14 - top_y;
            if (top_h < 140) {
                top_h = 140;
            }

            draw_elevated_card(hdc, 18, top_y, full_w, top_h, card_bg, card_bd, 14);
            draw_elevated_card(hdc, 18, act_y, full_w, act_h, card_bg, card_bd, 14);

            SetBkMode(hdc, TRANSPARENT);
            HGDIOBJ old_f = SelectObject(hdc, g_font_bold);
            SetTextColor(hdc, t->text_main);

            char top_hdr[128];
            snprintf(top_hdr, sizeof(top_hdr),
                     "OKUDUGUM KITAPLAR GECMISI (%s - Toplam %d Kayit)",
                     g_active_member.username, count_member_history(g_active_member.id));
            RECT r_top = {32, 26, w - 32, 46};
            DrawTextA(hdc, top_hdr, -1, &r_top, DT_LEFT | DT_SINGLELINE | DT_END_ELLIPSIS);

            RECT r_act = {32, act_y + 10, w - 32, act_y + 28};
            DrawTextA(hdc, "SECILI OKUNMUS KITAP ISLEMLERI", -1, &r_act, DT_LEFT | DT_SINGLELINE);
            SelectObject(hdc, old_f);

            paint_custom_status_bar(hdc, 18, status_y, full_w, g_hist_status_text, g_hist_status_kind);

            if (hdc == mem_dc) {
                BitBlt(hdc_screen, 0, 0, rc.right, rc.bottom, mem_dc, 0, 0, SRCCOPY);
                SelectObject(mem_dc, old_bmp);
            }
            if (mem_bmp != NULL) {
                DeleteObject(mem_bmp);
            }
            if (mem_dc != NULL) {
                DeleteDC(mem_dc);
            }
            EndPaint(hwnd, &ps);
            return 0;
        }
        case WM_MEASUREITEM: {
            LPMEASUREITEMSTRUCT mis = (LPMEASUREITEMSTRUCT)lParam;
            if (mis->CtlType == ODT_COMBOBOX) {
                mis->itemHeight = 24;
                return TRUE;
            }
            break;
        }
        case WM_SETCURSOR: {
            HWND hTarget = (HWND)wParam;
            if (hTarget != g_hovered_btn && (hTarget == hwnd || IsChild(hwnd, hTarget))) {
                HWND prev = g_hovered_btn;
                g_hovered_btn = is_styled_button(hTarget) ? hTarget : NULL;
                if (prev != NULL && IsWindow(prev)) {
                    InvalidateRect(prev, NULL, FALSE);
                }
                if (g_hovered_btn != NULL) {
                    InvalidateRect(g_hovered_btn, NULL, FALSE);
                    TRACKMOUSEEVENT tme;
                    tme.cbSize = sizeof(TRACKMOUSEEVENT);
                    tme.dwFlags = TME_LEAVE;
                    tme.hwndTrack = hwnd;
                    tme.dwHoverTime = 0;
                    TrackMouseEvent(&tme);
                }
            }
            if (is_styled_button(hTarget)) {
                SetCursor(LoadCursorA(NULL, IDC_HAND));
                return TRUE;
            }
            break;
        }
        case WM_MOUSELEAVE:
            if (g_hovered_btn != NULL) {
                HWND prev = g_hovered_btn;
                g_hovered_btn = NULL;
                if (IsWindow(prev)) {
                    InvalidateRect(prev, NULL, FALSE);
                }
            }
            return 0;
        case WM_DRAWITEM: {
            LPDRAWITEMSTRUCT dis = (LPDRAWITEMSTRUCT)lParam;
            if (dis->CtlType == ODT_COMBOBOX) {
                handle_draw_combobox(dis);
                return TRUE;
            }
            if (dis->CtlType == ODT_BUTTON) {
                handle_draw_button(dis, get_card_bg_color());
                return TRUE;
            }
            break;
        }
        case WM_CTLCOLORSTATIC: {
            HDC hdc = (HDC)wParam;
            const ThemePalette *t = get_theme();
            SetTextColor(hdc, t->text_main);
            SetBkColor(hdc, t->card);
            return (LRESULT)g_brush_card;
        }
        case WM_CTLCOLORLISTBOX: {
            HDC hdc = (HDC)wParam;
            const ThemePalette *t = get_theme();
            SetTextColor(hdc, t->text_main);
            SetBkColor(hdc, t->input);
            return (LRESULT)g_brush_input;
        }
        case WM_NOTIFY: {
            LPNMHDR nmhdr = (LPNMHDR)lParam;
            if (nmhdr->hwndFrom == g_hwnd_hist_hdr && nmhdr->code == NM_CUSTOMDRAW) {
                return handle_generic_header_customdraw(g_hwnd_hist_hdr, (LPNMCUSTOMDRAW)lParam);
            }
            if (nmhdr->idFrom == IDC_HIST_LIST) {
                if (nmhdr->code == NM_CUSTOMDRAW) {
                    return handle_hist_list_customdraw((LPNMLVCUSTOMDRAW)lParam);
                }
                if (nmhdr->code == LVN_ITEMCHANGED) {
                    LPNMLISTVIEW pnmv = (LPNMLISTVIEW)lParam;
                    if ((pnmv->uChanged & LVIF_STATE) != 0 && (pnmv->uNewState & LVIS_SELECTED) != 0) {
                        int hidx = get_selected_history_index();
                        if (hidx != -1 && hHistComboRate != NULL && IsWindow(hHistComboRate)) {
                            int rsel = (g_history[hidx].rating >= 1 && g_history[hidx].rating <= 5)
                                       ? (g_history[hidx].rating - 1) : 4;
                            SendMessageA(hHistComboRate, CB_SETCURSEL, (WPARAM)rsel, 0);
                            InvalidateRect(hHistComboRate, NULL, FALSE);
                        }
                    }
                    return 0;
                }
            }
            break;
        }
        case WM_COMMAND: {
            int id = LOWORD(wParam);
            int code = HIWORD(wParam);
            if (id == IDC_HIST_COMBO_RATE &&
                (code == CBN_DROPDOWN || code == CBN_CLOSEUP || code == CBN_SELCHANGE)) {
                InvalidateRect(hHistComboRate, NULL, FALSE);
                return 0;
            }
            switch (id) {
                case IDC_BTN_HIST_RATE: {
                    int hidx = get_selected_history_index();
                    if (hidx == -1) {
                        set_hist_status("Puan vermek icin once listeden bir kitap secin.", STATUS_WARN);
                        break;
                    }
                    int rsel = (int)SendMessageA(hHistComboRate, CB_GETCURSEL, 0, 0);
                    int rating = (rsel >= 0 && rsel <= 4) ? (rsel + 1) : 5;
                    g_history[hidx].rating = rating;
                    csv_save_history(HISTORY_FILE, g_history, g_history_count);
                    populate_history_listview(hidx);
                    refresh_book_list();
                    char msg[192];
                    snprintf(msg, sizeof(msg), "'%s' icin puaniniz %d / 5 olarak kaydedildi.",
                             g_history[hidx].book_title, rating);
                    set_hist_status(msg, STATUS_OK);
                    break;
                }
                case IDC_BTN_HIST_SIMILAR: {
                    int hidx = get_selected_history_index();
                    if (hidx == -1) {
                        set_hist_status("Benzer kitaplari gormek icin once bir kayit secin.", STATUS_WARN);
                        break;
                    }
                    int bid = g_history[hidx].book_id;
                    if (avl_search(g_avl_root, bid) == NULL) {
                        char warn[256];
                        snprintf(warn, sizeof(warn),
                                 "'%s' (ID:%d) su an kutuphane katalogundan silindigi icin benzer kitap onerisi gosterilemiyor.",
                                 g_history[hidx].book_title, bid);
                        set_hist_status("Bu kitap katalogdan silinmis.", STATUS_WARN);
                        MessageBoxA(hwnd, warn, "Katalogda Bulunamadi", MB_OK | MB_ICONINFORMATION);
                        break;
                    }
                    open_graph_window_for_book(bid);
                    set_hist_status("Dijkstra Kitap Oneri Grafi secili kitap icin acildi.", STATUS_OK);
                    break;
                }
                case IDC_BTN_HIST_BORROW: {
                    int hidx = get_selected_history_index();
                    if (hidx == -1) {
                        set_hist_status("Islem yapmak icin once listeden bir kitap secin.", STATUS_WARN);
                        break;
                    }
                    int bid = g_history[hidx].book_id;
                    Book *b = avl_search(g_avl_root, bid);
                    if (b == NULL) {
                        char warn[256];
                        snprintf(warn, sizeof(warn),
                                 "'%s' (ID:%d) kutuphane katalogundan silinmis, tekrar odunc alinamaz.",
                                 g_history[hidx].book_title, bid);
                        set_hist_status("Kitap katalogdan silindigi icin odunc alinamaz.", STATUS_ERR);
                        MessageBoxA(hwnd, warn, "Kitap Bulunamadi", MB_OK | MB_ICONWARNING);
                        break;
                    }
                    if (loans_find_index(g_loans, g_loan_count, b->id, g_active_member.id) != -1) {
                        set_hist_status("Bu kitabin bir kopyasi su an zaten elinizde bulunmaktadir.", STATUS_WARN);
                        MessageBoxA(hwnd, "Bu kitabin bir kopyasi su an zaten sizin uzerinizde kayitli.\nAyni kitaptan ikinci kopya odunc alinamaz.", "Bilgi", MB_OK | MB_ICONINFORMATION);
                    } else if (book_available_copies(b, g_loans, g_loan_count) > 0) {
                        if (g_loan_count >= MAX_LOANS) {
                            set_hist_status("Maksimum aktif odunc kapasitesine ulasildi.", STATUS_ERR);
                            break;
                        }
                        g_loans[g_loan_count].book_id = b->id;
                        g_loans[g_loan_count].member_id = g_active_member.id;
                        g_loans[g_loan_count].days_borrowed = 0;
                        g_loans[g_loan_count].extended = 0;
                        g_loan_count++;
                        if (queue_remove_member_for_book(&g_res_queue, b->id, g_active_member.id)) {
                            csv_save_reservations(RESERVATIONS_FILE, &g_res_queue);
                        }
                        sync_book_summary_from_loans(b);
                        csv_save_loans(LOANS_FILE, g_loans, g_loan_count);
                        csv_save_books(BOOKS_FILE, g_avl_root);
                        refresh_book_list();
                        refresh_users_window();
                        refresh_profile_window();
                        char msg[192];
                        snprintf(msg, sizeof(msg), "'%s' tekrar uzerinize odunc verildi (15 gun).", b->title);
                        set_hist_status(msg, STATUS_OK);
                        set_status_ex(msg, STATUS_OK);
                    } else if (queue_has_member_for_book(&g_res_queue, b->id, g_active_member.id)) {
                        set_hist_status("Bu kitap icin zaten bekleme kuyrugundasiniz.", STATUS_WARN);
                        MessageBoxA(hwnd, "Bu kitap icin zaten bekleme kuyrugundasiniz.", "Bilgi", MB_OK | MB_ICONINFORMATION);
                    } else {
                        char ask[256];
                        snprintf(ask, sizeof(ask),
                                 "'%s' su an odunc verilemiyor.\nBekleme kuyruguna (FIFO) eklenmek ister misiniz?",
                                 b->title);
                        if (MessageBoxA(hwnd, ask, "Bekleme Kuyruguna Gir", MB_YESNO | MB_ICONQUESTION) == IDYES) {
                            queue_enqueue(&g_res_queue, b->id, g_active_member.id);
                            csv_save_reservations(RESERVATIONS_FILE, &g_res_queue);
                            refresh_kpi_area();
                            refresh_users_window();
                            refresh_profile_window();
                            set_hist_status("Kitap icin FIFO bekleme kuyruguna eklendiniz.", STATUS_OK);
                            set_status_ex("Bekleme kuyruguna (FIFO Queue) kayit eklendi.", STATUS_OK);
                        }
                    }
                    break;
                }
            }
            return 0;
        }
        case WM_CLOSE:
            if (g_hovered_btn != NULL && IsChild(hwnd, g_hovered_btn)) {
                g_hovered_btn = NULL;
            }
            if (g_hovered_combo == hHistComboRate) {
                g_hovered_combo = NULL;
            }
            g_hwnd_history = NULL;
            g_hwnd_hist_hdr = NULL;
            hHistList = NULL;
            hHistComboRate = NULL;
            hHistLblRate = NULL;
            hBtnHistRate = NULL;
            hBtnHistSimilar = NULL;
            hBtnHistBorrow = NULL;
            DestroyWindow(hwnd);
            return 0;
    }
    return DefWindowProcA(hwnd, msg, wParam, lParam);
}

static void open_history_window(void) {
    if (g_hwnd_history != NULL && IsWindow(g_hwnd_history)) {
        SetForegroundWindow(g_hwnd_history);
        refresh_history_window();
        return;
    }
    HINSTANCE hInst = GetModuleHandleA(NULL);
    DWORD style = WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN | WS_VISIBLE;
    RECT wrc = {0, 0, 900, 520};
    AdjustWindowRectEx(&wrc, style, FALSE, 0);

    g_hwnd_history = CreateWindowExA(
        0, "KutuphaneHistoryClass",
        "Okudugum Kitaplar (Okuma Gecmisi)",
        style,
        CW_USEDEFAULT, CW_USEDEFAULT,
        wrc.right - wrc.left, wrc.bottom - wrc.top,
        g_hwnd_main, NULL, hInst, NULL);
    if (g_hwnd_history == NULL) {
        return;
    }

    hHistList = CreateWindowExA(
        0, WC_LISTVIEWA, "",
        WS_CHILD | WS_VISIBLE | LVS_REPORT | LVS_SINGLESEL | LVS_SHOWSELALWAYS,
        28, 52, 844, 306, g_hwnd_history, (HMENU)(INT_PTR)IDC_HIST_LIST, hInst, NULL);
    SendMessageA(hHistList, WM_SETFONT, (WPARAM)g_font_ui, TRUE);
    ListView_SetExtendedListViewStyle(hHistList, LVS_EX_FULLROWSELECT | LVS_EX_DOUBLEBUFFER);
    g_hwnd_hist_hdr = ListView_GetHeader(hHistList);
    if (g_himl_row != NULL) {
        ListView_SetImageList(hHistList, g_himl_row, LVSIL_SMALL);
    }

    LVCOLUMNA col;
    memset(&col, 0, sizeof(col));
    col.mask = LVCF_TEXT | LVCF_WIDTH | LVCF_SUBITEM;

    col.pszText = "ID"; col.cx = 48; col.iSubItem = 0;
    SendMessageA(hHistList, LVM_INSERTCOLUMNA, 0, (LPARAM)&col);
    col.pszText = "Kitap Adi"; col.cx = 224; col.iSubItem = 1;
    SendMessageA(hHistList, LVM_INSERTCOLUMNA, 1, (LPARAM)&col);
    col.pszText = "Yazar"; col.cx = 160; col.iSubItem = 2;
    SendMessageA(hHistList, LVM_INSERTCOLUMNA, 2, (LPARAM)&col);
    col.pszText = "Okuma Suresi"; col.cx = 92; col.iSubItem = 3;
    SendMessageA(hHistList, LVM_INSERTCOLUMNA, 3, (LPARAM)&col);
    col.pszText = "Iade Tarihi"; col.cx = 104; col.iSubItem = 4;
    SendMessageA(hHistList, LVM_INSERTCOLUMNA, 4, (LPARAM)&col);
    col.pszText = "Odenen Ceza"; col.cx = 100; col.iSubItem = 5;
    SendMessageA(hHistList, LVM_INSERTCOLUMNA, 5, (LPARAM)&col);
    col.pszText = "Puan"; col.cx = 94; col.iSubItem = 6;
    SendMessageA(hHistList, LVM_INSERTCOLUMNA, 6, (LPARAM)&col);

    hHistLblRate = CreateWindowExA(0, "STATIC", "Puan:", WS_CHILD | WS_VISIBLE, 32, 426, 46, 20, g_hwnd_history, NULL, hInst, NULL);
    hHistComboRate = CreateWindowExA(0, "COMBOBOX", "", WS_CHILD | WS_VISIBLE | CBS_DROPDOWNLIST | CBS_OWNERDRAWFIXED | CBS_HASSTRINGS | WS_VSCROLL, 82, 420, 142, 160, g_hwnd_history, (HMENU)(INT_PTR)IDC_HIST_COMBO_RATE, hInst, NULL);
    SendMessageA(hHistComboRate, CB_ADDSTRING, 0, (LPARAM)"1 - Cok Kotu");
    SendMessageA(hHistComboRate, CB_ADDSTRING, 0, (LPARAM)"2 - Zayif");
    SendMessageA(hHistComboRate, CB_ADDSTRING, 0, (LPARAM)"3 - Orta");
    SendMessageA(hHistComboRate, CB_ADDSTRING, 0, (LPARAM)"4 - Iyi");
    SendMessageA(hHistComboRate, CB_ADDSTRING, 0, (LPARAM)"5 - Mukemmel");
    SendMessageA(hHistComboRate, CB_SETITEMHEIGHT, (WPARAM)-1, 24);
    SendMessageA(hHistComboRate, CB_SETCURSEL, 4, 0);
    attach_combo_subclass(hHistComboRate);

    hBtnHistRate = CreateWindowExA(0, "BUTTON", "Puan Ver (1-5)", WS_CHILD | WS_VISIBLE | BS_OWNERDRAW, 236, 420, 148, 32, g_hwnd_history, (HMENU)(INT_PTR)IDC_BTN_HIST_RATE, hInst, NULL);
    hBtnHistSimilar = CreateWindowExA(0, "BUTTON", "Benzer Kitaplari Gor", WS_CHILD | WS_VISIBLE | BS_OWNERDRAW, 396, 420, 210, 32, g_hwnd_history, (HMENU)(INT_PTR)IDC_BTN_HIST_SIMILAR, hInst, NULL);
    hBtnHistBorrow = CreateWindowExA(0, "BUTTON", "Tekrar Odunc Al / Kuyruga Gir", WS_CHILD | WS_VISIBLE | BS_OWNERDRAW, 618, 420, 250, 32, g_hwnd_history, (HMENU)(INT_PTR)IDC_BTN_HIST_BORROW, hInst, NULL);

    SendMessageA(hHistLblRate, WM_SETFONT, (WPARAM)g_font_bold, TRUE);
    SendMessageA(hHistComboRate, WM_SETFONT, (WPARAM)g_font_ui, TRUE);
    SendMessageA(hBtnHistRate, WM_SETFONT, (WPARAM)g_font_bold, TRUE);
    SendMessageA(hBtnHistSimilar, WM_SETFONT, (WPARAM)g_font_bold, TRUE);
    SendMessageA(hBtnHistBorrow, WM_SETFONT, (WPARAM)g_font_bold, TRUE);

    RECT crc;
    GetClientRect(g_hwnd_history, &crc);
    layout_history_window(g_hwnd_history, crc.right, crc.bottom);

    set_hist_status("Okudugunuz kitaplari puanlayabilir, benzer onerileri gorebilir veya tekrar odunc alabilirsiniz.", STATUS_INFO);
    populate_history_listview(-1);

    apply_dark_titlebar(g_hwnd_history);
    apply_generic_listview_theme(hHistList, g_hwnd_hist_hdr);
    apply_combo_theme(hHistComboRate);
    refresh_window_tree(g_hwnd_history);
}

static void set_prof_status(const char *msg, int kind) {
    strncpy(g_prof_status_text, msg, sizeof(g_prof_status_text) - 1);
    g_prof_status_text[sizeof(g_prof_status_text) - 1] = '\0';
    g_prof_status_kind = kind;
    if (g_hwnd_profile != NULL && IsWindow(g_hwnd_profile)) {
        RECT crc;
        GetClientRect(g_hwnd_profile, &crc);
        RECT rc = {0, crc.bottom - 44, crc.right, crc.bottom};
        InvalidateRect(g_hwnd_profile, &rc, FALSE);
    }
}

static void populate_profile_lists(void) {
    if (hProfBorrowedList != NULL && IsWindow(hProfBorrowedList)) {
        SendMessageA(hProfBorrowedList, WM_SETREDRAW, FALSE, 0);
        ListView_DeleteAllItems(hProfBorrowedList);

        int row_idx = 0;
        for (int i = 0; i < g_loan_count; i++) {
            if (g_loans[i].member_id != g_active_member.id) {
                continue;
            }
            const ActiveLoan *l = &g_loans[i];
            Book *b = avl_search(g_avl_root, l->book_id);
            int limit = loan_due_limit(l);
            int late = loan_overdue_days(l);
            int fine = loan_fine_tl(l);

            char id_str[16];
            char title_str[MAX_TITLE];
            char author_str[MAX_AUTHOR];
            char days_str[20];
            char lim_str[24];
            char late_str[20];
            char fine_str[20];

            snprintf(id_str, sizeof(id_str), "%d", l->book_id);
            snprintf(title_str, sizeof(title_str), "%s", b ? b->title : "Bilinmeyen Kitap");
            snprintf(author_str, sizeof(author_str), "%s", b ? b->author : "-");
            snprintf(days_str, sizeof(days_str), "%d gun", l->days_borrowed);
            snprintf(lim_str, sizeof(lim_str), "%d gun%s", limit, l->extended ? " (+3)" : "");
            if (late > 0) {
                snprintf(late_str, sizeof(late_str), "%d gun", late);
            } else {
                snprintf(late_str, sizeof(late_str), "0");
            }
            snprintf(fine_str, sizeof(fine_str), "%d TL", fine);

            LVITEMA item;
            memset(&item, 0, sizeof(item));
            item.mask = LVIF_TEXT | LVIF_PARAM;
            item.iItem = row_idx;
            item.iSubItem = 0;
            item.pszText = id_str;
            item.lParam = (LPARAM)(INT_PTR)l->book_id;

            int row = (int)SendMessageA(hProfBorrowedList, LVM_INSERTITEMA, 0, (LPARAM)&item);
            ListView_SetItemText(hProfBorrowedList, row, 1, title_str);
            ListView_SetItemText(hProfBorrowedList, row, 2, author_str);
            ListView_SetItemText(hProfBorrowedList, row, 3, days_str);
            ListView_SetItemText(hProfBorrowedList, row, 4, lim_str);
            ListView_SetItemText(hProfBorrowedList, row, 5, late_str);
            ListView_SetItemText(hProfBorrowedList, row, 6, fine_str);
            row_idx++;
        }
        SendMessageA(hProfBorrowedList, WM_SETREDRAW, TRUE, 0);
        InvalidateRect(hProfBorrowedList, NULL, TRUE);
    }

    if (hProfQueueList != NULL && IsWindow(hProfQueueList)) {
        SendMessageA(hProfQueueList, WM_SETREDRAW, FALSE, 0);
        ListView_DeleteAllItems(hProfQueueList);

        const QueueNode *curr = g_res_queue.front;
        int row_idx = 0;
        while (curr != NULL) {
            if (curr->data.member_id == g_active_member.id) {
                Book *bk = avl_search(g_avl_root, curr->data.book_id);
                int pos = queue_position_for_member_book(&g_res_queue, curr->data.book_id, g_active_member.id);

                char id_str[16];
                char title_str[MAX_TITLE];
                char author_str[MAX_AUTHOR];
                char pos_str[24];

                snprintf(id_str, sizeof(id_str), "%d", curr->data.book_id);
                snprintf(title_str, sizeof(title_str), "%s", bk ? bk->title : "Bilinmeyen Kitap");
                snprintf(author_str, sizeof(author_str), "%s", bk ? bk->author : "-");
                snprintf(pos_str, sizeof(pos_str), "%d. sirada", pos);

                LVITEMA item;
                memset(&item, 0, sizeof(item));
                item.mask = LVIF_TEXT | LVIF_PARAM;
                item.iItem = row_idx;
                item.iSubItem = 0;
                item.pszText = id_str;
                item.lParam = (LPARAM)(INT_PTR)curr->data.book_id;

                int row = (int)SendMessageA(hProfQueueList, LVM_INSERTITEMA, 0, (LPARAM)&item);
                ListView_SetItemText(hProfQueueList, row, 1, title_str);
                ListView_SetItemText(hProfQueueList, row, 2, author_str);
                ListView_SetItemText(hProfQueueList, row, 3, pos_str);
                row_idx++;
            }
            curr = curr->next;
        }
        SendMessageA(hProfQueueList, WM_SETREDRAW, TRUE, 0);
        InvalidateRect(hProfQueueList, NULL, TRUE);
    }
}

static void refresh_profile_window(void) {
    if (g_hwnd_profile == NULL || !IsWindow(g_hwnd_profile)) {
        return;
    }
    char title[96];
    snprintf(title, sizeof(title), "Profilim - %s (%s)",
             g_active_member.username, role_label(g_active_member.role));
    SetWindowTextA(g_hwnd_profile, title);
    populate_profile_lists();
    InvalidateRect(g_hwnd_profile, NULL, FALSE);
}

static int get_selected_listview_lparam_id(HWND hList) {
    if (hList == NULL || !IsWindow(hList)) {
        return -1;
    }
    int sel = ListView_GetNextItem(hList, -1, LVNI_SELECTED);
    if (sel == -1) {
        return -1;
    }
    LVITEMA item;
    memset(&item, 0, sizeof(item));
    item.mask = LVIF_PARAM;
    item.iItem = sel;
    if (SendMessageA(hList, LVM_GETITEMA, 0, (LPARAM)&item)) {
        return (int)(INT_PTR)item.lParam;
    }
    return -1;
}

static LRESULT handle_prof_borrowed_customdraw(LPNMLVCUSTOMDRAW lplvcd) {
    if (lplvcd->nmcd.dwDrawStage == CDDS_PREPAINT) {
        return CDRF_NOTIFYITEMDRAW;
    }
    if (lplvcd->nmcd.dwDrawStage == CDDS_ITEMPREPAINT) {
        return CDRF_NOTIFYSUBITEMDRAW;
    }
    if (lplvcd->nmcd.dwDrawStage == (CDDS_ITEMPREPAINT | CDDS_SUBITEM)) {
        const ThemePalette *t = get_theme();
        int row = (int)lplvcd->nmcd.dwItemSpec;
        int col = lplvcd->iSubItem;
        int book_id = (int)(INT_PTR)lplvcd->nmcd.lItemlParam;
        int lidx = loans_find_index(g_loans, g_loan_count, book_id, g_active_member.id);
        const ActiveLoan *loan = (lidx != -1) ? &g_loans[lidx] : NULL;
        int is_sel = (ListView_GetItemState(hProfBorrowedList, row, LVIS_SELECTED) & LVIS_SELECTED) != 0;

        COLORREF zebra_bg = (row % 2 == 0) ? t->input : t->zebra;
        COLORREF text_fg = t->text_main;
        COLORREF muted_fg = t->text_muted;

        if ((col == 5 || col == 6) && loan != NULL && loan_overdue_days(loan) > 0) {
            lplvcd->clrTextBk = t->tint_bad_bg;
            lplvcd->clrText = t->status_bad;
            SelectObject(lplvcd->nmcd.hdc, g_font_badge);
        } else if (col == 4 && loan != NULL && loan->extended) {
            lplvcd->clrTextBk = t->tint_good_bg;
            lplvcd->clrText = t->status_good;
            SelectObject(lplvcd->nmcd.hdc, g_font_badge);
        } else {
            if (is_sel) {
                lplvcd->clrTextBk = t->row_sel;
                lplvcd->clrText = text_fg;
            } else {
                lplvcd->clrTextBk = zebra_bg;
                lplvcd->clrText = (col == 0 || col == 5 || col == 6) ? muted_fg : text_fg;
            }
            SelectObject(lplvcd->nmcd.hdc, (col == 1) ? g_font_bold : g_font_ui);
        }
        return CDRF_NEWFONT;
    }
    return CDRF_DODEFAULT;
}

static LRESULT handle_prof_queue_customdraw(LPNMLVCUSTOMDRAW lplvcd) {
    if (lplvcd->nmcd.dwDrawStage == CDDS_PREPAINT) {
        return CDRF_NOTIFYITEMDRAW;
    }
    if (lplvcd->nmcd.dwDrawStage == CDDS_ITEMPREPAINT) {
        return CDRF_NOTIFYSUBITEMDRAW;
    }
    if (lplvcd->nmcd.dwDrawStage == (CDDS_ITEMPREPAINT | CDDS_SUBITEM)) {
        const ThemePalette *t = get_theme();
        int row = (int)lplvcd->nmcd.dwItemSpec;
        int col = lplvcd->iSubItem;
        int is_sel = (ListView_GetItemState(hProfQueueList, row, LVIS_SELECTED) & LVIS_SELECTED) != 0;

        COLORREF zebra_bg = (row % 2 == 0) ? t->input : t->zebra;
        COLORREF text_fg = t->text_main;
        COLORREF muted_fg = t->text_muted;

        if (col == 3) {
            lplvcd->clrTextBk = t->tint_info_bg;
            lplvcd->clrText = t->status_info;
            SelectObject(lplvcd->nmcd.hdc, g_font_badge);
        } else {
            if (is_sel) {
                lplvcd->clrTextBk = t->row_sel;
                lplvcd->clrText = text_fg;
            } else {
                lplvcd->clrTextBk = zebra_bg;
                lplvcd->clrText = (col == 0) ? muted_fg : text_fg;
            }
            SelectObject(lplvcd->nmcd.hdc, (col == 1) ? g_font_bold : g_font_ui);
        }
        return CDRF_NEWFONT;
    }
    return CDRF_DODEFAULT;
}

static void paint_summary_pill(HDC hdc, int x, int y, int w, int h, const KpiStyle *ks, const char *label, const char *val) {
    draw_round_card(hdc, x, y, w, h, ks->bg, ks->border, 8);
    draw_round_card(hdc, x + 5, y + 6, 4, h - 12, ks->stripe, ks->stripe, 2);
    SetBkMode(hdc, TRANSPARENT);
    HGDIOBJ old_f = SelectObject(hdc, g_font_small);
    SetTextColor(hdc, ks->label);
    RECT r1 = {x + 15, y + 3, x + w - 6, y + 17};
    DrawTextA(hdc, label, -1, &r1, DT_LEFT | DT_SINGLELINE | DT_END_ELLIPSIS);
    SelectObject(hdc, g_font_badge);
    SetTextColor(hdc, ks->value);
    RECT r2 = {x + 15, y + 18, x + w - 6, y + h - 2};
    DrawTextA(hdc, val, -1, &r2, DT_LEFT | DT_SINGLELINE | DT_END_ELLIPSIS);
    SelectObject(hdc, old_f);
}

static void layout_profile_window(HWND hwnd, int w, int h) {
    if (hwnd == NULL || w <= 0 || h <= 0 || hProfBorrowedList == NULL) {
        return;
    }
    int full_w = w - 36;
    int status_y = h - 38;
    int extra_h = (h > 650) ? (h - 650) : 0;
    int bot_h = 274 + (extra_h * 35) / 100;
    int bot_y = status_y - 10 - bot_h;
    int mid_y = 84;
    int mid_h = bot_y - 12 - mid_y;
    if (mid_h < 156) {
        mid_h = 156;
        bot_y = mid_y + mid_h + 12;
        bot_h = status_y - 10 - bot_y;
    }

    int right_w = (full_w * 42) / 100;
    if (right_w < 376) {
        right_w = 376;
    } else if (right_w > 440) {
        right_w = 440;
    }
    int left_w = full_w - 16 - right_w;
    int right_x = 18 + left_w + 16;

    MoveWindow(hBtnProfHistory, w - 18 - 14 - 162, 26, 162, 34, TRUE);

    MoveWindow(hProfBorrowedList, 28, mid_y + 34, full_w - 20, mid_h - 86, TRUE);
    resize_prof_borrowed_columns();

    int by = mid_y + mid_h - 42;
    MoveWindow(hBtnProfReturn, 28, by, 210, 32, TRUE);
    MoveWindow(hBtnProfExtend, 250, by, 196, 32, TRUE);

    MoveWindow(hProfQueueList, 28, bot_y + 34, left_w - 20, bot_h - 90, TRUE);
    resize_prof_queue_columns();
    MoveWindow(hBtnProfLeaveQ, 28, bot_y + bot_h - 46, 180, 34, TRUE);

    int px = right_x + 16;
    int inp_x = right_x + 142;
    int inp_w = right_w - 158;
    if (inp_w < 180) {
        inp_w = 180;
    }
    MoveWindow(hProfLblOld, px, bot_y + 64, 120, 20, TRUE);
    MoveWindow(hProfOldPass, inp_x + 10, bot_y + 64, inp_w - 80, 20, TRUE);
    MoveWindow(hBtnProfShowPass, inp_x + inp_w - 64, bot_y + 62, 58, 24, TRUE);

    MoveWindow(hProfLblNew, px, bot_y + 108, 120, 20, TRUE);
    MoveWindow(hProfNewPass, inp_x + 10, bot_y + 108, inp_w - 20, 20, TRUE);

    MoveWindow(hProfLblNew2, px, bot_y + 152, 120, 20, TRUE);
    MoveWindow(hProfNewPass2, inp_x + 10, bot_y + 152, inp_w - 20, 20, TRUE);

    MoveWindow(hBtnProfChgPass, px, bot_y + 196, right_w - 32, 34, TRUE);
}

static LRESULT CALLBACK ProfileWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_GETMINMAXINFO:
            set_min_track_size(hwnd, lParam, 860, 590);
            return 0;
        case WM_SIZE:
            if (wParam != SIZE_MINIMIZED) {
                layout_profile_window(hwnd, (int)LOWORD(lParam), (int)HIWORD(lParam));
                refresh_window_tree(hwnd);
            }
            return 0;
        case WM_EXITSIZEMOVE:
            refresh_window_tree(hwnd);
            return 0;
        case WM_ERASEBKGND:
            return 1;
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC hdc_screen = BeginPaint(hwnd, &ps);
            RECT rc;
            GetClientRect(hwnd, &rc);
            int w = rc.right;
            int h = rc.bottom;

            HDC mem_dc = CreateCompatibleDC(hdc_screen);
            HBITMAP mem_bmp = (mem_dc != NULL) ? CreateCompatibleBitmap(hdc_screen, w, h) : NULL;
            HDC hdc = (mem_dc != NULL && mem_bmp != NULL) ? mem_dc : hdc_screen;
            HGDIOBJ old_bmp = (hdc == mem_dc) ? SelectObject(mem_dc, mem_bmp) : NULL;

            FillRect(hdc, &rc, g_brush_bg);
            const ThemePalette *t = get_theme();
            COLORREF card_bg = t->card;
            COLORREF card_bd = t->border;
            COLORREF txt_main = t->text_main;
            COLORREF txt_sub = t->text_muted;
            COLORREF focus_col = t->focus;
            HWND focused = GetFocus();

            int full_w = w - 36;
            int status_y = h - 38;
            int extra_h = (h > 650) ? (h - 650) : 0;
            int bot_h = 274 + (extra_h * 35) / 100;
            int bot_y = status_y - 10 - bot_h;
            int mid_y = 84;
            int mid_h = bot_y - 12 - mid_y;
            if (mid_h < 156) {
                mid_h = 156;
                bot_y = mid_y + mid_h + 12;
                bot_h = status_y - 10 - bot_y;
            }
            int right_w = (full_w * 42) / 100;
            if (right_w < 376) {
                right_w = 376;
            } else if (right_w > 440) {
                right_w = 440;
            }
            int left_w = full_w - 16 - right_w;
            int right_x = 18 + left_w + 16;

            draw_elevated_card(hdc, 18, 14, full_w, 58, card_bg, card_bd, 12);
            draw_elevated_card(hdc, 18, mid_y, full_w, mid_h, card_bg, card_bd, 14);
            draw_elevated_card(hdc, 18, bot_y, left_w, bot_h, card_bg, card_bd, 14);
            draw_elevated_card(hdc, right_x, bot_y, right_w, bot_h, card_bg, card_bd, 14);

            int btn_hist_x = w - 18 - 14 - 162;
            int uname_w = (w >= 960) ? 248 : 194;
            SetBkMode(hdc, TRANSPARENT);
            HGDIOBJ old_f = SelectObject(hdc, g_font_bold);
            SetTextColor(hdc, txt_main);
            RECT r_uname = {32, 22, 32 + uname_w, 42};
            DrawTextA(hdc, g_active_member.username, -1, &r_uname, DT_LEFT | DT_SINGLELINE | DT_END_ELLIPSIS);

            COLORREF badge_bg;
            COLORREF badge_fg;
            if (g_active_member.role == ROLE_MAIN_ADMIN) {
                badge_bg = t->tint_mid_bg;
                badge_fg = t->status_mid;
            } else if (g_active_member.role == ROLE_ADMIN) {
                badge_bg = t->tint_info_bg;
                badge_fg = t->status_info;
            } else {
                badge_bg = t->tint_good_bg;
                badge_fg = t->status_good;
            }
            draw_round_card(hdc, 32, 44, 104, 20, badge_bg, badge_bg, 6);
            SelectObject(hdc, g_font_small);
            SetTextColor(hdc, badge_fg);
            RECT r_role = {32, 44, 136, 64};
            DrawTextA(hdc, role_label(g_active_member.role), -1, &r_role, DT_CENTER | DT_VCENTER | DT_SINGLELINE);

            int borrowed = 0;
            int overdue = 0;
            int total_fine = 0;
            count_member_books(g_avl_root, g_active_member.id, &borrowed, &overdue);
            count_member_fine(g_avl_root, g_active_member.id, &total_fine);
            int read_cnt = count_member_history(g_active_member.id);
            int q_cnt = queue_count_by_member(&g_res_queue, g_active_member.id);

            char p1[32], p2[32], p3[32], p4[32];
            snprintf(p1, sizeof(p1), "%d Kitap", borrowed);
            snprintf(p2, sizeof(p2), "%d TL", total_fine);
            snprintf(p3, sizeof(p3), "%d Kitap", read_cnt);
            snprintf(p4, sizeof(p4), "%d Kitap", q_cnt);

            int pills_x = 32 + uname_w + 10;
            int pills_right = btn_hist_x - 10;
            int pills_avail = pills_right - pills_x;
            int pw = (pills_avail - 24) / 4;
            if (pw < 80) {
                pw = 80;
            }
            int px0 = pills_x;
            int px1 = px0 + pw + 8;
            int px2 = px1 + pw + 8;
            int px3 = px2 + pw + 8;
            int pw3 = pills_right - px3;
            if (pw3 < 80) {
                pw3 = pw;
            }

            paint_summary_pill(hdc, px0, 24, pw, 38, &t->kpi_indigo, "ELIMDEKI", p1);
            paint_summary_pill(hdc, px1, 24, pw, 38, total_fine > 0 ? &t->kpi_rose : &t->kpi_emerald, "GUNCEL CEZA", p2);
            paint_summary_pill(hdc, px2, 24, pw, 38, &t->kpi_amber, "OKUDUGUM", p3);
            paint_summary_pill(hdc, px3, 24, pw3, 38, &t->kpi_violet, "SIRADA", p4);

            SelectObject(hdc, g_font_bold);
            SetTextColor(hdc, t->text_main);
            RECT r_h1 = {32, mid_y + 10, w - 32, mid_y + 30};
            DrawTextA(hdc, "ELIMDEKI KITAPLAR (ODUNC ALINANLAR)", -1, &r_h1, DT_LEFT | DT_SINGLELINE);

            RECT r_h2 = {32, bot_y + 10, 18 + left_w - 12, bot_y + 30};
            DrawTextA(hdc, "SIRADA BEKLEDIGIM KITAPLAR (FIFO KUYRUK)", -1, &r_h2, DT_LEFT | DT_SINGLELINE | DT_END_ELLIPSIS);

            RECT r_h3 = {right_x + 16, bot_y + 10, right_x + right_w - 16, bot_y + 30};
            DrawTextA(hdc, "SIFREMI DEGISTIR", -1, &r_h3, DT_LEFT | DT_SINGLELINE);

            int by = mid_y + mid_h - 42;
            SelectObject(hdc, g_font_small);
            SetTextColor(hdc, txt_sub);
            RECT r_rule = {460, by + 7, w - 28, by + 26};
            DrawTextA(hdc, "Kural: +3 gun uzatma tek seferliktir ve kitapta bekleyen yoksa gecerlidir.", -1, &r_rule, DT_LEFT | DT_SINGLELINE | DT_END_ELLIPSIS);

            RECT r_psub = {right_x + 16, bot_y + 30, right_x + right_w - 16, bot_y + 48};
            DrawTextA(hdc, "Kendi hesabinizin sifresini guvenle guncelleyin", -1, &r_psub, DT_LEFT | DT_SINGLELINE | DT_END_ELLIPSIS);

            RECT r_pfoot = {right_x + 16, bot_y + bot_h - 34, right_x + right_w - 16, bot_y + bot_h - 14};
            DrawTextA(hdc, "Degisiklik aninda data/members.csv dosyasina kaydedilir.", -1, &r_pfoot, DT_LEFT | DT_SINGLELINE | DT_END_ELLIPSIS);
            SelectObject(hdc, old_f);

            int inp_x = right_x + 142;
            int inp_w = right_w - 158;
            if (inp_w < 180) {
                inp_w = 180;
            }
            draw_input_frame(hdc, inp_x, bot_y + 58, inp_w, 32, 8, focused == hProfOldPass, focus_col);
            draw_input_frame(hdc, inp_x, bot_y + 102, inp_w, 32, 8, focused == hProfNewPass, focus_col);
            draw_input_frame(hdc, inp_x, bot_y + 146, inp_w, 32, 8, focused == hProfNewPass2, focus_col);

            paint_custom_status_bar(hdc, 18, status_y, full_w, g_prof_status_text, g_prof_status_kind);

            if (hdc == mem_dc) {
                BitBlt(hdc_screen, 0, 0, rc.right, rc.bottom, mem_dc, 0, 0, SRCCOPY);
                SelectObject(mem_dc, old_bmp);
            }
            if (mem_bmp != NULL) {
                DeleteObject(mem_bmp);
            }
            if (mem_dc != NULL) {
                DeleteDC(mem_dc);
            }
            EndPaint(hwnd, &ps);
            return 0;
        }
        case WM_SETCURSOR: {
            HWND hTarget = (HWND)wParam;
            if (hTarget != g_hovered_btn && (hTarget == hwnd || IsChild(hwnd, hTarget))) {
                HWND prev = g_hovered_btn;
                g_hovered_btn = is_styled_button(hTarget) ? hTarget : NULL;
                if (prev != NULL && IsWindow(prev)) {
                    InvalidateRect(prev, NULL, FALSE);
                }
                if (g_hovered_btn != NULL) {
                    InvalidateRect(g_hovered_btn, NULL, FALSE);
                    TRACKMOUSEEVENT tme;
                    tme.cbSize = sizeof(TRACKMOUSEEVENT);
                    tme.dwFlags = TME_LEAVE;
                    tme.hwndTrack = hwnd;
                    tme.dwHoverTime = 0;
                    TrackMouseEvent(&tme);
                }
            }
            if (is_styled_button(hTarget)) {
                SetCursor(LoadCursorA(NULL, IDC_HAND));
                return TRUE;
            }
            break;
        }
        case WM_MOUSELEAVE:
            if (g_hovered_btn != NULL) {
                HWND prev = g_hovered_btn;
                g_hovered_btn = NULL;
                if (IsWindow(prev)) {
                    InvalidateRect(prev, NULL, FALSE);
                }
            }
            return 0;
        case WM_DRAWITEM: {
            LPDRAWITEMSTRUCT dis = (LPDRAWITEMSTRUCT)lParam;
            if (dis->CtlType == ODT_BUTTON) {
                COLORREF pcol = ((int)dis->CtlID == IDC_BTN_PROF_SHOW_PASS)
                                ? get_input_bg_color()
                                : get_card_bg_color();
                handle_draw_button(dis, pcol);
                return TRUE;
            }
            break;
        }
        case WM_CTLCOLORSTATIC: {
            HDC hdc = (HDC)wParam;
            const ThemePalette *t = get_theme();
            SetTextColor(hdc, t->text_main);
            SetBkColor(hdc, t->card);
            return (LRESULT)g_brush_card;
        }
        case WM_CTLCOLOREDIT: {
            HDC hdc = (HDC)wParam;
            const ThemePalette *t = get_theme();
            SetTextColor(hdc, t->text_main);
            SetBkColor(hdc, t->input);
            return (LRESULT)g_brush_input;
        }
        case WM_NOTIFY: {
            LPNMHDR nmhdr = (LPNMHDR)lParam;
            if (nmhdr->hwndFrom == g_hwnd_prof_b_hdr && nmhdr->code == NM_CUSTOMDRAW) {
                return handle_generic_header_customdraw(g_hwnd_prof_b_hdr, (LPNMCUSTOMDRAW)lParam);
            }
            if (nmhdr->hwndFrom == g_hwnd_prof_q_hdr && nmhdr->code == NM_CUSTOMDRAW) {
                return handle_generic_header_customdraw(g_hwnd_prof_q_hdr, (LPNMCUSTOMDRAW)lParam);
            }
            if (nmhdr->idFrom == IDC_PROF_BORROWED_LIST && nmhdr->code == NM_CUSTOMDRAW) {
                return handle_prof_borrowed_customdraw((LPNMLVCUSTOMDRAW)lParam);
            }
            if (nmhdr->idFrom == IDC_PROF_QUEUE_LIST && nmhdr->code == NM_CUSTOMDRAW) {
                return handle_prof_queue_customdraw((LPNMLVCUSTOMDRAW)lParam);
            }
            break;
        }
        case WM_COMMAND: {
            int id = LOWORD(wParam);
            int code = HIWORD(wParam);
            if ((code == EN_SETFOCUS || code == EN_KILLFOCUS) &&
                (id == IDC_PROF_OLD_PASS || id == IDC_PROF_NEW_PASS || id == IDC_PROF_NEW_PASS2)) {
                InvalidateRect(hwnd, NULL, FALSE);
                InvalidateRect((HWND)lParam, NULL, TRUE);
                return 0;
            }
            switch (id) {
                case IDC_BTN_PROF_HISTORY:
                    open_history_window();
                    break;

                case IDC_BTN_PROF_RETURN: {
                    int bid = get_selected_listview_lparam_id(hProfBorrowedList);
                    if (bid == -1) {
                        set_prof_status("Iade etmek icin 'Elimdeki Kitaplar' tablosundan bir kitap secin.", STATUS_WARN);
                        break;
                    }
                    Book *b = avl_search(g_avl_root, bid);
                    int lidx = loans_find_index(g_loans, g_loan_count, bid, g_active_member.id);
                    if (b == NULL || lidx == -1) {
                        set_prof_status("Secili kitap su an elinizde degil.", STATUS_ERR);
                        refresh_profile_window();
                        break;
                    }
                    char st[256];
                    process_loan_return_gui(hwnd, b, lidx, st, sizeof(st));
                    set_prof_status(st, STATUS_OK);
                    set_status_ex(st, STATUS_OK);
                    break;
                }

                case IDC_BTN_PROF_EXTEND: {
                    int bid = get_selected_listview_lparam_id(hProfBorrowedList);
                    if (bid == -1) {
                        set_prof_status("Sure uzatmak icin 'Elimdeki Kitaplar' tablosundan bir kitap secin.", STATUS_WARN);
                        break;
                    }
                    Book *b = avl_search(g_avl_root, bid);
                    int lidx = loans_find_index(g_loans, g_loan_count, bid, g_active_member.id);
                    if (b == NULL || lidx == -1) {
                        set_prof_status("Secili kitap su an elinizde degil.", STATUS_ERR);
                        refresh_profile_window();
                        break;
                    }
                    if (loan_overdue_days(&g_loans[lidx]) > 0) {
                        char warn[256];
                        snprintf(warn, sizeof(warn),
                                 "'%s' iade suresi %d gun gecikmis durumda (Mevcut ceza: %d TL).\nGecikmis kitaplarin iade suresi uzatilamaz.",
                                 b->title, loan_overdue_days(&g_loans[lidx]), loan_fine_tl(&g_loans[lidx]));
                        set_prof_status("ENGEL: Iade suresi gecikmis kitaplar uzatilamaz.", STATUS_ERR);
                        MessageBoxA(hwnd, warn, "Uzatma Engeli", MB_OK | MB_ICONWARNING);
                        break;
                    }
                    if (g_loans[lidx].extended) {
                        set_prof_status("ENGEL: Bu kitap icin +3 gun uzatma hakki daha once kullanilmis.", STATUS_ERR);
                        MessageBoxA(hwnd, "Bu kitap icin +3 gun sure uzatma hakki daha once kullanilmistir.\nHer kitap en fazla 1 kez uzatilabilir.", "Uzatma Engeli", MB_OK | MB_ICONWARNING);
                        break;
                    }
                    if (queue_has_waiter_for_book(&g_res_queue, b->id)) {
                        set_prof_status("ENGEL: Bekleme kuyrugunda bekleyen uye oldugu icin sure uzatilamaz.", STATUS_ERR);
                        MessageBoxA(hwnd, "Bu kitap icin FIFO bekleme kuyrugunda bekleyen baska bir uye bulunuyor.\nSirada bekleyen varken sure uzatilamaz.", "Uzatma Engeli", MB_OK | MB_ICONWARNING);
                        break;
                    }
                    g_loans[lidx].extended = 1;
                    sync_book_summary_from_loans(b);
                    csv_save_loans(LOANS_FILE, g_loans, g_loan_count);
                    csv_save_books(BOOKS_FILE, g_avl_root);
                    refresh_book_list();
                    refresh_users_window();
                    refresh_profile_window();
                    char msg[224];
                    snprintf(msg, sizeof(msg), "'%s' iade suresi +3 gun uzatildi (Yeni limit: %d gun).",
                             b->title, loan_due_limit(&g_loans[lidx]));
                    set_prof_status(msg, STATUS_OK);
                    set_status_ex(msg, STATUS_OK);
                    break;
                }

                case IDC_BTN_PROF_LEAVE_Q: {
                    int bid = get_selected_listview_lparam_id(hProfQueueList);
                    if (bid == -1) {
                        set_prof_status("Siradan cikmak icin bekleme tablosundan bir kitap secin.", STATUS_WARN);
                        break;
                    }
                    if (queue_remove_member_for_book(&g_res_queue, bid, g_active_member.id)) {
                        csv_save_reservations(RESERVATIONS_FILE, &g_res_queue);
                        refresh_kpi_area();
                        refresh_users_window();
                        refresh_profile_window();
                        char msg[160];
                        snprintf(msg, sizeof(msg), "Kitap ID:%d icin bekleme sirasindan ciktiniz.", bid);
                        set_prof_status(msg, STATUS_OK);
                        set_status_ex(msg, STATUS_INFO);
                    } else {
                        set_prof_status("Secili rezervasyon kaydi bulunamadi.", STATUS_WARN);
                        refresh_profile_window();
                    }
                    break;
                }

                case IDC_BTN_PROF_SHOW_PASS:
                    g_prof_pass_visible = !g_prof_pass_visible;
                    SendMessageA(hProfOldPass, EM_SETPASSWORDCHAR, g_prof_pass_visible ? 0 : g_pass_char, 0);
                    SendMessageA(hProfNewPass, EM_SETPASSWORDCHAR, g_prof_pass_visible ? 0 : g_pass_char, 0);
                    SendMessageA(hProfNewPass2, EM_SETPASSWORDCHAR, g_prof_pass_visible ? 0 : g_pass_char, 0);
                    SetWindowTextA(hBtnProfShowPass, g_prof_pass_visible ? "Gizle" : "Goster");
                    InvalidateRect(hProfOldPass, NULL, TRUE);
                    InvalidateRect(hProfNewPass, NULL, TRUE);
                    InvalidateRect(hProfNewPass2, NULL, TRUE);
                    break;

                case IDC_BTN_PROF_CHG_PASS: {
                    char old_p[MAX_USERNAME];
                    char new_p[MAX_USERNAME];
                    char new_p2[MAX_USERNAME];
                    GetWindowTextA(hProfOldPass, old_p, sizeof(old_p));
                    GetWindowTextA(hProfNewPass, new_p, sizeof(new_p));
                    GetWindowTextA(hProfNewPass2, new_p2, sizeof(new_p2));

                    if (old_p[0] == '\0' || new_p[0] == '\0' || new_p2[0] == '\0') {
                        set_prof_status("Sifre degistirmek icin tum alanlari doldurun.", STATUS_WARN);
                        break;
                    }
                    if (strcmp(old_p, g_active_member.password) != 0) {
                        set_prof_status("HATA: Mevcut sifreniz yanlis!", STATUS_ERR);
                        SetFocus(hProfOldPass);
                        SendMessageA(hProfOldPass, EM_SETSEL, 0, -1);
                        break;
                    }
                    if (strcmp(new_p, new_p2) != 0) {
                        set_prof_status("HATA: Yeni sifre ve tekrari birbiriyle eslesmiyor.", STATUS_ERR);
                        SetWindowTextA(hProfNewPass2, "");
                        SetFocus(hProfNewPass2);
                        break;
                    }
                    if (has_invalid_csv_chars(new_p)) {
                        set_prof_status("HATA: Sifre virgul (,) veya satir sonu iceremez.", STATUS_ERR);
                        break;
                    }

                    int idx = find_member_index_by_id(g_active_member.id);
                    if (idx == -1) {
                        set_prof_status("Aktif hesap kaydi bulunamadi.", STATUS_ERR);
                        break;
                    }
                    strncpy(g_members[idx].password, new_p, MAX_USERNAME - 1);
                    g_members[idx].password[MAX_USERNAME - 1] = '\0';
                    g_active_member = g_members[idx];
                    csv_save_members(MEMBERS_FILE, g_members, g_member_count);
                    refresh_users_window();

                    SetWindowTextA(hProfOldPass, "");
                    SetWindowTextA(hProfNewPass, "");
                    SetWindowTextA(hProfNewPass2, "");
                    g_prof_pass_visible = 0;
                    SendMessageA(hProfOldPass, EM_SETPASSWORDCHAR, g_pass_char, 0);
                    SendMessageA(hProfNewPass, EM_SETPASSWORDCHAR, g_pass_char, 0);
                    SendMessageA(hProfNewPass2, EM_SETPASSWORDCHAR, g_pass_char, 0);
                    SetWindowTextA(hBtnProfShowPass, "Goster");

                    set_prof_status("Sifreniz basariyla guncellendi ve data/members.csv dosyasina kaydedildi.", STATUS_OK);
                    MessageBoxA(hwnd, "Sifreniz basariyla guncellendi!", "Sifre Degistirildi", MB_OK | MB_ICONINFORMATION);
                    break;
                }
            }
            return 0;
        }
        case WM_CLOSE:
            if (g_hovered_btn != NULL && IsChild(hwnd, g_hovered_btn)) {
                g_hovered_btn = NULL;
            }
            if (g_hwnd_history != NULL && IsWindow(g_hwnd_history)) {
                SendMessageA(g_hwnd_history, WM_CLOSE, 0, 0);
            }
            g_hwnd_profile = NULL;
            g_hwnd_prof_b_hdr = NULL;
            g_hwnd_prof_q_hdr = NULL;
            hProfBorrowedList = NULL;
            hProfQueueList = NULL;
            hProfOldPass = NULL;
            hProfNewPass = NULL;
            hProfNewPass2 = NULL;
            hBtnProfShowPass = NULL;
            hBtnProfHistory = NULL;
            hBtnProfReturn = NULL;
            hBtnProfExtend = NULL;
            hBtnProfLeaveQ = NULL;
            hProfLblOld = NULL;
            hProfLblNew = NULL;
            hProfLblNew2 = NULL;
            hBtnProfChgPass = NULL;
            g_prof_pass_visible = 0;
            DestroyWindow(hwnd);
            return 0;
    }
    return DefWindowProcA(hwnd, msg, wParam, lParam);
}

static void open_profile_window(void) {
    if (g_hwnd_profile != NULL && IsWindow(g_hwnd_profile)) {
        SetForegroundWindow(g_hwnd_profile);
        refresh_profile_window();
        return;
    }
    HINSTANCE hInst = GetModuleHandleA(NULL);
    DWORD style = WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN | WS_VISIBLE;
    DWORD ex_style = WS_EX_CONTROLPARENT;
    RECT wrc = {0, 0, 960, 650};
    AdjustWindowRectEx(&wrc, style, FALSE, ex_style);

    char title[96];
    snprintf(title, sizeof(title), "Profilim - %s (%s)",
             g_active_member.username, role_label(g_active_member.role));

    g_hwnd_profile = CreateWindowExA(
        ex_style, "KutuphaneProfileClass",
        title,
        style,
        CW_USEDEFAULT, CW_USEDEFAULT,
        wrc.right - wrc.left, wrc.bottom - wrc.top,
        g_hwnd_main, NULL, hInst, NULL);
    if (g_hwnd_profile == NULL) {
        return;
    }

    hBtnProfHistory = CreateWindowExA(0, "BUTTON", "Okudugum Kitaplar", WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_OWNERDRAW, 766, 26, 162, 34, g_hwnd_profile, (HMENU)(INT_PTR)IDC_BTN_PROF_HISTORY, hInst, NULL);

    hProfBorrowedList = CreateWindowExA(
        0, WC_LISTVIEWA, "",
        WS_CHILD | WS_VISIBLE | WS_TABSTOP | LVS_REPORT | LVS_SINGLESEL | LVS_SHOWSELALWAYS,
        28, 118, 904, 146, g_hwnd_profile, (HMENU)(INT_PTR)IDC_PROF_BORROWED_LIST, hInst, NULL);
    SendMessageA(hProfBorrowedList, WM_SETFONT, (WPARAM)g_font_ui, TRUE);
    ListView_SetExtendedListViewStyle(hProfBorrowedList, LVS_EX_FULLROWSELECT | LVS_EX_DOUBLEBUFFER);
    g_hwnd_prof_b_hdr = ListView_GetHeader(hProfBorrowedList);
    if (g_himl_row != NULL) {
        ListView_SetImageList(hProfBorrowedList, g_himl_row, LVSIL_SMALL);
    }

    LVCOLUMNA col;
    memset(&col, 0, sizeof(col));
    col.mask = LVCF_TEXT | LVCF_WIDTH | LVCF_SUBITEM;

    col.pszText = "ID"; col.cx = 48; col.iSubItem = 0;
    SendMessageA(hProfBorrowedList, LVM_INSERTCOLUMNA, 0, (LPARAM)&col);
    col.pszText = "Kitap Adi"; col.cx = 238; col.iSubItem = 1;
    SendMessageA(hProfBorrowedList, LVM_INSERTCOLUMNA, 1, (LPARAM)&col);
    col.pszText = "Yazar"; col.cx = 168; col.iSubItem = 2;
    SendMessageA(hProfBorrowedList, LVM_INSERTCOLUMNA, 2, (LPARAM)&col);
    col.pszText = "Elde (Gun)"; col.cx = 92; col.iSubItem = 3;
    SendMessageA(hProfBorrowedList, LVM_INSERTCOLUMNA, 3, (LPARAM)&col);
    col.pszText = "Sure Siniri"; col.cx = 128; col.iSubItem = 4;
    SendMessageA(hProfBorrowedList, LVM_INSERTCOLUMNA, 4, (LPARAM)&col);
    col.pszText = "Gecikme"; col.cx = 100; col.iSubItem = 5;
    SendMessageA(hProfBorrowedList, LVM_INSERTCOLUMNA, 5, (LPARAM)&col);
    col.pszText = "Ceza (TL)"; col.cx = 108; col.iSubItem = 6;
    SendMessageA(hProfBorrowedList, LVM_INSERTCOLUMNA, 6, (LPARAM)&col);

    hBtnProfReturn = CreateWindowExA(0, "BUTTON", "Secili Kitabi Iade Et", WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_OWNERDRAW, 28, 274, 210, 32, g_hwnd_profile, (HMENU)(INT_PTR)IDC_BTN_PROF_RETURN, hInst, NULL);
    hBtnProfExtend = CreateWindowExA(0, "BUTTON", "Sure Uzat (+3 Gun)", WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_OWNERDRAW, 250, 274, 196, 32, g_hwnd_profile, (HMENU)(INT_PTR)IDC_BTN_PROF_EXTEND, hInst, NULL);

    hProfQueueList = CreateWindowExA(
        0, WC_LISTVIEWA, "",
        WS_CHILD | WS_VISIBLE | WS_TABSTOP | LVS_REPORT | LVS_SINGLESEL | LVS_SHOWSELALWAYS,
        28, 362, 484, 184, g_hwnd_profile, (HMENU)(INT_PTR)IDC_PROF_QUEUE_LIST, hInst, NULL);
    SendMessageA(hProfQueueList, WM_SETFONT, (WPARAM)g_font_ui, TRUE);
    ListView_SetExtendedListViewStyle(hProfQueueList, LVS_EX_FULLROWSELECT | LVS_EX_DOUBLEBUFFER);
    g_hwnd_prof_q_hdr = ListView_GetHeader(hProfQueueList);
    if (g_himl_row != NULL) {
        ListView_SetImageList(hProfQueueList, g_himl_row, LVSIL_SMALL);
    }

    col.pszText = "ID"; col.cx = 46; col.iSubItem = 0;
    SendMessageA(hProfQueueList, LVM_INSERTCOLUMNA, 0, (LPARAM)&col);
    col.pszText = "Kitap Adi"; col.cx = 186; col.iSubItem = 1;
    SendMessageA(hProfQueueList, LVM_INSERTCOLUMNA, 1, (LPARAM)&col);
    col.pszText = "Yazar"; col.cx = 134; col.iSubItem = 2;
    SendMessageA(hProfQueueList, LVM_INSERTCOLUMNA, 2, (LPARAM)&col);
    col.pszText = "Sira"; col.cx = 96; col.iSubItem = 3;
    SendMessageA(hProfQueueList, LVM_INSERTCOLUMNA, 3, (LPARAM)&col);

    hBtnProfLeaveQ = CreateWindowExA(0, "BUTTON", "Siradan Cik", WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_OWNERDRAW, 28, 556, 180, 34, g_hwnd_profile, (HMENU)(INT_PTR)IDC_BTN_PROF_LEAVE_Q, hInst, NULL);

    hProfLblOld = CreateWindowExA(0, "STATIC", "Mevcut Sifre:", WS_CHILD | WS_VISIBLE, 554, 392, 120, 20, g_hwnd_profile, NULL, hInst, NULL);
    hProfOldPass = CreateWindowExA(0, "EDIT", "", WS_CHILD | WS_VISIBLE | WS_TABSTOP | ES_PASSWORD | ES_AUTOHSCROLL, 690, 392, 166, 20, g_hwnd_profile, (HMENU)(INT_PTR)IDC_PROF_OLD_PASS, hInst, NULL);
    SendMessageA(hProfOldPass, EM_SETLIMITTEXT, MAX_USERNAME - 1, 0);
    SendMessageA(hProfOldPass, EM_SETPASSWORDCHAR, g_pass_char, 0);

    hProfLblNew = CreateWindowExA(0, "STATIC", "Yeni Sifre:", WS_CHILD | WS_VISIBLE, 554, 436, 120, 20, g_hwnd_profile, NULL, hInst, NULL);
    hProfNewPass = CreateWindowExA(0, "EDIT", "", WS_CHILD | WS_VISIBLE | WS_TABSTOP | ES_PASSWORD | ES_AUTOHSCROLL, 690, 436, 226, 20, g_hwnd_profile, (HMENU)(INT_PTR)IDC_PROF_NEW_PASS, hInst, NULL);
    SendMessageA(hProfNewPass, EM_SETLIMITTEXT, MAX_USERNAME - 1, 0);
    SendMessageA(hProfNewPass, EM_SETPASSWORDCHAR, g_pass_char, 0);

    hProfLblNew2 = CreateWindowExA(0, "STATIC", "Yeni (Tekrar):", WS_CHILD | WS_VISIBLE, 554, 480, 120, 20, g_hwnd_profile, NULL, hInst, NULL);
    hProfNewPass2 = CreateWindowExA(0, "EDIT", "", WS_CHILD | WS_VISIBLE | WS_TABSTOP | ES_PASSWORD | ES_AUTOHSCROLL, 690, 480, 226, 20, g_hwnd_profile, (HMENU)(INT_PTR)IDC_PROF_NEW_PASS2, hInst, NULL);
    SendMessageA(hProfNewPass2, EM_SETLIMITTEXT, MAX_USERNAME - 1, 0);
    SendMessageA(hProfNewPass2, EM_SETPASSWORDCHAR, g_pass_char, 0);

    hBtnProfShowPass = CreateWindowExA(0, "BUTTON", "Goster", WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_OWNERDRAW, 862, 390, 58, 24, g_hwnd_profile, (HMENU)(INT_PTR)IDC_BTN_PROF_SHOW_PASS, hInst, NULL);
    hBtnProfChgPass = CreateWindowExA(0, "BUTTON", "Sifreyi Guncelle", WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_OWNERDRAW, 554, 524, 372, 34, g_hwnd_profile, (HMENU)(INT_PTR)IDC_BTN_PROF_CHG_PASS, hInst, NULL);

    SendMessageA(hBtnProfHistory, WM_SETFONT, (WPARAM)g_font_bold, TRUE);
    SendMessageA(hBtnProfReturn, WM_SETFONT, (WPARAM)g_font_bold, TRUE);
    SendMessageA(hBtnProfExtend, WM_SETFONT, (WPARAM)g_font_bold, TRUE);
    SendMessageA(hBtnProfLeaveQ, WM_SETFONT, (WPARAM)g_font_bold, TRUE);
    SendMessageA(hProfLblOld, WM_SETFONT, (WPARAM)g_font_bold, TRUE);
    SendMessageA(hProfOldPass, WM_SETFONT, (WPARAM)g_font_ui, TRUE);
    SendMessageA(hBtnProfShowPass, WM_SETFONT, (WPARAM)g_font_small, TRUE);
    SendMessageA(hProfLblNew, WM_SETFONT, (WPARAM)g_font_bold, TRUE);
    SendMessageA(hProfNewPass, WM_SETFONT, (WPARAM)g_font_ui, TRUE);
    SendMessageA(hProfLblNew2, WM_SETFONT, (WPARAM)g_font_bold, TRUE);
    SendMessageA(hProfNewPass2, WM_SETFONT, (WPARAM)g_font_ui, TRUE);
    SendMessageA(hBtnProfChgPass, WM_SETFONT, (WPARAM)g_font_bold, TRUE);

    RECT crc;
    GetClientRect(g_hwnd_profile, &crc);
    layout_profile_window(g_hwnd_profile, crc.right, crc.bottom);

    g_prof_pass_visible = 0;
    set_prof_status("Profil ozetiniz ve aktif islemleriniz asagida listelenmistir.", STATUS_INFO);
    populate_profile_lists();

    apply_dark_titlebar(g_hwnd_profile);
    apply_generic_listview_theme(hProfBorrowedList, g_hwnd_prof_b_hdr);
    apply_generic_listview_theme(hProfQueueList, g_hwnd_prof_q_hdr);
    refresh_window_tree(g_hwnd_profile);
    SetFocus(hProfBorrowedList);
}

static LRESULT CALLBACK CatDlgWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_ERASEBKGND:
            return 1;
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC hdc_screen = BeginPaint(hwnd, &ps);
            RECT rc;
            GetClientRect(hwnd, &rc);

            HDC mem_dc = CreateCompatibleDC(hdc_screen);
            HBITMAP mem_bmp = (mem_dc != NULL) ? CreateCompatibleBitmap(hdc_screen, rc.right, rc.bottom) : NULL;
            HDC hdc = (mem_dc != NULL && mem_bmp != NULL) ? mem_dc : hdc_screen;
            HGDIOBJ old_bmp = (hdc == mem_dc) ? SelectObject(mem_dc, mem_bmp) : NULL;

            FillRect(hdc, &rc, g_brush_bg);
            const ThemePalette *t = get_theme();
            COLORREF card_bg = t->card;
            COLORREF card_bd = t->border;
            COLORREF focus_col = t->focus;

            draw_elevated_card(hdc, 14, 14, 352, 142, card_bg, card_bd, 12);

            SetBkMode(hdc, TRANSPARENT);
            HGDIOBJ old_f = SelectObject(hdc, g_font_bold);
            SetTextColor(hdc, t->text_main);
            RECT r_hdr = {28, 24, 352, 44};
            DrawTextA(hdc, "YENI KATEGORI EKLE", -1, &r_hdr, DT_LEFT | DT_SINGLELINE);

            draw_input_frame(hdc, 28, 52, 324, 34, 8, GetFocus() == hCatDlgEdit, focus_col);

            if (g_cat_dlg_msg[0] != '\0') {
                SelectObject(hdc, g_font_small);
                SetTextColor(hdc, t->status_bad);
                RECT r_err = {28, 90, 352, 108};
                DrawTextA(hdc, g_cat_dlg_msg, -1, &r_err, DT_LEFT | DT_SINGLELINE | DT_END_ELLIPSIS);
            }
            SelectObject(hdc, old_f);

            if (hdc == mem_dc) {
                BitBlt(hdc_screen, 0, 0, rc.right, rc.bottom, mem_dc, 0, 0, SRCCOPY);
                SelectObject(mem_dc, old_bmp);
            }
            if (mem_bmp != NULL) {
                DeleteObject(mem_bmp);
            }
            if (mem_dc != NULL) {
                DeleteDC(mem_dc);
            }
            EndPaint(hwnd, &ps);
            return 0;
        }
        case WM_SETCURSOR: {
            HWND hTarget = (HWND)wParam;
            if (hTarget != g_hovered_btn && (hTarget == hwnd || IsChild(hwnd, hTarget))) {
                HWND prev = g_hovered_btn;
                g_hovered_btn = is_styled_button(hTarget) ? hTarget : NULL;
                if (prev != NULL && IsWindow(prev)) {
                    InvalidateRect(prev, NULL, FALSE);
                }
                if (g_hovered_btn != NULL) {
                    InvalidateRect(g_hovered_btn, NULL, FALSE);
                    TRACKMOUSEEVENT tme;
                    tme.cbSize = sizeof(TRACKMOUSEEVENT);
                    tme.dwFlags = TME_LEAVE;
                    tme.hwndTrack = hwnd;
                    tme.dwHoverTime = 0;
                    TrackMouseEvent(&tme);
                }
            }
            if (is_styled_button(hTarget)) {
                SetCursor(LoadCursorA(NULL, IDC_HAND));
                return TRUE;
            }
            break;
        }
        case WM_MOUSELEAVE:
            if (g_hovered_btn != NULL) {
                HWND prev = g_hovered_btn;
                g_hovered_btn = NULL;
                if (IsWindow(prev)) {
                    InvalidateRect(prev, NULL, FALSE);
                }
            }
            return 0;
        case WM_DRAWITEM: {
            LPDRAWITEMSTRUCT dis = (LPDRAWITEMSTRUCT)lParam;
            if (dis->CtlType == ODT_BUTTON) {
                handle_draw_button(dis, get_card_bg_color());
                return TRUE;
            }
            break;
        }
        case WM_CTLCOLOREDIT: {
            HDC hdc = (HDC)wParam;
            const ThemePalette *t = get_theme();
            SetTextColor(hdc, t->text_main);
            SetBkColor(hdc, t->input);
            return (LRESULT)g_brush_input;
        }
        case WM_COMMAND: {
            int id = LOWORD(wParam);
            int code = HIWORD(wParam);
            if (id == IDC_CAT_DLG_EDIT && (code == EN_SETFOCUS || code == EN_KILLFOCUS)) {
                InvalidateRect(hwnd, NULL, FALSE);
                InvalidateRect(hCatDlgEdit, NULL, TRUE);
                return 0;
            }
            if (id == IDC_CAT_DLG_EDIT && code == EN_CHANGE && g_cat_dlg_msg[0] != '\0') {
                g_cat_dlg_msg[0] = '\0';
                InvalidateRect(hwnd, NULL, FALSE);
                return 0;
            }
            if (id == IDC_BTN_CAT_CANCEL) {
                PostMessageA(hwnd, WM_CLOSE, 0, 0);
                return 0;
            }
            if (id == IDC_BTN_CAT_OK) {
                char raw[MAX_CATEGORY];
                char clean[MAX_CATEGORY];
                GetWindowTextA(hCatDlgEdit, raw, sizeof(raw));
                trim_copy_str(raw, clean, sizeof(clean));

                if (clean[0] == '\0') {
                    snprintf(g_cat_dlg_msg, sizeof(g_cat_dlg_msg), "Kategori adi bos birakilamaz.");
                    InvalidateRect(hwnd, NULL, FALSE);
                    SetFocus(hCatDlgEdit);
                    return 0;
                }
                if (has_invalid_csv_chars(clean)) {
                    snprintf(g_cat_dlg_msg, sizeof(g_cat_dlg_msg), "Kategori adi virgul (,) veya satir sonu iceremez.");
                    InvalidateRect(hwnd, NULL, FALSE);
                    SetFocus(hCatDlgEdit);
                    return 0;
                }
                for (int i = 0; i < g_category_count; i++) {
                    if (category_equals_nocase(g_categories[i], clean)) {
                        snprintf(g_cat_dlg_msg, sizeof(g_cat_dlg_msg), "'%s' kategorisi zaten kayitli.", g_categories[i]);
                        InvalidateRect(hwnd, NULL, FALSE);
                        SetFocus(hCatDlgEdit);
                        SendMessageA(hCatDlgEdit, EM_SETSEL, 0, -1);
                        return 0;
                    }
                }
                if (g_category_count >= MAX_CATEGORIES) {
                    snprintf(g_cat_dlg_msg, sizeof(g_cat_dlg_msg), "Maksimum kategori kapasitesine ulasildi.");
                    InvalidateRect(hwnd, NULL, FALSE);
                    return 0;
                }

                strncpy(g_categories[g_category_count], clean, MAX_CATEGORY - 1);
                g_categories[g_category_count][MAX_CATEGORY - 1] = '\0';
                g_category_count++;
                csv_save_categories(CATEGORIES_FILE, (const char (*)[MAX_CATEGORY])g_categories, g_category_count);
                populate_category_combos(clean, 1);

                char msg[160];
                snprintf(msg, sizeof(msg), "Yeni kategori eklendi ve secildi: '%s'.", clean);
                set_status_ex(msg, STATUS_OK);
                PostMessageA(hwnd, WM_CLOSE, 0, 0);
                return 0;
            }
            break;
        }
        case WM_CLOSE:
            if (g_hovered_btn != NULL && IsChild(hwnd, g_hovered_btn)) {
                g_hovered_btn = NULL;
            }
            g_hwnd_cat_dlg = NULL;
            hCatDlgEdit = NULL;
            g_cat_dlg_msg[0] = '\0';
            DestroyWindow(hwnd);
            return 0;
    }
    return DefWindowProcA(hwnd, msg, wParam, lParam);
}

static void open_add_category_dialog(void) {
    if (!member_is_staff(&g_active_member)) {
        return;
    }
    if (g_hwnd_cat_dlg != NULL && IsWindow(g_hwnd_cat_dlg)) {
        SetForegroundWindow(g_hwnd_cat_dlg);
        if (hCatDlgEdit != NULL) {
            SetFocus(hCatDlgEdit);
        }
        return;
    }
    HINSTANCE hInst = GetModuleHandleA(NULL);
    DWORD style = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_CLIPCHILDREN | WS_VISIBLE;
    DWORD ex_style = WS_EX_DLGMODALFRAME;
    RECT wrc = {0, 0, 380, 170};
    AdjustWindowRectEx(&wrc, style, FALSE, ex_style);

    g_cat_dlg_msg[0] = '\0';
    g_hwnd_cat_dlg = CreateWindowExA(
        ex_style, "KutuphaneCatDlgClass",
        "Yeni Kategori Ekle",
        style,
        CW_USEDEFAULT, CW_USEDEFAULT,
        wrc.right - wrc.left, wrc.bottom - wrc.top,
        g_hwnd_main, NULL, hInst, NULL);
    if (g_hwnd_cat_dlg == NULL) {
        return;
    }

    hCatDlgEdit = CreateWindowExA(
        0, "EDIT", "",
        WS_CHILD | WS_VISIBLE | WS_TABSTOP | ES_AUTOHSCROLL,
        38, 59, 304, 20, g_hwnd_cat_dlg, (HMENU)(INT_PTR)IDC_CAT_DLG_EDIT, hInst, NULL);
    SendMessageA(hCatDlgEdit, EM_SETLIMITTEXT, MAX_CATEGORY - 1, 0);

    HWND bOk = CreateWindowExA(0, "BUTTON", "Kategori Ekle", WS_CHILD | WS_VISIBLE | BS_OWNERDRAW, 134, 112, 126, 32, g_hwnd_cat_dlg, (HMENU)(INT_PTR)IDC_BTN_CAT_OK, hInst, NULL);
    HWND bCancel = CreateWindowExA(0, "BUTTON", "Iptal", WS_CHILD | WS_VISIBLE | BS_OWNERDRAW, 268, 112, 84, 32, g_hwnd_cat_dlg, (HMENU)(INT_PTR)IDC_BTN_CAT_CANCEL, hInst, NULL);

    SendMessageA(hCatDlgEdit, WM_SETFONT, (WPARAM)g_font_ui, TRUE);
    SendMessageA(bOk, WM_SETFONT, (WPARAM)g_font_bold, TRUE);
    SendMessageA(bCancel, WM_SETFONT, (WPARAM)g_font_bold, TRUE);

    apply_dark_titlebar(g_hwnd_cat_dlg);
    refresh_window_tree(g_hwnd_cat_dlg);
    SetFocus(hCatDlgEdit);
}

static LRESULT CALLBACK RetDlgWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_ERASEBKGND:
            return 1;
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC hdc_screen = BeginPaint(hwnd, &ps);
            RECT rc;
            GetClientRect(hwnd, &rc);

            HDC mem_dc = CreateCompatibleDC(hdc_screen);
            HBITMAP mem_bmp = (mem_dc != NULL) ? CreateCompatibleBitmap(hdc_screen, rc.right, rc.bottom) : NULL;
            HDC hdc = (mem_dc != NULL && mem_bmp != NULL) ? mem_dc : hdc_screen;
            HGDIOBJ old_bmp = (hdc == mem_dc) ? SelectObject(mem_dc, mem_bmp) : NULL;

            FillRect(hdc, &rc, g_brush_bg);
            const ThemePalette *t = get_theme();
            COLORREF card_bg = t->card;
            COLORREF card_bd = t->border;
            COLORREF txt_sub = t->text_muted;

            draw_elevated_card(hdc, 14, 14, 392, 148, card_bg, card_bd, 12);

            SetBkMode(hdc, TRANSPARENT);
            HGDIOBJ old_f = SelectObject(hdc, g_font_bold);
            SetTextColor(hdc, t->text_main);
            RECT r_hdr = {28, 24, 392, 44};
            DrawTextA(hdc, "IADE ALINACAK UYEYI SECIN", -1, &r_hdr, DT_LEFT | DT_SINGLELINE);

            SelectObject(hdc, g_font_small);
            SetTextColor(hdc, txt_sub);
            Book *b = avl_search(g_avl_root, g_ret_dlg_book_id);
            char sub[192];
            snprintf(sub, sizeof(sub), "Kitap: %s (Birden fazla kopya oduncte)", b ? b->title : "-");
            RECT r_sub = {28, 44, 392, 62};
            DrawTextA(hdc, sub, -1, &r_sub, DT_LEFT | DT_SINGLELINE | DT_END_ELLIPSIS);
            SelectObject(hdc, old_f);

            if (hdc == mem_dc) {
                BitBlt(hdc_screen, 0, 0, rc.right, rc.bottom, mem_dc, 0, 0, SRCCOPY);
                SelectObject(mem_dc, old_bmp);
            }
            if (mem_bmp != NULL) {
                DeleteObject(mem_bmp);
            }
            if (mem_dc != NULL) {
                DeleteDC(mem_dc);
            }
            EndPaint(hwnd, &ps);
            return 0;
        }
        case WM_MEASUREITEM: {
            LPMEASUREITEMSTRUCT mis = (LPMEASUREITEMSTRUCT)lParam;
            if (mis->CtlType == ODT_COMBOBOX) {
                mis->itemHeight = 24;
                return TRUE;
            }
            break;
        }
        case WM_SETCURSOR: {
            HWND hTarget = (HWND)wParam;
            if (hTarget != g_hovered_btn && (hTarget == hwnd || IsChild(hwnd, hTarget))) {
                HWND prev = g_hovered_btn;
                g_hovered_btn = is_styled_button(hTarget) ? hTarget : NULL;
                if (prev != NULL && IsWindow(prev)) {
                    InvalidateRect(prev, NULL, FALSE);
                }
                if (g_hovered_btn != NULL) {
                    InvalidateRect(g_hovered_btn, NULL, FALSE);
                    TRACKMOUSEEVENT tme;
                    tme.cbSize = sizeof(TRACKMOUSEEVENT);
                    tme.dwFlags = TME_LEAVE;
                    tme.hwndTrack = hwnd;
                    tme.dwHoverTime = 0;
                    TrackMouseEvent(&tme);
                }
            }
            if (is_styled_button(hTarget)) {
                SetCursor(LoadCursorA(NULL, IDC_HAND));
                return TRUE;
            }
            break;
        }
        case WM_MOUSELEAVE:
            if (g_hovered_btn != NULL) {
                HWND prev = g_hovered_btn;
                g_hovered_btn = NULL;
                if (IsWindow(prev)) {
                    InvalidateRect(prev, NULL, FALSE);
                }
            }
            return 0;
        case WM_DRAWITEM: {
            LPDRAWITEMSTRUCT dis = (LPDRAWITEMSTRUCT)lParam;
            if (dis->CtlType == ODT_COMBOBOX) {
                handle_draw_combobox(dis);
                return TRUE;
            }
            if (dis->CtlType == ODT_BUTTON) {
                handle_draw_button(dis, get_card_bg_color());
                return TRUE;
            }
            break;
        }
        case WM_CTLCOLORLISTBOX: {
            HDC hdc = (HDC)wParam;
            const ThemePalette *t = get_theme();
            SetTextColor(hdc, t->text_main);
            SetBkColor(hdc, t->input);
            return (LRESULT)g_brush_input;
        }
        case WM_COMMAND: {
            int id = LOWORD(wParam);
            int code = HIWORD(wParam);
            if (id == IDC_RET_DLG_COMBO &&
                (code == CBN_DROPDOWN || code == CBN_CLOSEUP || code == CBN_SELCHANGE)) {
                InvalidateRect(hRetDlgCombo, NULL, FALSE);
                return 0;
            }
            if (id == IDC_BTN_RET_CANCEL) {
                PostMessageA(hwnd, WM_CLOSE, 0, 0);
                return 0;
            }
            if (id == IDC_BTN_RET_OK) {
                int sel = (int)SendMessageA(hRetDlgCombo, CB_GETCURSEL, 0, 0);
                if (sel >= 0 && sel < g_ret_dlg_count) {
                    int mid = g_ret_dlg_members[sel];
                    Book *b = avl_search(g_avl_root, g_ret_dlg_book_id);
                    int lidx = loans_find_index(g_loans, g_loan_count, g_ret_dlg_book_id, mid);
                    if (b != NULL && lidx != -1) {
                        char st[256];
                        process_loan_return_gui(hwnd, b, lidx, st, sizeof(st));
                        set_status_ex(st, STATUS_OK);
                    }
                }
                PostMessageA(hwnd, WM_CLOSE, 0, 0);
                return 0;
            }
            break;
        }
        case WM_CLOSE:
            if (g_hovered_btn != NULL && IsChild(hwnd, g_hovered_btn)) {
                g_hovered_btn = NULL;
            }
            if (g_hovered_combo == hRetDlgCombo) {
                g_hovered_combo = NULL;
            }
            g_hwnd_ret_dlg = NULL;
            hRetDlgCombo = NULL;
            g_ret_dlg_book_id = -1;
            g_ret_dlg_count = 0;
            DestroyWindow(hwnd);
            return 0;
    }
    return DefWindowProcA(hwnd, msg, wParam, lParam);
}

static void open_return_picker_dialog(Book *b) {
    if (b == NULL || !member_is_staff(&g_active_member)) {
        return;
    }
    if (g_hwnd_ret_dlg != NULL && IsWindow(g_hwnd_ret_dlg)) {
        SendMessageA(g_hwnd_ret_dlg, WM_CLOSE, 0, 0);
    }

    g_ret_dlg_book_id = b->id;
    g_ret_dlg_count = 0;

    HINSTANCE hInst = GetModuleHandleA(NULL);
    DWORD style = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_CLIPCHILDREN | WS_VISIBLE;
    DWORD ex_style = WS_EX_DLGMODALFRAME;
    RECT wrc = {0, 0, 420, 176};
    AdjustWindowRectEx(&wrc, style, FALSE, ex_style);

    g_hwnd_ret_dlg = CreateWindowExA(
        ex_style, "KutuphaneRetDlgClass",
        "Kopya Iade Secimi",
        style,
        CW_USEDEFAULT, CW_USEDEFAULT,
        wrc.right - wrc.left, wrc.bottom - wrc.top,
        g_hwnd_main, NULL, hInst, NULL);
    if (g_hwnd_ret_dlg == NULL) {
        return;
    }

    hRetDlgCombo = CreateWindowExA(
        0, "COMBOBOX", "",
        WS_CHILD | WS_VISIBLE | CBS_DROPDOWNLIST | CBS_OWNERDRAWFIXED | CBS_HASSTRINGS | WS_VSCROLL,
        28, 70, 364, 180, g_hwnd_ret_dlg, (HMENU)(INT_PTR)IDC_RET_DLG_COMBO, hInst, NULL);
    SendMessageA(hRetDlgCombo, CB_SETITEMHEIGHT, (WPARAM)-1, 24);
    attach_combo_subclass(hRetDlgCombo);

    for (int i = 0; i < g_loan_count && g_ret_dlg_count < 64; i++) {
        if (g_loans[i].book_id != b->id) {
            continue;
        }
        const ActiveLoan *l = &g_loans[i];
        char label[128];
        int late = loan_overdue_days(l);
        if (late > 0) {
            snprintf(label, sizeof(label), "#%d - %s (%d/%d gun | Gecikti: %d TL)",
                     l->member_id, find_member_name(l->member_id),
                     l->days_borrowed, loan_due_limit(l), loan_fine_tl(l));
        } else {
            snprintf(label, sizeof(label), "#%d - %s (%d/%d gun%s)",
                     l->member_id, find_member_name(l->member_id),
                     l->days_borrowed, loan_due_limit(l), l->extended ? " +3" : "");
        }
        SendMessageA(hRetDlgCombo, CB_ADDSTRING, 0, (LPARAM)label);
        g_ret_dlg_members[g_ret_dlg_count++] = l->member_id;
    }
    if (g_ret_dlg_count > 0) {
        SendMessageA(hRetDlgCombo, CB_SETCURSEL, 0, 0);
    }

    HWND bOk = CreateWindowExA(0, "BUTTON", "Secili Kopyayi Iade Al", WS_CHILD | WS_VISIBLE | BS_OWNERDRAW, 126, 118, 174, 32, g_hwnd_ret_dlg, (HMENU)(INT_PTR)IDC_BTN_RET_OK, hInst, NULL);
    HWND bCancel = CreateWindowExA(0, "BUTTON", "Iptal", WS_CHILD | WS_VISIBLE | BS_OWNERDRAW, 308, 118, 84, 32, g_hwnd_ret_dlg, (HMENU)(INT_PTR)IDC_BTN_RET_CANCEL, hInst, NULL);

    SendMessageA(hRetDlgCombo, WM_SETFONT, (WPARAM)g_font_ui, TRUE);
    SendMessageA(bOk, WM_SETFONT, (WPARAM)g_font_bold, TRUE);
    SendMessageA(bCancel, WM_SETFONT, (WPARAM)g_font_bold, TRUE);

    apply_dark_titlebar(g_hwnd_ret_dlg);
    apply_combo_theme(hRetDlgCombo);
    refresh_window_tree(g_hwnd_ret_dlg);
}

static void add_login_ctrl(HWND h, HFONT f) {
    SendMessageA(h, WM_SETFONT, (WPARAM)f, TRUE);
    g_login_controls[g_login_ctrl_count++] = h;
}

static void add_reg_ctrl(HWND h, HFONT f) {
    SendMessageA(h, WM_SETFONT, (WPARAM)f, TRUE);
    g_register_controls[g_register_ctrl_count++] = h;
}

static void add_dash_ctrl(HWND h, HFONT f) {
    SendMessageA(h, WM_SETFONT, (WPARAM)f, TRUE);
    g_dash_controls[g_dash_ctrl_count++] = h;
}

static void add_admin_ctrl(HWND h, HFONT f) {
    SendMessageA(h, WM_SETFONT, (WPARAM)f, TRUE);
    g_admin_controls[g_admin_ctrl_count++] = h;
}

static HWND create_input_box(HWND parent, HINSTANCE hInst, int id, DWORD extra_style,
                             int fx, int fy, int fw, int fh, int pad_right, int radius,
                             int view, int admin_only, const char *cue) {
    int ey = fy + (fh - 20) / 2;
    int ew = fw - 20 - pad_right;
    HWND hEdit = CreateWindowExA(
        0, "EDIT", "",
        WS_CHILD | extra_style,
        fx + 10, ey, ew, 20,
        parent, (HMENU)(INT_PTR)id, hInst, NULL);
    register_input_box(hEdit, fx, fy, fw, fh, radius, view, admin_only, cue);
    attach_edit_subclass(hEdit);
    return hEdit;
}

static void setup_button_styles(void) {
    /* A. Dolu (Solid) Ana Aksiyon Butonlari */
    /* Indigo: Giris, Kayit/Kaydet, Odunc Al, Ekle, Uzat */
    register_btn_style(IDC_BTN_LOGIN, BTN_SOLID_INDIGO);
    register_btn_style(IDC_BTN_REG_SUBMIT, BTN_SOLID_INDIGO);
    register_btn_style(IDC_BTN_BORROW, BTN_SOLID_INDIGO);
    register_btn_style(IDC_BTN_ADD_BOOK, BTN_SOLID_INDIGO);
    register_btn_style(IDC_BTN_USER_ADD, BTN_SOLID_INDIGO);
    register_btn_style(IDC_BTN_USER_SAVE, BTN_SOLID_INDIGO);
    register_btn_style(IDC_BTN_PROF_CHG_PASS, BTN_SOLID_INDIGO);
    register_btn_style(IDC_BTN_PROF_EXTEND, BTN_SOLID_INDIGO);
    register_btn_style(IDC_BTN_HIST_BORROW, BTN_SOLID_INDIGO);

    /* Zumrut: Iade Et, Onay / Tamam */
    register_btn_style(IDC_BTN_RETURN, BTN_SOLID_EMERALD);
    register_btn_style(IDC_BTN_PROF_RETURN, BTN_SOLID_EMERALD);
    register_btn_style(IDC_BTN_CAT_OK, BTN_SOLID_EMERALD);
    register_btn_style(IDC_BTN_RET_OK, BTN_SOLID_EMERALD);

    /* Menekse: Bekleme Kuyrugu (FIFO Queue) */
    register_btn_style(IDC_BTN_QUEUE_VIEW, BTN_SOLID_VIOLET);

    /* Okyanus Teal: Kitap Oneri Grafi & Yol Bul (BFS & Dijkstra) */
    register_btn_style(IDC_BTN_GRAPH_VIEW, BTN_SOLID_OCEAN);
    register_btn_style(IDC_BTN_GRAPH_PATH, BTN_SOLID_OCEAN);

    /* B. Canli Dolgulu-Cerceveli (Tinted Jewel) Butonlar */
    /* Gul / Mercan: Sil, Cikis, Iptal / Kapat */
    register_btn_style(IDC_BTN_LOGOUT, BTN_JEWEL_ROSE);
    register_btn_style(IDC_BTN_DEL_BOOK, BTN_JEWEL_ROSE);
    register_btn_style(IDC_BTN_USER_DEL, BTN_JEWEL_ROSE);
    register_btn_style(IDC_BTN_PROF_LEAVE_Q, BTN_JEWEL_ROSE);
    register_btn_style(IDC_BTN_CAT_CANCEL, BTN_JEWEL_ROSE);
    register_btn_style(IDC_BTN_RET_CANCEL, BTN_JEWEL_ROSE);

    /* Indigo: Geri Al (Undo), ID/Yil Bul, Oneri, Sifre Goster */
    register_btn_style(IDC_BTN_UNDO_DEL, BTN_JEWEL_INDIGO);
    register_btn_style(IDC_BTN_AVL_SEARCH, BTN_JEWEL_INDIGO);
    register_btn_style(IDC_BTN_YEAR_SEARCH, BTN_JEWEL_INDIGO);
    register_btn_style(IDC_BTN_GRAPH_REC, BTN_JEWEL_INDIGO);

    /* Kehribar: Gecikenler ve Ceza Raporu, Tema, Puanla */
    register_btn_style(IDC_BTN_OVERDUE, BTN_JEWEL_AMBER);
    register_btn_style(IDC_BTN_THEME, BTN_JEWEL_AMBER);
    register_btn_style(IDC_BTN_LOGIN_THEME, BTN_JEWEL_AMBER);
    register_btn_style(IDC_BTN_HIST_RATE, BTN_JEWEL_AMBER);

    /* Turkuaz / Teal: Kullanici Yonetimi, Tumu, Temizle, Benzer Oneriler */
    register_btn_style(IDC_BTN_USERS, BTN_JEWEL_TEAL);
    register_btn_style(IDC_BTN_HIST_SIMILAR, BTN_JEWEL_TEAL);

    /* Menekse: Profilim, Okuma Gecmisi, Geri Don */
    register_btn_style(IDC_BTN_PROFILE, BTN_JEWEL_VIOLET);
    register_btn_style(IDC_BTN_PROF_HISTORY, BTN_JEWEL_VIOLET);
    register_btn_style(IDC_BTN_REG_BACK, BTN_JEWEL_VIOLET);

    /* Gokyuzu Cyan: Big-O & Benchmark */
    register_btn_style(IDC_BTN_BENCHMARK, BTN_JEWEL_CYAN);

    /* Zumrut: + Kat, Yeni Hesap Olustur */
    register_btn_style(IDC_BTN_ADD_CAT, BTN_JEWEL_EMERALD);
    register_btn_style(IDC_BTN_REGISTER, BTN_JEWEL_EMERALD);

    update_subtle_btn_styles();
}

static void init_ui_controls(HWND hwnd, HINSTANCE hInst) {
    setup_button_styles();

    hBtnLoginTheme = CreateWindowExA(0, "BUTTON", "Tema: Acik", WS_CHILD | WS_TABSTOP | BS_OWNERDRAW, 920, 20, 115, 32, hwnd, (HMENU)(INT_PTR)IDC_BTN_LOGIN_THEME, hInst, NULL);
    SendMessageA(hBtnLoginTheme, WM_SETFONT, (WPARAM)g_font_bold, TRUE);

    hLoginTitle = CreateWindowExA(0, "STATIC", "KUTUPHANE ARAMA MOTORU", WS_CHILD | SS_CENTER, 310, 142, 440, 36, hwnd, NULL, hInst, NULL);
    add_login_ctrl(hLoginTitle, g_font_title);

    hLoginSub = CreateWindowExA(0, "STATIC", "AVL Tree  |  Trie  |  Graph (BFS & Dijkstra)  |  QuickSort & MergeSort", WS_CHILD | SS_CENTER | SS_NOPREFIX, 310, 180, 440, 20, hwnd, NULL, hInst, NULL);
    add_login_ctrl(hLoginSub, g_font_small);

    hLblUser = CreateWindowExA(0, "STATIC", "Kullanici Adi", WS_CHILD, 340, 218, 200, 18, hwnd, NULL, hInst, NULL);
    add_login_ctrl(hLblUser, g_font_bold);
    hEditUser = create_input_box(hwnd, hInst, IDC_LOGIN_USER, WS_TABSTOP | ES_AUTOHSCROLL, 340, 240, 380, 36, 0, 10, VIEW_LOGIN, 0, "Kullanici adiniz");
    add_login_ctrl(hEditUser, g_font_ui);

    hLblPass = CreateWindowExA(0, "STATIC", "Sifre", WS_CHILD, 340, 290, 200, 18, hwnd, NULL, hInst, NULL);
    add_login_ctrl(hLblPass, g_font_bold);
    hEditPass = create_input_box(hwnd, hInst, IDC_LOGIN_PASS, WS_TABSTOP | ES_PASSWORD | ES_AUTOHSCROLL, 340, 312, 380, 36, 62, 10, VIEW_LOGIN, 0, "Sifreniz");
    add_login_ctrl(hEditPass, g_font_ui);

    g_pass_char = (WPARAM)SendMessageA(hEditPass, EM_GETPASSWORDCHAR, 0, 0);
    if (g_pass_char == 0) {
        g_pass_char = '*';
    }

    hBtnLoginShowPass = CreateWindowExA(0, "BUTTON", "Goster", WS_CHILD | BS_OWNERDRAW, 656, 318, 58, 24, hwnd, (HMENU)(INT_PTR)IDC_BTN_LOGIN_SHOW_PASS, hInst, NULL);
    add_login_ctrl(hBtnLoginShowPass, g_font_small);

    hBtnLogin = CreateWindowExA(0, "BUTTON", "Oturum Ac", WS_CHILD | WS_TABSTOP | BS_OWNERDRAW, 340, 386, 184, 38, hwnd, (HMENU)(INT_PTR)IDC_BTN_LOGIN, hInst, NULL);
    add_login_ctrl(hBtnLogin, g_font_bold);

    hBtnReg = CreateWindowExA(0, "BUTTON", "Yeni Kayit Ol", WS_CHILD | WS_TABSTOP | BS_OWNERDRAW, 536, 386, 184, 38, hwnd, (HMENU)(INT_PTR)IDC_BTN_REGISTER, hInst, NULL);
    add_login_ctrl(hBtnReg, g_font_bold);

    hLoginHint = CreateWindowExA(0, "STATIC", "Main Admin: admin / admin   |   Admin: fatih / 1234   |   Uye: lwod / 123", WS_CHILD | SS_CENTER, 310, 446, 440, 20, hwnd, NULL, hInst, NULL);
    add_login_ctrl(hLoginHint, g_font_small);

    hRegTitle = CreateWindowExA(0, "STATIC", "YENI UYE KAYDI", WS_CHILD | SS_CENTER, 310, 114, 440, 36, hwnd, NULL, hInst, NULL);
    add_reg_ctrl(hRegTitle, g_font_title);

    hRegSub = CreateWindowExA(0, "STATIC", "Standart uye hesabi olusturmak icin bilgileri girin", WS_CHILD | SS_CENTER, 310, 152, 440, 20, hwnd, NULL, hInst, NULL);
    add_reg_ctrl(hRegSub, g_font_small);

    hLblRegUser = CreateWindowExA(0, "STATIC", "Yeni Kullanici Adi", WS_CHILD, 340, 188, 240, 18, hwnd, NULL, hInst, NULL);
    add_reg_ctrl(hLblRegUser, g_font_bold);
    hEditRegUser = create_input_box(hwnd, hInst, IDC_REG_USER, WS_TABSTOP | ES_AUTOHSCROLL, 340, 210, 380, 36, 0, 10, VIEW_REGISTER, 0, "Benzersiz kullanici adi");
    add_reg_ctrl(hEditRegUser, g_font_ui);

    hLblRegPass = CreateWindowExA(0, "STATIC", "Sifre", WS_CHILD, 340, 258, 240, 18, hwnd, NULL, hInst, NULL);
    add_reg_ctrl(hLblRegPass, g_font_bold);
    hEditRegPass = create_input_box(hwnd, hInst, IDC_REG_PASS, WS_TABSTOP | ES_PASSWORD | ES_AUTOHSCROLL, 340, 280, 380, 36, 62, 10, VIEW_REGISTER, 0, "Sifre belirleyin");
    add_reg_ctrl(hEditRegPass, g_font_ui);

    hBtnRegShowPass = CreateWindowExA(0, "BUTTON", "Goster", WS_CHILD | BS_OWNERDRAW, 656, 286, 58, 24, hwnd, (HMENU)(INT_PTR)IDC_BTN_REG_SHOW_PASS, hInst, NULL);
    add_reg_ctrl(hBtnRegShowPass, g_font_small);

    hLblRegPass2 = CreateWindowExA(0, "STATIC", "Sifre (Tekrar)", WS_CHILD, 340, 328, 240, 18, hwnd, NULL, hInst, NULL);
    add_reg_ctrl(hLblRegPass2, g_font_bold);
    hEditRegPass2 = create_input_box(hwnd, hInst, IDC_REG_PASS2, WS_TABSTOP | ES_PASSWORD | ES_AUTOHSCROLL, 340, 350, 380, 36, 0, 10, VIEW_REGISTER, 0, "Sifreyi tekrar girin");
    add_reg_ctrl(hEditRegPass2, g_font_ui);

    hBtnRegSubmit = CreateWindowExA(0, "BUTTON", "Kaydi Tamamla", WS_CHILD | WS_TABSTOP | BS_OWNERDRAW, 340, 424, 184, 38, hwnd, (HMENU)(INT_PTR)IDC_BTN_REG_SUBMIT, hInst, NULL);
    add_reg_ctrl(hBtnRegSubmit, g_font_bold);

    hBtnRegBack = CreateWindowExA(0, "BUTTON", "Girise Don", WS_CHILD | WS_TABSTOP | BS_OWNERDRAW, 536, 424, 184, 38, hwnd, (HMENU)(INT_PTR)IDC_BTN_REG_BACK, hInst, NULL);
    add_reg_ctrl(hBtnRegBack, g_font_bold);

    hRegHint = CreateWindowExA(0, "STATIC", "Tab: Alan degistir    |    Enter: Kaydi tamamla", WS_CHILD | SS_CENTER, 310, 486, 440, 20, hwnd, NULL, hInst, NULL);
    add_reg_ctrl(hRegHint, g_font_small);

    hBtnProfile = CreateWindowExA(0, "BUTTON", "Profilim", WS_CHILD | BS_OWNERDRAW, 535, 14, 100, 30, hwnd, (HMENU)(INT_PTR)IDC_BTN_PROFILE, hInst, NULL);
    add_dash_ctrl(hBtnProfile, g_font_bold);

    hBtnBench = CreateWindowExA(0, "BUTTON", "Big-O & Benchmark", WS_CHILD | BS_OWNERDRAW, 645, 14, 160, 30, hwnd, (HMENU)(INT_PTR)IDC_BTN_BENCHMARK, hInst, NULL);
    add_dash_ctrl(hBtnBench, g_font_bold);

    hBtnTheme = CreateWindowExA(0, "BUTTON", "Tema: Acik", WS_CHILD | BS_OWNERDRAW, 815, 14, 110, 30, hwnd, (HMENU)(INT_PTR)IDC_BTN_THEME, hInst, NULL);
    add_dash_ctrl(hBtnTheme, g_font_bold);

    hBtnLogout = CreateWindowExA(0, "BUTTON", "Cikis Yap", WS_CHILD | BS_OWNERDRAW, 935, 14, 105, 30, hwnd, (HMENU)(INT_PTR)IDC_BTN_LOGOUT, hInst, NULL);
    add_dash_ctrl(hBtnLogout, g_font_bold);

    hLblTrie = CreateWindowExA(0, "STATIC", "Ara:", WS_CHILD, 30, 173, 32, 20, hwnd, NULL, hInst, NULL);
    add_dash_ctrl(hLblTrie, g_font_bold);
    hEditTrie = create_input_box(hwnd, hInst, IDC_EDIT_TRIE, ES_AUTOHSCROLL, 64, 167, 214, 30, 0, 8, VIEW_DASHBOARD, 0, "Kitap / yazar ara...");
    add_dash_ctrl(hEditTrie, g_font_ui);

    hLblFilterCat = CreateWindowExA(0, "STATIC", "Kategori:", WS_CHILD, 286, 173, 62, 20, hwnd, NULL, hInst, NULL);
    add_dash_ctrl(hLblFilterCat, g_font_bold);
    hComboFilterCat = CreateWindowExA(0, "COMBOBOX", "", WS_CHILD | CBS_DROPDOWNLIST | CBS_OWNERDRAWFIXED | CBS_HASSTRINGS | WS_VSCROLL, 350, 167, 138, 220, hwnd, (HMENU)(INT_PTR)IDC_COMBO_FILTER_CAT, hInst, NULL);
    add_dash_ctrl(hComboFilterCat, g_font_ui);
    SendMessageA(hComboFilterCat, CB_SETITEMHEIGHT, (WPARAM)-1, 24);
    attach_combo_subclass(hComboFilterCat);

    hLblAvl = CreateWindowExA(0, "STATIC", "ID:", WS_CHILD, 498, 173, 22, 20, hwnd, NULL, hInst, NULL);
    add_dash_ctrl(hLblAvl, g_font_bold);
    hEditAvl = create_input_box(hwnd, hInst, IDC_EDIT_AVL_ID, ES_NUMBER, 522, 167, 46, 30, 0, 8, VIEW_DASHBOARD, 0, "ID");
    add_dash_ctrl(hEditAvl, g_font_ui);
    hBtnAvl = CreateWindowExA(0, "BUTTON", "Bul", WS_CHILD | BS_OWNERDRAW, 572, 167, 38, 30, hwnd, (HMENU)(INT_PTR)IDC_BTN_AVL_SEARCH, hInst, NULL);
    add_dash_ctrl(hBtnAvl, g_font_bold);

    hLblYear = CreateWindowExA(0, "STATIC", "Yil:", WS_CHILD, 620, 173, 24, 20, hwnd, NULL, hInst, NULL);
    add_dash_ctrl(hLblYear, g_font_bold);
    hEditYear = create_input_box(hwnd, hInst, IDC_EDIT_YEAR, ES_NUMBER, 646, 167, 52, 30, 0, 8, VIEW_DASHBOARD, 0, "Yil");
    add_dash_ctrl(hEditYear, g_font_ui);
    hBtnYear = CreateWindowExA(0, "BUTTON", "Bul", WS_CHILD | BS_OWNERDRAW, 702, 167, 38, 30, hwnd, (HMENU)(INT_PTR)IDC_BTN_YEAR_SEARCH, hInst, NULL);
    add_dash_ctrl(hBtnYear, g_font_bold);

    hLblSort = CreateWindowExA(0, "STATIC", "Sirala:", WS_CHILD, 750, 173, 44, 20, hwnd, NULL, hInst, NULL);
    add_dash_ctrl(hLblSort, g_font_bold);
    hComboSort = CreateWindowExA(0, "COMBOBOX", "", WS_CHILD | CBS_DROPDOWNLIST | CBS_OWNERDRAWFIXED | CBS_HASSTRINGS | WS_VSCROLL, 796, 167, 164, 180, hwnd, (HMENU)(INT_PTR)IDC_COMBO_SORT, hInst, NULL);
    add_dash_ctrl(hComboSort, g_font_ui);
    SendMessageA(hComboSort, CB_ADDSTRING, 0, (LPARAM)"ID (AVL In-Order)");
    SendMessageA(hComboSort, CB_ADDSTRING, 0, (LPARAM)"Baslik (MergeSort)");
    SendMessageA(hComboSort, CB_ADDSTRING, 0, (LPARAM)"Gecikme (QuickSort)");
    SendMessageA(hComboSort, CB_ADDSTRING, 0, (LPARAM)"Yil (MergeSort)");
    SendMessageA(hComboSort, CB_ADDSTRING, 0, (LPARAM)"Puan (Ortalama)");
    SendMessageA(hComboSort, CB_SETITEMHEIGHT, (WPARAM)-1, 24);
    SendMessageA(hComboSort, CB_SETCURSEL, 0, 0);
    attach_combo_subclass(hComboSort);

    hBtnShowAll = CreateWindowExA(0, "BUTTON", "Tumu", WS_CHILD | BS_OWNERDRAW, 968, 167, 60, 30, hwnd, (HMENU)(INT_PTR)IDC_BTN_SHOW_ALL, hInst, NULL);
    add_dash_ctrl(hBtnShowAll, g_font_bold);

    hListBooks = CreateWindowExA(
        0, WC_LISTVIEWA, "",
        WS_CHILD | LVS_REPORT | LVS_SINGLESEL | LVS_SHOWSELALWAYS,
        24, 222, 1012, 290, hwnd, (HMENU)(INT_PTR)IDC_LIST_BOOKS, hInst, NULL);
    add_dash_ctrl(hListBooks, g_font_ui);
    ListView_SetExtendedListViewStyle(hListBooks, LVS_EX_FULLROWSELECT | LVS_EX_DOUBLEBUFFER);
    g_hwnd_list_hdr = ListView_GetHeader(hListBooks);

    g_himl_row = ImageList_Create(1, 32, ILC_COLOR, 1, 1);
    if (g_himl_row != NULL) {
        ListView_SetImageList(hListBooks, g_himl_row, LVSIL_SMALL);
    }
    configure_book_list_columns(0);

    hBtnBorrow = CreateWindowExA(0, "BUTTON", "Odunc Al / Bekleme Sirasina Gir", WS_CHILD | BS_OWNERDRAW, 20, 528, 255, 34, hwnd, (HMENU)(INT_PTR)IDC_BTN_BORROW, hInst, NULL);
    add_dash_ctrl(hBtnBorrow, g_font_bold);

    hBtnReturn = CreateWindowExA(0, "BUTTON", "Secili Kitabi Iade Et", WS_CHILD | BS_OWNERDRAW, 287, 528, 195, 34, hwnd, (HMENU)(INT_PTR)IDC_BTN_RETURN, hInst, NULL);
    add_dash_ctrl(hBtnReturn, g_font_bold);

    hBtnQueue = CreateWindowExA(0, "BUTTON", "Bekleme Kuyrugu", WS_CHILD | BS_OWNERDRAW, 494, 528, 235, 34, hwnd, (HMENU)(INT_PTR)IDC_BTN_QUEUE_VIEW, hInst, NULL);
    add_dash_ctrl(hBtnQueue, g_font_bold);

    hBtnGraph = CreateWindowExA(0, "BUTTON", "Kitap Oneri Grafi", WS_CHILD | BS_OWNERDRAW, 741, 528, 299, 34, hwnd, (HMENU)(INT_PTR)IDC_BTN_GRAPH_VIEW, hInst, NULL);
    add_dash_ctrl(hBtnGraph, g_font_bold);

    hLblAdminHdr = CreateWindowExA(0, "STATIC", "YONETICI KONTROL PANELI (AVL Ekle/Sil  |  Stok & Kategori  |  Stack Undo  |  Kullanici Yonetimi)", WS_CHILD | SS_NOPREFIX, 34, 584, 990, 20, hwnd, NULL, hInst, NULL);
    add_admin_ctrl(hLblAdminHdr, g_font_bold);

    hLblAddTitle = CreateWindowExA(0, "STATIC", "Adi:", WS_CHILD, 32, 615, 34, 20, hwnd, NULL, hInst, NULL);
    add_admin_ctrl(hLblAddTitle, g_font_ui);
    hEditAddTitle = create_input_box(hwnd, hInst, IDC_EDIT_ADD_TITLE, ES_AUTOHSCROLL, 68, 609, 182, 30, 0, 8, VIEW_DASHBOARD, 1, "Orn: Sefiller");
    add_admin_ctrl(hEditAddTitle, g_font_ui);

    hLblAddAuthor = CreateWindowExA(0, "STATIC", "Yazar:", WS_CHILD, 260, 615, 44, 20, hwnd, NULL, hInst, NULL);
    add_admin_ctrl(hLblAddAuthor, g_font_ui);
    hEditAddAuthor = create_input_box(hwnd, hInst, IDC_EDIT_ADD_AUTHOR, ES_AUTOHSCROLL, 306, 609, 154, 30, 0, 8, VIEW_DASHBOARD, 1, "Yazar adi");
    add_admin_ctrl(hEditAddAuthor, g_font_ui);

    hLblAddCat = CreateWindowExA(0, "STATIC", "Kat:", WS_CHILD, 470, 615, 30, 20, hwnd, NULL, hInst, NULL);
    add_admin_ctrl(hLblAddCat, g_font_ui);
    hComboAddCat = CreateWindowExA(0, "COMBOBOX", "", WS_CHILD | CBS_DROPDOWNLIST | CBS_OWNERDRAWFIXED | CBS_HASSTRINGS | WS_VSCROLL, 502, 609, 116, 200, hwnd, (HMENU)(INT_PTR)IDC_COMBO_ADD_CAT, hInst, NULL);
    add_admin_ctrl(hComboAddCat, g_font_ui);
    SendMessageA(hComboAddCat, CB_SETITEMHEIGHT, (WPARAM)-1, 24);
    attach_combo_subclass(hComboAddCat);

    hBtnAddCat = CreateWindowExA(0, "BUTTON", "+ Kat", WS_CHILD | BS_OWNERDRAW, 622, 609, 54, 30, hwnd, (HMENU)(INT_PTR)IDC_BTN_ADD_CAT, hInst, NULL);
    add_admin_ctrl(hBtnAddCat, g_font_bold);

    hLblAddYear = CreateWindowExA(0, "STATIC", "Yil:", WS_CHILD, 686, 615, 24, 20, hwnd, NULL, hInst, NULL);
    add_admin_ctrl(hLblAddYear, g_font_ui);
    hEditAddYear = create_input_box(hwnd, hInst, IDC_EDIT_ADD_YEAR, ES_NUMBER, 712, 609, 54, 30, 0, 8, VIEW_DASHBOARD, 1, "2024");
    SetWindowTextA(hEditAddYear, "2024");
    add_admin_ctrl(hEditAddYear, g_font_ui);

    hLblAddCopies = CreateWindowExA(0, "STATIC", "Adet:", WS_CHILD, 776, 615, 38, 20, hwnd, NULL, hInst, NULL);
    add_admin_ctrl(hLblAddCopies, g_font_ui);
    hEditAddCopies = create_input_box(hwnd, hInst, IDC_EDIT_ADD_COPIES, ES_NUMBER, 816, 609, 48, 30, 0, 8, VIEW_DASHBOARD, 1, "1");
    SetWindowTextA(hEditAddCopies, "1");
    add_admin_ctrl(hEditAddCopies, g_font_ui);

    hBtnAddBook = CreateWindowExA(0, "BUTTON", "Yeni Kitap Ekle", WS_CHILD | BS_OWNERDRAW, 874, 609, 154, 30, hwnd, (HMENU)(INT_PTR)IDC_BTN_ADD_BOOK, hInst, NULL);
    add_admin_ctrl(hBtnAddBook, g_font_bold);

    populate_category_combos(NULL, 0);

    hBtnDelBook = CreateWindowExA(0, "BUTTON", "Secili Kitabi Sil", WS_CHILD | BS_OWNERDRAW, 34, 649, 195, 30, hwnd, (HMENU)(INT_PTR)IDC_BTN_DEL_BOOK, hInst, NULL);
    add_admin_ctrl(hBtnDelBook, g_font_bold);

    hBtnUndoDel = CreateWindowExA(0, "BUTTON", "Son Silineni Geri Al", WS_CHILD | BS_OWNERDRAW, 241, 649, 255, 30, hwnd, (HMENU)(INT_PTR)IDC_BTN_UNDO_DEL, hInst, NULL);
    add_admin_ctrl(hBtnUndoDel, g_font_bold);

    hBtnOverdue = CreateWindowExA(0, "BUTTON", "Gecikenler ve Ceza Raporu", WS_CHILD | BS_OWNERDRAW, 508, 649, 295, 30, hwnd, (HMENU)(INT_PTR)IDC_BTN_OVERDUE, hInst, NULL);
    add_admin_ctrl(hBtnOverdue, g_font_bold);

    hBtnUsers = CreateWindowExA(0, "BUTTON", "Kullanici Yonetimi", WS_CHILD | BS_OWNERDRAW, 815, 649, 212, 30, hwnd, (HMENU)(INT_PTR)IDC_BTN_USERS, hInst, NULL);
    add_admin_ctrl(hBtnUsers, g_font_bold);
}

static void layout_main_window(HWND hwnd, int w, int h) {
    if (hwnd == NULL || w <= 0 || h <= 0 || hListBooks == NULL) {
        return;
    }

    MoveWindow(hBtnLoginTheme, w - 24 - 115, 20, 115, 32, TRUE);

    /* Login view centered card (470 x 405) */
    int lcx = (w - 470) / 2;
    int lcy = (h - 405) / 2;
    if (lcy < 60) {
        lcy = 60;
    }
    MoveWindow(hLoginTitle, lcx + 15, lcy + 27, 440, 36, TRUE);
    MoveWindow(hLoginSub, lcx + 15, lcy + 65, 440, 20, TRUE);
    MoveWindow(hLblUser, lcx + 45, lcy + 103, 200, 18, TRUE);
    move_input_box(hEditUser, lcx + 45, lcy + 125, 380, 36, 0);
    MoveWindow(hLblPass, lcx + 45, lcy + 175, 200, 18, TRUE);
    move_input_box(hEditPass, lcx + 45, lcy + 197, 380, 36, 62);
    MoveWindow(hBtnLoginShowPass, lcx + 361, lcy + 203, 58, 24, TRUE);
    MoveWindow(hBtnLogin, lcx + 45, lcy + 271, 184, 38, TRUE);
    MoveWindow(hBtnReg, lcx + 241, lcy + 271, 184, 38, TRUE);
    MoveWindow(hLoginHint, lcx + 15, lcy + 331, 440, 20, TRUE);

    /* Register view centered card (470 x 476) */
    int rcx = (w - 470) / 2;
    int rcy = (h - 476) / 2;
    if (rcy < 60) {
        rcy = 60;
    }
    MoveWindow(hRegTitle, rcx + 15, rcy + 26, 440, 36, TRUE);
    MoveWindow(hRegSub, rcx + 15, rcy + 64, 440, 20, TRUE);
    MoveWindow(hLblRegUser, rcx + 45, rcy + 100, 240, 18, TRUE);
    move_input_box(hEditRegUser, rcx + 45, rcy + 122, 380, 36, 0);
    MoveWindow(hLblRegPass, rcx + 45, rcy + 170, 240, 18, TRUE);
    move_input_box(hEditRegPass, rcx + 45, rcy + 192, 380, 36, 62);
    MoveWindow(hBtnRegShowPass, rcx + 361, rcy + 198, 58, 24, TRUE);
    MoveWindow(hLblRegPass2, rcx + 45, rcy + 240, 240, 18, TRUE);
    move_input_box(hEditRegPass2, rcx + 45, rcy + 262, 380, 36, 0);
    MoveWindow(hBtnRegSubmit, rcx + 45, rcy + 336, 184, 38, TRUE);
    MoveWindow(hBtnRegBack, rcx + 241, rcy + 336, 184, 38, TRUE);
    MoveWindow(hRegHint, rcx + 15, rcy + 398, 440, 20, TRUE);

    /* Dashboard Top Navbar buttons (right-anchored) */
    int x_logout = w - 20 - 105;
    int x_theme = x_logout - 10 - 110;
    int x_bench = x_theme - 10 - 160;
    int x_prof = x_bench - 10 - 100;
    MoveWindow(hBtnProfile, x_prof, 14, 100, 30, TRUE);
    MoveWindow(hBtnBench, x_bench, 14, 160, 30, TRUE);
    MoveWindow(hBtnTheme, x_theme, 14, 110, 30, TRUE);
    MoveWindow(hBtnLogout, x_logout, 14, 105, 30, TRUE);

    /* Dashboard Search & Filter bar (y = 167, h = 30) */
    int right_x = w - 32;
    int x_show_all = right_x - 60;
    int sort_w = (w >= 1120) ? 174 : 156;
    int x_sort = x_show_all - 8 - sort_w;
    int x_lbl_sort = x_sort - 4 - 44;
    int x_btn_year = x_lbl_sort - 10 - 38;
    int x_edit_year = x_btn_year - 4 - 52;
    int x_lbl_year = x_edit_year - 4 - 24;
    int x_btn_avl = x_lbl_year - 10 - 38;
    int x_edit_avl = x_btn_avl - 4 - 46;
    int x_lbl_avl = x_edit_avl - 4 - 22;
    int cat_w = (w >= 1180) ? 156 : 134;
    int x_cat = x_lbl_avl - 10 - cat_w;
    int x_lbl_cat = x_cat - 4 - 62;
    int trie_w = (x_lbl_cat - 10) - 64;
    if (trie_w < 110) {
        trie_w = 110;
    }

    MoveWindow(hLblTrie, 30, 173, 32, 20, TRUE);
    move_input_box(hEditTrie, 64, 167, trie_w, 30, 0);
    MoveWindow(hLblFilterCat, x_lbl_cat, 173, 62, 20, TRUE);
    MoveWindow(hComboFilterCat, x_cat, 167, cat_w, 220, TRUE);
    MoveWindow(hLblAvl, x_lbl_avl, 173, 22, 20, TRUE);
    move_input_box(hEditAvl, x_edit_avl, 167, 46, 30, 0);
    MoveWindow(hBtnAvl, x_btn_avl, 167, 38, 30, TRUE);
    MoveWindow(hLblYear, x_lbl_year, 173, 24, 20, TRUE);
    move_input_box(hEditYear, x_edit_year, 167, 52, 30, 0);
    MoveWindow(hBtnYear, x_btn_year, 167, 38, 30, TRUE);
    MoveWindow(hLblSort, x_lbl_sort, 173, 44, 20, TRUE);
    MoveWindow(hComboSort, x_sort, 167, sort_w, 180, TRUE);
    MoveWindow(hBtnShowAll, x_show_all, 167, 60, 30, TRUE);

    /* Bottom-anchored vertical layout */
    int content_w = w - 40;
    int status_y = h - 40;
    int is_staff = member_is_staff(&g_active_member);
    int admin_h = 114;
    int admin_y = status_y - 8 - admin_h;
    int act_h = 34;
    int act_y = is_staff ? (admin_y - 12 - act_h) : (status_y - 12 - act_h);
    int list_card_y = 218;
    int list_card_h = act_y - 12 - list_card_y;
    if (list_card_h < 120) {
        list_card_h = 120;
    }

    MoveWindow(hListBooks, 24, list_card_y + 4, content_w - 8, list_card_h - 8, TRUE);
    resize_main_list_columns();

    /* Action Bar (4 buttons across 20 .. w-20) */
    int act_avail = content_w - 36;
    int ab1 = (act_avail * 26) / 100;
    int ab2 = (act_avail * 20) / 100;
    int ab3 = (act_avail * 24) / 100;
    int ab4 = act_avail - ab1 - ab2 - ab3;
    int ax = 20;
    MoveWindow(hBtnBorrow, ax, act_y, ab1, act_h, TRUE);
    ax += ab1 + 12;
    MoveWindow(hBtnReturn, ax, act_y, ab2, act_h, TRUE);
    ax += ab2 + 12;
    MoveWindow(hBtnQueue, ax, act_y, ab3, act_h, TRUE);
    ax += ab3 + 12;
    MoveWindow(hBtnGraph, ax, act_y, ab4, act_h, TRUE);

    /* Admin Panel (bottom-anchored inside 20, admin_y, content_w, 114) */
    MoveWindow(hLblAdminHdr, 34, admin_y + 10, content_w - 28, 20, TRUE);

    int row1_y = admin_y + 35;
    int inner_w = w - 64;
    int fixed_row1 = 520;
    int flex_w = inner_w - fixed_row1;
    if (flex_w < 300) {
        flex_w = 300;
    }
    int add_cat_w = 108 + ((flex_w > 396) ? ((flex_w - 396) * 18) / 100 : 0);
    if (add_cat_w > 190) {
        add_cat_w = 190;
    }
    int rem_w = flex_w - add_cat_w;
    int add_title_w = (rem_w * 55) / 100;
    int add_author_w = rem_w - add_title_w;

    int rx = 32;
    MoveWindow(hLblAddTitle, rx, row1_y + 6, 34, 20, TRUE);
    rx += 36;
    move_input_box(hEditAddTitle, rx, row1_y, add_title_w, 30, 0);
    rx += add_title_w + 8;

    MoveWindow(hLblAddAuthor, rx, row1_y + 6, 44, 20, TRUE);
    rx += 46;
    move_input_box(hEditAddAuthor, rx, row1_y, add_author_w, 30, 0);
    rx += add_author_w + 8;

    MoveWindow(hLblAddCat, rx, row1_y + 6, 30, 20, TRUE);
    rx += 32;
    MoveWindow(hComboAddCat, rx, row1_y, add_cat_w, 200, TRUE);
    rx += add_cat_w + 4;

    MoveWindow(hBtnAddCat, rx, row1_y, 52, 30, TRUE);
    rx += 52 + 8;

    MoveWindow(hLblAddYear, rx, row1_y + 6, 24, 20, TRUE);
    rx += 26;
    move_input_box(hEditAddYear, rx, row1_y, 52, 30, 0);
    rx += 52 + 8;

    MoveWindow(hLblAddCopies, rx, row1_y + 6, 38, 20, TRUE);
    rx += 40;
    move_input_box(hEditAddCopies, rx, row1_y, 46, 30, 0);
    rx += 46 + 8;

    int add_btn_w = (w - 32) - rx;
    if (add_btn_w < 130) {
        add_btn_w = 130;
    }
    MoveWindow(hBtnAddBook, rx, row1_y, add_btn_w, 30, TRUE);

    int row2_y = admin_y + 75;
    int avail2 = (w - 68) - 36;
    int bw1 = (avail2 * 20) / 100;
    int bw2 = (avail2 * 27) / 100;
    int bw3 = (avail2 * 31) / 100;
    int bw4 = avail2 - bw1 - bw2 - bw3;
    int bx = 34;
    MoveWindow(hBtnDelBook, bx, row2_y, bw1, 30, TRUE);
    bx += bw1 + 12;
    MoveWindow(hBtnUndoDel, bx, row2_y, bw2, 30, TRUE);
    bx += bw2 + 12;
    MoveWindow(hBtnOverdue, bx, row2_y, bw3, 30, TRUE);
    bx += bw3 + 12;
    MoveWindow(hBtnUsers, bx, row2_y, bw4, 30, TRUE);
}

static void paint_kpi_card(HDC hdc, int x, int y, int w, int h, const KpiStyle *ks, const char *label, const char *val_str, const char *sub_str) {
    draw_elevated_card(hdc, x, y, w, h, ks->bg, ks->border, 12);
    draw_round_card(hdc, x + 8, y + 12, 4, h - 24, ks->stripe, ks->stripe, 3);

    SetBkMode(hdc, TRANSPARENT);
    HGDIOBJ old_f = SelectObject(hdc, g_font_small);
    SetTextColor(hdc, ks->label);
    RECT r1 = {x + 22, y + 10, x + w - 10, y + 26};
    DrawTextA(hdc, label, -1, &r1, DT_LEFT | DT_SINGLELINE | DT_END_ELLIPSIS);

    SelectObject(hdc, g_font_kpi);
    SetTextColor(hdc, ks->value);
    RECT r2 = {x + 22, y + 28, x + w - 10, y + 54};
    DrawTextA(hdc, val_str, -1, &r2, DT_LEFT | DT_SINGLELINE | DT_END_ELLIPSIS);

    SelectObject(hdc, g_font_small);
    SetTextColor(hdc, ks->label);
    RECT r3 = {x + 22, y + 53, x + w - 10, y + 69};
    DrawTextA(hdc, sub_str, -1, &r3, DT_LEFT | DT_SINGLELINE | DT_END_ELLIPSIS);

    SelectObject(hdc, old_f);
}

static void paint_inline_banner(HDC hdc, int x, int y, int w, int h, const char *text, int kind) {
    if (text[0] == '\0') {
        return;
    }
    const ThemePalette *t = get_theme();
    COLORREF bg;
    COLORREF bd;
    COLORREF fg;
    if (kind == STATUS_OK) {
        bg = t->tint_good_bg;
        bd = t->status_good;
        fg = t->status_good;
    } else if (kind == STATUS_WARN) {
        bg = t->tint_mid_bg;
        bd = t->status_mid;
        fg = t->status_mid;
    } else if (kind == STATUS_ERR) {
        bg = t->tint_bad_bg;
        bd = t->status_bad;
        fg = t->status_bad;
    } else {
        bg = t->tint_info_bg;
        bd = t->border;
        fg = t->text_muted;
    }

    draw_round_card(hdc, x, y, w, h, bg, bd, 8);
    SetBkMode(hdc, TRANSPARENT);
    SetTextColor(hdc, fg);
    HGDIOBJ old_f = SelectObject(hdc, g_font_badge);
    RECT rc = {x + 10, y, x + w - 10, y + h};
    DrawTextA(hdc, text, -1, &rc, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
    SelectObject(hdc, old_f);
}

static void paint_status_bar(HDC hdc, int client_w, int client_h) {
    int bar_y = client_h - 40;
    int bar_w = client_w - 40;
    if (bar_w < 100) {
        bar_w = 100;
    }
    paint_custom_status_bar(hdc, 20, bar_y, bar_w, g_status_text, g_status_kind);
}

static void paint_view_inputs(HDC hdc, int view, COLORREF focus_col) {
    HWND focused = GetFocus();
    for (int i = 0; i < g_input_box_count; i++) {
        const InputBox *ib = &g_input_boxes[i];
        if (ib->view != view) {
            continue;
        }
        if (ib->admin_only && !member_is_staff(&g_active_member)) {
            continue;
        }
        draw_input_frame(hdc, ib->x, ib->y, ib->w, ib->h, ib->radius, focused == ib->hwnd, focus_col);
    }
}

static void paint_main_window(HWND hwnd) {
    PAINTSTRUCT ps;
    HDC hdc_screen = BeginPaint(hwnd, &ps);
    RECT client_rc;
    GetClientRect(hwnd, &client_rc);
    int w = client_rc.right;
    int h = client_rc.bottom;

    HDC mem_dc = CreateCompatibleDC(hdc_screen);
    HBITMAP mem_bmp = (mem_dc != NULL) ? CreateCompatibleBitmap(hdc_screen, w, h) : NULL;
    HDC hdc = (mem_dc != NULL && mem_bmp != NULL) ? mem_dc : hdc_screen;
    HGDIOBJ old_bmp = (hdc == mem_dc) ? SelectObject(mem_dc, mem_bmp) : NULL;

    FillRect(hdc, &client_rc, g_brush_bg);

    const ThemePalette *t = get_theme();
    COLORREF card_bg = t->card;
    COLORREF card_bd = t->border;
    COLORREF focus_col = t->focus;

    if (g_current_view == VIEW_LOGIN) {
        int lcx = (w - 470) / 2;
        int lcy = (h - 405) / 2;
        if (lcy < 60) {
            lcy = 60;
        }
        draw_elevated_card(hdc, lcx, lcy, 470, 405, card_bg, card_bd, 18);
        draw_round_card(hdc, lcx, lcy, 470, 8, t->nav_accent, t->nav_accent, 6);
        paint_view_inputs(hdc, VIEW_LOGIN, focus_col);
        paint_inline_banner(hdc, lcx + 45, lcy + 240, 380, 24, g_login_msg, g_login_msg_kind);
    } else if (g_current_view == VIEW_REGISTER) {
        int rcx = (w - 470) / 2;
        int rcy = (h - 476) / 2;
        if (rcy < 60) {
            rcy = 60;
        }
        draw_elevated_card(hdc, rcx, rcy, 470, 476, card_bg, card_bd, 18);
        draw_round_card(hdc, rcx, rcy, 470, 8, t->status_good, t->status_good, 6);
        paint_view_inputs(hdc, VIEW_REGISTER, focus_col);
        paint_inline_banner(hdc, rcx + 45, rcy + 305, 380, 24, g_reg_msg, g_reg_msg_kind);
    } else {
        int content_w = w - 40;
        HBRUSH nav_br = CreateSolidBrush(t->nav_bg);
        RECT nav_rc = {0, 0, w, 58};
        FillRect(hdc, &nav_rc, nav_br);
        DeleteObject(nav_br);

        HPEN nav_pen = CreatePen(PS_SOLID, 2, t->nav_accent);
        HGDIOBJ old_p = SelectObject(hdc, nav_pen);
        MoveToEx(hdc, 0, 57, NULL);
        LineTo(hdc, w, 57);
        SelectObject(hdc, old_p);
        DeleteObject(nav_pen);

        int title_max_x = w - 20 - 105 - 10 - 110 - 10 - 160 - 10 - 100 - 14;
        if (title_max_x < 220) {
            title_max_x = 220;
        }
        SetBkMode(hdc, TRANSPARENT);
        HGDIOBJ old_f = SelectObject(hdc, g_font_bold);
        SetTextColor(hdc, t->text_main);
        RECT title_rc = {22, 10, title_max_x, 32};
        DrawTextA(hdc, "KUTUPHANE ARAMA VE ONERI MOTORU", -1, &title_rc, DT_LEFT | DT_SINGLELINE | DT_END_ELLIPSIS);

        SelectObject(hdc, g_font_small);
        SetTextColor(hdc, t->text_muted);
        char user_line[160];
        snprintf(user_line, sizeof(user_line), "Aktif Hesap: %s  |  Rol: %s",
                 g_active_member.username, role_label(g_active_member.role));
        RECT user_rc = {22, 32, title_max_x, 50};
        DrawTextA(hdc, user_line, -1, &user_rc, DT_LEFT | DT_SINGLELINE | DT_END_ELLIPSIS);
        SelectObject(hdc, old_f);

        int total = 0, on_shelf = 0, borrowed = 0, overdue = 0;
        compute_library_stats(&total, &on_shelf, &borrowed, &overdue);

        int kpi_w = (content_w - 42) / 4;
        int k0 = 20;
        int k1 = k0 + kpi_w + 14;
        int k2 = k1 + kpi_w + 14;
        int k3 = k2 + kpi_w + 14;
        int kw3 = (w - 20) - k3;

        char b1[32], b2[32], b3[32], b3_sub[48], b4[32];
        snprintf(b1, sizeof(b1), "%d Kitap", total);
        if (member_is_staff(&g_active_member)) {
            snprintf(b2, sizeof(b2), "%d Adet", on_shelf);
            snprintf(b3, sizeof(b3), "%d Odunc", borrowed);
            snprintf(b3_sub, sizeof(b3_sub), "%d Geciken (Ceza Aktif)", overdue);
            paint_kpi_card(hdc, k0, 72, kpi_w, 74, &t->kpi_indigo, "TOPLAM KAYIT (AVL)", b1, "O(log n) Dengeli Indeks");
            paint_kpi_card(hdc, k1, 72, kpi_w, 74, &t->kpi_emerald, "BOSTA KOPYA", b2, "Odunc Alinmaya Hazir");
            paint_kpi_card(hdc, k2, 72, kpi_w, 74, &t->kpi_amber, "AKTIF ODUNC / GECIKME", b3, b3_sub);
        } else {
            snprintf(b2, sizeof(b2), "%d Kitap", on_shelf);
            snprintf(b3, sizeof(b3), "%d Kitap", borrowed);
            snprintf(b3_sub, sizeof(b3_sub), "%d Geciken Kitabiniz", overdue);
            paint_kpi_card(hdc, k0, 72, kpi_w, 74, &t->kpi_indigo, "KATALOG KAYDI", b1, "O(log n) Dengeli Indeks");
            paint_kpi_card(hdc, k1, 72, kpi_w, 74, &t->kpi_emerald, "ODUNC ALINABILIR", b2, "Su An Musait Basliklar");
            paint_kpi_card(hdc, k2, 72, kpi_w, 74, &t->kpi_amber, "ELIMDEKI KITAPLAR", b3, b3_sub);
        }
        snprintf(b4, sizeof(b4), "%d Kisi", g_res_queue.size);
        paint_kpi_card(hdc, k3, 72, kw3, 74, &t->kpi_violet, "BEKLEME KUYRUGU", b4, "FIFO Rezervasyon Sirasi");

        int status_y = h - 40;
        int is_staff = member_is_staff(&g_active_member);
        int admin_h = 114;
        int admin_y = status_y - 8 - admin_h;
        int act_h = 34;
        int act_y = is_staff ? (admin_y - 12 - act_h) : (status_y - 12 - act_h);
        int list_card_y = 218;
        int list_card_h = act_y - 12 - list_card_y;
        if (list_card_h < 120) {
            list_card_h = 120;
        }

        draw_elevated_card(hdc, 20, 156, content_w, 52, card_bg, card_bd, 12);
        draw_elevated_card(hdc, 20, list_card_y, content_w, list_card_h, card_bg, card_bd, 12);

        if (is_staff) {
            draw_elevated_card(hdc, 20, admin_y, content_w, admin_h, card_bg, card_bd, 12);
        }

        paint_view_inputs(hdc, VIEW_DASHBOARD, focus_col);
        paint_status_bar(hdc, w, h);
    }

    if (hdc == mem_dc) {
        BitBlt(hdc_screen, 0, 0, w, h, mem_dc, 0, 0, SRCCOPY);
        SelectObject(mem_dc, old_bmp);
    }
    if (mem_bmp != NULL) {
        DeleteObject(mem_bmp);
    }
    if (mem_dc != NULL) {
        DeleteDC(mem_dc);
    }
    EndPaint(hwnd, &ps);
}

static void toggle_theme(HWND hwnd) {
    g_dark_mode = !g_dark_mode;
    apply_app_dark_mode_policy();
    update_theme_resources();
    SetWindowTextA(hBtnTheme, g_dark_mode ? "Tema: Koyu" : "Tema: Acik");
    SetWindowTextA(hBtnLoginTheme, g_dark_mode ? "Tema: Koyu" : "Tema: Acik");
    apply_dark_titlebar(hwnd);
    apply_list_theme();
    apply_combo_theme(hComboFilterCat);
    apply_combo_theme(hComboSort);
    apply_combo_theme(hComboAddCat);
    for (int i = 0; i < g_input_box_count; i++) {
        if (g_input_boxes[i].hwnd != NULL && IsWindow(g_input_boxes[i].hwnd)) {
            InvalidateRect(g_input_boxes[i].hwnd, NULL, TRUE);
        }
    }
    refresh_window_tree(hwnd);
    if (g_hwnd_graph != NULL && IsWindow(g_hwnd_graph)) {
        apply_dark_titlebar(g_hwnd_graph);
        apply_scrollbar_theme(hGraphOutput);
        InvalidateRect(hGraphRefId, NULL, TRUE);
        InvalidateRect(hGraphSrcId, NULL, TRUE);
        InvalidateRect(hGraphDstId, NULL, TRUE);
        refresh_window_tree(g_hwnd_graph);
    }
    if (g_hwnd_users != NULL && IsWindow(g_hwnd_users)) {
        apply_dark_titlebar(g_hwnd_users);
        apply_users_list_theme();
        apply_combo_theme(hUsersComboRole);
        apply_scrollbar_theme(hUsersDetail);
        if (hUsersEditName != NULL && IsWindow(hUsersEditName)) {
            InvalidateRect(hUsersEditName, NULL, TRUE);
        }
        if (hUsersEditPass != NULL && IsWindow(hUsersEditPass)) {
            InvalidateRect(hUsersEditPass, NULL, TRUE);
        }
        refresh_window_tree(g_hwnd_users);
    }
    if (g_hwnd_profile != NULL && IsWindow(g_hwnd_profile)) {
        apply_dark_titlebar(g_hwnd_profile);
        apply_generic_listview_theme(hProfBorrowedList, g_hwnd_prof_b_hdr);
        apply_generic_listview_theme(hProfQueueList, g_hwnd_prof_q_hdr);
        if (hProfOldPass != NULL && IsWindow(hProfOldPass)) {
            InvalidateRect(hProfOldPass, NULL, TRUE);
        }
        if (hProfNewPass != NULL && IsWindow(hProfNewPass)) {
            InvalidateRect(hProfNewPass, NULL, TRUE);
        }
        if (hProfNewPass2 != NULL && IsWindow(hProfNewPass2)) {
            InvalidateRect(hProfNewPass2, NULL, TRUE);
        }
        refresh_window_tree(g_hwnd_profile);
    }
    if (g_hwnd_history != NULL && IsWindow(g_hwnd_history)) {
        apply_dark_titlebar(g_hwnd_history);
        apply_generic_listview_theme(hHistList, g_hwnd_hist_hdr);
        apply_combo_theme(hHistComboRate);
        refresh_window_tree(g_hwnd_history);
    }
    if (g_hwnd_cat_dlg != NULL && IsWindow(g_hwnd_cat_dlg)) {
        apply_dark_titlebar(g_hwnd_cat_dlg);
        if (hCatDlgEdit != NULL && IsWindow(hCatDlgEdit)) {
            InvalidateRect(hCatDlgEdit, NULL, TRUE);
        }
        refresh_window_tree(g_hwnd_cat_dlg);
    }
    if (g_hwnd_ret_dlg != NULL && IsWindow(g_hwnd_ret_dlg)) {
        apply_dark_titlebar(g_hwnd_ret_dlg);
        apply_combo_theme(hRetDlgCombo);
        refresh_window_tree(g_hwnd_ret_dlg);
    }
    apply_theme_to_popups();
}

static LRESULT handle_header_customdraw(LPNMCUSTOMDRAW nmcd) {
    const ThemePalette *t = get_theme();
    COLORREF hdr_bg = t->header_bg;
    COLORREF hdr_sep = t->border;
    COLORREF hdr_fg = t->header_fg;

    if (nmcd->dwDrawStage == CDDS_PREPAINT) {
        RECT full_rc;
        GetClientRect(g_hwnd_list_hdr, &full_rc);
        HBRUSH br = CreateSolidBrush(hdr_bg);
        FillRect(nmcd->hdc, &full_rc, br);
        DeleteObject(br);
        HPEN pen = CreatePen(PS_SOLID, 1, hdr_sep);
        HGDIOBJ old_p = SelectObject(nmcd->hdc, pen);
        MoveToEx(nmcd->hdc, full_rc.left, full_rc.bottom - 1, NULL);
        LineTo(nmcd->hdc, full_rc.right, full_rc.bottom - 1);
        SelectObject(nmcd->hdc, old_p);
        DeleteObject(pen);
        return CDRF_NOTIFYITEMDRAW | CDRF_NOTIFYPOSTPAINT;
    }
    if (nmcd->dwDrawStage == CDDS_POSTPAINT) {
        RECT full_rc;
        GetClientRect(g_hwnd_list_hdr, &full_rc);
        int cnt = (int)SendMessageA(g_hwnd_list_hdr, HDM_GETITEMCOUNT, 0, 0);
        int fill_left = 0;
        if (cnt > 0) {
            RECT last_rc;
            if (SendMessageA(g_hwnd_list_hdr, HDM_GETITEMRECT, (WPARAM)(cnt - 1), (LPARAM)&last_rc)) {
                fill_left = last_rc.right;
            }
        }
        if (fill_left < full_rc.right) {
            RECT tail_rc = {fill_left, full_rc.top, full_rc.right, full_rc.bottom};
            HBRUSH br = CreateSolidBrush(hdr_bg);
            FillRect(nmcd->hdc, &tail_rc, br);
            DeleteObject(br);
            HPEN pen = CreatePen(PS_SOLID, 1, hdr_sep);
            HGDIOBJ old_p = SelectObject(nmcd->hdc, pen);
            MoveToEx(nmcd->hdc, tail_rc.left, tail_rc.bottom - 1, NULL);
            LineTo(nmcd->hdc, tail_rc.right, tail_rc.bottom - 1);
            SelectObject(nmcd->hdc, old_p);
            DeleteObject(pen);
        }
        return CDRF_DODEFAULT;
    }
    if (nmcd->dwDrawStage == CDDS_ITEMPREPAINT) {
        HBRUSH br = CreateSolidBrush(hdr_bg);
        FillRect(nmcd->hdc, &nmcd->rc, br);
        DeleteObject(br);

        HPEN pen = CreatePen(PS_SOLID, 1, hdr_sep);
        HGDIOBJ old_p = SelectObject(nmcd->hdc, pen);
        MoveToEx(nmcd->hdc, nmcd->rc.left, nmcd->rc.bottom - 1, NULL);
        LineTo(nmcd->hdc, nmcd->rc.right, nmcd->rc.bottom - 1);
        MoveToEx(nmcd->hdc, nmcd->rc.right - 1, nmcd->rc.top + 4, NULL);
        LineTo(nmcd->hdc, nmcd->rc.right - 1, nmcd->rc.bottom - 4);
        SelectObject(nmcd->hdc, old_p);
        DeleteObject(pen);

        char htext[64] = "";
        HDITEMA hdi;
        memset(&hdi, 0, sizeof(hdi));
        hdi.mask = HDI_TEXT;
        hdi.pszText = htext;
        hdi.cchTextMax = sizeof(htext);
        SendMessageA(g_hwnd_list_hdr, HDM_GETITEMA, (WPARAM)nmcd->dwItemSpec, (LPARAM)&hdi);

        char label[80];
        if ((int)nmcd->dwItemSpec == g_sort_col) {
            snprintf(label, sizeof(label), "%s %s", htext, g_sort_asc ? "^" : "v");
        } else {
            snprintf(label, sizeof(label), "%s", htext);
        }

        RECT trc = nmcd->rc;
        trc.left += 8;
        trc.right -= 4;
        SetBkMode(nmcd->hdc, TRANSPARENT);
        SetTextColor(nmcd->hdc, hdr_fg);
        HGDIOBJ old_f = SelectObject(nmcd->hdc, g_font_badge);
        DrawTextA(nmcd->hdc, label, -1, &trc, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
        SelectObject(nmcd->hdc, old_f);
        return CDRF_SKIPDEFAULT;
    }
    return CDRF_DODEFAULT;
}

static LRESULT handle_list_customdraw(LPNMLVCUSTOMDRAW lplvcd) {
    if (lplvcd->nmcd.dwDrawStage == CDDS_PREPAINT) {
        return CDRF_NOTIFYITEMDRAW;
    }
    if (lplvcd->nmcd.dwDrawStage == CDDS_ITEMPREPAINT) {
        return CDRF_NOTIFYSUBITEMDRAW;
    }
    if (lplvcd->nmcd.dwDrawStage == (CDDS_ITEMPREPAINT | CDDS_SUBITEM)) {
        const ThemePalette *t = get_theme();
        int row = (int)lplvcd->nmcd.dwItemSpec;
        int col = lplvcd->iSubItem;
        int book_id = (int)(INT_PTR)lplvcd->nmcd.lItemlParam;
        Book *b = avl_search(g_avl_root, book_id);
        int is_sel = (ListView_GetItemState(hListBooks, row, LVIS_SELECTED) & LVIS_SELECTED) != 0;

        COLORREF zebra_bg = (row % 2 == 0) ? t->input : t->zebra;
        COLORREF text_fg = t->text_main;
        COLORREF muted_fg = t->text_muted;

        int status_col = g_list_staff_mode ? 7 : 6;

        if (col == 5 && b != NULL) {
            int votes = 0;
            double avg = book_rating_average(g_history, g_history_count, b->id, &votes);
            lplvcd->clrTextBk = is_sel ? t->row_sel : zebra_bg;
            if (votes > 0) {
                int tenths = (int)(avg * 10.0 + 0.5);
                if (tenths >= 40) {
                    lplvcd->clrText = t->status_good;
                } else if (tenths >= 25) {
                    lplvcd->clrText = t->status_mid;
                } else {
                    lplvcd->clrText = t->status_bad;
                }
                SelectObject(lplvcd->nmcd.hdc, g_font_badge);
            } else {
                lplvcd->clrText = muted_fg;
                SelectObject(lplvcd->nmcd.hdc, g_font_ui);
            }
        } else if (g_list_staff_mode && col == 6 && b != NULL) {
            int borrowed_c = loans_count_for_book(g_loans, g_loan_count, b->id);
            int avail_c = book_available_copies(b, g_loans, g_loan_count);
            lplvcd->clrTextBk = is_sel ? t->row_sel : zebra_bg;
            if (avail_c == 0) {
                lplvcd->clrText = t->status_bad;
            } else if (borrowed_c > 0) {
                lplvcd->clrText = t->status_mid;
            } else {
                lplvcd->clrText = t->status_good;
            }
            SelectObject(lplvcd->nmcd.hdc, g_font_badge);
        } else if (col == status_col && b != NULL) {
            int borrowed_c = loans_count_for_book(g_loans, g_loan_count, b->id);
            int avail_c = book_available_copies(b, g_loans, g_loan_count);
            int my_idx = loans_find_index(g_loans, g_loan_count, b->id, g_active_member.id);
            if (g_list_staff_mode) {
                int any_overdue = 0;
                for (int i = 0; i < g_loan_count; i++) {
                    if (g_loans[i].book_id == b->id && loan_overdue_days(&g_loans[i]) > 0) {
                        any_overdue = 1;
                        break;
                    }
                }
                if (borrowed_c == 0) {
                    lplvcd->clrTextBk = t->tint_good_bg;
                    lplvcd->clrText = t->status_good;
                } else if (any_overdue) {
                    lplvcd->clrTextBk = t->tint_bad_bg;
                    lplvcd->clrText = t->status_bad;
                } else if (my_idx != -1) {
                    lplvcd->clrTextBk = t->tint_mine_bg;
                    lplvcd->clrText = t->status_mine;
                } else if (avail_c > 0) {
                    lplvcd->clrTextBk = t->tint_mid_bg;
                    lplvcd->clrText = t->status_mid;
                } else {
                    lplvcd->clrTextBk = t->tint_mid_bg;
                    lplvcd->clrText = t->status_mid;
                }
            } else {
                if (my_idx != -1) {
                    if (loan_overdue_days(&g_loans[my_idx]) > 0) {
                        lplvcd->clrTextBk = t->tint_bad_bg;
                        lplvcd->clrText = t->status_bad;
                    } else {
                        lplvcd->clrTextBk = t->tint_mine_bg;
                        lplvcd->clrText = t->status_mine;
                    }
                } else if (avail_c > 0) {
                    lplvcd->clrTextBk = t->tint_good_bg;
                    lplvcd->clrText = t->status_good;
                } else {
                    lplvcd->clrTextBk = t->tint_mid_bg;
                    lplvcd->clrText = t->status_mid;
                }
            }
            SelectObject(lplvcd->nmcd.hdc, g_font_badge);
        } else {
            if (is_sel) {
                lplvcd->clrTextBk = t->row_sel;
                lplvcd->clrText = text_fg;
            } else {
                lplvcd->clrTextBk = zebra_bg;
                lplvcd->clrText = (col == 0 || col == 4) ? muted_fg : text_fg;
            }
            if (col == 1) {
                SelectObject(lplvcd->nmcd.hdc, g_font_bold);
            } else {
                SelectObject(lplvcd->nmcd.hdc, g_font_ui);
            }
        }
        return CDRF_NEWFONT;
    }
    return CDRF_DODEFAULT;
}

static LRESULT CALLBACK MainWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_CREATE:
            g_hwnd_main = hwnd;
            init_ui_controls(hwnd, ((LPCREATESTRUCT)lParam)->hInstance);
            apply_dark_titlebar(hwnd);
            apply_list_theme();
            apply_combo_theme(hComboFilterCat);
            apply_combo_theme(hComboSort);
            apply_combo_theme(hComboAddCat);
            switch_view(VIEW_LOGIN);
            return 0;

        case WM_GETMINMAXINFO:
            set_min_track_size(hwnd, lParam, 980, 660);
            return 0;

        case WM_SIZE:
            if (wParam != SIZE_MINIMIZED) {
                layout_main_window(hwnd, (int)LOWORD(lParam), (int)HIWORD(lParam));
                refresh_window_tree(hwnd);
            }
            return 0;

        case WM_EXITSIZEMOVE:
            refresh_window_tree(hwnd);
            return 0;

        case WM_ERASEBKGND:
            return 1;

        case WM_PAINT:
            paint_main_window(hwnd);
            return 0;

        case WM_MEASUREITEM: {
            LPMEASUREITEMSTRUCT mis = (LPMEASUREITEMSTRUCT)lParam;
            if (mis->CtlType == ODT_COMBOBOX) {
                mis->itemHeight = 24;
                return TRUE;
            }
            break;
        }

        case WM_SETCURSOR: {
            HWND hTarget = (HWND)wParam;
            if (hTarget != g_hovered_btn) {
                HWND prev = g_hovered_btn;
                g_hovered_btn = is_styled_button(hTarget) ? hTarget : NULL;
                if (prev != NULL && IsWindow(prev)) {
                    InvalidateRect(prev, NULL, FALSE);
                }
                if (g_hovered_btn != NULL) {
                    InvalidateRect(g_hovered_btn, NULL, FALSE);
                    TRACKMOUSEEVENT tme;
                    tme.cbSize = sizeof(TRACKMOUSEEVENT);
                    tme.dwFlags = TME_LEAVE;
                    tme.hwndTrack = hwnd;
                    tme.dwHoverTime = 0;
                    TrackMouseEvent(&tme);
                }
            }
            if (is_styled_button(hTarget)) {
                SetCursor(LoadCursorA(NULL, IDC_HAND));
                return TRUE;
            }
            break;
        }

        case WM_MOUSELEAVE:
            if (g_hovered_btn != NULL) {
                HWND prev = g_hovered_btn;
                g_hovered_btn = NULL;
                if (IsWindow(prev)) {
                    InvalidateRect(prev, NULL, FALSE);
                }
            }
            return 0;

        case WM_DRAWITEM: {
            LPDRAWITEMSTRUCT dis = (LPDRAWITEMSTRUCT)lParam;
            if (dis->CtlType == ODT_COMBOBOX) {
                handle_draw_combobox(dis);
                return TRUE;
            }
            if (dis->CtlType == ODT_BUTTON) {
                int id = (int)dis->CtlID;
                COLORREF parent_col;
                if (id == IDC_BTN_PROFILE || id == IDC_BTN_BENCHMARK || id == IDC_BTN_THEME || id == IDC_BTN_LOGOUT) {
                    parent_col = get_theme()->nav_bg;
                } else if (id == IDC_BTN_LOGIN_SHOW_PASS || id == IDC_BTN_REG_SHOW_PASS) {
                    parent_col = get_input_bg_color();
                } else if (id == IDC_BTN_BORROW || id == IDC_BTN_RETURN || id == IDC_BTN_QUEUE_VIEW || id == IDC_BTN_GRAPH_VIEW || id == IDC_BTN_LOGIN_THEME) {
                    parent_col = get_bg_color();
                } else {
                    parent_col = get_card_bg_color();
                }
                handle_draw_button(dis, parent_col);
                return TRUE;
            }
            break;
        }

        case WM_CTLCOLORSTATIC: {
            HDC hdc = (HDC)wParam;
            HWND hCtrl = (HWND)lParam;
            const ThemePalette *t = get_theme();
            if (hCtrl == hLoginTitle || hCtrl == hLblAdminHdr) {
                SetTextColor(hdc, t->text_main);
            } else if (hCtrl == hRegTitle) {
                SetTextColor(hdc, t->status_good);
            } else if (hCtrl == hLoginSub || hCtrl == hLoginHint || hCtrl == hRegSub || hCtrl == hRegHint) {
                SetTextColor(hdc, t->text_muted);
            } else {
                SetTextColor(hdc, t->text_main);
            }
            SetBkColor(hdc, t->card);
            return (LRESULT)g_brush_card;
        }

        case WM_CTLCOLOREDIT: {
            HDC hdc = (HDC)wParam;
            const ThemePalette *t = get_theme();
            SetTextColor(hdc, t->text_main);
            SetBkColor(hdc, t->input);
            return (LRESULT)g_brush_input;
        }

        case WM_CTLCOLORLISTBOX: {
            HDC hdc = (HDC)wParam;
            const ThemePalette *t = get_theme();
            SetTextColor(hdc, t->text_main);
            SetBkColor(hdc, t->input);
            return (LRESULT)g_brush_input;
        }

        case WM_NOTIFY: {
            LPNMHDR nmhdr = (LPNMHDR)lParam;
            if (nmhdr->hwndFrom == g_hwnd_list_hdr && nmhdr->code == NM_CUSTOMDRAW) {
                return handle_header_customdraw((LPNMCUSTOMDRAW)lParam);
            }
            if (nmhdr->idFrom == IDC_LIST_BOOKS) {
                if (nmhdr->code == NM_CUSTOMDRAW) {
                    return handle_list_customdraw((LPNMLVCUSTOMDRAW)lParam);
                }
                if (nmhdr->code == LVN_COLUMNCLICK) {
                    LPNMLISTVIEW pnmv = (LPNMLISTVIEW)lParam;
                    sort_displayed_books_by_col(pnmv->iSubItem);
                    return 0;
                }
            }
            break;
        }

        case WM_COMMAND: {
            int id = LOWORD(wParam);
            int code = HIWORD(wParam);

            if ((id == IDC_COMBO_FILTER_CAT || id == IDC_COMBO_SORT || id == IDC_COMBO_ADD_CAT) &&
                (code == CBN_DROPDOWN || code == CBN_CLOSEUP)) {
                InvalidateRect((HWND)lParam, NULL, FALSE);
                return 0;
            }

            if (code == EN_SETFOCUS || code == EN_KILLFOCUS) {
                const InputBox *ib = find_input_box_by_hwnd((HWND)lParam);
                if (ib != NULL) {
                    RECT frc = {ib->x - 2, ib->y - 2, ib->x + ib->w + 2, ib->y + ib->h + 2};
                    InvalidateRect(hwnd, &frc, FALSE);
                    InvalidateRect(ib->hwnd, NULL, TRUE);
                }
                return 0;
            }

            if (code == EN_CHANGE) {
                if ((id == IDC_LOGIN_USER || id == IDC_LOGIN_PASS) && g_login_msg[0] != '\0') {
                    set_login_msg("", STATUS_ERR);
                } else if ((id == IDC_REG_USER || id == IDC_REG_PASS || id == IDC_REG_PASS2) && g_reg_msg[0] != '\0') {
                    set_reg_msg("", STATUS_ERR);
                }
            }

            if (id == IDC_EDIT_TRIE && code == EN_CHANGE && g_current_view == VIEW_DASHBOARD) {
                handle_trie_live_search();
                return 0;
            }
            if (id == IDC_COMBO_FILTER_CAT && code == CBN_SELCHANGE && g_current_view == VIEW_DASHBOARD) {
                InvalidateRect(hComboFilterCat, NULL, FALSE);
                refresh_book_list_internal(1);
                return 0;
            }
            if (id == IDC_COMBO_SORT && code == CBN_SELCHANGE && g_current_view == VIEW_DASHBOARD) {
                int sort_idx = (int)SendMessageA(hComboSort, CB_GETCURSEL, 0, 0);
                if (sort_idx == 0) {
                    g_sort_col = 0;
                    g_sort_asc = 1;
                } else if (sort_idx == 1) {
                    g_sort_col = 1;
                    g_sort_asc = 1;
                } else if (sort_idx == 2) {
                    g_sort_col = g_list_staff_mode ? 7 : 6;
                    g_sort_asc = 0;
                } else if (sort_idx == 3) {
                    g_sort_col = 4;
                    g_sort_asc = 1;
                } else if (sort_idx == 4) {
                    g_sort_col = 5;
                    g_sort_asc = 0;
                }
                InvalidateRect(hComboSort, NULL, FALSE);
                refresh_book_list();
                set_status_ex("Siralama algoritmasi uygulandi.", STATUS_INFO);
                return 0;
            }
            if (id == IDC_COMBO_ADD_CAT && code == CBN_SELCHANGE) {
                InvalidateRect(hComboAddCat, NULL, FALSE);
                return 0;
            }

            switch (id) {
                case IDC_BTN_LOGIN_SHOW_PASS:
                    g_login_pass_visible = !g_login_pass_visible;
                    SendMessageA(hEditPass, EM_SETPASSWORDCHAR, g_login_pass_visible ? 0 : g_pass_char, 0);
                    SetWindowTextA(hBtnLoginShowPass, g_login_pass_visible ? "Gizle" : "Goster");
                    InvalidateRect(hEditPass, NULL, TRUE);
                    break;

                case IDC_BTN_REG_SHOW_PASS:
                    g_reg_pass_visible = !g_reg_pass_visible;
                    SendMessageA(hEditRegPass, EM_SETPASSWORDCHAR, g_reg_pass_visible ? 0 : g_pass_char, 0);
                    SendMessageA(hEditRegPass2, EM_SETPASSWORDCHAR, g_reg_pass_visible ? 0 : g_pass_char, 0);
                    SetWindowTextA(hBtnRegShowPass, g_reg_pass_visible ? "Gizle" : "Goster");
                    InvalidateRect(hEditRegPass, NULL, TRUE);
                    InvalidateRect(hEditRegPass2, NULL, TRUE);
                    break;

                case IDC_BTN_LOGIN: {
                    char uname[MAX_USERNAME];
                    char pass[MAX_USERNAME];
                    GetWindowTextA(hEditUser, uname, sizeof(uname));
                    GetWindowTextA(hEditPass, pass, sizeof(pass));

                    if (uname[0] == '\0' || pass[0] == '\0') {
                        set_login_msg("Kullanici adi ve sifre bos birakilamaz.", STATUS_WARN);
                        SetFocus(uname[0] == '\0' ? hEditUser : hEditPass);
                        break;
                    }

                    int found = 0;
                    for (int i = 0; i < g_member_count; i++) {
                        if (strcmp(g_members[i].username, uname) == 0 &&
                            strcmp(g_members[i].password, pass) == 0) {
                            g_active_member = g_members[i];
                            found = 1;
                            break;
                        }
                    }
                    if (found) {
                        g_login_msg[0] = '\0';
                        reset_password_visibility();
                        SetWindowTextA(hEditPass, "");
                        switch_view(VIEW_DASHBOARD);
                    } else {
                        set_login_msg("Hatali kullanici adi veya sifre!", STATUS_ERR);
                        SetFocus(hEditPass);
                        SendMessageA(hEditPass, EM_SETSEL, 0, -1);
                    }
                    break;
                }

                case IDC_BTN_REGISTER:
                    g_login_msg[0] = '\0';
                    g_reg_msg[0] = '\0';
                    reset_password_visibility();
                    SetWindowTextA(hEditRegUser, "");
                    SetWindowTextA(hEditRegPass, "");
                    SetWindowTextA(hEditRegPass2, "");
                    switch_view(VIEW_REGISTER);
                    break;

                case IDC_BTN_REG_BACK:
                    g_reg_msg[0] = '\0';
                    reset_password_visibility();
                    SetWindowTextA(hEditRegPass, "");
                    SetWindowTextA(hEditRegPass2, "");
                    switch_view(VIEW_LOGIN);
                    break;

                case IDC_BTN_REG_SUBMIT: {
                    char uname[MAX_USERNAME];
                    char pass[MAX_USERNAME];
                    char pass2[MAX_USERNAME];
                    GetWindowTextA(hEditRegUser, uname, sizeof(uname));
                    GetWindowTextA(hEditRegPass, pass, sizeof(pass));
                    GetWindowTextA(hEditRegPass2, pass2, sizeof(pass2));

                    if (is_blank_str(uname) || pass[0] == '\0' || pass2[0] == '\0') {
                        set_reg_msg("Tum alanlari doldurmaniz gerekiyor.", STATUS_WARN);
                        if (is_blank_str(uname)) {
                            SetFocus(hEditRegUser);
                        } else if (pass[0] == '\0') {
                            SetFocus(hEditRegPass);
                        } else {
                            SetFocus(hEditRegPass2);
                        }
                        break;
                    }
                    if (has_invalid_csv_chars(uname) || has_invalid_csv_chars(pass)) {
                        set_reg_msg("Kullanici adi ve sifre virgul (,) veya satir sonu iceremez.", STATUS_ERR);
                        break;
                    }
                    if (strcmp(pass, pass2) != 0) {
                        set_reg_msg("Girilen sifreler birbiriyle eslesmiyor.", STATUS_ERR);
                        SetWindowTextA(hEditRegPass2, "");
                        SetFocus(hEditRegPass2);
                        break;
                    }
                    if (g_member_count >= MAX_MEMBERS) {
                        set_reg_msg("Maksimum uye kapasitesine ulasildi.", STATUS_ERR);
                        break;
                    }
                    int exists = 0;
                    for (int i = 0; i < g_member_count; i++) {
                        if (strcmp(g_members[i].username, uname) == 0) {
                            exists = 1;
                            break;
                        }
                    }
                    if (exists) {
                        set_reg_msg("Bu kullanici adi zaten kayitli.", STATUS_ERR);
                        SetFocus(hEditRegUser);
                        SendMessageA(hEditRegUser, EM_SETSEL, 0, -1);
                        break;
                    }

                    int new_id = get_next_member_id();
                    g_members[g_member_count].id = new_id;
                    strncpy(g_members[g_member_count].username, uname, MAX_USERNAME - 1);
                    g_members[g_member_count].username[MAX_USERNAME - 1] = '\0';
                    strncpy(g_members[g_member_count].password, pass, MAX_USERNAME - 1);
                    g_members[g_member_count].password[MAX_USERNAME - 1] = '\0';
                    g_members[g_member_count].role = ROLE_MEMBER;
                    g_member_count++;

                    csv_save_members(MEMBERS_FILE, g_members, g_member_count);
                    reset_password_visibility();
                    SetWindowTextA(hEditUser, uname);
                    SetWindowTextA(hEditPass, "");
                    SetWindowTextA(hEditRegUser, "");
                    SetWindowTextA(hEditRegPass, "");
                    SetWindowTextA(hEditRegPass2, "");
                    g_reg_msg[0] = '\0';
                    set_login_msg("Kayit basarili! Sifrenizle oturum acabilirsiniz.", STATUS_OK);
                    switch_view(VIEW_LOGIN);
                    SetFocus(hEditPass);
                    break;
                }

                case IDC_BTN_LOGOUT:
                    if (g_hwnd_cat_dlg != NULL && IsWindow(g_hwnd_cat_dlg)) {
                        SendMessageA(g_hwnd_cat_dlg, WM_CLOSE, 0, 0);
                    }
                    if (g_hwnd_ret_dlg != NULL && IsWindow(g_hwnd_ret_dlg)) {
                        SendMessageA(g_hwnd_ret_dlg, WM_CLOSE, 0, 0);
                    }
                    if (g_hwnd_history != NULL && IsWindow(g_hwnd_history)) {
                        SendMessageA(g_hwnd_history, WM_CLOSE, 0, 0);
                    }
                    if (g_hwnd_profile != NULL && IsWindow(g_hwnd_profile)) {
                        SendMessageA(g_hwnd_profile, WM_CLOSE, 0, 0);
                    }
                    if (g_hwnd_users != NULL && IsWindow(g_hwnd_users)) {
                        SendMessageA(g_hwnd_users, WM_CLOSE, 0, 0);
                    }
                    if (g_hwnd_graph != NULL && IsWindow(g_hwnd_graph)) {
                        SendMessageA(g_hwnd_graph, WM_CLOSE, 0, 0);
                    }
                    g_vis_path_len = 0;
                    g_vis_bfs_path_len = 0;
                    g_vis_focus_id = -1;
                    for (int i = 0; i < MAX_POPUPS; i++) {
                        HWND hp = g_popups[i];
                        if (hp != NULL && IsWindow(hp)) {
                            SendMessageA(hp, WM_CLOSE, 0, 0);
                        }
                        g_popups[i] = NULL;
                    }
                    stack_free(&g_undo_stack);
                    stack_init(&g_undo_stack);
                    csv_save_books(BOOKS_FILE, g_avl_root);
                    csv_save_loans(LOANS_FILE, g_loans, g_loan_count);
                    csv_save_categories(CATEGORIES_FILE, (const char (*)[MAX_CATEGORY])g_categories, g_category_count);
                    csv_save_relations(RELATIONS_FILE, g_graph);
                    csv_save_members(MEMBERS_FILE, g_members, g_member_count);
                    csv_save_reservations(RESERVATIONS_FILE, &g_res_queue);
                    csv_save_history(HISTORY_FILE, g_history, g_history_count);
                    g_login_msg[0] = '\0';
                    reset_password_visibility();
                    switch_view(VIEW_LOGIN);
                    break;

                case IDC_BTN_PROFILE:
                    open_profile_window();
                    break;

                case IDC_BTN_THEME:
                case IDC_BTN_LOGIN_THEME:
                    toggle_theme(hwnd);
                    break;

                case IDC_BTN_BENCHMARK:
                    build_and_show_benchmarks();
                    break;

                case IDC_BTN_AVL_SEARCH: {
                    char buf[32];
                    GetWindowTextA(hEditAvl, buf, sizeof(buf));
                    if (buf[0] == '\0') {
                        set_status_ex("Lutfen aranacak bir Kitap ID girin.", STATUS_WARN);
                        break;
                    }
                    int target_id = atoi(buf);
                    Book *b = avl_search(g_avl_root, target_id);
                    if (b == NULL) {
                        set_status_ex("Belirtilen ID ile kitap bulunamadi.", STATUS_WARN);
                        MessageBoxA(hwnd, "Belirtilen ID ile kitap bulunamadi.", "AVL Arama", MB_OK | MB_ICONINFORMATION);
                    } else {
                        Book *single[1] = {b};
                        populate_listview_from_array(single, 1);
                        char msg[256];
                        snprintf(msg, sizeof(msg), "AVL Tree O(log n) Arama: ID:%d (%s) bulundu.", b->id, b->title);
                        set_status_ex(msg, STATUS_OK);
                    }
                    break;
                }

                case IDC_BTN_YEAR_SEARCH: {
                    char buf[32];
                    GetWindowTextA(hEditYear, buf, sizeof(buf));
                    if (buf[0] == '\0') {
                        set_status_ex("Lutfen aranacak bir yayin yili girin.", STATUS_WARN);
                        break;
                    }
                    int target_year = atoi(buf);
                    int n = avl_count(g_avl_root);
                    if (n == 0) {
                        break;
                    }
                    Book **arr = (Book **)malloc(sizeof(Book *) * (size_t)n);
                    if (arr == NULL) {
                        set_status_ex("Bellek ayrilamadi.", STATUS_ERR);
                        break;
                    }
                    int idx = 0;
                    avl_to_array(g_avl_root, arr, &idx);
                    merge_sort_by_year(arr, 0, n - 1);

                    int pos = binary_search_by_year(arr, n, target_year);
                    if (pos == -1) {
                        set_status_ex("Bu yayin yilina ait kitap bulunamadi.", STATUS_WARN);
                        MessageBoxA(hwnd, "Bu yayin yilina ait kitap bulunamadi.", "Binary Search", MB_OK | MB_ICONINFORMATION);
                    } else {
                        int count = 0;
                        int scan = pos;
                        while (scan < n && arr[scan]->year == target_year) {
                            arr[count++] = arr[scan++];
                        }
                        populate_listview_from_array(arr, count);
                        char msg[128];
                        snprintf(msg, sizeof(msg), "Binary Search: %d yilina ait %d kitap listelendi.", target_year, count);
                        set_status_ex(msg, STATUS_OK);
                    }
                    free(arr);
                    break;
                }

                case IDC_BTN_SHOW_ALL:
                    g_sort_col = 0;
                    g_sort_asc = 1;
                    SetWindowTextA(hEditTrie, "");
                    SetWindowTextA(hEditAvl, "");
                    SetWindowTextA(hEditYear, "");
                    SendMessageA(hComboFilterCat, CB_SETCURSEL, 0, 0);
                    SendMessageA(hComboSort, CB_SETCURSEL, 0, 0);
                    InvalidateRect(hComboFilterCat, NULL, FALSE);
                    refresh_book_list();
                    set_status_ex("Tum kitaplar AVL In-Order sirasiyla listelendi.", STATUS_INFO);
                    break;

                case IDC_BTN_BORROW: {
                    Book *b = get_selected_book();
                    if (b == NULL) {
                        set_status_ex("Lutfen tablodan bir kitap secin.", STATUS_WARN);
                        break;
                    }
                    if (loans_find_index(g_loans, g_loan_count, b->id, g_active_member.id) != -1) {
                        set_status_ex("Bu kitabin bir kopyasi su an zaten uzerinizde kayitli.", STATUS_WARN);
                        MessageBoxA(hwnd, "Bu kitabin bir kopyasi su an zaten uzerinizde kayitli.\nAyni kitaptan ikinci bir kopya odunc alinamaz.", "Odunc Engeli", MB_OK | MB_ICONINFORMATION);
                    } else if (book_available_copies(b, g_loans, g_loan_count) > 0) {
                        if (g_loan_count >= MAX_LOANS) {
                            set_status_ex("Maksimum aktif odunc kapasitesine ulasildi.", STATUS_ERR);
                            break;
                        }
                        g_loans[g_loan_count].book_id = b->id;
                        g_loans[g_loan_count].member_id = g_active_member.id;
                        g_loans[g_loan_count].days_borrowed = 0;
                        g_loans[g_loan_count].extended = 0;
                        g_loan_count++;
                        if (queue_remove_member_for_book(&g_res_queue, b->id, g_active_member.id)) {
                            csv_save_reservations(RESERVATIONS_FILE, &g_res_queue);
                        }
                        sync_book_summary_from_loans(b);
                        csv_save_loans(LOANS_FILE, g_loans, g_loan_count);
                        csv_save_books(BOOKS_FILE, g_avl_root);
                        refresh_book_list();
                        refresh_users_window();
                        refresh_profile_window();
                        char msg[192];
                        snprintf(msg, sizeof(msg), "'%s' uzerinize tanimlandi (Iade suresi: 15 gun).", b->title);
                        set_status_ex(msg, STATUS_OK);
                    } else {
                        if (queue_has_member_for_book(&g_res_queue, b->id, g_active_member.id)) {
                            set_status_ex("Bu kitap icin zaten bekleme kuyrugundasiniz.", STATUS_WARN);
                        } else {
                            queue_enqueue(&g_res_queue, b->id, g_active_member.id);
                            csv_save_reservations(RESERVATIONS_FILE, &g_res_queue);
                            refresh_kpi_area();
                            refresh_users_window();
                            refresh_profile_window();
                            MessageBoxA(hwnd, "Kitap su an odunc verilemedigi icin FIFO bekleme kuyruguna eklendiniz!", "Bekleme Sirasi", MB_OK | MB_ICONINFORMATION);
                            set_status_ex("Bekleme kuyruguna (FIFO Queue) kayit eklendi.", STATUS_OK);
                        }
                    }
                    break;
                }

                case IDC_BTN_RETURN: {
                    Book *b = get_selected_book();
                    if (b == NULL) {
                        set_status_ex("Lutfen iade etmek icin tablodan bir kitap secin.", STATUS_WARN);
                        break;
                    }
                    int my_idx = loans_find_index(g_loans, g_loan_count, b->id, g_active_member.id);
                    if (my_idx != -1) {
                        char st_msg[256];
                        process_loan_return_gui(hwnd, b, my_idx, st_msg, sizeof(st_msg));
                        set_status_ex(st_msg, STATUS_OK);
                        break;
                    }
                    if (!member_is_staff(&g_active_member)) {
                        set_status_ex("Bu kitap su an uzerinizde kayitli degil.", STATUS_ERR);
                        break;
                    }
                    int total_loans = loans_count_for_book(g_loans, g_loan_count, b->id);
                    if (total_loans == 0) {
                        set_status_ex("Bu kitap icin aktif odunc kaydi bulunmamaktadir.", STATUS_WARN);
                        break;
                    }
                    if (total_loans == 1) {
                        int only_idx = -1;
                        for (int i = 0; i < g_loan_count; i++) {
                            if (g_loans[i].book_id == b->id) {
                                only_idx = i;
                                break;
                            }
                        }
                        if (only_idx != -1) {
                            char st_msg[256];
                            process_loan_return_gui(hwnd, b, only_idx, st_msg, sizeof(st_msg));
                            set_status_ex(st_msg, STATUS_OK);
                        }
                    } else {
                        open_return_picker_dialog(b);
                    }
                    break;
                }

                case IDC_BTN_QUEUE_VIEW: {
                    char qbuf[2048];
                    if (member_is_staff(&g_active_member)) {
                        if (queue_is_empty(&g_res_queue)) {
                            snprintf(qbuf, sizeof(qbuf), "Bekleme kuyrugu (FIFO Queue) su an bos.");
                        } else {
                            int off = init_snprintf_off(snprintf(qbuf, sizeof(qbuf),
                                "AKTIF REZERVASYON BEKLEME KUYRUGU (FIFO)\r\n"
                                "====================================================\r\n"), sizeof(qbuf));
                            QueueNode *curr = g_res_queue.front;
                            int pos = 1;
                            while (curr != NULL && off >= 0 && (size_t)off < sizeof(qbuf)) {
                                Book *bk = avl_search(g_avl_root, curr->data.book_id);
                                const char *uname = find_member_name(curr->data.member_id);
                                int w = snprintf(qbuf + off, sizeof(qbuf) - (size_t)off,
                                    "%d. Sira -> Kitap ID:%d (%s) | Bekleyen Uye ID:%d (%s)\r\n",
                                    pos++, curr->data.book_id, bk ? bk->title : "?", curr->data.member_id, uname);
                                advance_snprintf_off(&off, w, sizeof(qbuf));
                                curr = curr->next;
                            }
                        }
                    } else {
                        int off = init_snprintf_off(snprintf(qbuf, sizeof(qbuf),
                            "BEKLEME KUYRUGU KAYITLARINIZ (FIFO)\r\n"
                            "====================================================\r\n"), sizeof(qbuf));
                        const QueueNode *curr = g_res_queue.front;
                        int shown = 0;
                        while (curr != NULL && off >= 0 && (size_t)off < sizeof(qbuf)) {
                            if (curr->data.member_id == g_active_member.id) {
                                Book *bk = avl_search(g_avl_root, curr->data.book_id);
                                int book_pos = queue_position_for_member_book(&g_res_queue, curr->data.book_id, g_active_member.id);
                                int w = snprintf(qbuf + off, sizeof(qbuf) - (size_t)off,
                                    "- Kitap ID:%d (%s) | Kuyruktaki Siraniz: %d. sira\r\n",
                                    curr->data.book_id, bk ? bk->title : "?", book_pos);
                                advance_snprintf_off(&off, w, sizeof(qbuf));
                                shown++;
                            }
                            curr = curr->next;
                        }
                        if (shown == 0 && off >= 0 && (size_t)off < sizeof(qbuf)) {
                            snprintf(qbuf + off, sizeof(qbuf) - (size_t)off,
                                     "Bekleme kuyrugunda aktif kaydiniz bulunmamaktadir.\r\n");
                        }
                    }
                    show_text_dialog("Bekleme Kuyrugu (FIFO Queue)", qbuf);
                    break;
                }

                case IDC_BTN_GRAPH_VIEW:
                    open_graph_window();
                    break;

                case IDC_BTN_ADD_CAT:
                    if (member_is_staff(&g_active_member)) {
                        open_add_category_dialog();
                    }
                    break;

                case IDC_BTN_ADD_BOOK: {
                    if (!member_is_staff(&g_active_member)) {
                        break;
                    }
                    Book b;
                    GetWindowTextA(hEditAddTitle, b.title, sizeof(b.title));
                    GetWindowTextA(hEditAddAuthor, b.author, sizeof(b.author));
                    char year_buf[16];
                    char copies_buf[16];
                    GetWindowTextA(hEditAddYear, year_buf, sizeof(year_buf));
                    GetWindowTextA(hEditAddCopies, copies_buf, sizeof(copies_buf));

                    if (is_blank_str(b.title) || is_blank_str(b.author)) {
                        set_status_ex("Kitap adi ve yazar bos birakilamaz.", STATUS_WARN);
                        break;
                    }
                    if (has_invalid_csv_chars(b.title) || has_invalid_csv_chars(b.author)) {
                        set_status_ex("Kitap adi ve yazar virgul (,) veya satir sonu iceremez.", STATUS_ERR);
                        break;
                    }

                    char *end_y = NULL;
                    long parsed_year = strtol(year_buf, &end_y, 10);
                    while (end_y != NULL && *end_y != '\0' && isspace((unsigned char)*end_y)) {
                        end_y++;
                    }
                    if (year_buf[0] == '\0' || end_y == year_buf || *end_y != '\0' ||
                        parsed_year < 1000 || parsed_year > 2100) {
                        set_status_ex("Yayin yili 1000-2100 arasi gecerli bir yil olmalidir.", STATUS_ERR);
                        SetFocus(hEditAddYear);
                        SendMessageA(hEditAddYear, EM_SETSEL, 0, -1);
                        break;
                    }

                    char *end_c = NULL;
                    long parsed_copies = strtol(copies_buf, &end_c, 10);
                    if (copies_buf[0] == '\0' || end_c == copies_buf || parsed_copies < 1 || parsed_copies > 999) {
                        set_status_ex("Adet en az 1 (1-999 arasi gecerli tam sayi) olmalidir.", STATUS_ERR);
                        SetFocus(hEditAddCopies);
                        SendMessageA(hEditAddCopies, EM_SETSEL, 0, -1);
                        break;
                    }

                    int cat_idx = (int)SendMessageA(hComboAddCat, CB_GETCURSEL, 0, 0);
                    if (cat_idx < 0 || cat_idx >= g_category_count) {
                        strncpy(b.category, "Roman", MAX_CATEGORY - 1);
                        b.category[MAX_CATEGORY - 1] = '\0';
                    } else {
                        SendMessageA(hComboAddCat, CB_GETLBTEXT, (WPARAM)cat_idx, (LPARAM)b.category);
                    }

                    b.id = get_next_book_id(g_avl_root);
                    b.year = (int)parsed_year;
                    b.is_on_shelf = 1;
                    b.borrowed_by_id = -1;
                    b.days_borrowed = 0;
                    b.extended = 0;
                    b.total_copies = (int)parsed_copies;

                    int inserted = 0;
                    g_avl_root = avl_insert(g_avl_root, b, &inserted);
                    if (inserted) {
                        trie_insert_text(g_trie_root, b.title, b.id);
                        trie_insert_text(g_author_trie, b.author, b.id);
                        int added_edges = graph_auto_connect_book(g_graph, g_avl_root, &b);
                        csv_save_books(BOOKS_FILE, g_avl_root);
                        if (added_edges > 0) {
                            csv_save_relations(RELATIONS_FILE, g_graph);
                        }
                        if (g_hwnd_graph != NULL && IsWindow(g_hwnd_graph)) {
                            InvalidateRect(g_hwnd_graph, NULL, FALSE);
                        }
                        SetWindowTextA(hEditAddTitle, "");
                        SetWindowTextA(hEditAddAuthor, "");
                        SetWindowTextA(hEditAddCopies, "1");
                        refresh_book_list();
                        char msg[196];
                        snprintf(msg, sizeof(msg), "Yeni kitap AVL, Trie ve Grafa eklendi (ID:%d, Adet:%d, Bag:%d).",
                                 b.id, b.total_copies, added_edges);
                        set_status_ex(msg, STATUS_OK);
                    }
                    break;
                }

                case IDC_BTN_DEL_BOOK: {
                    if (!member_is_staff(&g_active_member)) {
                        break;
                    }
                    Book *target = get_selected_book();
                    if (target == NULL) {
                        set_status_ex("Silmek icin listeden bir kitap secin.", STATUS_WARN);
                        break;
                    }
                    int active_l = loans_count_for_book(g_loans, g_loan_count, target->id);
                    if (active_l > 0) {
                        char err[224];
                        snprintf(err, sizeof(err),
                                 "GUVENLIK IHLALI: Bu kitabin %d adet kopyasi su an uyelerde!\nTum kopyalar iade edilmeden kitap sistemden silinemez.",
                                 active_l);
                        set_status_ex("GUVENLIK: Oduncte kopyasi bulunan kitap silinemez.", STATUS_ERR);
                        MessageBoxA(hwnd, err, "Silme Engellendi", MB_OK | MB_ICONERROR);
                        break;
                    }

                    Book deleted_copy;
                    int deleted = 0;
                    int target_id = target->id;
                    char old_title[MAX_TITLE];
                    strncpy(old_title, target->title, MAX_TITLE - 1);
                    old_title[MAX_TITLE - 1] = '\0';

                    g_avl_root = avl_delete(g_avl_root, target_id, &deleted_copy, &deleted);
                    if (deleted) {
                        trie_remove_text(g_trie_root, old_title, deleted_copy.id);
                        trie_remove_text(g_author_trie, deleted_copy.author, deleted_copy.id);
                        stack_push(&g_undo_stack, deleted_copy);
                        csv_save_books(BOOKS_FILE, g_avl_root);
                        refresh_book_list();
                        refresh_users_window();
                        if (is_node_on_vis_path(deleted_copy.id) || is_node_on_bfs_path(deleted_copy.id)) {
                            g_vis_path_len = 0;
                            g_vis_bfs_path_len = 0;
                        }
                        if (g_hwnd_graph != NULL && IsWindow(g_hwnd_graph)) {
                            InvalidateRect(g_hwnd_graph, NULL, FALSE);
                        }
                        char msg[192];
                        snprintf(msg, sizeof(msg), "'%s' silindi ve Undo Stack yiginina yedeklendi.", deleted_copy.title);
                        set_status_ex(msg, STATUS_WARN);
                    }
                    break;
                }

                case IDC_BTN_UNDO_DEL: {
                    if (!member_is_staff(&g_active_member)) {
                        break;
                    }
                    Book restored;
                    if (stack_pop(&g_undo_stack, &restored)) {
                        if (restored.total_copies <= 0) {
                            restored.total_copies = 1;
                        }
                        int inserted = 0;
                        g_avl_root = avl_insert(g_avl_root, restored, &inserted);
                        if (inserted) {
                            trie_insert_text(g_trie_root, restored.title, restored.id);
                            trie_insert_text(g_author_trie, restored.author, restored.id);
                            csv_save_books(BOOKS_FILE, g_avl_root);
                            refresh_book_list();
                            if (g_hwnd_graph != NULL && IsWindow(g_hwnd_graph)) {
                                InvalidateRect(g_hwnd_graph, NULL, FALSE);
                            }
                            char msg[192];
                            snprintf(msg, sizeof(msg), "Stack Undo Basarili: '%s' (ID:%d) geri yuklendi.", restored.title, restored.id);
                            set_status_ex(msg, STATUS_OK);
                        } else {
                            stack_push(&g_undo_stack, restored);
                            char err[256];
                            snprintf(err, sizeof(err),
                                     "Undo Hatasi: '%s' (ID:%d) kataloga geri yuklenemedi (ID cakismasi veya bellek hatasi).\nKayit Undo yigininda korundu.",
                                     restored.title, restored.id);
                            set_status_ex("HATA: Geri yukleme basarisiz; kayit Undo yigininda korundu.", STATUS_ERR);
                            MessageBoxA(hwnd, err, "Undo Hatasi", MB_OK | MB_ICONERROR);
                        }
                    } else {
                        set_status_ex("Geri alinacak silme islemi bulunamadi (Undo Stack bos).", STATUS_INFO);
                    }
                    break;
                }

                case IDC_BTN_OVERDUE: {
                    if (!member_is_staff(&g_active_member)) {
                        break;
                    }
                    char rbuf[4096];
                    int off = init_snprintf_off(snprintf(rbuf, sizeof(rbuf),
                        "GECIKEN KITAPLAR VE CEZA RAPORU (Aktif Odunc Kayitlari)\r\n"
                        "Kural: 15/18 Gun Odunc Suresi | Gunluk 5 TL Gecikme Cezasi\r\n"
                        "==================================================================\r\n"), sizeof(rbuf));
                    ActiveLoan sorted_loans[MAX_LOANS];
                    int scnt = 0;
                    for (int i = 0; i < g_loan_count; i++) {
                        if (loan_overdue_days(&g_loans[i]) > 0) {
                            sorted_loans[scnt++] = g_loans[i];
                        }
                    }
                    if (scnt > 1) {
                        quick_sort_loans_by_overdue(sorted_loans, 0, scnt - 1);
                    }
                    for (int i = 0; i < scnt && off >= 0 && (size_t)off < sizeof(rbuf); i++) {
                        Book *bk = avl_search(g_avl_root, sorted_loans[i].book_id);
                        int late = loan_overdue_days(&sorted_loans[i]);
                        int w = snprintf(rbuf + off, sizeof(rbuf) - (size_t)off,
                            "[ID:%d] %-26.26s | #%d - %s | %d Gun Gecikme | Ceza: %d TL\r\n",
                            sorted_loans[i].book_id, bk ? bk->title : "Bilinmeyen Kitap",
                            sorted_loans[i].member_id, find_member_name(sorted_loans[i].member_id),
                            late, loan_fine_tl(&sorted_loans[i]));
                        advance_snprintf_off(&off, w, sizeof(rbuf));
                    }
                    if (scnt == 0 && off >= 0 && (size_t)off < sizeof(rbuf)) {
                        snprintf(rbuf + off, sizeof(rbuf) - (size_t)off, "Geciken kitap bulunmamaktadir.\r\n");
                    }
                    show_text_dialog("Geciken Kitaplar ve Ceza Raporu", rbuf);
                    break;
                }

                case IDC_BTN_USERS:
                    if (member_is_staff(&g_active_member)) {
                        open_users_window();
                    }
                    break;
            }
            return 0;
        }

        case WM_CLOSE:
            csv_save_books(BOOKS_FILE, g_avl_root);
            csv_save_loans(LOANS_FILE, g_loans, g_loan_count);
            csv_save_categories(CATEGORIES_FILE, (const char (*)[MAX_CATEGORY])g_categories, g_category_count);
            csv_save_relations(RELATIONS_FILE, g_graph);
            csv_save_members(MEMBERS_FILE, g_members, g_member_count);
            csv_save_reservations(RESERVATIONS_FILE, &g_res_queue);
            csv_save_history(HISTORY_FILE, g_history, g_history_count);
            DestroyWindow(hwnd);
            return 0;

        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcA(hwnd, msg, wParam, lParam);
}

int main(void) {
    InitCommonControls();
    apply_app_dark_mode_policy();

    g_trie_root = trie_create_node();
    g_author_trie = trie_create_node();
    g_graph = graph_create(32);
    if (g_trie_root == NULL || g_author_trie == NULL || g_graph == NULL) {
        trie_free(g_trie_root);
        trie_free(g_author_trie);
        graph_free(g_graph);
        MessageBoxA(NULL, "Baslangic veri yapilari icin bellek ayrilamadi.", "Kritik Hata", MB_OK | MB_ICONERROR);
        return 1;
    }
    stack_init(&g_undo_stack);
    queue_init(&g_res_queue);

    g_member_count = csv_load_members(MEMBERS_FILE, g_members, MAX_MEMBERS);
    csv_load_books(BOOKS_FILE, &g_avl_root, g_trie_root);
    index_avl_into_tries_gui(g_avl_root, g_trie_root, g_author_trie);
    csv_load_relations(RELATIONS_FILE, g_graph);
    csv_load_reservations(RESERVATIONS_FILE, &g_res_queue);
    g_history_count = csv_load_history(HISTORY_FILE, g_history, MAX_HISTORY);
    int loans_existed = 0;
    g_loan_count = csv_load_loans(LOANS_FILE, g_loans, MAX_LOANS, &loans_existed);
    if (!loans_existed) {
        migrate_legacy_loans_from_avl(g_avl_root);
        csv_save_loans(LOANS_FILE, g_loans, g_loan_count);
    }
    sync_all_books_from_loans(g_avl_root);
    g_category_count = csv_load_categories(CATEGORIES_FILE, g_categories, MAX_CATEGORIES, g_avl_root);

    g_font_ui = make_font(16, FW_NORMAL, "Segoe UI", DEFAULT_PITCH | FF_SWISS);
    g_font_bold = make_font(16, FW_SEMIBOLD, "Segoe UI", DEFAULT_PITCH | FF_SWISS);
    g_font_title = make_font(26, FW_BOLD, "Segoe UI", DEFAULT_PITCH | FF_SWISS);
    g_font_kpi = make_font(22, FW_BOLD, "Segoe UI", DEFAULT_PITCH | FF_SWISS);
    g_font_small = make_font(13, FW_NORMAL, "Segoe UI", DEFAULT_PITCH | FF_SWISS);
    g_font_badge = make_font(14, FW_SEMIBOLD, "Segoe UI", DEFAULT_PITCH | FF_SWISS);
    g_font_mono = make_font(15, FW_NORMAL, "Consolas", FIXED_PITCH | FF_MODERN);

    update_theme_resources();

    HINSTANCE hInst = GetModuleHandleA(NULL);

    WNDCLASSEXA wc;
    memset(&wc, 0, sizeof(wc));
    wc.cbSize = sizeof(WNDCLASSEXA);
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = MainWndProc;
    wc.hInstance = hInst;
    wc.hCursor = LoadCursorA(NULL, IDC_ARROW);
    wc.lpszClassName = "KutuphaneMainClass";
    RegisterClassExA(&wc);

    WNDCLASSEXA wc_graph;
    memset(&wc_graph, 0, sizeof(wc_graph));
    wc_graph.cbSize = sizeof(WNDCLASSEXA);
    wc_graph.style = CS_HREDRAW | CS_VREDRAW;
    wc_graph.lpfnWndProc = GraphWndProc;
    wc_graph.hInstance = hInst;
    wc_graph.hCursor = LoadCursorA(NULL, IDC_ARROW);
    wc_graph.lpszClassName = "KutuphaneGraphClass";
    RegisterClassExA(&wc_graph);

    WNDCLASSEXA wc_pop;
    memset(&wc_pop, 0, sizeof(wc_pop));
    wc_pop.cbSize = sizeof(WNDCLASSEXA);
    wc_pop.style = CS_HREDRAW | CS_VREDRAW;
    wc_pop.lpfnWndProc = PopupWndProc;
    wc_pop.hInstance = hInst;
    wc_pop.hCursor = LoadCursorA(NULL, IDC_ARROW);
    wc_pop.lpszClassName = "KutuphanePopupClass";
    RegisterClassExA(&wc_pop);

    WNDCLASSEXA wc_users;
    memset(&wc_users, 0, sizeof(wc_users));
    wc_users.cbSize = sizeof(WNDCLASSEXA);
    wc_users.style = CS_HREDRAW | CS_VREDRAW;
    wc_users.lpfnWndProc = UsersWndProc;
    wc_users.hInstance = hInst;
    wc_users.hCursor = LoadCursorA(NULL, IDC_ARROW);
    wc_users.lpszClassName = "KutuphaneUsersClass";
    RegisterClassExA(&wc_users);

    WNDCLASSEXA wc_prof;
    memset(&wc_prof, 0, sizeof(wc_prof));
    wc_prof.cbSize = sizeof(WNDCLASSEXA);
    wc_prof.style = CS_HREDRAW | CS_VREDRAW;
    wc_prof.lpfnWndProc = ProfileWndProc;
    wc_prof.hInstance = hInst;
    wc_prof.hCursor = LoadCursorA(NULL, IDC_ARROW);
    wc_prof.lpszClassName = "KutuphaneProfileClass";
    RegisterClassExA(&wc_prof);

    WNDCLASSEXA wc_hist;
    memset(&wc_hist, 0, sizeof(wc_hist));
    wc_hist.cbSize = sizeof(WNDCLASSEXA);
    wc_hist.style = CS_HREDRAW | CS_VREDRAW;
    wc_hist.lpfnWndProc = HistoryWndProc;
    wc_hist.hInstance = hInst;
    wc_hist.hCursor = LoadCursorA(NULL, IDC_ARROW);
    wc_hist.lpszClassName = "KutuphaneHistoryClass";
    RegisterClassExA(&wc_hist);

    WNDCLASSEXA wc_cat;
    memset(&wc_cat, 0, sizeof(wc_cat));
    wc_cat.cbSize = sizeof(WNDCLASSEXA);
    wc_cat.lpfnWndProc = CatDlgWndProc;
    wc_cat.hInstance = hInst;
    wc_cat.hCursor = LoadCursorA(NULL, IDC_ARROW);
    wc_cat.lpszClassName = "KutuphaneCatDlgClass";
    RegisterClassExA(&wc_cat);

    WNDCLASSEXA wc_ret;
    memset(&wc_ret, 0, sizeof(wc_ret));
    wc_ret.cbSize = sizeof(WNDCLASSEXA);
    wc_ret.lpfnWndProc = RetDlgWndProc;
    wc_ret.hInstance = hInst;
    wc_ret.hCursor = LoadCursorA(NULL, IDC_ARROW);
    wc_ret.lpszClassName = "KutuphaneRetDlgClass";
    RegisterClassExA(&wc_ret);

    int scr_w = GetSystemMetrics(SM_CXSCREEN);
    int scr_h = GetSystemMetrics(SM_CYSCREEN);
    DWORD main_style = WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN | WS_VISIBLE;
    RECT main_rc = {0, 0, 1060, 736};
    AdjustWindowRectEx(&main_rc, main_style, FALSE, 0);
    int win_w = main_rc.right - main_rc.left;
    int win_h = main_rc.bottom - main_rc.top;
    int pos_x = (scr_w - win_w) / 2;
    int pos_y = (scr_h - win_h) / 2;
    if (pos_x < 0) {
        pos_x = 0;
    }
    if (pos_y < 0) {
        pos_y = 0;
    }

    g_hwnd_main = CreateWindowExA(
        0, "KutuphaneMainClass",
        "Kutuphane Arama ve Oneri Motoru (C Dashboard)",
        main_style,
        pos_x, pos_y, win_w, win_h,
        NULL, NULL, hInst, NULL);

    SetFocus(hEditUser);

    MSG msg;
    while (GetMessageA(&msg, NULL, 0, 0) > 0) {
        if (handle_global_key(&msg)) {
            continue;
        }
        if (g_hwnd_users != NULL && IsWindow(g_hwnd_users) &&
            (msg.hwnd == g_hwnd_users || IsChild(g_hwnd_users, msg.hwnd))) {
            if (IsDialogMessageA(g_hwnd_users, &msg)) {
                continue;
            }
        }
        if (g_hwnd_profile != NULL && IsWindow(g_hwnd_profile) &&
            (msg.hwnd == g_hwnd_profile || IsChild(g_hwnd_profile, msg.hwnd))) {
            if (IsDialogMessageA(g_hwnd_profile, &msg)) {
                continue;
            }
        }
        TranslateMessage(&msg);
        DispatchMessageA(&msg);
    }

    if (g_himl_row != NULL) {
        ImageList_Destroy(g_himl_row);
    }
    DeleteObject(g_font_ui);
    DeleteObject(g_font_bold);
    DeleteObject(g_font_title);
    DeleteObject(g_font_kpi);
    DeleteObject(g_font_small);
    DeleteObject(g_font_badge);
    DeleteObject(g_font_mono);
    DeleteObject(g_brush_bg);
    DeleteObject(g_brush_card);
    DeleteObject(g_brush_input);

    stack_free(&g_undo_stack);
    queue_free(&g_res_queue);
    graph_free(g_graph);
    trie_free(g_trie_root);
    trie_free(g_author_trie);
    avl_free(g_avl_root);
    return 0;
}