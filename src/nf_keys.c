/* nf_keys -- see nf_keys.h. */
#define _CRT_SECURE_NO_WARNINGS
#include "nf_keys.h"

#include <windows.h>
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* drivecfg.def in race.viv: the D-pad's up and down are free while driving,
 * where the stick's also turns the camera. */
static const NfKeyRow k_foot[] = {
    { "Forward", "+forward" }, { "Back", "+back" },
    { "Strafe left", "+moveleft" }, { "Strafe right", "+moveright" },
    { "Fire", "+attack" }, { "Alternate fire / zoom", "+attack2" }, { "Manual aim", "+aim" },
    { "Jump", "+jump" }, { "Crouch", "+duck" },
    { "Use", "+use" }, { "Reload", "+reload" }, { "Vision mode", "+vision" },
    { "Next weapon", "+nextweapon" }, { "Previous weapon", "+prevweapon" },
    { "Next gadget", "+nextgadget" }, { "Previous gadget", "+prevgadget" },
    { "Zoom in (scope)", "+zoomin" }, { "Zoom out (scope)", "+zoomout" },
    { "Pause", "+pause" },
    { "Menu: Y button", "+menu_y" }, { "Menu: X button", "+menu_x" },
};
static const NfKeyRow k_drive[] = {
    { "Accelerate", "right_trigger" }, { "Brake", "left_trigger" },
    { "Steer left", "left_stick_left" }, { "Steer right", "left_stick_right" },
    { "Fire", "a", "+attack" },
    { "Handbrake", "b" }, { "Use gadget", "x" }, { "Camera view", "y" },
    { "Previous weapon", "white" }, { "Next weapon", "black" },
    { "Look back", "right_thumb" }, { "Pause", "start" },
};
#define KEY_ROWS 32     /* room for the longer page (21) */

static const struct { const char *sec, *name; const NfKeyRow *rows; int n; } k_pages[NF_KEY_PAGES] = {
    { "nightfire", "On foot", k_foot, (int)(sizeof k_foot / sizeof k_foot[0]) },
    { "nightfire_driving", "Driving", k_drive, (int)(sizeof k_drive / sizeof k_drive[0]) },
};

/* The toolkit's key names (input_map.c). No label: the keyboard's own name
 * for the key, which depends on the layout. */
static const struct { const char *name; unsigned vk; const char *label; } k_names[] = {
    { "mouse1", VK_LBUTTON, "Mouse L" }, { "mouse2", VK_RBUTTON, "Mouse R" },
    { "mouse3", VK_MBUTTON, "Mouse M" }, { "mouse4", VK_XBUTTON1, "Mouse 4" },
    { "mouse5", VK_XBUTTON2, "Mouse 5" }, { "wheelup", 0, "Wheel up" }, { "wheeldown", 0, "Wheel down" },
    { "aim+wheelup", 0, "Wheel up" }, { "aim+wheeldown", 0, "Wheel down" },
    { "space", VK_SPACE, "Space" }, { "enter", VK_RETURN, "Enter" }, { "escape", VK_ESCAPE, "Esc" },
    { "tab", VK_TAB, "Tab" }, { "backspace", VK_BACK, "Backspace" }, { "capslock", VK_CAPITAL, "Caps Lock" },
    { "up", VK_UP, "Up" }, { "down", VK_DOWN, "Down" },
    { "left", VK_LEFT, "Left" }, { "right", VK_RIGHT, "Right" },
    { "lshift", VK_LSHIFT, "Left Shift" }, { "rshift", VK_RSHIFT, "Right Shift" },
    { "lctrl", VK_LCONTROL, "Left Ctrl" }, { "rctrl", VK_RCONTROL, "Right Ctrl" },
    { "lalt", VK_LMENU, "Alt" }, { "ralt", VK_RMENU, "Alt Gr" },
    { "insert", VK_INSERT, "Insert" }, { "delete", VK_DELETE, "Delete" }, { "home", VK_HOME, "Home" },
    { "end", VK_END, "End" }, { "pageup", VK_PRIOR, "Page Up" }, { "pagedown", VK_NEXT, "Page Down" },
    { "pause", VK_PAUSE, "Pause" }, { "numpadmultiply", VK_MULTIPLY, "Num *" }, { "numpadadd", VK_ADD, "Num +" },
    { "numpadsubtract", VK_SUBTRACT, "Num -" }, { "numpaddecimal", VK_DECIMAL, "Num ." },
    { "numpaddivide", VK_DIVIDE, "Num /" }, { "semicolon", VK_OEM_1 }, { "equals", VK_OEM_PLUS },
    { "comma", VK_OEM_COMMA }, { "minus", VK_OEM_MINUS }, { "period", VK_OEM_PERIOD }, { "slash", VK_OEM_2 },
    { "grave", VK_OEM_3 }, { "leftbracket", VK_OEM_4 }, { "backslash", VK_OEM_5 },
    { "rightbracket", VK_OEM_6 }, { "quote", VK_OEM_7 },
};
#define NNAMES (sizeof k_names / sizeof k_names[0])

