/* nf_pad -- see nf_pad.h. */
#define _CRT_SECURE_NO_WARNINGS
#include "nf_pad.h"
#include "nf_keys.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const NfPadButton k_buttons[NF_PB_COUNT] = {
    { "up", "D-pad up", 0 }, { "down", "D-pad down", 1 }, { "left", "D-pad left", 2 },
    { "right", "D-pad right", 3 }, { "back", "Back", 5 }, { "l3", "LS click", 6 },
    { "r3", "RS click", 7 }, { "a", "A", 16 }, { "b", "B", 17 }, { "x", "X", 18 },
    { "y", "Y", 19 }, { "black", "RB (Black)", 20 }, { "white", "LB (White)", 21 },
    { "lt", "LT", 22 }, { "rt", "RT", 23 },
};

/* The labels the controller setup shows, in the game's words. */
static const NfPadAction k_actions[NF_PA_COUNT] = {
    { "fire", "Fire", "Fire" }, { "altfire", "Alt Fire", "Alt. Fire" },
    { "aim", "Manual Aim", "Manual Aim" }, { "jump", "Jump", "Jump" },
    { "crouch", "Crouch", "Crouch" }, { "use", "Use", "Action" }, { "reload", "Reload", "Reload" },
    { "vision", "Vision Mode", "Vision Mode" }, { "nextweapon", "Next Weapon", "Next Weapon" },
    { "prevweapon", "Previous Weapon", "Prev Weapon" }, { "nextgadget", "Next Gadget", "Next Gadget" },
    { "prevgadget", "Previous Gadget", "Prev Gadget" }, { "zoomin", "Zoom In (scope)", "Zoom In" },
    { "zoomout", "Zoom Out (scope)", "Zoom Out" },
};

/* The game's layouts with sticks of their own: Classic Bond moves and turns
 * on the left stick, NightFire moves and strafes, Dr. No turns on the left
 * and moves on the right, GoldenEye moves and strafes and looks with the
 * right stick's other axis. */
static const struct { int layout; const char *label, *key; } k_sticks[NF_PAD_STICKS] = {
    { 7, "Classic Bond", "classic bond" }, { 0, "NightFire", "nightfire" },
    { 4, "Dr. No", "dr. no" }, { 6, "GoldenEye", "goldeneye" },
};

/* The driving image's buttons (drivecfg), as mkb.ini's driving keys name them. */
static const struct { const char *key, *label; int target; } k_drive[NF_PD_COUNT] = {
    { "accelerate", "Accelerate", NF_PB_RT }, { "brake", "Brake", NF_PB_LT },
    { "fire", "Fire", NF_PB_A }, { "handbrake", "Handbrake", NF_PB_B },
    { "gadget", "Use gadget", NF_PB_X }, { "camera", "Camera view", NF_PB_Y },
    { "prevweapon", "Previous weapon", NF_PB_WHITE }, { "nextweapon", "Next weapon", NF_PB_BLACK },
};

static int s_bind[NF_PA_COUNT][NF_PAD_SLOTS];
static int s_dbind[NF_PD_COUNT][NF_PAD_SLOTS];
static int s_sticks, s_active;

const NfPadAction *nf_pad_action(int a) { return a >= 0 && a < NF_PA_COUNT ? &k_actions[a] : NULL; }
const NfPadButton *nf_pad_button(int b) { return b >= 0 && b < NF_PB_COUNT ? &k_buttons[b] : NULL; }

int nf_pad_button_of_bit(unsigned bit)
{
    int b;

    for (b = 0; b < NF_PB_COUNT; b++)
        if (k_buttons[b].bit == bit)
            return b;
    return -1;
}

int nf_pad_sticks(void) { return s_sticks; }
int nf_pad_sticks_layout(int i) { return k_sticks[i >= 0 && i < NF_PAD_STICKS ? i : 0].layout; }
const char *nf_pad_sticks_label(int i) { return k_sticks[i >= 0 && i < NF_PAD_STICKS ? i : 0].label; }
void nf_pad_set_sticks(int i) { s_sticks = i >= 0 && i < NF_PAD_STICKS ? i : 0; }
int nf_pad_active(void) { return s_active; }
void nf_pad_set_active(int on) { s_active = on != 0; }

int nf_pad_drive_target(int a) { return a >= 0 && a < NF_PD_COUNT ? k_drive[a].target : -1; }
int nf_pad_rows(int page) { return page ? NF_PD_COUNT : NF_PA_COUNT; }

