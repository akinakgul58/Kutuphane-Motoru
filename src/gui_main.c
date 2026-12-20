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

#define BOOKS_FILE "data/books.csv"
#define RELATIONS_FILE "data/relations.csv"
#define MEMBERS_FILE "data/members.csv"
#define RESERVATIONS_FILE "data/reservations.csv"
#define MAX_MEMBERS 100
#define MAX_STYLED_BTNS 36
#define MAX_INPUT_BOXES 20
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

#define IDC_EDIT_ADD_TITLE  301
#define IDC_EDIT_ADD_AUTHOR 302
#define IDC_COMBO_ADD_CAT   303
#define IDC_EDIT_ADD_YEAR   304
#define IDC_BTN_ADD_BOOK    305
#define IDC_BTN_DEL_BOOK    306
#define IDC_BTN_UNDO_DEL    307
#define IDC_BTN_OVERDUE     308

#define IDC_GRAPH_REF_ID    401
#define IDC_BTN_GRAPH_REC   402
#define IDC_GRAPH_SRC_ID    403
#define IDC_GRAPH_DST_ID    404
#define IDC_BTN_GRAPH_PATH  405
#define IDC_GRAPH_OUTPUT    406

typedef LONG (WINAPI *RtlGetVersionFn)(POSVERSIONINFOW);
typedef HRESULT (WINAPI *DwmSetWindowAttributeFn)(HWND, DWORD, LPCVOID, DWORD);
typedef HRESULT (WINAPI *SetWindowThemeFn)(HWND, LPCWSTR, LPCWSTR);
typedef int (WINAPI *SetPreferredAppModeFn)(int);
typedef BOOL (WINAPI *AllowDarkModeForWindowFn)(HWND, BOOL);
typedef void (WINAPI *RefreshImmersiveColorPolicyStateFn)(void);

typedef struct {
    int ctrl_id;
    COLORREF bg_normal;
    COLORREF bg_hover;
    COLORREF fg_color;
} BtnStyle;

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
static UndoStack g_undo_stack;
static ResQueue g_res_queue;
static BookGraph *g_graph = NULL;

static Member g_members[MAX_MEMBERS];
static int g_member_count = 0;
static Member g_active_member;
static int g_current_view = VIEW_LOGIN;
static int g_dark_mode = 0;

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
static HWND g_hwnd_list_hdr = NULL;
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

static HWND g_admin_controls[16];
static int g_admin_ctrl_count = 0;

static HWND hLoginTitle, hLoginSub, hLblUser, hEditUser, hLblPass, hEditPass, hBtnLoginShowPass, hBtnLogin, hBtnReg, hBtnLoginTheme, hLoginHint;
static HWND hRegTitle, hRegSub, hLblRegUser, hEditRegUser, hLblRegPass, hEditRegPass, hBtnRegShowPass, hLblRegPass2, hEditRegPass2, hBtnRegSubmit, hBtnRegBack, hRegHint;
static HWND hBtnLogout, hBtnTheme, hBtnBench;
static HWND hLblTrie, hEditTrie, hLblAvl, hEditAvl, hBtnAvl, hLblYear, hEditYear, hBtnYear, hLblSort, hComboSort, hBtnShowAll;
static HWND hListBooks;
static HWND hBtnBorrow, hBtnReturn, hBtnQueue, hBtnGraph;
static HWND hLblAdminHdr, hLblAddTitle, hEditAddTitle, hLblAddAuthor, hEditAddAuthor, hLblAddCat, hComboAddCat, hLblAddYear, hEditAddYear;
static HWND hBtnAddBook, hBtnDelBook, hBtnUndoDel, hBtnOverdue;

static HWND hGraphRefId, hGraphSrcId, hGraphDstId, hGraphOutput;
static int g_vis_path[64];
static int g_vis_path_len = 0;
static int g_vis_focus_id = -1;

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