static char s_bound[NF_KEY_PAGES][KEY_ROWS][NF_KEY_SLOTS][NF_KEY_NAME];

int nf_keys_rows(int page)
{
    return page >= 0 && page < NF_KEY_PAGES ? k_pages[page].n : 0;
}

const NfKeyRow *nf_keys_row(int page, int row)
{
    return row >= 0 && row < nf_keys_rows(page) ? &k_pages[page].rows[row] : NULL;
}

const char *nf_keys_page_name(int page)
{
    return page >= 0 && page < NF_KEY_PAGES ? k_pages[page].name : "";
}

/* ---- mkb.ini's lines ---------------------------------------------------- */

static const char *line_end(const char *p)
{
    while (*p && *p != '\n')
        p++;
    return p;
}

/* The page of a "[section]" line, -1 for any other section, -2 if it is none. */
static int section_of(const char *p, const char *e)
{
    int i;

    while (p < e && (*p == ' ' || *p == '\t'))
        p++;
    if (p == e || *p != '[')
        return -2;
    p++;
    for (i = 0; i < NF_KEY_PAGES; i++) {
        size_t n = strlen(k_pages[i].sec);
        if ((size_t)(e - p) > n && !strncmp(p, k_pages[i].sec, n) && p[n] == ']')
            return i;
    }
    return -1;
}

/* Whether the line p..e is the "[*]" heading, the section every title reads. */
static int section_all(const char *p, const char *e)
{
    while (p < e && (*p == ' ' || *p == '\t'))
        p++;
    return e - p >= 3 && !strncmp(p, "[*]", 3);
}

/* A "key = value" line: its key, and where its value begins and ends. */
static int line_key(const char *p, const char *e, char *key, size_t cap, const char **val, const char **end)
{
    const char *eq, *k;
    size_t n;

    while (p < e && (*p == ' ' || *p == '\t'))
        p++;
    for (eq = p; eq < e && *eq != '=' && *eq != '#' && *eq != ';'; eq++)
        ;
    if (eq == e || *eq != '=' || eq == p)
        return 0;
    for (k = eq; k > p && (k[-1] == ' ' || k[-1] == '\t'); k--)
        ;
    n = (size_t)(k - p);
    if (!n || n >= cap)
        return 0;
    memcpy(key, p, n);
    key[n] = 0;
    for (p = eq + 1; p < e && (*p == ' ' || *p == '\t'); p++)
        ;
    *val = p;
    while (p < e && *p != '#' && *p != ';' && *p != '\r' && *p != '\n')
        p++;
    while (p > *val && (p[-1] == ' ' || p[-1] == '\t'))
        p--;
    *end = p;
    return 1;
}