const char *nf_pad_label(int page, int a)
{
    if (a < 0 || a >= nf_pad_rows(page))
        return NULL;
    return page ? k_drive[a].label : k_actions[a].label;
}

static int (*binds(int page))[NF_PAD_SLOTS]
{
    return page ? s_dbind : s_bind;
}

int nf_pad_pget(int page, int a, int slot)
{
    return a >= 0 && a < nf_pad_rows(page) && slot >= 0 && slot < NF_PAD_SLOTS ? binds(page)[a][slot] : -1;
}

void nf_pad_pset(int page, int a, int slot, int button)
{
    int (*b)[NF_PAD_SLOTS] = binds(page), s;

    if (a < 0 || a >= nf_pad_rows(page) || slot < 0 || slot >= NF_PAD_SLOTS)
        return;
    if (button < 0) {                       /* the later one moves up */
        for (s = slot; s + 1 < NF_PAD_SLOTS; s++)
            b[a][s] = b[a][s + 1];
        b[a][NF_PAD_SLOTS - 1] = -1;
        return;
    }
    for (s = 0; s < NF_PAD_SLOTS; s++)      /* once per action */
        if (s != slot && b[a][s] == button)
            return;
    for (s = 0; s < slot && b[a][s] >= 0; s++)
        ;
    b[a][s] = button;
}

int nf_pad_get(int action, int slot) { return nf_pad_pget(0, action, slot); }
void nf_pad_set(int action, int slot, int button) { nf_pad_pset(0, action, slot, button); }

unsigned nf_pad_mask(int action)
{
    unsigned m = 0;
    int s;

    for (s = 0; s < NF_PAD_SLOTS; s++)
        if (nf_pad_get(action, s) >= 0)
            m |= 1u << k_buttons[s_bind[action][s]].bit;
    return m;
}

/* Classic Bond's buttons (sub_000DE720, layout 7), so a codename turned to
 * Custom plays on as it did with the layout most start with. */
void nf_pad_defaults(void)
{
    static const struct { int a, b1, b2; } d[] = {
        { NF_PA_FIRE, NF_PB_RT, -1 }, { NF_PA_ALTFIRE, NF_PB_BLACK, -1 }, { NF_PA_AIM, NF_PB_LT, -1 },
        { NF_PA_JUMP, NF_PB_Y, -1 }, { NF_PA_CROUCH, NF_PB_X, -1 }, { NF_PA_USE, NF_PB_A, -1 },
        { NF_PA_RELOAD, NF_PB_A, -1 }, { NF_PA_VISION, NF_PB_WHITE, -1 },
        { NF_PA_NEXTWPN, NF_PB_DOWN, NF_PB_B }, { NF_PA_PREVWPN, NF_PB_UP, -1 },
        { NF_PA_NEXTGAD, NF_PB_RIGHT, -1 }, { NF_PA_PREVGAD, NF_PB_LEFT, -1 },
        { NF_PA_ZOOMIN, NF_PB_UP, -1 }, { NF_PA_ZOOMOUT, NF_PB_DOWN, -1 },
    };
    size_t i;

    memset(s_bind, 0xFF, sizeof s_bind);
    for (i = 0; i < sizeof d / sizeof d[0]; i++) {
        s_bind[d[i].a][0] = d[i].b1;
        s_bind[d[i].a][1] = d[i].b2;
    }
    s_sticks = 0;
    s_active = 0;
    memset(s_dbind, 0xFF, sizeof s_dbind);
    for (i = 0; i < NF_PD_COUNT; i++)
        s_dbind[i][0] = k_drive[i].target;
}

static const char *pad_path(void)
{
    const char *p = getenv("NF_PAD_INI");
    return p && *p ? p : "pad.ini";
}

static char *trim(char *s)
{
    char *e;

    while (*s == ' ' || *s == '\t')
        s++;
    for (e = s + strlen(s); e > s && (e[-1] == ' ' || e[-1] == '\t' || e[-1] == '\r' || e[-1] == '\n'); e--)
        ;
    *e = 0;
    return s;
}