static void register_btn_style(int id, COLORREF norm, COLORREF hover, COLORREF fg) {
    for (int i = 0; i < g_btn_style_count; i++) {
        if (g_btn_styles[i].ctrl_id == id) {
            g_btn_styles[i].bg_normal = norm;
            g_btn_styles[i].bg_hover = hover;
            g_btn_styles[i].fg_color = fg;
            return;
        }
    }
    if (g_btn_style_count < MAX_STYLED_BTNS) {
        g_btn_styles[g_btn_style_count].ctrl_id = id;
        g_btn_styles[g_btn_style_count].bg_normal = norm;
        g_btn_styles[g_btn_style_count].bg_hover = hover;
        g_btn_styles[g_btn_style_count].fg_color = fg;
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

static void update_subtle_btn_styles(void) {
    if (g_dark_mode) {
        register_btn_style(IDC_BTN_LOGIN_SHOW_PASS, RGB(51, 65, 85), RGB(71, 85, 105), RGB(226, 232, 240));
        register_btn_style(IDC_BTN_REG_SHOW_PASS, RGB(51, 65, 85), RGB(71, 85, 105), RGB(226, 232, 240));
        register_btn_style(IDC_BTN_SHOW_ALL, RGB(71, 85, 105), RGB(100, 116, 139), RGB(248, 250, 252));
    } else {
        register_btn_style(IDC_BTN_LOGIN_SHOW_PASS, RGB(203, 213, 225), RGB(182, 195, 211), RGB(51, 65, 85));
        register_btn_style(IDC_BTN_REG_SHOW_PASS, RGB(203, 213, 225), RGB(182, 195, 211), RGB(51, 65, 85));
        register_btn_style(IDC_BTN_SHOW_ALL, RGB(100, 116, 139), RGB(71, 85, 105), RGB(255, 255, 255));
    }
}

static void update_theme_resources(void) {
    if (g_brush_bg != NULL) {
        DeleteObject(g_brush_bg);
    }
    if (g_brush_card != NULL) {
        DeleteObject(g_brush_card);
    }
    if (g_brush_input != NULL) {
        DeleteObject(g_brush_input);
    }
    if (g_dark_mode) {
        g_brush_bg = CreateSolidBrush(RGB(15, 23, 42));
        g_brush_card = CreateSolidBrush(RGB(30, 41, 59));
        g_brush_input = CreateSolidBrush(RGB(15, 23, 42));
    } else {
        g_brush_bg = CreateSolidBrush(RGB(226, 232, 240));
        g_brush_card = CreateSolidBrush(RGB(255, 255, 255));
        g_brush_input = CreateSolidBrush(RGB(241, 245, 249));
    }
    update_subtle_btn_styles();
}

static COLORREF get_input_bg_color(void) {
    return g_dark_mode ? RGB(15, 23, 42) : RGB(241, 245, 249);
}

static COLORREF get_card_bg_color(void) {
    return g_dark_mode ? RGB(30, 41, 59) : RGB(255, 255, 255);
}

static COLORREF get_bg_color(void) {
    return g_dark_mode ? RGB(15, 23, 42) : RGB(226, 232, 240);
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
    if (!g_dark_mode) {
        draw_round_card(hdc, x, y + 2, w, h, RGB(203, 213, 225), RGB(203, 213, 225), radius);
    }
    draw_round_card(hdc, x, y, w, h, fill, border, radius);
}

static void draw_input_frame(HDC hdc, int x, int y, int w, int h, int radius, int focused, COLORREF focus_col) {
    COLORREF fill = get_input_bg_color();
    COLORREF norm_bd = g_dark_mode ? RGB(71, 85, 105) : RGB(148, 163, 184);
    COLORREF bd = focused ? focus_col : norm_bd;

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
                    RECT rc;
                    GetClientRect(hwnd, &rc);
                    HBRUSH bg_br = CreateSolidBrush(get_input_bg_color());
                    FillRect(hdc, &rc, bg_br);
                    DeleteObject(bg_br);
                    SetBkMode(hdc, TRANSPARENT);
                    SetTextColor(hdc, RGB(100, 116, 139));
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

            HBRUSH clear_br = CreateSolidBrush(get_card_bg_color());
            FillRect(hdc, &rc, clear_br);
            DeleteObject(clear_br);

            int focused = (GetFocus() == hwnd) || (SendMessageA(hwnd, CB_GETDROPPEDSTATE, 0, 0) != 0);
            int hovered = (hwnd == g_hovered_combo);
            COLORREF focus_col = g_dark_mode ? RGB(129, 140, 248) : RGB(79, 70, 229);
            if (focused) {
                draw_input_frame(hdc, 0, 0, rc.right, rc.bottom, 8, 1, focus_col);
            } else if (hovered) {
                COLORREF hover_bd = RGB(100, 116, 139);
                draw_round_card(hdc, 0, 0, rc.right, rc.bottom, get_input_bg_color(), hover_bd, 8);
            } else {
                draw_input_frame(hdc, 0, 0, rc.right, rc.bottom, 8, 0, focus_col);
            }

            int sel = (int)SendMessageA(hwnd, CB_GETCURSEL, 0, 0);
            char buf[128] = "";
            if (sel >= 0) {
                SendMessageA(hwnd, CB_GETLBTEXT, (WPARAM)sel, (LPARAM)buf);
            }

            RECT trc = {10, 0, rc.right - 28, rc.bottom};
            SetBkMode(hdc, TRANSPARENT);
            SetTextColor(hdc, g_dark_mode ? RGB(248, 250, 252) : RGB(15, 23, 42));
            HGDIOBJ old_f = SelectObject(hdc, g_font_ui);
            DrawTextA(hdc, buf, -1, &trc, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
            SelectObject(hdc, old_f);

            COLORREF sep_col = g_dark_mode ? RGB(51, 65, 85) : RGB(203, 213, 225);
            HPEN sep_pen = CreatePen(PS_SOLID, 1, sep_col);
            HGDIOBJ old_p = SelectObject(hdc, sep_pen);
            MoveToEx(hdc, rc.right - 24, 6, NULL);
            LineTo(hdc, rc.right - 24, rc.bottom - 6);
            SelectObject(hdc, old_p);
            DeleteObject(sep_pen);

            int ax = rc.right - 12;
            int ay = rc.bottom / 2;
            COLORREF arrow_col = focused
                ? focus_col
                : (g_dark_mode ? RGB(203, 213, 225) : RGB(71, 85, 105));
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
    const BtnStyle *st = find_btn_style((int)dis->CtlID);
    COLORREF bg = st ? st->bg_normal : RGB(79, 70, 229);
    COLORREF hover = st ? st->bg_hover : RGB(67, 56, 202);
    COLORREF fg = st ? st->fg_color : RGB(255, 255, 255);

    int is_pressed = (dis->itemState & ODS_SELECTED) != 0;
    int is_focused = (dis->itemState & ODS_FOCUS) != 0;
    int is_hovered = (dis->hwndItem == g_hovered_btn);

    COLORREF active_bg = bg;
    if (is_pressed) {
        int r = (int)GetRValue(bg) - 22;
        int g = (int)GetGValue(bg) - 22;
        int b = (int)GetBValue(bg) - 22;
        active_bg = RGB(r < 0 ? 0 : r, g < 0 ? 0 : g, b < 0 ? 0 : b);
    } else if (is_hovered) {
        active_bg = hover;
    }

    HBRUSH clear_br = CreateSolidBrush(parent_bg);
    FillRect(dis->hDC, &dis->rcItem, clear_br);
    DeleteObject(clear_br);

    RECT rc = dis->rcItem;
    int radius = ((rc.bottom - rc.top) <= 26) ? 8 : 10;
    draw_round_card(dis->hDC, rc.left, rc.top, rc.right - rc.left, rc.bottom - rc.top, active_bg, active_bg, radius);

    SetBkMode(dis->hDC, TRANSPARENT);
    if (is_focused) {
        COLORREF fcol = (GetRValue(active_bg) > 190 && GetGValue(active_bg) > 190) ? RGB(51, 65, 85) : RGB(255, 255, 255);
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
    DrawTextA(dis->hDC, text, -1, &rc, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
}

static void handle_draw_combobox(LPDRAWITEMSTRUCT dis) {
    if (dis->itemID == (UINT)-1) {
        return;
    }
    int is_sel = (dis->itemState & ODS_SELECTED) != 0;
    int is_edit = (dis->itemState & ODS_COMBOBOXEDIT) != 0;

    COLORREF bg;
    COLORREF fg;
    if (is_sel && !is_edit) {
        bg = RGB(79, 70, 229);
        fg = RGB(255, 255, 255);
    } else {
        bg = get_input_bg_color();
        fg = g_dark_mode ? RGB(241, 245, 249) : RGB(15, 23, 42);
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
    if (g_dark_mode) {
        ListView_SetBkColor(hListBooks, RGB(30, 41, 59));
        ListView_SetTextBkColor(hListBooks, RGB(30, 41, 59));
        ListView_SetTextColor(hListBooks, RGB(241, 245, 249));
    } else {
        ListView_SetBkColor(hListBooks, RGB(255, 255, 255));
        ListView_SetTextBkColor(hListBooks, RGB(255, 255, 255));
        ListView_SetTextColor(hListBooks, RGB(15, 23, 42));
    }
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
        RECT rc = {18, 694, 1044, 728};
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
        RECT rc = {330, 352, 730, 384};
        InvalidateRect(g_hwnd_main, &rc, FALSE);
    }
}

static void set_reg_msg(const char *msg, int kind) {
    strncpy(g_reg_msg, msg, sizeof(g_reg_msg) - 1);
    g_reg_msg[sizeof(g_reg_msg) - 1] = '\0';
    g_reg_msg_kind = kind;
    if (g_hwnd_main != NULL && g_current_view == VIEW_REGISTER) {
        RECT rc = {330, 390, 730, 422};
        InvalidateRect(g_hwnd_main, &rc, FALSE);
    }
}

static void refresh_kpi_area(void) {
    if (g_hwnd_main != NULL && g_current_view == VIEW_DASHBOARD) {
        RECT rc = {0, 0, 1060, 155};
        InvalidateRect(g_hwnd_main, &rc, FALSE);
    }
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

static const char *find_member_name(int member_id) {
    for (int i = 0; i < g_member_count; i++) {
        if (g_members[i].id == member_id) {
            return g_members[i].username;
        }
    }
    return "?";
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
    *total = n;
    for (int i = 0; i < n; i++) {
        if (arr[i]->is_on_shelf) {
            (*on_shelf)++;
        } else {
            (*borrowed)++;
            if (arr[i]->days_borrowed > 15) {
                (*overdue)++;
            }
        }
    }
    free(arr);
}

static void format_book_status(const Book *b, char *buf, size_t size) {
    if (b->is_on_shelf) {
        snprintf(buf, size, "Mevcut (Rafta)");
    } else if (b->borrowed_by_id == g_active_member.id) {
        if (b->days_borrowed > 15) {
            snprintf(buf, size, "Sizde (%d gun gecikti - %d TL)",
                     b->days_borrowed - 15, (b->days_borrowed - 15) * 5);
        } else {
            snprintf(buf, size, "Sizde (%d gundur)", b->days_borrowed);
        }
    } else if (g_active_member.is_admin) {
        if (b->days_borrowed > 15) {
            snprintf(buf, size, "Uye ID:%d (Gecikti: %d TL)",
                     b->borrowed_by_id, (b->days_borrowed - 15) * 5);
        } else {
            snprintf(buf, size, "Uye ID:%d (%d gun)",
                     b->borrowed_by_id, b->days_borrowed);
        }
    } else {
        snprintf(buf, size, "Odunc Alinmis");
    }
}

static void populate_listview_from_array(Book **arr, int count) {
    SendMessageA(hListBooks, WM_SETREDRAW, FALSE, 0);
    ListView_DeleteAllItems(hListBooks);
    for (int i = 0; i < count; i++) {
        Book *b = arr[i];
        char id_str[16];
        char year_str[16];
        char status_str[96];

        snprintf(id_str, sizeof(id_str), "%d", b->id);
        snprintf(year_str, sizeof(year_str), "%d", b->year);
        format_book_status(b, status_str, sizeof(status_str));

        LVITEMA item;
        memset(&item, 0, sizeof(item));
        item.mask = LVIF_TEXT | LVIF_PARAM;
        item.iItem = i;
        item.iSubItem = 0;
        item.pszText = id_str;
        item.lParam = (LPARAM)b;

        int row = (int)SendMessageA(hListBooks, LVM_INSERTITEMA, 0, (LPARAM)&item);
        ListView_SetItemText(hListBooks, row, 1, b->title);
        ListView_SetItemText(hListBooks, row, 2, b->author);
        ListView_SetItemText(hListBooks, row, 3, b->category);
        ListView_SetItemText(hListBooks, row, 4, year_str);
        ListView_SetItemText(hListBooks, row, 5, status_str);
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
        quick_sort_by_overdue(arr, 0, count - 1);
        if (asc) {
            reverse_book_array(arr, count);
        }
    } else {
        g_cmp_col = col;
        qsort(arr, (size_t)count, sizeof(Book *), compare_book_ptr);
        if (!asc) {
            reverse_book_array(arr, count);
        }
    }
}

static void sort_displayed_books_by_col(int col) {
    if (g_sort_col == col) {
        g_sort_asc = !g_sort_asc;
    } else {
        g_sort_col = col;
        g_sort_asc = (col == 5) ? 0 : 1;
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
                if (SendMessageA(hListBooks, LVM_GETITEMA, 0, (LPARAM)&item) && item.lParam != 0) {
                    arr[valid++] = (Book *)item.lParam;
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
    } else if (col == 5) {
        SendMessageA(hComboSort, CB_SETCURSEL, 2, 0);
    } else if (col == 4) {
        SendMessageA(hComboSort, CB_SETCURSEL, 3, 0);
    }

    if (g_hwnd_list_hdr != NULL) {
        InvalidateRect(g_hwnd_list_hdr, NULL, TRUE);
    }

    const char *names[6] = {"ID", "Kitap Adi", "Yazar", "Kategori", "Yayin Yili", "Durum/Gecikme"};
    char msg[160];
    snprintf(msg, sizeof(msg), "Tablo '%s' sutununa gore %s siralandi.",
             names[col], g_sort_asc ? "artan" : "azalan");
    set_status_ex(msg, STATUS_INFO);
}

static void refresh_book_list(void) {
    int n = avl_count(g_avl_root);
    if (n == 0) {
        ListView_DeleteAllItems(hListBooks);
        refresh_kpi_area();
        return;
    }
    Book **arr = (Book **)malloc(sizeof(Book *) * (size_t)n);
    if (arr == NULL) {
        return;
    }
    int idx = 0;
    avl_to_array(g_avl_root, arr, &idx);

    sort_book_array_by_col(arr, n, g_sort_col, g_sort_asc);
    populate_listview_from_array(arr, n);
    free(arr);
    if (g_hwnd_list_hdr != NULL) {
        InvalidateRect(g_hwnd_list_hdr, NULL, TRUE);
    }
    refresh_kpi_area();
}

static void handle_trie_live_search(void) {
    char prefix[MAX_TITLE];
    GetWindowTextA(hEditTrie, prefix, sizeof(prefix));
    if (prefix[0] == '\0') {
        refresh_book_list();
        set_status("Tum kitaplar listelendi.");
        return;
    }

    int max_n = avl_count(g_avl_root);
    if (max_n <= 0) {
        ListView_DeleteAllItems(hListBooks);
        return;
    }

    int *ids = (int *)malloc(sizeof(int) * (size_t)max_n);
    Book **matches = (Book **)malloc(sizeof(Book *) * (size_t)max_n);
    if (ids == NULL || matches == NULL) {
        free(ids);
        free(matches);
        return;
    }

    int found_ids = trie_collect_prefix_ids(g_trie_root, prefix, ids, max_n);
    int found = 0;
    for (int i = 0; i < found_ids; i++) {
        Book *b = avl_search(g_avl_root, ids[i]);
        if (b != NULL) {
            matches[found++] = b;
        }
    }

    sort_book_array_by_col(matches, found, g_sort_col, g_sort_asc);
    populate_listview_from_array(matches, found);
    free(ids);
    free(matches);

    char msg[256];
    if (found == 0) {
        snprintf(msg, sizeof(msg), "Trie Arama: '%s' oneki ile baslayan kitap bulunamadi.", prefix);
        set_status_ex(msg, STATUS_WARN);
    } else {
        snprintf(msg, sizeof(msg), "Trie Otomatik Tamamlama: '%s' icin %d eslesme bulundu.", prefix, found);
        set_status_ex(msg, STATUS_OK);
    }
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
        return (Book *)item.lParam;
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
    int show_admin = (view == VIEW_DASHBOARD && g_active_member.is_admin) ? SW_SHOW : SW_HIDE;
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
            if (top == g_hwnd_graph || is_popup_window(top)) {
                PostMessageA(top, WM_CLOSE, 0, 0);
                return 1;
            }
        }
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
        case WM_ERASEBKGND:
            return 1;
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hwnd, &ps);
            RECT rc;
            GetClientRect(hwnd, &rc);
            FillRect(hdc, &rc, g_brush_bg);
            COLORREF card_bg = get_card_bg_color();
            COLORREF card_bd = g_dark_mode ? RGB(51, 65, 85) : RGB(188, 200, 215);
            draw_elevated_card(hdc, 14, 14, rc.right - 28, rc.bottom - 28, card_bg, card_bd, 12);
            EndPaint(hwnd, &ps);
            return 0;
        }
        case WM_CTLCOLORSTATIC: {
            HDC hdc = (HDC)wParam;
            SetTextColor(hdc, g_dark_mode ? RGB(226, 232, 240) : RGB(15, 23, 42));
            SetBkColor(hdc, get_card_bg_color());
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
    HWND hDlg = CreateWindowExA(
        WS_EX_DLGMODALFRAME, "KutuphanePopupClass", title,
        WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_CLIPCHILDREN | WS_VISIBLE,
        CW_USEDEFAULT, CW_USEDEFAULT, 780, 510,
        g_hwnd_main, NULL, GetModuleHandleA(NULL), NULL);

    HWND hEdit = CreateWindowExA(
        0, "EDIT", content,
        WS_CHILD | WS_VISIBLE | WS_VSCROLL | WS_HSCROLL | ES_MULTILINE | ES_READONLY | ES_AUTOVSCROLL,
        24, 24, 716, 422, hDlg, NULL, GetModuleHandleA(NULL), NULL);
    SendMessageA(hEdit, WM_SETFONT, (WPARAM)g_font_mono, TRUE);
    SetWindowLongPtrA(hDlg, GWLP_USERDATA, (LONG_PTR)hEdit);
    register_popup(hDlg);
    apply_dark_titlebar(hDlg);
    apply_scrollbar_theme(hEdit);
    refresh_window_tree(hDlg);
}

static void build_and_show_benchmarks(void) {
    char report[4096];
    int offset = 0;

    offset += snprintf(report + offset, sizeof(report) - (size_t)offset,
        "ZAMAN VE UZAY KARMASIKLIGI ANALIZI\r\n"
        "========================================================================\r\n"
        "Veri Yapisi / Alg.    | Operasyon          | Zaman (Ort.)   | Uzay\r\n"
        "------------------------------------------------------------------------\r\n"
        "AVL Tree              | Insert/Search/Del  | O(log n)       | O(n)\r\n"
        "Trie (Prefix Tree)    | Insert/PrefixSrch  | O(L)           | O(N*L*256)\r\n"
        "Undo Stack (Linked)   | Push / Pop         | O(1) / O(1)    | O(k)\r\n"
        "FIFO Queue (Linked)   | Enqueue / Dequeue  | O(1) / O(1)    | O(m)\r\n"
        "Graph (Adj. List)     | BFS Shortest Path  | O(V + E)       | O(V + E)\r\n"
        "Graph (Adj. List)     | Dijkstra Path      | O(V^2)         | O(V + E)\r\n"
        "QuickSort             | Sort Array         | O(n log n)     | O(log n)\r\n"
        "MergeSort             | Sort Array         | O(n log n)     | O(n)\r\n"
        "Binary Search         | Search Sorted Arr  | O(log n)       | O(1)\r\n"
        "========================================================================\r\n\r\n"
        "CANLI PERFORMANS OLCUMLERI (milisaniye)\r\n"
        "========================================================================\r\n"
        "N     | AVL_Ins | AVL_Srch| Trie_Ins| QSort   | MergeSrt| BinSrch | BFS+Dijk\r\n"
        "------------------------------------------------------------------------\r\n");

    int sizes[3] = {100, 500, 1000};
    for (int s = 0; s < 3; s++) {
        int n = sizes[s];
        AVLNode *avl = NULL;
        TrieNode *trie = trie_create_node();
        BookGraph *graph = graph_create(n);
        Book *raw = (Book *)malloc(sizeof(Book) * (size_t)n);
        if (raw == NULL || trie == NULL || graph == NULL) {
            free(raw);
            if (graph != NULL) {
                graph_free(graph);
            }
            if (trie != NULL) {
                trie_free(trie);
            }
            continue;
        }

        for (int i = 0; i < n; i++) {
            raw[i].id = i + 1;
            snprintf(raw[i].title, MAX_TITLE, "BookTitle_%d", (i * 7) % n);
            snprintf(raw[i].author, MAX_AUTHOR, "Author_%d", i % 50);
            snprintf(raw[i].category, MAX_CATEGORY, "Cat_%d", i % 5);
            raw[i].year = 1950 + (i % 75);
            raw[i].is_on_shelf = 1;
            raw[i].borrowed_by_id = -1;
            raw[i].days_borrowed = i % 30;
        }

        clock_t t0 = clock();
        for (int i = 0; i < n; i++) {
            int ins = 0;
            avl = avl_insert(avl, raw[i], &ins);
        }
        double avl_ins = ((double)(clock() - t0) / CLOCKS_PER_SEC) * 1000.0;

        t0 = clock();
        for (int i = 0; i < n; i++) {
            avl_search(avl, (i % n) + 1);
        }
        double avl_srch = ((double)(clock() - t0) / CLOCKS_PER_SEC) * 1000.0;

        t0 = clock();
        for (int i = 0; i < n; i++) {
            trie_insert(trie, raw[i].title, raw[i].id);
        }
        double trie_ins = ((double)(clock() - t0) / CLOCKS_PER_SEC) * 1000.0;

        int count = avl_count(avl);
        Book **a1 = (Book **)malloc(sizeof(Book *) * (size_t)count);
        Book **a2 = (Book **)malloc(sizeof(Book *) * (size_t)count);
        if (a1 == NULL || a2 == NULL) {
            free(a1);
            free(a2);
            free(raw);
            graph_free(graph);
            trie_free(trie);
            avl_free(avl);
            continue;
        }
        int idx = 0;
        avl_to_array(avl, a1, &idx);
        memcpy(a2, a1, sizeof(Book *) * (size_t)count);

        t0 = clock();
        quick_sort_by_overdue(a1, 0, count - 1);
        double qs_ms = ((double)(clock() - t0) / CLOCKS_PER_SEC) * 1000.0;

        t0 = clock();
        merge_sort_by_year(a2, 0, count - 1);
        double ms_ms = ((double)(clock() - t0) / CLOCKS_PER_SEC) * 1000.0;

        t0 = clock();
        for (int i = 0; i < 1000; i++) {
            binary_search_by_year(a2, count, 1950 + (i % 75));
        }
        double bs_ms = ((double)(clock() - t0) / CLOCKS_PER_SEC) * 1000.0;

        for (int i = 1; i < n; i++) {
            graph_add_edge(graph, i, i + 1, (i % 5) + 1);
        }
        int *path = (int *)malloc(sizeof(int) * (size_t)n);
        if (path != NULL) {
            int plen = 0;
            t0 = clock();
            graph_bfs_shortest_path(graph, 1, n, path, &plen);
            graph_dijkstra_shortest_path(graph, 1, n, path, &plen);
            double gr_ms = ((double)(clock() - t0) / CLOCKS_PER_SEC) * 1000.0;

            if (offset >= 0 && (size_t)offset < sizeof(report)) {
                int written = snprintf(report + offset, sizeof(report) - (size_t)offset,
                    "%-5d | %-7.3f | %-7.3f | %-7.3f | %-7.3f | %-7.3f | %-7.3f | %-7.3f\r\n",
                    n, avl_ins, avl_srch, trie_ins, qs_ms, ms_ms, bs_ms, gr_ms);
                if (written > 0) {
                    offset += written;
                }
            }
            free(path);
        }

        free(a1);
        free(a2);
        free(raw);
        graph_free(graph);
        trie_free(trie);
        avl_free(avl);
    }

    show_text_dialog("Performans Benchmark ve Big-O Analizi", report);
}static void compute_dijkstra_recommendations_text(int start_book_id, char *out, size_t out_size) {
    int start = graph_find_vertex(g_graph, start_book_id);
    if (start == -1) {
        snprintf(out, out_size, "ID:%d icin graf uzerinde iliski kaydi bulunamadi.", start_book_id);
        return;
    }
    int n = g_graph->num_vertices;
    int *dist = (int *)malloc(sizeof(int) * (size_t)n);
    int *visited = (int *)calloc((size_t)n, sizeof(int));
    if (dist == NULL || visited == NULL) {
        free(dist);
        free(visited);
        return;
    }
    for (int i = 0; i < n; i++) {
        dist[i] = INT_MAX;
    }
    dist[start] = 0;

    for (int count = 0; count < n; count++) {
        int u = -1;
        int min_dist = INT_MAX;
        for (int i = 0; i < n; i++) {
            if (!visited[i] && dist[i] < min_dist) {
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
            if (!visited[v] && dist[u] != INT_MAX && dist[u] + adj->weight < dist[v]) {
                dist[v] = dist[u] + adj->weight;
            }
            adj = adj->next;
        }
    }

    Book *ref = avl_search(g_avl_root, start_book_id);
    int off = snprintf(out, out_size,
        "Referans Kitap: [ID:%d] %s\r\n"
        "Dijkstra En Yakin Oneriler (Dusuk maliyet = Guclu benzerlik):\r\n"
        "----------------------------------------------------------\r\n",
        start_book_id, ref ? ref->title : "Bilinmiyor");

    int shown = 0;
    for (int cost = 1; cost <= 20 && shown < 6; cost++) {
        for (int i = 0; i < n && shown < 6; i++) {
            if (i != start && dist[i] == cost) {
                Book *b = avl_search(g_avl_root, g_graph->book_ids[i]);
                if (b != NULL && off >= 0 && (size_t)off < out_size) {
                    int w = snprintf(out + off, out_size - (size_t)off,
                        " [Maliyet: %d] ID:%d | %s (%s)\r\n",
                        dist[i], b->id, b->title, b->category);
                    if (w > 0) {
                        off += w;
                    }
                    shown++;
                }
            }
        }
    }
    if (shown == 0 && off >= 0 && (size_t)off < out_size) {
        snprintf(out + off, out_size - (size_t)off, " Baglantili baska kitap bulunamadi.\r\n");
    }

    free(dist);
    free(visited);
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

static int is_node_on_vis_path(int book_id) {
    for (int i = 0; i < g_vis_path_len; i++) {
        if (g_vis_path[i] == book_id) {
            return 1;
        }
    }
    return 0;
}

static void paint_graph_canvas(HDC hdc) {
    int panel_x = 465;
    int panel_y = 18;
    int panel_w = 465;
    int panel_h = 472;

    COLORREF card_bg = get_card_bg_color();
    COLORREF card_bd = g_dark_mode ? RGB(51, 65, 85) : RGB(188, 200, 215);
    COLORREF txt_main = g_dark_mode ? RGB(241, 245, 249) : RGB(15, 23, 42);
    COLORREF txt_sub = g_dark_mode ? RGB(148, 163, 184) : RGB(100, 116, 139);

    draw_elevated_card(hdc, panel_x, panel_y, panel_w, panel_h, card_bg, card_bd, 14);

    SetBkMode(hdc, TRANSPARENT);
    HGDIOBJ old_font = SelectObject(hdc, g_font_bold);
    SetTextColor(hdc, txt_main);
    RECT hdr_rc = {panel_x + 16, panel_y + 12, panel_x + panel_w - 16, panel_y + 34};
    DrawTextA(hdc, "CANLI KITAP ILISKI GRAFI (Adjacency List)", -1, &hdr_rc, DT_LEFT | DT_SINGLELINE);

    SelectObject(hdc, g_font_small);
    SetTextColor(hdc, txt_sub);
    RECT sub_rc = {panel_x + 16, panel_y + 34, panel_x + panel_w - 16, panel_y + 52};
    DrawTextA(hdc, "Yesil Cizgi: Secili En Kisa Yol  |  Daire Icindekiler: Kitap ID", -1, &sub_rc, DT_LEFT | DT_SINGLELINE);

    if (g_graph == NULL || g_graph->num_vertices == 0) {
        SelectObject(hdc, old_font);
        return;
    }

    int count = g_graph->num_vertices;
    if (count > 20) {
        count = 20;
    }

    int cx = panel_x + panel_w / 2;
    int cy = panel_y + 265;
    int radius = 165;

    POINT pts[20];
    for (int i = 0; i < count; i++) {
        double angle = -PI_VAL / 2.0 + (2.0 * PI_VAL * (double)i) / (double)count;
        pts[i].x = cx + (int)(cos(angle) * (double)radius);
        pts[i].y = cy + (int)(sin(angle) * (double)radius);
    }

    for (int i = 0; i < count; i++) {
        int id1 = g_graph->book_ids[i];
        AdjNode *adj = g_graph->head[i];
        while (adj != NULL) {
            int j = adj->dest_index;
            if (j < count && i < j) {
                int id2 = g_graph->book_ids[j];
                int active = is_edge_on_vis_path(id1, id2);

                HPEN edge_pen = CreatePen(
                    PS_SOLID,
                    active ? 3 : 1,
                    active ? RGB(16, 185, 129) : (g_dark_mode ? RGB(71, 85, 105) : RGB(148, 163, 184))
                );
                HGDIOBJ old_p = SelectObject(hdc, edge_pen);
                MoveToEx(hdc, pts[i].x, pts[i].y, NULL);
                LineTo(hdc, pts[j].x, pts[j].y);
                SelectObject(hdc, old_p);
                DeleteObject(edge_pen);

                int mx = (pts[i].x + pts[j].x) / 2;
                int my = (pts[i].y + pts[j].y) / 2;
                draw_round_card(hdc, mx - 10, my - 9, 20, 18,
                                active ? RGB(16, 185, 129) : (g_dark_mode ? RGB(51, 65, 85) : RGB(226, 232, 240)),
                                active ? RGB(16, 185, 129) : card_bd, 6);
                char wbuf[8];
                snprintf(wbuf, sizeof(wbuf), "%d", adj->weight);
                SetTextColor(hdc, active ? RGB(255, 255, 255) : txt_main);
                RECT wrc = {mx - 10, my - 9, mx + 10, my + 9};
                DrawTextA(hdc, wbuf, -1, &wrc, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
            }
            adj = adj->next;
        }
    }

    SelectObject(hdc, g_font_bold);
    for (int i = 0; i < count; i++) {
        int bid = g_graph->book_ids[i];
        int on_path = is_node_on_vis_path(bid);
        int is_focus = (bid == g_vis_focus_id);

        COLORREF node_fill = g_dark_mode ? RGB(51, 65, 85) : RGB(238, 242, 255);
        COLORREF node_border = RGB(99, 102, 241);
        COLORREF node_txt = g_dark_mode ? RGB(255, 255, 255) : RGB(49, 46, 129);

        if (is_focus) {
            node_fill = RGB(79, 70, 229);
            node_border = RGB(129, 140, 248);
            node_txt = RGB(255, 255, 255);
        } else if (on_path) {
            node_fill = RGB(16, 185, 129);
            node_border = RGB(5, 150, 105);
            node_txt = RGB(255, 255, 255);
        }

        HBRUSH nbr = CreateSolidBrush(node_fill);
        HPEN npen = CreatePen(PS_SOLID, 2, node_border);
        HGDIOBJ ob = SelectObject(hdc, nbr);
        HGDIOBJ op = SelectObject(hdc, npen);
        Ellipse(hdc, pts[i].x - 18, pts[i].y - 18, pts[i].x + 18, pts[i].y + 18);
        SelectObject(hdc, ob);
        SelectObject(hdc, op);
        DeleteObject(nbr);
        DeleteObject(npen);

        char idbuf[12];
        snprintf(idbuf, sizeof(idbuf), "%d", bid);
        SetTextColor(hdc, node_txt);
        RECT nrc = {pts[i].x - 18, pts[i].y - 18, pts[i].x + 18, pts[i].y + 18};
        DrawTextA(hdc, idbuf, -1, &nrc, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    }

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
            COLORREF card_bg = get_card_bg_color();
            COLORREF card_bd = g_dark_mode ? RGB(51, 65, 85) : RGB(188, 200, 215);
            COLORREF focus_col = g_dark_mode ? RGB(129, 140, 248) : RGB(79, 70, 229);
            HWND focused = GetFocus();

            draw_elevated_card(hdc, 18, 18, 430, 472, card_bg, card_bd, 14);
            draw_input_frame(hdc, 162, 34, 65, 30, 8, focused == hGraphRefId, focus_col);
            draw_input_frame(hdc, 106, 75, 54, 30, 8, focused == hGraphSrcId, focus_col);
            draw_input_frame(hdc, 218, 75, 54, 30, 8, focused == hGraphDstId, focus_col);
            draw_input_frame(hdc, 32, 118, 400, 356, 10, 0, focus_col);
            paint_graph_canvas(hdc);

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
            SetTextColor(hdc, g_dark_mode ? RGB(241, 245, 249) : RGB(15, 23, 42));
            if (hCtrl == hGraphOutput) {
                SetBkColor(hdc, get_input_bg_color());
                return (LRESULT)g_brush_input;
            }
            SetBkColor(hdc, get_card_bg_color());
            return (LRESULT)g_brush_card;
        }
        case WM_CTLCOLOREDIT: {
            HDC hdc = (HDC)wParam;
            SetTextColor(hdc, g_dark_mode ? RGB(248, 250, 252) : RGB(15, 23, 42));
            SetBkColor(hdc, get_input_bg_color());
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
                int hops = graph_bfs_shortest_path(g_graph, id1, id2, path, &len);
                if (hops == -1) {
                    g_vis_path_len = 0;
                    snprintf(out, sizeof(out), "ID:%d ile ID:%d arasinda graf baglantisi bulunamadi.", id1, id2);
                } else {
                    int off = snprintf(out, sizeof(out),
                        "1) BFS En Az Adimli Zincir (%d adim):\r\n   ", hops);
                    for (int i = 0; i < len; i++) {
                        Book *bk = avl_search(g_avl_root, path[i]);
                        if (off >= 0 && (size_t)off < sizeof(out)) {
                            int w = snprintf(out + off, sizeof(out) - (size_t)off,
                                "[%d: %s]%s", path[i], bk ? bk->title : "?", (i + 1 < len) ? " -> " : "\r\n\r\n");
                            if (w > 0) {
                                off += w;
                            }
                        }
                    }
                    int cost = graph_dijkstra_shortest_path(g_graph, id1, id2, path, &len);
                    if (off >= 0 && (size_t)off < sizeof(out)) {
                        int w = snprintf(out + off, sizeof(out) - (size_t)off,
                            "2) Dijkstra En Guclu Oneri Yolu (Maliyet: %d):\r\n   ", cost);
                        if (w > 0) {
                            off += w;
                        }
                    }
                    for (int i = 0; i < len; i++) {
                        Book *bk = avl_search(g_avl_root, path[i]);
                        if (off >= 0 && (size_t)off < sizeof(out)) {
                            int w = snprintf(out + off, sizeof(out) - (size_t)off,
                                "[%d: %s]%s", path[i], bk ? bk->title : "?", (i + 1 < len) ? " -> " : "\r\n");
                            if (w > 0) {
                                off += w;
                            }
                        }
                    }
                    g_vis_path_len = len < 64 ? len : 64;
                    for (int i = 0; i < g_vis_path_len; i++) {
                        g_vis_path[i] = path[i];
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
            DestroyWindow(hwnd);
            return 0;
    }
    return DefWindowProcA(hwnd, msg, wParam, lParam);
}

static void open_graph_window(void) {
    if (g_hwnd_graph != NULL) {
        SetForegroundWindow(g_hwnd_graph);
        return;
    }
    HINSTANCE hInst = GetModuleHandleA(NULL);
    g_hwnd_graph = CreateWindowExA(
        WS_EX_DLGMODALFRAME, "KutuphaneGraphClass",
        "Kitap Oneri ve Iliski Grafi (BFS & Dijkstra Analiz Penceresi)",
        WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_CLIPCHILDREN | WS_VISIBLE,
        CW_USEDEFAULT, CW_USEDEFAULT, 965, 545,
        g_hwnd_main, NULL, hInst, NULL);

    Book *sel = get_selected_book();
    char def_id[16] = "1";
    if (sel != NULL) {
        snprintf(def_id, sizeof(def_id), "%d", sel->id);
    }
    g_vis_focus_id = atoi(def_id);
    g_vis_path_len = 0;

    HWND c1 = CreateWindowExA(0, "STATIC", "Referans Kitap ID:", WS_CHILD | WS_VISIBLE, 34, 40, 125, 20, g_hwnd_graph, NULL, hInst, NULL);
    hGraphRefId = CreateWindowExA(0, "EDIT", def_id, WS_CHILD | WS_VISIBLE | ES_NUMBER, 170, 40, 49, 19, g_hwnd_graph, (HMENU)IDC_GRAPH_REF_ID, hInst, NULL);
    HWND b1 = CreateWindowExA(0, "BUTTON", "Dijkstra Onerileri", WS_CHILD | WS_VISIBLE | BS_OWNERDRAW, 238, 34, 192, 30, g_hwnd_graph, (HMENU)IDC_BTN_GRAPH_REC, hInst, NULL);

    HWND c2 = CreateWindowExA(0, "STATIC", "Baslangic:", WS_CHILD | WS_VISIBLE, 34, 81, 70, 20, g_hwnd_graph, NULL, hInst, NULL);
    hGraphSrcId = CreateWindowExA(0, "EDIT", def_id, WS_CHILD | WS_VISIBLE | ES_NUMBER, 114, 81, 38, 19, g_hwnd_graph, (HMENU)IDC_GRAPH_SRC_ID, hInst, NULL);
    HWND c3 = CreateWindowExA(0, "STATIC", "Hedef:", WS_CHILD | WS_VISIBLE, 170, 81, 46, 20, g_hwnd_graph, NULL, hInst, NULL);
    hGraphDstId = CreateWindowExA(0, "EDIT", "9", WS_CHILD | WS_VISIBLE | ES_NUMBER, 226, 81, 38, 19, g_hwnd_graph, (HMENU)IDC_GRAPH_DST_ID, hInst, NULL);
    HWND b2 = CreateWindowExA(0, "BUTTON", "BFS / Dijkstra Yol", WS_CHILD | WS_VISIBLE | BS_OWNERDRAW, 282, 75, 148, 30, g_hwnd_graph, (HMENU)IDC_BTN_GRAPH_PATH, hInst, NULL);

    char init_out[2048];
    compute_dijkstra_recommendations_text(atoi(def_id), init_out, sizeof(init_out));
    hGraphOutput = CreateWindowExA(
        0, "EDIT", init_out,
        WS_CHILD | WS_VISIBLE | WS_VSCROLL | ES_MULTILINE | ES_READONLY | ES_AUTOVSCROLL,
        38, 124, 388, 344, g_hwnd_graph, (HMENU)IDC_GRAPH_OUTPUT, hInst, NULL);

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
    register_btn_style(IDC_BTN_LOGIN, RGB(79, 70, 229), RGB(67, 56, 202), RGB(255, 255, 255));
    register_btn_style(IDC_BTN_REGISTER, RGB(16, 185, 129), RGB(5, 150, 105), RGB(255, 255, 255));
    register_btn_style(IDC_BTN_LOGIN_THEME, RGB(71, 85, 105), RGB(51, 65, 85), RGB(255, 255, 255));

    register_btn_style(IDC_BTN_REG_SUBMIT, RGB(16, 185, 129), RGB(5, 150, 105), RGB(255, 255, 255));
    register_btn_style(IDC_BTN_REG_BACK, RGB(100, 116, 139), RGB(71, 85, 105), RGB(255, 255, 255));

    register_btn_style(IDC_BTN_BENCHMARK, RGB(14, 165, 233), RGB(2, 132, 199), RGB(255, 255, 255));
    register_btn_style(IDC_BTN_THEME, RGB(71, 85, 105), RGB(51, 65, 85), RGB(255, 255, 255));
    register_btn_style(IDC_BTN_LOGOUT, RGB(225, 29, 72), RGB(190, 18, 60), RGB(255, 255, 255));

    register_btn_style(IDC_BTN_AVL_SEARCH, RGB(79, 70, 229), RGB(67, 56, 202), RGB(255, 255, 255));
    register_btn_style(IDC_BTN_YEAR_SEARCH, RGB(79, 70, 229), RGB(67, 56, 202), RGB(255, 255, 255));

    register_btn_style(IDC_BTN_BORROW, RGB(16, 185, 129), RGB(5, 150, 105), RGB(255, 255, 255));
    register_btn_style(IDC_BTN_RETURN, RGB(217, 119, 6), RGB(180, 83, 9), RGB(255, 255, 255));
    register_btn_style(IDC_BTN_QUEUE_VIEW, RGB(2, 132, 199), RGB(3, 105, 161), RGB(255, 255, 255));
    register_btn_style(IDC_BTN_GRAPH_VIEW, RGB(79, 70, 229), RGB(67, 56, 202), RGB(255, 255, 255));

    register_btn_style(IDC_BTN_ADD_BOOK, RGB(16, 185, 129), RGB(5, 150, 105), RGB(255, 255, 255));
    register_btn_style(IDC_BTN_DEL_BOOK, RGB(225, 29, 72), RGB(190, 18, 60), RGB(255, 255, 255));
    register_btn_style(IDC_BTN_UNDO_DEL, RGB(217, 119, 6), RGB(180, 83, 9), RGB(255, 255, 255));
    register_btn_style(IDC_BTN_OVERDUE, RGB(99, 102, 241), RGB(79, 70, 229), RGB(255, 255, 255));

    register_btn_style(IDC_BTN_GRAPH_REC, RGB(79, 70, 229), RGB(67, 56, 202), RGB(255, 255, 255));
    register_btn_style(IDC_BTN_GRAPH_PATH, RGB(16, 185, 129), RGB(5, 150, 105), RGB(255, 255, 255));
    update_subtle_btn_styles();
}

static void init_ui_controls(HWND hwnd, HINSTANCE hInst) {
    setup_button_styles();

    hBtnLoginTheme = CreateWindowExA(0, "BUTTON", "Tema: Acik", WS_CHILD | WS_TABSTOP | BS_OWNERDRAW, 920, 20, 115, 32, hwnd, (HMENU)IDC_BTN_LOGIN_THEME, hInst, NULL);
    SendMessageA(hBtnLoginTheme, WM_SETFONT, (WPARAM)g_font_bold, TRUE);

    hLoginTitle = CreateWindowExA(0, "STATIC", "KUTUPHANE ARAMA MOTORU", WS_CHILD | SS_CENTER, 310, 142, 440, 36, hwnd, NULL, hInst, NULL);
    add_login_ctrl(hLoginTitle, g_font_title);

    hLoginSub = CreateWindowExA(0, "STATIC", "AVL Tree  |  Trie  |  Graph (BFS & Dijkstra)  |  QuickSort & MergeSort", WS_CHILD | SS_CENTER, 310, 180, 440, 20, hwnd, NULL, hInst, NULL);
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

    hBtnLoginShowPass = CreateWindowExA(0, "BUTTON", "Goster", WS_CHILD | BS_OWNERDRAW, 656, 318, 58, 24, hwnd, (HMENU)IDC_BTN_LOGIN_SHOW_PASS, hInst, NULL);
    add_login_ctrl(hBtnLoginShowPass, g_font_small);

    hBtnLogin = CreateWindowExA(0, "BUTTON", "Oturum Ac", WS_CHILD | WS_TABSTOP | BS_OWNERDRAW, 340, 386, 184, 38, hwnd, (HMENU)IDC_BTN_LOGIN, hInst, NULL);
    add_login_ctrl(hBtnLogin, g_font_bold);

    hBtnReg = CreateWindowExA(0, "BUTTON", "Yeni Kayit Ol", WS_CHILD | WS_TABSTOP | BS_OWNERDRAW, 536, 386, 184, 38, hwnd, (HMENU)IDC_BTN_REGISTER, hInst, NULL);
    add_login_ctrl(hBtnReg, g_font_bold);

    hLoginHint = CreateWindowExA(0, "STATIC", "Yonetici: admin / admin    |    Standart Uye: akin / 1234", WS_CHILD | SS_CENTER, 310, 446, 440, 20, hwnd, NULL, hInst, NULL);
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

    hBtnRegShowPass = CreateWindowExA(0, "BUTTON", "Goster", WS_CHILD | BS_OWNERDRAW, 656, 286, 58, 24, hwnd, (HMENU)IDC_BTN_REG_SHOW_PASS, hInst, NULL);
    add_reg_ctrl(hBtnRegShowPass, g_font_small);

    hLblRegPass2 = CreateWindowExA(0, "STATIC", "Sifre (Tekrar)", WS_CHILD, 340, 328, 240, 18, hwnd, NULL, hInst, NULL);
    add_reg_ctrl(hLblRegPass2, g_font_bold);
    hEditRegPass2 = create_input_box(hwnd, hInst, IDC_REG_PASS2, WS_TABSTOP | ES_PASSWORD | ES_AUTOHSCROLL, 340, 350, 380, 36, 0, 10, VIEW_REGISTER, 0, "Sifreyi tekrar girin");
    add_reg_ctrl(hEditRegPass2, g_font_ui);

    hBtnRegSubmit = CreateWindowExA(0, "BUTTON", "Kaydi Tamamla", WS_CHILD | WS_TABSTOP | BS_OWNERDRAW, 340, 424, 184, 38, hwnd, (HMENU)IDC_BTN_REG_SUBMIT, hInst, NULL);
    add_reg_ctrl(hBtnRegSubmit, g_font_bold);

    hBtnRegBack = CreateWindowExA(0, "BUTTON", "Girise Don", WS_CHILD | WS_TABSTOP | BS_OWNERDRAW, 536, 424, 184, 38, hwnd, (HMENU)IDC_BTN_REG_BACK, hInst, NULL);
    add_reg_ctrl(hBtnRegBack, g_font_bold);

    hRegHint = CreateWindowExA(0, "STATIC", "Tab: Alan degistir    |    Enter: Kaydi tamamla", WS_CHILD | SS_CENTER, 310, 486, 440, 20, hwnd, NULL, hInst, NULL);
    add_reg_ctrl(hRegHint, g_font_small);

    hBtnBench = CreateWindowExA(0, "BUTTON", "Big-O & Benchmark", WS_CHILD | BS_OWNERDRAW, 645, 14, 160, 30, hwnd, (HMENU)IDC_BTN_BENCHMARK, hInst, NULL);
    add_dash_ctrl(hBtnBench, g_font_bold);

    hBtnTheme = CreateWindowExA(0, "BUTTON", "Tema: Acik", WS_CHILD | BS_OWNERDRAW, 815, 14, 110, 30, hwnd, (HMENU)IDC_BTN_THEME, hInst, NULL);
    add_dash_ctrl(hBtnTheme, g_font_bold);

    hBtnLogout = CreateWindowExA(0, "BUTTON", "Cikis Yap", WS_CHILD | BS_OWNERDRAW, 935, 14, 105, 30, hwnd, (HMENU)IDC_BTN_LOGOUT, hInst, NULL);
    add_dash_ctrl(hBtnLogout, g_font_bold);

    hLblTrie = CreateWindowExA(0, "STATIC", "Baslik Ara (Trie):", WS_CHILD, 34, 173, 112, 20, hwnd, NULL, hInst, NULL);
    add_dash_ctrl(hLblTrie, g_font_bold);
    hEditTrie = create_input_box(hwnd, hInst, IDC_EDIT_TRIE, ES_AUTOHSCROLL, 148, 167, 198, 30, 0, 8, VIEW_DASHBOARD, 0, "Kitap adi yazin...");
    add_dash_ctrl(hEditTrie, g_font_ui);

    hLblAvl = CreateWindowExA(0, "STATIC", "ID (AVL):", WS_CHILD, 360, 173, 60, 20, hwnd, NULL, hInst, NULL);
    add_dash_ctrl(hLblAvl, g_font_bold);
    hEditAvl = create_input_box(hwnd, hInst, IDC_EDIT_AVL_ID, ES_NUMBER, 422, 167, 56, 30, 0, 8, VIEW_DASHBOARD, 0, "ID");
    add_dash_ctrl(hEditAvl, g_font_ui);
    hBtnAvl = CreateWindowExA(0, "BUTTON", "Bul", WS_CHILD | BS_OWNERDRAW, 484, 167, 46, 30, hwnd, (HMENU)IDC_BTN_AVL_SEARCH, hInst, NULL);
    add_dash_ctrl(hBtnAvl, g_font_bold);

    hLblYear = CreateWindowExA(0, "STATIC", "Yil (BinSrch):", WS_CHILD, 544, 173, 86, 20, hwnd, NULL, hInst, NULL);
    add_dash_ctrl(hLblYear, g_font_bold);
    hEditYear = create_input_box(hwnd, hInst, IDC_EDIT_YEAR, ES_NUMBER, 632, 167, 60, 30, 0, 8, VIEW_DASHBOARD, 0, "Yil");
    add_dash_ctrl(hEditYear, g_font_ui);
    hBtnYear = CreateWindowExA(0, "BUTTON", "Bul", WS_CHILD | BS_OWNERDRAW, 698, 167, 46, 30, hwnd, (HMENU)IDC_BTN_YEAR_SEARCH, hInst, NULL);
    add_dash_ctrl(hBtnYear, g_font_bold);

    hLblSort = CreateWindowExA(0, "STATIC", "Sirala:", WS_CHILD, 758, 173, 46, 20, hwnd, NULL, hInst, NULL);
    add_dash_ctrl(hLblSort, g_font_bold);
    hComboSort = CreateWindowExA(0, "COMBOBOX", "", WS_CHILD | CBS_DROPDOWNLIST | CBS_OWNERDRAWFIXED | CBS_HASSTRINGS | WS_VSCROLL, 806, 167, 152, 160, hwnd, (HMENU)IDC_COMBO_SORT, hInst, NULL);
    add_dash_ctrl(hComboSort, g_font_ui);
    SendMessageA(hComboSort, CB_ADDSTRING, 0, (LPARAM)"ID (AVL In-Order)");
    SendMessageA(hComboSort, CB_ADDSTRING, 0, (LPARAM)"Baslik (MergeSort)");
    SendMessageA(hComboSort, CB_ADDSTRING, 0, (LPARAM)"Gecikme (QuickSort)");
    SendMessageA(hComboSort, CB_ADDSTRING, 0, (LPARAM)"Yil (MergeSort)");
    SendMessageA(hComboSort, CB_SETITEMHEIGHT, (WPARAM)-1, 24);
    SendMessageA(hComboSort, CB_SETCURSEL, 0, 0);
    attach_combo_subclass(hComboSort);

    hBtnShowAll = CreateWindowExA(0, "BUTTON", "Tumu", WS_CHILD | BS_OWNERDRAW, 965, 167, 62, 30, hwnd, (HMENU)IDC_BTN_SHOW_ALL, hInst, NULL);
    add_dash_ctrl(hBtnShowAll, g_font_bold);

    hListBooks = CreateWindowExA(
        0, WC_LISTVIEWA, "",
        WS_CHILD | LVS_REPORT | LVS_SINGLESEL | LVS_SHOWSELALWAYS,
        24, 222, 1012, 290, hwnd, (HMENU)IDC_LIST_BOOKS, hInst, NULL);
    add_dash_ctrl(hListBooks, g_font_ui);
    ListView_SetExtendedListViewStyle(hListBooks, LVS_EX_FULLROWSELECT | LVS_EX_DOUBLEBUFFER);
    g_hwnd_list_hdr = ListView_GetHeader(hListBooks);

    g_himl_row = ImageList_Create(1, 32, ILC_COLOR, 1, 1);
    if (g_himl_row != NULL) {
        ListView_SetImageList(hListBooks, g_himl_row, LVSIL_SMALL);
    }

    LVCOLUMNA col;
    memset(&col, 0, sizeof(col));
    col.mask = LVCF_TEXT | LVCF_WIDTH | LVCF_SUBITEM;

    col.pszText = "ID"; col.cx = 56; col.iSubItem = 0;
    SendMessageA(hListBooks, LVM_INSERTCOLUMNA, 0, (LPARAM)&col);
    col.pszText = "Kitap Adi"; col.cx = 276; col.iSubItem = 1;
    SendMessageA(hListBooks, LVM_INSERTCOLUMNA, 1, (LPARAM)&col);
    col.pszText = "Yazar"; col.cx = 198; col.iSubItem = 2;
    SendMessageA(hListBooks, LVM_INSERTCOLUMNA, 2, (LPARAM)&col);
    col.pszText = "Kategori"; col.cx = 108; col.iSubItem = 3;
    SendMessageA(hListBooks, LVM_INSERTCOLUMNA, 3, (LPARAM)&col);
    col.pszText = "Yil"; col.cx = 64; col.iSubItem = 4;
    SendMessageA(hListBooks, LVM_INSERTCOLUMNA, 4, (LPARAM)&col);
    col.pszText = "Durum ve Gecikme Cezasi"; col.cx = 286; col.iSubItem = 5;
    SendMessageA(hListBooks, LVM_INSERTCOLUMNA, 5, (LPARAM)&col);

    hBtnBorrow = CreateWindowExA(0, "BUTTON", "Odunc Al / Bekleme Sirasina Gir", WS_CHILD | BS_OWNERDRAW, 20, 528, 255, 34, hwnd, (HMENU)IDC_BTN_BORROW, hInst, NULL);
    add_dash_ctrl(hBtnBorrow, g_font_bold);

    hBtnReturn = CreateWindowExA(0, "BUTTON", "Secili Kitabi Iade Et", WS_CHILD | BS_OWNERDRAW, 287, 528, 195, 34, hwnd, (HMENU)IDC_BTN_RETURN, hInst, NULL);
    add_dash_ctrl(hBtnReturn, g_font_bold);

    hBtnQueue = CreateWindowExA(0, "BUTTON", "Bekleme Kuyrugu (FIFO Queue)", WS_CHILD | BS_OWNERDRAW, 494, 528, 235, 34, hwnd, (HMENU)IDC_BTN_QUEUE_VIEW, hInst, NULL);
    add_dash_ctrl(hBtnQueue, g_font_bold);

    hBtnGraph = CreateWindowExA(0, "BUTTON", "Kitap Oneri Grafi (BFS & Dijkstra)", WS_CHILD | BS_OWNERDRAW, 741, 528, 299, 34, hwnd, (HMENU)IDC_BTN_GRAPH_VIEW, hInst, NULL);
    add_dash_ctrl(hBtnGraph, g_font_bold);

    hLblAdminHdr = CreateWindowExA(0, "STATIC", "YONETICI KONTROL PANELI (AVL Ekle/Sil  |  Stack Undo  |  QuickSort Ceza Raporu)", WS_CHILD, 34, 584, 990, 20, hwnd, NULL, hInst, NULL);
    add_admin_ctrl(hLblAdminHdr, g_font_bold);

    hLblAddTitle = CreateWindowExA(0, "STATIC", "Kitap Adi:", WS_CHILD, 34, 615, 70, 20, hwnd, NULL, hInst, NULL);
    add_admin_ctrl(hLblAddTitle, g_font_ui);
    hEditAddTitle = create_input_box(hwnd, hInst, IDC_EDIT_ADD_TITLE, ES_AUTOHSCROLL, 106, 609, 226, 30, 0, 8, VIEW_DASHBOARD, 1, "Orn: Sefiller");
    add_admin_ctrl(hEditAddTitle, g_font_ui);

    hLblAddAuthor = CreateWindowExA(0, "STATIC", "Yazar:", WS_CHILD, 344, 615, 48, 20, hwnd, NULL, hInst, NULL);
    add_admin_ctrl(hLblAddAuthor, g_font_ui);
    hEditAddAuthor = create_input_box(hwnd, hInst, IDC_EDIT_ADD_AUTHOR, ES_AUTOHSCROLL, 394, 609, 196, 30, 0, 8, VIEW_DASHBOARD, 1, "Yazar adi");
    add_admin_ctrl(hEditAddAuthor, g_font_ui);

    hLblAddCat = CreateWindowExA(0, "STATIC", "Kategori:", WS_CHILD, 602, 615, 64, 20, hwnd, NULL, hInst, NULL);
    add_admin_ctrl(hLblAddCat, g_font_ui);
    hComboAddCat = CreateWindowExA(0, "COMBOBOX", "", WS_CHILD | CBS_DROPDOWNLIST | CBS_OWNERDRAWFIXED | CBS_HASSTRINGS | WS_VSCROLL, 668, 609, 116, 160, hwnd, (HMENU)IDC_COMBO_ADD_CAT, hInst, NULL);
    add_admin_ctrl(hComboAddCat, g_font_ui);
    SendMessageA(hComboAddCat, CB_ADDSTRING, 0, (LPARAM)"Roman");
    SendMessageA(hComboAddCat, CB_ADDSTRING, 0, (LPARAM)"Tarih");
    SendMessageA(hComboAddCat, CB_ADDSTRING, 0, (LPARAM)"Bilim");
    SendMessageA(hComboAddCat, CB_ADDSTRING, 0, (LPARAM)"Yazilim");
    SendMessageA(hComboAddCat, CB_ADDSTRING, 0, (LPARAM)"Felsefe");
    SendMessageA(hComboAddCat, CB_SETITEMHEIGHT, (WPARAM)-1, 24);
    SendMessageA(hComboAddCat, CB_SETCURSEL, 0, 0);
    attach_combo_subclass(hComboAddCat);

    hLblAddYear = CreateWindowExA(0, "STATIC", "Yil:", WS_CHILD, 795, 615, 28, 20, hwnd, NULL, hInst, NULL);
    add_admin_ctrl(hLblAddYear, g_font_ui);
    hEditAddYear = create_input_box(hwnd, hInst, IDC_EDIT_ADD_YEAR, ES_NUMBER, 825, 609, 60, 30, 0, 8, VIEW_DASHBOARD, 1, "2024");
    SetWindowTextA(hEditAddYear, "2024");
    add_admin_ctrl(hEditAddYear, g_font_ui);

    hBtnAddBook = CreateWindowExA(0, "BUTTON", "Yeni Kitap Ekle", WS_CHILD | BS_OWNERDRAW, 895, 609, 132, 30, hwnd, (HMENU)IDC_BTN_ADD_BOOK, hInst, NULL);
    add_admin_ctrl(hBtnAddBook, g_font_bold);

    hBtnDelBook = CreateWindowExA(0, "BUTTON", "Secili Kitabi Sil", WS_CHILD | BS_OWNERDRAW, 34, 649, 220, 30, hwnd, (HMENU)IDC_BTN_DEL_BOOK, hInst, NULL);
    add_admin_ctrl(hBtnDelBook, g_font_bold);

    hBtnUndoDel = CreateWindowExA(0, "BUTTON", "Son Silineni Geri Al (Stack Undo)", WS_CHILD | BS_OWNERDRAW, 266, 649, 275, 30, hwnd, (HMENU)IDC_BTN_UNDO_DEL, hInst, NULL);
    add_admin_ctrl(hBtnUndoDel, g_font_bold);

    hBtnOverdue = CreateWindowExA(0, "BUTTON", "Gecikenler ve Ceza Raporu (QuickSort)", WS_CHILD | BS_OWNERDRAW, 553, 649, 310, 30, hwnd, (HMENU)IDC_BTN_OVERDUE, hInst, NULL);
    add_admin_ctrl(hBtnOverdue, g_font_bold);
}

static void paint_kpi_card(HDC hdc, int x, int y, int w, int h, COLORREF accent, const char *label, const char *val_str, const char *sub_str) {
    COLORREF card_bg = get_card_bg_color();
    COLORREF card_bd = g_dark_mode ? RGB(51, 65, 85) : RGB(188, 200, 215);
    COLORREF txt_main = g_dark_mode ? RGB(248, 250, 252) : RGB(15, 23, 42);
    COLORREF txt_muted = g_dark_mode ? RGB(148, 163, 184) : RGB(100, 116, 139);

    draw_elevated_card(hdc, x, y, w, h, card_bg, card_bd, 12);
    draw_round_card(hdc, x + 8, y + 12, 5, h - 24, accent, accent, 4);

    SetBkMode(hdc, TRANSPARENT);
    HGDIOBJ old_f = SelectObject(hdc, g_font_small);
    SetTextColor(hdc, txt_muted);
    RECT r1 = {x + 22, y + 10, x + w - 10, y + 26};
    DrawTextA(hdc, label, -1, &r1, DT_LEFT | DT_SINGLELINE);

    SelectObject(hdc, g_font_kpi);
    SetTextColor(hdc, txt_main);
    RECT r2 = {x + 22, y + 28, x + w - 10, y + 54};
    DrawTextA(hdc, val_str, -1, &r2, DT_LEFT | DT_SINGLELINE);

    SelectObject(hdc, g_font_small);
    SetTextColor(hdc, accent);
    RECT r3 = {x + 22, y + 53, x + w - 10, y + 69};
    DrawTextA(hdc, sub_str, -1, &r3, DT_LEFT | DT_SINGLELINE);

    SelectObject(hdc, old_f);
}

static void paint_inline_banner(HDC hdc, int x, int y, int w, int h, const char *text, int kind) {
    if (text[0] == '\0') {
        return;
    }
    COLORREF bg;
    COLORREF bd;
    COLORREF fg;
    if (kind == STATUS_OK) {
        bg = g_dark_mode ? RGB(20, 58, 44) : RGB(220, 252, 231);
        bd = g_dark_mode ? RGB(34, 197, 94) : RGB(134, 239, 172);
        fg = g_dark_mode ? RGB(187, 247, 208) : RGB(22, 101, 52);
    } else if (kind == STATUS_WARN) {
        bg = g_dark_mode ? RGB(69, 50, 18) : RGB(254, 243, 199);
        bd = g_dark_mode ? RGB(245, 158, 11) : RGB(252, 211, 77);
        fg = g_dark_mode ? RGB(254, 240, 138) : RGB(146, 64, 14);
    } else if (kind == STATUS_ERR) {
        bg = g_dark_mode ? RGB(76, 29, 36) : RGB(254, 226, 226);
        bd = g_dark_mode ? RGB(244, 63, 94) : RGB(252, 165, 165);
        fg = g_dark_mode ? RGB(254, 205, 211) : RGB(153, 27, 27);
    } else {
        bg = g_dark_mode ? RGB(30, 41, 59) : RGB(226, 232, 240);
        bd = g_dark_mode ? RGB(51, 65, 85) : RGB(203, 213, 225);
        fg = g_dark_mode ? RGB(203, 213, 225) : RGB(51, 65, 85);
    }

    draw_round_card(hdc, x, y, w, h, bg, bd, 8);
    SetBkMode(hdc, TRANSPARENT);
    SetTextColor(hdc, fg);
    HGDIOBJ old_f = SelectObject(hdc, g_font_badge);
    RECT rc = {x + 10, y, x + w - 10, y + h};
    DrawTextA(hdc, text, -1, &rc, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
    SelectObject(hdc, old_f);
}

static void paint_status_bar(HDC hdc) {
    COLORREF bg = get_card_bg_color();
    COLORREF bd = g_dark_mode ? RGB(51, 65, 85) : RGB(188, 200, 215);
    COLORREF accent;
    COLORREF fg;
    if (g_status_kind == STATUS_OK) {
        accent = RGB(16, 185, 129);
        fg = g_dark_mode ? RGB(134, 239, 172) : RGB(22, 101, 52);
    } else if (g_status_kind == STATUS_WARN) {
        accent = RGB(245, 158, 11);
        fg = g_dark_mode ? RGB(253, 224, 71) : RGB(146, 64, 14);
    } else if (g_status_kind == STATUS_ERR) {
        accent = RGB(225, 29, 72);
        fg = g_dark_mode ? RGB(253, 164, 175) : RGB(159, 18, 57);
    } else {
        accent = g_dark_mode ? RGB(129, 140, 248) : RGB(79, 70, 229);
        fg = g_dark_mode ? RGB(203, 213, 225) : RGB(51, 65, 85);
    }

    draw_elevated_card(hdc, 20, 696, 1020, 28, bg, bd, 8);
    draw_round_card(hdc, 26, 702, 4, 16, accent, accent, 3);
    SetBkMode(hdc, TRANSPARENT);
    SetTextColor(hdc, fg);
    HGDIOBJ old_f = SelectObject(hdc, g_font_badge);
    RECT rc = {38, 696, 1030, 724};
    DrawTextA(hdc, g_status_text, -1, &rc, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
    SelectObject(hdc, old_f);
}

static void paint_view_inputs(HDC hdc, int view, COLORREF focus_col) {
    HWND focused = GetFocus();
    for (int i = 0; i < g_input_box_count; i++) {
        const InputBox *ib = &g_input_boxes[i];
        if (ib->view != view) {
            continue;
        }
        if (ib->admin_only && !g_active_member.is_admin) {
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

    HDC mem_dc = CreateCompatibleDC(hdc_screen);
    HBITMAP mem_bmp = (mem_dc != NULL) ? CreateCompatibleBitmap(hdc_screen, client_rc.right, client_rc.bottom) : NULL;
    HDC hdc = (mem_dc != NULL && mem_bmp != NULL) ? mem_dc : hdc_screen;
    HGDIOBJ old_bmp = (hdc == mem_dc) ? SelectObject(mem_dc, mem_bmp) : NULL;

    FillRect(hdc, &client_rc, g_brush_bg);

    COLORREF card_bg = get_card_bg_color();
    COLORREF card_bd = g_dark_mode ? RGB(51, 65, 85) : RGB(188, 200, 215);
    COLORREF indigo_focus = g_dark_mode ? RGB(129, 140, 248) : RGB(79, 70, 229);
    COLORREF emerald_focus = g_dark_mode ? RGB(52, 211, 153) : RGB(16, 185, 129);

    if (g_current_view == VIEW_LOGIN) {
        draw_elevated_card(hdc, 295, 115, 470, 405, card_bg, card_bd, 18);
        draw_round_card(hdc, 295, 115, 470, 8, RGB(79, 70, 229), RGB(79, 70, 229), 6);
        paint_view_inputs(hdc, VIEW_LOGIN, indigo_focus);
        paint_inline_banner(hdc, 340, 355, 380, 24, g_login_msg, g_login_msg_kind);
    } else if (g_current_view == VIEW_REGISTER) {
        draw_elevated_card(hdc, 295, 88, 470, 476, card_bg, card_bd, 18);
        draw_round_card(hdc, 295, 88, 470, 8, RGB(16, 185, 129), RGB(16, 185, 129), 6);
        paint_view_inputs(hdc, VIEW_REGISTER, emerald_focus);
        paint_inline_banner(hdc, 340, 393, 380, 24, g_reg_msg, g_reg_msg_kind);
    } else {
        COLORREF nav_bg = g_dark_mode ? RGB(15, 23, 42) : RGB(30, 41, 59);
        HBRUSH nav_br = CreateSolidBrush(nav_bg);
        RECT nav_rc = {0, 0, client_rc.right, 58};
        FillRect(hdc, &nav_rc, nav_br);
        DeleteObject(nav_br);

        HPEN nav_pen = CreatePen(PS_SOLID, 1, g_dark_mode ? RGB(51, 65, 85) : RGB(15, 23, 42));
        HGDIOBJ old_p = SelectObject(hdc, nav_pen);
        MoveToEx(hdc, 0, 58, NULL);
        LineTo(hdc, client_rc.right, 58);
        SelectObject(hdc, old_p);
        DeleteObject(nav_pen);

        SetBkMode(hdc, TRANSPARENT);
        HGDIOBJ old_f = SelectObject(hdc, g_font_bold);
        SetTextColor(hdc, RGB(255, 255, 255));
        RECT title_rc = {22, 10, 460, 32};
        DrawTextA(hdc, "KUTUPHANE ARAMA VE ONERI MOTORU", -1, &title_rc, DT_LEFT | DT_SINGLELINE);

        SelectObject(hdc, g_font_small);
        SetTextColor(hdc, RGB(148, 163, 184));
        char user_line[160];
        snprintf(user_line, sizeof(user_line), "Aktif Hesap: %s  |  Rol: %s",
                 g_active_member.username, g_active_member.is_admin ? "Yonetici (Admin)" : "Standart Uye");
        RECT user_rc = {22, 32, 520, 50};
        DrawTextA(hdc, user_line, -1, &user_rc, DT_LEFT | DT_SINGLELINE);
        SelectObject(hdc, old_f);

        int total = 0, on_shelf = 0, borrowed = 0, overdue = 0;
        compute_library_stats(&total, &on_shelf, &borrowed, &overdue);

        char b1[32], b2[32], b3[32], b3_sub[48], b4[32];
        snprintf(b1, sizeof(b1), "%d Kitap", total);
        snprintf(b2, sizeof(b2), "%d Adet", on_shelf);
        snprintf(b3, sizeof(b3), "%d Odunc", borrowed);
        snprintf(b3_sub, sizeof(b3_sub), "%d Geciken (Ceza Aktif)", overdue);
        snprintf(b4, sizeof(b4), "%d Kisi", g_res_queue.size);

        paint_kpi_card(hdc, 20, 72, 242, 74, RGB(79, 70, 229), "TOPLAM KAYIT (AVL)", b1, "O(log n) Dengeli Indeks");
        paint_kpi_card(hdc, 276, 72, 242, 74, RGB(16, 185, 129), "RAFTA MEVCUT", b2, "Odunc Alinmaya Hazir");
        paint_kpi_card(hdc, 532, 72, 242, 74, overdue > 0 ? RGB(225, 29, 72) : RGB(217, 119, 6), "ODUNC / GECIKME", b3, b3_sub);
        paint_kpi_card(hdc, 788, 72, 252, 74, RGB(2, 132, 199), "BEKLEME KUYRUGU", b4, "FIFO Rezervasyon Sirasi");

        draw_elevated_card(hdc, 20, 156, 1020, 52, card_bg, card_bd, 12);
        draw_elevated_card(hdc, 20, 218, 1020, 298, card_bg, card_bd, 12);

        if (g_active_member.is_admin) {
            draw_elevated_card(hdc, 20, 574, 1020, 114, card_bg, card_bd, 12);
        }

        paint_view_inputs(hdc, VIEW_DASHBOARD, indigo_focus);
        paint_status_bar(hdc);
    }

    if (hdc == mem_dc) {
        BitBlt(hdc_screen, 0, 0, client_rc.right, client_rc.bottom, mem_dc, 0, 0, SRCCOPY);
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
    apply_theme_to_popups();
}

static LRESULT handle_header_customdraw(LPNMCUSTOMDRAW nmcd) {
    COLORREF hdr_bg = g_dark_mode ? RGB(15, 23, 42) : RGB(226, 232, 240);
    COLORREF hdr_sep = g_dark_mode ? RGB(51, 65, 85) : RGB(188, 200, 215);
    COLORREF hdr_fg = g_dark_mode ? RGB(203, 213, 225) : RGB(51, 65, 85);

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
        int row = (int)lplvcd->nmcd.dwItemSpec;
        int col = lplvcd->iSubItem;
        Book *b = (Book *)lplvcd->nmcd.lItemlParam;
        int is_sel = (ListView_GetItemState(hListBooks, row, LVIS_SELECTED) & LVIS_SELECTED) != 0;

        COLORREF zebra_bg;
        if (g_dark_mode) {
            zebra_bg = (row % 2 == 0) ? RGB(30, 41, 59) : RGB(24, 33, 49);
        } else {
            zebra_bg = (row % 2 == 0) ? RGB(255, 255, 255) : RGB(241, 245, 249);
        }
        COLORREF text_fg = g_dark_mode ? RGB(226, 232, 240) : RGB(30, 41, 59);
        COLORREF muted_fg = g_dark_mode ? RGB(148, 163, 184) : RGB(100, 116, 139);

        if (col == 5 && b != NULL) {
            if (b->is_on_shelf) {
                lplvcd->clrTextBk = g_dark_mode ? RGB(20, 58, 44) : RGB(220, 252, 231);
                lplvcd->clrText = g_dark_mode ? RGB(134, 239, 172) : RGB(22, 101, 52);
            } else if (b->borrowed_by_id == g_active_member.id) {
                if (b->days_borrowed > 15) {
                    lplvcd->clrTextBk = g_dark_mode ? RGB(76, 29, 36) : RGB(254, 226, 226);
                    lplvcd->clrText = g_dark_mode ? RGB(252, 165, 165) : RGB(153, 27, 27);
                } else {
                    lplvcd->clrTextBk = g_dark_mode ? RGB(69, 50, 18) : RGB(254, 243, 199);
                    lplvcd->clrText = g_dark_mode ? RGB(253, 224, 71) : RGB(146, 64, 14);
                }
            } else if (g_active_member.is_admin && b->days_borrowed > 15) {
                lplvcd->clrTextBk = g_dark_mode ? RGB(76, 29, 36) : RGB(254, 226, 226);
                lplvcd->clrText = g_dark_mode ? RGB(252, 165, 165) : RGB(153, 27, 27);
            } else {
                lplvcd->clrTextBk = g_dark_mode ? RGB(68, 28, 36) : RGB(255, 228, 230);
                lplvcd->clrText = g_dark_mode ? RGB(253, 164, 175) : RGB(159, 18, 57);
            }
            SelectObject(lplvcd->nmcd.hdc, g_font_badge);
        } else {
            if (is_sel) {
                lplvcd->clrTextBk = g_dark_mode ? RGB(51, 65, 85) : RGB(219, 234, 254);
                lplvcd->clrText = g_dark_mode ? RGB(248, 250, 252) : RGB(15, 23, 42);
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
            init_ui_controls(hwnd, ((LPCREATESTRUCT)lParam)->hInstance);
            apply_dark_titlebar(hwnd);
            apply_list_theme();
            apply_combo_theme(hComboSort);
            apply_combo_theme(hComboAddCat);
            switch_view(VIEW_LOGIN);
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
                if (id == IDC_BTN_BENCHMARK || id == IDC_BTN_THEME || id == IDC_BTN_LOGOUT) {
                    parent_col = g_dark_mode ? RGB(15, 23, 42) : RGB(30, 41, 59);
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
            if (hCtrl == hLoginTitle || hCtrl == hLblAdminHdr) {
                SetTextColor(hdc, g_dark_mode ? RGB(129, 140, 248) : RGB(67, 56, 202));
            } else if (hCtrl == hRegTitle) {
                SetTextColor(hdc, g_dark_mode ? RGB(52, 211, 153) : RGB(5, 150, 105));
            } else if (hCtrl == hLoginSub || hCtrl == hLoginHint || hCtrl == hRegSub || hCtrl == hRegHint) {
                SetTextColor(hdc, g_dark_mode ? RGB(148, 163, 184) : RGB(100, 116, 139));
            } else {
                SetTextColor(hdc, g_dark_mode ? RGB(241, 245, 249) : RGB(15, 23, 42));
            }
            SetBkColor(hdc, get_card_bg_color());
            return (LRESULT)g_brush_card;
        }

        case WM_CTLCOLOREDIT: {
            HDC hdc = (HDC)wParam;
            SetTextColor(hdc, g_dark_mode ? RGB(248, 250, 252) : RGB(15, 23, 42));
            SetBkColor(hdc, get_input_bg_color());
            return (LRESULT)g_brush_input;
        }

        case WM_CTLCOLORLISTBOX: {
            HDC hdc = (HDC)wParam;
            SetTextColor(hdc, g_dark_mode ? RGB(241, 245, 249) : RGB(15, 23, 42));
            SetBkColor(hdc, get_input_bg_color());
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

            if ((id == IDC_COMBO_SORT || id == IDC_COMBO_ADD_CAT) &&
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
            if (id == IDC_COMBO_SORT && code == CBN_SELCHANGE && g_current_view == VIEW_DASHBOARD) {
                int sort_idx = (int)SendMessageA(hComboSort, CB_GETCURSEL, 0, 0);
                if (sort_idx == 0) {
                    g_sort_col = 0;
                    g_sort_asc = 1;
                } else if (sort_idx == 1) {
                    g_sort_col = 1;
                    g_sort_asc = 1;
                } else if (sort_idx == 2) {
                    g_sort_col = 5;
                    g_sort_asc = 0;
                } else if (sort_idx == 3) {
                    g_sort_col = 4;
                    g_sort_asc = 1;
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

                    if (uname[0] == '\0' || pass[0] == '\0' || pass2[0] == '\0') {
                        set_reg_msg("Tum alanlari doldurmaniz gerekiyor.", STATUS_WARN);
                        if (uname[0] == '\0') {
                            SetFocus(hEditRegUser);
                        } else if (pass[0] == '\0') {
                            SetFocus(hEditRegPass);
                        } else {
                            SetFocus(hEditRegPass2);
                        }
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

                    int new_id = (g_member_count > 0) ? g_members[g_member_count - 1].id + 1 : 1;
                    g_members[g_member_count].id = new_id;
                    strncpy(g_members[g_member_count].username, uname, MAX_USERNAME - 1);
                    g_members[g_member_count].username[MAX_USERNAME - 1] = '\0';
                    strncpy(g_members[g_member_count].password, pass, MAX_USERNAME - 1);
                    g_members[g_member_count].password[MAX_USERNAME - 1] = '\0';
                    g_members[g_member_count].is_admin = 0;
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
                    csv_save_books(BOOKS_FILE, g_avl_root);
                    csv_save_relations(RELATIONS_FILE, g_graph);
                    csv_save_members(MEMBERS_FILE, g_members, g_member_count);
                    csv_save_reservations(RESERVATIONS_FILE, &g_res_queue);
                    g_login_msg[0] = '\0';
                    reset_password_visibility();
                    switch_view(VIEW_LOGIN);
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
                    SendMessageA(hComboSort, CB_SETCURSEL, 0, 0);
                    refresh_book_list();
                    set_status_ex("Tum kitaplar AVL In-Order sirasiyla listelendi.", STATUS_INFO);
                    break;

                case IDC_BTN_BORROW: {
                    Book *b = get_selected_book();
                    if (b == NULL) {
                        set_status_ex("Lutfen tablodan bir kitap secin.", STATUS_WARN);
                        break;
                    }
                    if (b->is_on_shelf) {
                        b->is_on_shelf = 0;
                        b->borrowed_by_id = g_active_member.id;
                        b->days_borrowed = 1;
                        csv_save_books(BOOKS_FILE, g_avl_root);
                        refresh_book_list();
                        char msg[192];
                        snprintf(msg, sizeof(msg), "'%s' uzerinize tanimlandi (Iade suresi: 15 gun).", b->title);
                        set_status_ex(msg, STATUS_OK);
                    } else if (b->borrowed_by_id == g_active_member.id) {
                        set_status_ex("Bu kitap zaten uzerinizde kayitli.", STATUS_WARN);
                    } else {
                        if (queue_has_member_for_book(&g_res_queue, b->id, g_active_member.id)) {
                            set_status_ex("Bu kitap icin zaten bekleme kuyrugundasiniz.", STATUS_WARN);
                        } else {
                            queue_enqueue(&g_res_queue, b->id, g_active_member.id);
                            csv_save_reservations(RESERVATIONS_FILE, &g_res_queue);
                            refresh_kpi_area();
                            MessageBoxA(hwnd, "Kitap baska uyede oldugu icin FIFO bekleme kuyruguna eklendiniz!", "Bekleme Sirasi", MB_OK | MB_ICONINFORMATION);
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
                    if (b->is_on_shelf || (b->borrowed_by_id != g_active_member.id && !g_active_member.is_admin)) {
                        set_status_ex("Bu kitap size ait degil veya zaten rafta.", STATUS_ERR);
                        break;
                    }

                    char info[256] = "";
                    if (b->days_borrowed > 15) {
                        int late = b->days_borrowed - 15;
                        snprintf(info, sizeof(info), "DIKKAT: %d gun gecikme tespit edildi!\nGecikme Cezasi: %d TL\n\n", late, late * 5);
                    }

                    int next_member_id = -1;
                    if (queue_pop_book_waiter(&g_res_queue, b->id, &next_member_id)) {
                        b->is_on_shelf = 0;
                        b->borrowed_by_id = next_member_id;
                        b->days_borrowed = 1;
                        char full_msg[512];
                        snprintf(full_msg, sizeof(full_msg), "%sKitap iade alindi ve bekleme kuyrugundaki Uye ID:%d adina otomatik atandi!", info, next_member_id);
                        MessageBoxA(hwnd, full_msg, "Iade ve Otomatik Atama", MB_OK | MB_ICONINFORMATION);
                        set_status_ex("Kitap iade edildi ve siradaki uyeye otomatik atandi.", STATUS_OK);
                    } else {
                        b->is_on_shelf = 1;
                        b->borrowed_by_id = -1;
                        b->days_borrowed = 0;
                        char full_msg[512];
                        snprintf(full_msg, sizeof(full_msg), "%s'%s' basariyla iade edildi ve rafa eklendi.", info, b->title);
                        MessageBoxA(hwnd, full_msg, "Iade Basarili", MB_OK | MB_ICONINFORMATION);
                        set_status_ex("Kitap iade edildi ve rafa eklendi.", STATUS_OK);
                    }

                    csv_save_books(BOOKS_FILE, g_avl_root);
                    csv_save_reservations(RESERVATIONS_FILE, &g_res_queue);
                    refresh_book_list();
                    break;
                }

                case IDC_BTN_QUEUE_VIEW: {
                    char qbuf[2048];
                    if (queue_is_empty(&g_res_queue)) {
                        snprintf(qbuf, sizeof(qbuf), "Bekleme kuyrugu (FIFO Queue) su an bos.");
                    } else {
                        int off = snprintf(qbuf, sizeof(qbuf),
                            "AKTIF REZERVASYON BEKLEME KUYRUGU (FIFO)\r\n"
                            "====================================================\r\n");
                        QueueNode *curr = g_res_queue.front;
                        int pos = 1;
                        while (curr != NULL && off >= 0 && (size_t)off < sizeof(qbuf)) {
                            Book *bk = avl_search(g_avl_root, curr->data.book_id);
                            const char *uname = find_member_name(curr->data.member_id);
                            int w = snprintf(qbuf + off, sizeof(qbuf) - (size_t)off,
                                "%d. Sira -> Kitap ID:%d (%s) | Bekleyen Uye ID:%d (%s)\r\n",
                                pos++, curr->data.book_id, bk ? bk->title : "?", curr->data.member_id, uname);
                            if (w > 0) {
                                off += w;
                            }
                            curr = curr->next;
                        }
                    }
                    show_text_dialog("Bekleme Kuyrugu (FIFO Queue)", qbuf);
                    break;
                }

                case IDC_BTN_GRAPH_VIEW:
                    open_graph_window();
                    break;

                case IDC_BTN_ADD_BOOK: {
                    if (!g_active_member.is_admin) {
                        break;
                    }
                    Book b;
                    GetWindowTextA(hEditAddTitle, b.title, sizeof(b.title));
                    GetWindowTextA(hEditAddAuthor, b.author, sizeof(b.author));
                    char year_buf[16];
                    GetWindowTextA(hEditAddYear, year_buf, sizeof(year_buf));

                    if (b.title[0] == '\0' || b.author[0] == '\0') {
                        set_status_ex("Kitap adi ve yazar bos birakilamaz.", STATUS_WARN);
                        break;
                    }

                    int cat_idx = (int)SendMessageA(hComboAddCat, CB_GETCURSEL, 0, 0);
                    SendMessageA(hComboAddCat, CB_GETLBTEXT, (WPARAM)cat_idx, (LPARAM)b.category);

                    b.id = get_next_book_id(g_avl_root);
                    b.year = atoi(year_buf);
                    b.is_on_shelf = 1;
                    b.borrowed_by_id = -1;
                    b.days_borrowed = 0;

                    int inserted = 0;
                    g_avl_root = avl_insert(g_avl_root, b, &inserted);
                    if (inserted) {
                        trie_insert(g_trie_root, b.title, b.id);
                        csv_save_books(BOOKS_FILE, g_avl_root);
                        SetWindowTextA(hEditAddTitle, "");
                        SetWindowTextA(hEditAddAuthor, "");
                        refresh_book_list();
                        char msg[160];
                        snprintf(msg, sizeof(msg), "Yeni kitap AVL ve Trie yapilarina eklendi (ID:%d).", b.id);
                        set_status_ex(msg, STATUS_OK);
                    }
                    break;
                }

                case IDC_BTN_DEL_BOOK: {
                    if (!g_active_member.is_admin) {
                        break;
                    }
                    Book *target = get_selected_book();
                    if (target == NULL) {
                        set_status_ex("Silmek icin listeden bir kitap secin.", STATUS_WARN);
                        break;
                    }
                    if (!target->is_on_shelf) {
                        set_status_ex("GUVENLIK: Iade edilmeyen kitaplar sistemden silinemez.", STATUS_ERR);
                        MessageBoxA(hwnd, "GUVENLIK IHLALI: Bu kitap su an bir uyede!\nIade edilmeyen kitaplar sistemden silinemez.", "Silme Engellendi", MB_OK | MB_ICONERROR);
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
                        trie_remove(g_trie_root, old_title, deleted_copy.id);
                        stack_push(&g_undo_stack, deleted_copy);
                        csv_save_books(BOOKS_FILE, g_avl_root);
                        refresh_book_list();
                        char msg[192];
                        snprintf(msg, sizeof(msg), "'%s' silindi ve Undo Stack yiginina yedeklendi.", deleted_copy.title);
                        set_status_ex(msg, STATUS_WARN);
                    }
                    break;
                }

                case IDC_BTN_UNDO_DEL: {
                    if (!g_active_member.is_admin) {
                        break;
                    }
                    Book restored;
                    if (stack_pop(&g_undo_stack, &restored)) {
                        int inserted = 0;
                        g_avl_root = avl_insert(g_avl_root, restored, &inserted);
                        if (inserted) {
                            trie_insert(g_trie_root, restored.title, restored.id);
                            csv_save_books(BOOKS_FILE, g_avl_root);
                            refresh_book_list();
                            char msg[192];
                            snprintf(msg, sizeof(msg), "Stack Undo Basarili: '%s' (ID:%d) geri yuklendi.", restored.title, restored.id);
                            set_status_ex(msg, STATUS_OK);
                        }
                    } else {
                        set_status_ex("Geri alinacak silme islemi bulunamadi (Undo Stack bos).", STATUS_INFO);
                    }
                    break;
                }

                case IDC_BTN_OVERDUE: {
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
                    quick_sort_by_overdue(arr, 0, n - 1);

                    char rbuf[4096];
                    int off = snprintf(rbuf, sizeof(rbuf),
                        "GECIKEN KITAPLAR VE CEZA RAPORU (QuickSort Siralamasi)\r\n"
                        "Kural: 15 Gun Odunc Suresi | Gunluk 5 TL Gecikme Cezasi\r\n"
                        "==================================================================\r\n");
                    int count = 0;
                    for (int i = 0; i < n && off >= 0 && (size_t)off < sizeof(rbuf); i++) {
                        if (!arr[i]->is_on_shelf && arr[i]->days_borrowed > 15) {
                            int late = arr[i]->days_borrowed - 15;
                            int w = snprintf(rbuf + off, sizeof(rbuf) - (size_t)off,
                                "[ID:%d] %-26s | Uye ID:%d | %d Gun Gecikme | Ceza: %d TL\r\n",
                                arr[i]->id, arr[i]->title, arr[i]->borrowed_by_id, late, late * 5);
                            if (w > 0) {
                                off += w;
                            }
                            count++;
                        }
                    }
                    if (count == 0 && off >= 0 && (size_t)off < sizeof(rbuf)) {
                        snprintf(rbuf + off, sizeof(rbuf) - (size_t)off, "Geciken kitap bulunmamaktadir.\r\n");
                    }
                    free(arr);
                    show_text_dialog("Geciken Kitaplar ve Ceza Raporu", rbuf);
                    break;
                }
            }
            return 0;
        }

        case WM_CLOSE:
            csv_save_books(BOOKS_FILE, g_avl_root);
            csv_save_relations(RELATIONS_FILE, g_graph);
            csv_save_members(MEMBERS_FILE, g_members, g_member_count);
            csv_save_reservations(RESERVATIONS_FILE, &g_res_queue);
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
    g_graph = graph_create(32);
    stack_init(&g_undo_stack);
    queue_init(&g_res_queue);

    g_member_count = csv_load_members(MEMBERS_FILE, g_members, MAX_MEMBERS);
    csv_load_books(BOOKS_FILE, &g_avl_root, g_trie_root);
    csv_load_relations(RELATIONS_FILE, g_graph);
    csv_load_reservations(RESERVATIONS_FILE, &g_res_queue);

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
    wc.lpfnWndProc = MainWndProc;
    wc.hInstance = hInst;
    wc.hCursor = LoadCursorA(NULL, IDC_ARROW);
    wc.lpszClassName = "KutuphaneMainClass";
    RegisterClassExA(&wc);

    WNDCLASSEXA wc_graph;
    memset(&wc_graph, 0, sizeof(wc_graph));
    wc_graph.cbSize = sizeof(WNDCLASSEXA);
    wc_graph.lpfnWndProc = GraphWndProc;
    wc_graph.hInstance = hInst;
    wc_graph.hCursor = LoadCursorA(NULL, IDC_ARROW);
    wc_graph.lpszClassName = "KutuphaneGraphClass";
    RegisterClassExA(&wc_graph);

    WNDCLASSEXA wc_pop;
    memset(&wc_pop, 0, sizeof(wc_pop));
    wc_pop.cbSize = sizeof(WNDCLASSEXA);
    wc_pop.lpfnWndProc = PopupWndProc;
    wc_pop.hInstance = hInst;
    wc_pop.hCursor = LoadCursorA(NULL, IDC_ARROW);
    wc_pop.lpszClassName = "KutuphanePopupClass";
    RegisterClassExA(&wc_pop);

    int scr_w = GetSystemMetrics(SM_CXSCREEN);
    int scr_h = GetSystemMetrics(SM_CYSCREEN);
    int win_w = 1076;
    int win_h = 772;
    int pos_x = (scr_w - win_w) / 2;
    int pos_y = (scr_h - win_h) / 2;

    g_hwnd_main = CreateWindowExA(
        0, "KutuphaneMainClass",
        "Kutuphane Arama ve Oneri Motoru (C Dashboard)",
        WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX | WS_CLIPCHILDREN | WS_VISIBLE,
        pos_x, pos_y, win_w, win_h,
        NULL, NULL, hInst, NULL);

    SetFocus(hEditUser);

    MSG msg;
    while (GetMessageA(&msg, NULL, 0, 0) > 0) {
        if (handle_global_key(&msg)) {
            continue;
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
    avl_free(g_avl_root);
    return 0;
}