void nf_keys_parse(const char *txt, int only)
{
    const char *p = txt, *e;
    int pg = -1;

    if (only < 0)
        memset(s_bound, 0, sizeof s_bound);
    else if (only < NF_KEY_PAGES)
        memset(s_bound[only], 0, sizeof s_bound[only]);
    for (; p && *p; p = *e ? e + 1 : e) {
        const char *v, *ve;
        char key[32];
        int h, r, slot = 0;

        e = line_end(p);
        if ((h = section_of(p, e)) != -2) {
            pg = h;
            continue;
        }
        if (pg < 0 || (only >= 0 && pg != only) || !line_key(p, e, key, sizeof key, &v, &ve))
            continue;
        for (r = 0; r < k_pages[pg].n && strcmp(key, k_pages[pg].rows[r].key); r++)
            ;
        if (r == k_pages[pg].n)
            continue;
        while (v < ve && slot < NF_KEY_SLOTS) {
            const char *c = v;
            size_t n;
            while (c < ve && *c != ',')
                c++;
            for (n = (size_t)(c - v); n && (v[n - 1] == ' ' || v[n - 1] == '\t'); n--)
                ;
            if (n && n < NF_KEY_NAME) {
                memcpy(s_bound[pg][r][slot], v, n);
                s_bound[pg][r][slot][n] = 0;
                slot++;
            }
            for (v = c < ve ? c + 1 : c; v < ve && (*v == ' ' || *v == '\t'); v++)
                ;
        }
    }
}

const char *nf_keys_get(int page, int row, int slot)
{
    if (!nf_keys_row(page, row) || slot < 0 || slot >= NF_KEY_SLOTS)
        return "";
    return s_bound[page][row][slot];
}

int nf_keys_count(int page, int row)
{
    int n = 0;

    while (n < NF_KEY_SLOTS && nf_keys_get(page, row, n)[0])
        n++;
    return n;
}

int nf_keys_take(int page, int row, int col, const char *tok)
{
    char (*keys)[NF_KEY_NAME], aimed[NF_KEY_NAME];
    int s, j, n;

    if (!nf_keys_row(page, row) || !tok || !tok[0])
        return col;
    keys = s_bound[page][row];
    /* The zoom acts while aiming: its wheel is the aim+ one, which leaves the
     * plain wheel to the weapons. */
    if (!strncmp(tok, "wheel", 5) && strstr(k_pages[page].rows[row].key, "zoom")) {
        snprintf(aimed, sizeof aimed, "aim+%s", tok);
        tok = aimed;
    }
    n = nf_keys_count(page, row);
    if (col > n)
        col = n;
    if (col >= NF_KEY_SLOTS)
        col = NF_KEY_SLOTS - 1;
    for (j = 0; j < n; j++)
        if (j != col && !strcmp(keys[j], tok)) {
            for (s = j; s + 1 < NF_KEY_SLOTS; s++)
                strcpy(keys[s], keys[s + 1]);
            keys[NF_KEY_SLOTS - 1][0] = 0;
            if (j < col)
                col--;
            break;
        }
    snprintf(keys[col], NF_KEY_NAME, "%s", tok);
    return col;
}

void nf_keys_clear(int page, int row, int col)
{
    char (*keys)[NF_KEY_NAME];
    int s;

    if (!nf_keys_row(page, row) || col < 0 || col >= NF_KEY_SLOTS)
        return;
    keys = s_bound[page][row];
    for (s = col; s + 1 < NF_KEY_SLOTS; s++)
        strcpy(keys[s], keys[s + 1]);
    keys[NF_KEY_SLOTS - 1][0] = 0;
}

int nf_keys_also(int page, int row, const char *tok)
{
    int r, s;

    for (r = 0; r < nf_keys_rows(page); r++)
        for (s = 0; s < NF_KEY_SLOTS; s++)
            if (r != row && tok && !strcmp(s_bound[page][r][s], tok))
                return r;
    return -1;
}

static void keys_value(int pg, int r, char *out, size_t cap)
{
    int s;

    out[0] = 0;
    for (s = 0; s < NF_KEY_SLOTS && s_bound[pg][r][s][0]; s++) {
        strncat(out, s ? ", " : "", cap - strlen(out) - 1);
        strncat(out, s_bound[pg][r][s], cap - strlen(out) - 1);
    }
}

/* Lines of a page's controls that the file does not have yet, placed after
 * the section's last line that is not blank. */