void nf_pad_load(void)
{
    char *txt = nf_keys_file_read(pad_path()), *line, *next;
    int in_custom = 0, a, b, s;   /* 1 [custom], 2 [driving] */

    nf_pad_defaults();
    if (!txt)
        return;
    for (line = txt; line && *line; line = next) {
        char *eq, *key, *val, *c;
        next = strchr(line, '\n');
        if (next)
            *next++ = 0;
        if ((c = strchr(line, '#')) != NULL)
            *c = 0;
        line = trim(line);
        if (*line == '[') {
            in_custom = !_strnicmp(line, "[custom]", 8) ? 1 : !_strnicmp(line, "[driving]", 9) ? 2 : 0;
            continue;
        }
        if (!in_custom || (eq = strchr(line, '=')) == NULL)
            continue;
        *eq = 0;
        key = trim(line);
        val = trim(eq + 1);
        if (in_custom == 2) {
            for (a = 0; a < NF_PD_COUNT && _stricmp(key, k_drive[a].key); a++)
                ;
            if (a == NF_PD_COUNT)
                continue;
            s_dbind[a][0] = s_dbind[a][1] = -1;
            for (s = 0, c = strtok(val, ","); c && s < NF_PAD_SLOTS; c = strtok(NULL, ",")) {
                c = trim(c);
                for (b = 0; b < NF_PB_COUNT && _stricmp(c, k_buttons[b].key); b++)
                    ;
                if (b < NF_PB_COUNT)
                    s_dbind[a][s++] = b;
            }
            continue;
        }
        if (!_stricmp(key, "active")) {
            s_active = !_stricmp(val, "yes") || !strcmp(val, "1");
            continue;
        }
        if (!_stricmp(key, "sticks")) {
            for (s = 0; s < NF_PAD_STICKS; s++)
                if (!_stricmp(val, k_sticks[s].key) || !_stricmp(val, k_sticks[s].label))
                    s_sticks = s;
            continue;
        }
        for (a = 0; a < NF_PA_COUNT && _stricmp(key, k_actions[a].key); a++)
            ;
        if (a == NF_PA_COUNT)
            continue;
        s_bind[a][0] = s_bind[a][1] = -1;
        for (s = 0, c = strtok(val, ","); c && s < NF_PAD_SLOTS; c = strtok(NULL, ",")) {
            c = trim(c);
            for (b = 0; b < NF_PB_COUNT && _stricmp(c, k_buttons[b].key); b++)
                ;
            if (b < NF_PB_COUNT)
                s_bind[a][s++] = b;
        }
    }
    free(txt);
}

int nf_pad_save(void)
{
    char text[2048];
    size_t n;
    int a, s;

    n = (size_t)snprintf(text, sizeof text,
                         "# The controller layout \"Custom\": changed in the game's Settings > Controls,\n"
                         "# which also chooses it. Another layout chosen in a codename's Controller\n"
                         "# Setup (or the pause menu's Controls) sets active to no.\n"
                         "# Buttons: a b x y black white lt rt up down left right back l3 r3, up to two\n"
                         "# per action. sticks: Classic Bond, NightFire, Dr. No or GoldenEye.\n"
                         "[custom]\nactive = %s\nsticks = %s\n", s_active ? "yes" : "no", k_sticks[s_sticks].label);
    for (a = 0; a < NF_PA_COUNT && n < sizeof text; a++) {
        n += (size_t)snprintf(text + n, sizeof text - n, "%-10s =", k_actions[a].key);
        for (s = 0; s < NF_PAD_SLOTS && n < sizeof text; s++)
            if (s_bind[a][s] >= 0)
                n += (size_t)snprintf(text + n, sizeof text - n, "%s %s", s ? "," : "", k_buttons[s_bind[a][s]].key);
        if (n < sizeof text)
            n += (size_t)snprintf(text + n, sizeof text - n, "\n");
    }
    if (n < sizeof text)
        n += (size_t)snprintf(text + n, sizeof text - n,
                              "\n# The driving missions, always: the buttons that press each action.\n[driving]\n");
    for (a = 0; a < NF_PD_COUNT && n < sizeof text; a++) {
        n += (size_t)snprintf(text + n, sizeof text - n, "%-10s =", k_drive[a].key);
        for (s = 0; s < NF_PAD_SLOTS && n < sizeof text; s++)
            if (s_dbind[a][s] >= 0)
                n += (size_t)snprintf(text + n, sizeof text - n, "%s %s", s ? "," : "", k_buttons[s_dbind[a][s]].key);
        if (n < sizeof text)
            n += (size_t)snprintf(text + n, sizeof text - n, "\n");
    }
    return nf_keys_file_write(pad_path(), text);
}