static size_t keys_missing(char *out, size_t n, int pg, char seen[NF_KEY_PAGES][KEY_ROWS][2], const char *eol)
{
    char text[1024];
    size_t at = n, tn;
    int r, k;

    text[0] = 0;
    for (r = 0; r < k_pages[pg].n; r++)
        for (k = 0; k < 2; k++) {
            const char *key = k ? k_pages[pg].rows[r].key2 : k_pages[pg].rows[r].key;
            char val[128];
            if (!key || seen[pg][r][k])
                continue;
            keys_value(pg, r, val, sizeof val);
            snprintf(text + strlen(text), sizeof text - strlen(text), "%s = %s%s", key, val, eol);
        }
    if (!text[0])
        return n;
    while (at && (out[at - 1] == '\n' || out[at - 1] == '\r'))
        at--;
    while (at < n && out[at] != '\n')
        at++;
    if (at < n)
        at++;
    tn = strlen(text);
    memmove(out + at + tn, out + at, n - at);
    memcpy(out + at, text, tn);
    return n + tn;
}

char *nf_keys_merge(const char *in)
{
    size_t cap = strlen(in) + 16384, n = 0;
    char *out = (char *)malloc(cap);
    char seen[NF_KEY_PAGES][KEY_ROWS][2];
    const char *eol = strstr(in, "\r\n") ? "\r\n" : "\n", *p = in, *e;
    int pg = -1, had[NF_KEY_PAGES] = { 0, 0 }, i;

    if (!out)
        return NULL;
    memset(seen, 0, sizeof seen);
    for (; *p; p = e) {
        const char *v, *ve;
        char key[32], val[128];
        int h, r, k, found = 0;

        e = line_end(p);
        if (*e)
            e++;
        if ((h = section_of(p, e)) != -2) {
            if (pg >= 0)
                n = keys_missing(out, n, pg, seen, eol);
            pg = h;
            if (h >= 0)
                had[h] = 1;
        } else if (pg >= 0 && line_key(p, e, key, sizeof key, &v, &ve)) {
            for (r = 0; r < k_pages[pg].n && !found; r++) {
                const NfKeyRow *row = &k_pages[pg].rows[r];
                k = row->key2 && !strcmp(key, row->key2);
                if (k || !strcmp(key, row->key)) {
                    found = 1;
                    seen[pg][r][k] = 1;
                    keys_value(pg, r, val, sizeof val);
                }
            }
            if (found && (strlen(val) != (size_t)(ve - v) || memcmp(val, v, (size_t)(ve - v)))) {
                const char *tail = ve;
                size_t len = strlen(val), head = (size_t)(v - p);
                while (tail < e && (*tail == ' ' || *tail == '\t'))
                    tail++;
                memcpy(out + n, p, head);
                n += head;
                memcpy(out + n, val, len);
                n += len;
                if (*tail == '#' || *tail == ';') {
                    size_t gap = (size_t)(tail - v) > len ? (size_t)(tail - v) - len : 1;
                    memset(out + n, ' ', gap);
                    n += gap;
                }
                memcpy(out + n, tail, (size_t)(e - tail));
                n += (size_t)(e - tail);
                continue;
            }
        }
        memcpy(out + n, p, (size_t)(e - p));
        n += (size_t)(e - p);
    }
    if (pg >= 0)
        n = keys_missing(out, n, pg, seen, eol);
    if (n && out[n - 1] != '\n') {
        memcpy(out + n, eol, strlen(eol));
        n += strlen(eol);
    }
    for (i = 0; i < NF_KEY_PAGES; i++)
        if (!had[i]) {
            n += (size_t)sprintf(out + n, "%s[%s]%s", eol, k_pages[i].sec, eol);
            n = keys_missing(out, n, i, seen, eol);
        }
    out[n] = 0;
    return out;
}

/* ---- The [*] section ----------------------------------------------------- */

void nf_keys_all_get(const char *txt, const char *name, char *out, size_t cap)
{
    const char *p, *e, *v, *ve;
    char key[32];
    int in = 0;

    out[0] = 0;
    for (p = txt; p && *p; p = *e ? e + 1 : e) {
        e = line_end(p);
        if (section_of(p, e) != -2)
            in = section_all(p, e);
        else if (in && line_key(p, e, key, sizeof key, &v, &ve) && !_stricmp(key, name)
                && (size_t)(ve - v) < cap) {
            memcpy(out, v, (size_t)(ve - v));
            out[ve - v] = 0;
        }
    }
}

char *nf_keys_all_put(const char *in, const char *name, const char *val)
{
    char *out, key[32];
    const char *eol, *p, *e, *v, *ve, *at = NULL;
    size_t n = 0, vl = strlen(val);
    int sec = 0, done = 0;

    eol = strstr(in, "\r\n") ? "\r\n" : "\n";
    if ((out = (char *)malloc(strlen(in) + strlen(name) + vl + 32)) == NULL)
        return NULL;
    for (p = in; *p; p = e) {
        e = line_end(p);
        if (*e)
            e++;
        if (section_of(p, e) != -2) {
            sec = section_all(p, e);
            if (sec && !at)
                at = e;
        } else if (sec && !done && line_key(p, e, key, sizeof key, &v, &ve) && !_stricmp(key, name)) {
            memcpy(out + n, p, (size_t)(v - p));
            n += (size_t)(v - p);
            memcpy(out + n, val, vl);
            n += vl;
            memcpy(out + n, ve, (size_t)(e - ve));
            n += (size_t)(e - ve);
            done = 1;
            continue;
        }
        memcpy(out + n, p, (size_t)(e - p));
        n += (size_t)(e - p);
    }
    out[n] = 0;
    if (!done) {
        /* Under the heading, or a new [*] at the top. */
        size_t head = at ? (size_t)(at - in) : 0;
        char line[160];
        int ln = snprintf(line, sizeof line, "%s%s%s = %s%s", at ? "" : "[*]", at ? "" : eol,
                          name, val, eol);
        memmove(out + head + ln, out + head, n - head + 1);
        memcpy(out + head, line, (size_t)ln);
    }
    return out;
}

/* ---- The file ------------------------------------------------------------ */

char *nf_keys_file_read(const char *path)
{
    FILE *f = path ? fopen(path, "rb") : NULL;
    char *t = NULL;
    long n;

    if (!f)
        return NULL;
    if (!fseek(f, 0, SEEK_END) && (n = ftell(f)) >= 0 && !fseek(f, 0, SEEK_SET)
            && (t = (char *)malloc((size_t)n + 1)) != NULL) {
        if (fread(t, 1, (size_t)n, f) != (size_t)n) {
            free(t);
            t = NULL;
        } else {
            t[n] = 0;
        }
    }
    fclose(f);
    return t;
}

int nf_keys_file_write(const char *path, const char *text)
{
    char tmp[MAX_PATH + 8];
    FILE *f;
    int ok = 0;

    if (!path || !text || snprintf(tmp, sizeof tmp, "%s.tmp", path) >= (int)sizeof tmp)
        return 0;
    if ((f = fopen(tmp, "wb")) != NULL) {
        ok = fwrite(text, 1, strlen(text), f) == strlen(text);
        ok = !fclose(f) && ok;
        ok = ok && MoveFileExA(tmp, path, MOVEFILE_REPLACE_EXISTING);
        if (!ok)
            DeleteFileA(tmp);
    }
    return ok;
}

/* ---- Key names ----------------------------------------------------------- */

void nf_keys_label(const char *tok, char *out, size_t cap)
{
    size_t i;
    unsigned vk = 0;

    out[0] = 0;
    if (!tok || !tok[0] || !cap)
        return;
    for (i = 0; i < NNAMES; i++)
        if (!_stricmp(tok, k_names[i].name)) {
            if (k_names[i].label) {
                snprintf(out, cap, "%s", k_names[i].label);
                return;
            }
            vk = k_names[i].vk;
        }
    if (!vk && tok[1] == 0 && isalnum((unsigned char)tok[0]))
        vk = (unsigned)toupper((unsigned char)tok[0]);
    if (vk && GetKeyNameTextA((LONG)(MapVirtualKeyA(vk, MAPVK_VK_TO_VSC) << 16), out, (int)cap))
        return;
    snprintf(out, cap, "%s", tok);
    for (i = 0; out[i]; i++)
        out[i] = (char)toupper((unsigned char)out[i]);
}

const char *nf_keys_vk_token(unsigned vk)
{
    static char b[12];
    size_t i;

    if ((vk >= 'A' && vk <= 'Z') || (vk >= '0' && vk <= '9')) {
        b[0] = (char)(vk >= 'A' ? vk + 32 : vk);
        b[1] = 0;
        return b;
    }
    if (vk >= VK_F1 && vk <= VK_F12) {
        snprintf(b, sizeof b, "f%u", vk - VK_F1 + 1);
        return b;
    }
    if (vk >= VK_NUMPAD0 && vk <= VK_NUMPAD9) {
        snprintf(b, sizeof b, "numpad%u", vk - VK_NUMPAD0);
        return b;
    }
    for (i = 0; i < NNAMES; i++)
        if (k_names[i].vk && k_names[i].vk == vk)
            return k_names[i].name;
    return NULL;
}

int nf_keys_reserved(const char *tok)
{
    return tok && (!strcmp(tok, "f9") || !strcmp(tok, "f11"));
}

/* Typing. A key types when it gives a character on the keyboard's layout
 * (Shift, Caps Lock and Alt Gr as held), printable ASCII, or is Backspace
 * or Enter; Escape and Tab never do. */
static HKL typing_layout(void)
{
    return GetKeyboardLayout(GetWindowThreadProcessId(GetForegroundWindow(), NULL));
}

static char key_char(unsigned vk, const BYTE *state, HKL hkl)
{
    WCHAR w[4];

    if (vk == VK_BACK)
        return '\b';
    if (vk == VK_RETURN)
        return '\r';
    if (vk == VK_ESCAPE || vk == VK_TAB || (vk >= VK_SHIFT && vk <= VK_MENU)
            || (vk >= VK_LSHIFT && vk <= VK_RMENU) || vk == VK_LWIN || vk == VK_RWIN
            || vk < 8 || vk == VK_CAPITAL)
        return 0;
    /* flag 4: the layout's dead keys keep their state */
    if (ToUnicodeEx(vk, MapVirtualKeyExW(vk, MAPVK_VK_TO_VSC, hkl), state, w, 4, 4, hkl) == 1
            && w[0] >= 0x20 && w[0] < 0x7F)
        return (char)w[0];
    return 0;
}

static void typing_state(BYTE state[256])
{
    memset(state, 0, 256);
    if (GetAsyncKeyState(VK_SHIFT) < 0)
        state[VK_SHIFT] = 0x80;
    if (GetKeyState(VK_CAPITAL) & 1)
        state[VK_CAPITAL] = 1;
    if (GetAsyncKeyState(VK_RMENU) < 0)
        state[VK_CONTROL] = state[VK_MENU] = 0x80;
}

static int game_in_front(void)
{
    DWORD pid = 0;
    GetWindowThreadProcessId(GetForegroundWindow(), &pid);
    return pid == GetCurrentProcessId();
}

int nf_keys_type(char *out, int cap)
{
    static unsigned char was[256];
    static DWORD last;
    DWORD now = GetTickCount();
    int fresh = now - last > 250, n = 0, front = game_in_front();
    unsigned vk;
    BYTE state[256];
    HKL hkl = typing_layout();

    last = now;
    typing_state(state);
    for (vk = 8; vk < 256; vk++) {
        int down = GetAsyncKeyState((int)vk) < 0;
        char c;
        if (down && !was[vk] && !fresh && front && n < cap && (c = key_char(vk, state, hkl)) != 0)
            out[n++] = c;
        was[vk] = (unsigned char)down;
    }
    return n;
}

int nf_keys_types(const char *tok)
{
    unsigned vk;
    BYTE state[256];
    HKL hkl = typing_layout();
    const char *t;

    typing_state(state);
    for (vk = 8; vk < 256; vk++)
        if (GetAsyncKeyState((int)vk) < 0 && (t = nf_keys_vk_token(vk)) != NULL
                && !_stricmp(t, tok) && key_char(vk, state, hkl))
            return 1;
    return 0;
}

int nf_keys_typing_held(void)
{
    unsigned vk;
    BYTE state[256];
    HKL hkl = typing_layout();

    typing_state(state);
    for (vk = 8; vk < 256; vk++)
        if (GetAsyncKeyState((int)vk) < 0 && key_char(vk, state, hkl))
            return 1;
    return 0;
}
