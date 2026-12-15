/**
 * Manual function overrides for Driving.xbe (nightfire_driving.exe)
 *
 * Same rules as manual_main.c, with Driving.xbe's addresses: a fix says
 * "both modes" in its body, an enhancement asks nf_enhanced() first.
 */

#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "recomp_types.h"
#include "recomp_funcs.h"
#include "nf_pad.h"
#include "nf_keys.h"

typedef void (*recomp_func_t)(void);

/* Direct mouse look in the gun passages (Alpine Escape's opening, Paris
 * Prelude), the way the main game's mouse turns: the view turns by the mouse
 * counts since the last frame, sensitivity * 0.022 degrees per count, with no
 * stick, ramp or smoothing in between. The pad keeps its own path untouched.
 *
 * sub_000857D0 runs the aiming camera: it eases the pitch [cam+0x1E8] and the
 * yaw [cam+0x1EC] (both in turns, 1.0 = 360 degrees; yaw grows to the right,
 * pitch downward) toward where the right stick steers them, then hands both to
 * sub_00083190 (this, limits, &pitch, &yaw), which clamps them to the
 * passage's range. The mouse is added just before that clamp, so the title's
 * limits hold for it too. Free driving uses another camera and never gets
 * here, so the mouse aims only where the stick does. The clamp runs twice a
 * frame; the second call finds no counts left. */
extern void sub_00083190_gen(void);
extern void sub_00051B40_gen(void);
int mkb_mouse_look(double *yaw_deg, double *pitch_deg);  /* xboxrecomp mkb_input.h */
int mkb_action(const char *name);                         /* xboxrecomp mkb_input.h */
int nf_enhanced(void);  /* main.c: 0 in the original mode, where every
                         * enhancement below calls the title's code only */

static unsigned s_input_frame;   /* sub_00051B40 calls, pad 1 */
static unsigned s_gun_frame;     /* s_input_frame when the gun camera last ran */
static int s_mouse_leads;        /* the mouse moved last, not the right stick */

/* Auto aim: before the clamp, sub_000857D0 also eases the gun toward a target
 * it picks itself (the camera's maxAutoaimYaw/Pitch, autoaimInterpolSpeed)
 * and zeroes the stick's turn speeds while it does. A mouse aims by itself,
 * as in the main game: while it leads, the gun starts each frame from where
 * the last one left it, plus the mouse, so nothing else turns it. The right
 * stick hands the gun back to the title. */
static uint32_t s_last_cam;
static float s_last_pitch, s_last_yaw;

/* The very first Paris Prelude, played before a profile exists, aims by
 * itself by design: the game hands it auto aim whatever a profile would say.
 * The mouse then turns the view, but does not take the gun over from auto
 * aim, and holds still while the camera zooms in on a target by itself:
 * sub_000857D0 aims it at the object in [cam+0x150] for as long as one is
 * there (eased in over [cam+0x174] frames, counted down in [cam+0x170]),
 * however soon a shot ends it. Told by the launch data the main game passes
 * (the handoff's RECOMP_LAUNCH_DATA_FILE): +0x480 holds 999 there, a
 * profile's slot otherwise (measured: 999 on a first start, 2 with a
 * profile). */
static int race_autoaim_forced(void)
{
    static int v = -1;
    if (v < 0) {
        const char *f = getenv("RECOMP_LAUNCH_DATA_FILE");
        FILE *h = f && *f ? fopen(f, "rb") : NULL;
        unsigned char b[4];
        v = 0;
        if (h) {
            if (fseek(h, 0x480, SEEK_SET) == 0 && fread(b, 1, 4, h) == 4)
                v = (b[0] | b[1] << 8 | b[2] << 16 | (uint32_t)b[3] << 24) == 999;
            fclose(h);
        }
    }
    return v;
}

void sub_00083190(void)
{
    uint32_t cam = g_ecx, pitch = MEM32(g_esp + 8), yaw = MEM32(g_esp + 12);
    double dyaw = 0.0, dpitch = 0.0;

    if (!nf_enhanced()) {
        sub_00083190_gen();
        return;
    }
    s_gun_frame = s_input_frame;
    if (!mkb_mouse_look(&dyaw, &dpitch) || race_autoaim_forced()) {
        s_mouse_leads = 0;
        if (race_autoaim_forced() && MEM32(cam + 0x150))
            dyaw = dpitch = 0.0;   /* zoomed in on a target: the counts are dropped */
    } else if (dyaw != 0.0 || dpitch != 0.0)
        s_mouse_leads = 1;
    if (pitch && yaw) {
        if (s_mouse_leads && cam == s_last_cam) {
            MEMF(yaw) = s_last_yaw;
            MEMF(pitch) = s_last_pitch;
        }
        MEMF(yaw) += (float)(dyaw / 360.0);
        MEMF(pitch) -= (float)(dpitch / 360.0);
    }
    sub_00083190_gen();
    if (pitch && yaw) {
        s_last_cam = cam;
        s_last_yaw = MEMF(yaw);
        s_last_pitch = MEMF(pitch);
    }
}

/* The keys on the gun. The gun passages read the pad through a layout of
 * their own (race.viv's data\Control\povcfg0-7.def, one per controller
 * scheme), not drivecfg.def's: no gas, brake or gadget there, and the same
 * button means another thing from scheme to scheme -- A reloads in most, the
 * D-pad and B switch guns in some and zoom in others. mkb.ini's driving keys
 * press the car's buttons, so on the gun they keep their meaning, not their
 * button: while the gun camera runs, the buttons that only the keys pressed
 * are let go, and each key's action presses the button the scheme in use
 * gives that action -- fire (+attack), scope (+attack2), the previous and
 * next weapon (white and black, as in drivecfg.def: TOGGLESECONDARYUP and
 * DOWN) and look back (the gun turns round, CAMSPIN). The pad keeps its own
 * buttons; Start stays the pause. Only once the gun's layout is in (for its
 * first frames the camera runs on the car's, which has the gas) and not
 * under a menu.
 *
 * sub_00051B40 copies a pad's state into the device's channels at
 * [dev+0x0C], 4 bytes each: the four sticks, the eight analog buttons (A, B,
 * X, Y, black, white, left and right trigger) as 0..1, then the digital ones
 * in the pad's bit order (D-pad up, down, left, right, start, back, the left
 * and right thumb). The layout in use is the input manager's (0x1E45A0, its
 * per-port tables at +0x48, the port at 0x244520; sub_00051100): a count and
 * a list of channels 0x3C long, each a count and a list (+8) of triggers 0xC
 * long whose action id sits at +8. */
#define RACE_CHANNELS 20

static volatile unsigned short s_real_buttons;   /* race_pad_filter's last, port 0 */
static volatile unsigned char s_real_analog[8];
static volatile clock_t s_real_when;
static uint32_t s_race_menu;                      /* below: the in-race menus' object */

static int race_action_channel(int action)
{
    uint32_t port = MEM32(0x244520), map, list, c, t, n;
    int best = -1, fewest = 1 << 30;

    if (port >= 16 || (map = MEM32(0x1E45E8 + port * 4)) == 0 || (list = MEM32(map + 4)) == 0)
        return -1;
    for (c = 0; c < MEM32(map) && c < RACE_CHANNELS; c++) {
        uint32_t ch = list + c * 0x3C, trg = MEM32(ch + 8);
        int has = 0, other = 0;
        for (t = 0, n = MEM32(ch); trg && t < n && t < 32; t++) {
            if (MEM32(trg + t * 0xC + 8) == (uint32_t)action)
                has = 1;
            else
                other++;
        }
        if (has && other < fewest) {   /* the channel that does the least else */
            best = (int)c;
            fewest = other;
        }
    }
    return best;
}

static void race_gun_press(uint32_t cur, int action, int fallback)
{
    int c = race_action_channel(action);
    if (c < 4)
        c = fallback;
    if (c >= 4 && c < RACE_CHANNELS)
        MEMF(cur + c * 4) = 1.0f;
}

static void race_gun_keys(uint32_t cur)
{
    unsigned short rb = 0;
    unsigned char ra[8] = { 0 };
    int key[RACE_CHANNELS] = { 0 }, c;

    if ((s_race_menu && MEM8(s_race_menu + 0x2B0)) || race_action_channel(0x16) >= 0)
        return;                          /* a menu over the race, or the car's layout (gas) */
    if (s_real_when && clock() - s_real_when < CLOCKS_PER_SEC / 4) {
        rb = s_real_buttons;
        for (c = 0; c < 8; c++)
            ra[c] = s_real_analog[c];
    }
    for (c = 4; c < RACE_CHANNELS; c++) {
        int real = c < 12 ? ra[c - 4] != 0 : (rb >> (c - 12)) & 1;
        if (c == 16 || real || MEMF(cur + c * 4) == 0.0f)
            continue;                    /* Start, the pad's own, or not pressed */
        key[c] = 1;
        MEMF(cur + c * 4) = 0.0f;
    }
    if (mkb_action("attack"))
        race_gun_press(cur, 0x1F, 11);   /* FIRESECONDARY, the right trigger */
    if (mkb_action("attack2"))
        race_gun_press(cur, 0x38, 10);   /* AIMZOOMRIGHT, the left trigger */
    if (key[9])
        race_gun_press(cur, 0x22, -1);   /* white: TOGGLESECONDARYUP */
    if (key[8])
        race_gun_press(cur, 0x23, -1);   /* black: TOGGLESECONDARYDOWN */
    if (key[19])
        race_gun_press(cur, 0x32, -1);   /* right thumb (look back): CAMSPIN */
}

static void race_menu_mouse(uint32_t pad);

static void race_fov_apply(void);

void xbox_InputSetPadFilter(void (*filter)(unsigned long port, unsigned short *buttons,
                                           unsigned char analog[8]));   /* xboxrecomp xinput_xbox.h */
static void race_pad_filter(unsigned long port, unsigned short *buttons, unsigned char analog[8]);

/* The pause menu's driving controls (de_input below): shown, which, the
 * chosen line, listening, and the pad's button heard. */
static int s_de_edit, s_de_pad, s_de_focus, s_de_listen, s_de_pad_hit = -1;
static unsigned s_de_pad_prev;
static float s_de_hy;                    /* the tab's first text: our first line's height */
static int de_input(uint32_t pad);
static void de_pad_listen(unsigned short buttons, const unsigned char analog[8]);
static int de_tab(void);
static uint32_t de_str(int slot, const char *t);

/* 60 Hz on a European disc (enhanced, NF_PAL60 from main.c): the driving
 * image has the console's PAL-60 mode of its own -- video mode 3, beside 1
 * NTSC and 2 PAL (0x2445AC, from its arguments "ntsc", "pal", "pal60";
 * sub_00059920) -- and hands it to D3D here (0x243540). PAL stays PAL-60:
 * the European movies and texts at 60 Hz. */
extern void sub_00117D80_gen(void);

void sub_00117D80(void)
{
    sub_00117D80_gen();
    if (!nf_enhanced() || !getenv("NF_PAL60"))
        return;
    if (MEM32(0x243540) == 2)
        MEM32(0x243540) = 3;
}

void sub_00051B40(void)
{
    uint32_t dev = g_ecx, cur;

    sub_00051B40_gen();
    if (!nf_enhanced())
        return;
    {
        static int filter_on;
        if (!filter_on) {                   /* the next poll on, with pad.ini's buttons */
            filter_on = 1;
            nf_pad_load();
            xbox_InputSetPadFilter(race_pad_filter);
        }
    }
    race_fov_apply();
    if (!dev || MEM32(dev + 0x18) != 0)
        return;
    s_input_frame++;
    if ((cur = MEM32(dev + 0xC)) != 0 && (MEMF(cur + 8) != 0.0f || MEMF(cur + 12) != 0.0f))
        s_mouse_leads = 0;   /* the right stick, past its deadzone */
    if (s_input_frame - s_gun_frame <= 3 && (cur = MEM32(dev + 0xC)) != 0)
        race_gun_keys(cur);
    if ((cur = MEM32(dev + 0xC)) != 0 && !de_input(cur))
        race_menu_mouse(cur);
}

/* Auto aim on the crosshair: the aim object at 0x23E1B0 (sub_000CE620) keeps
 * the enemies near the crosshair as candidates (+0x30, count +0x70) and locks
 * the first one (+0x28); the crosshair and the aim point (+0x10, on screen
 * +0x20) then drift onto it while the gun holds still. Measured in Alpine
 * Escape: locked, the crosshair sat at 343/255 with the gun at rest; with the
 * list cleared it stays at the centre, 320/240, and the aim point straight
 * ahead. While the mouse leads on the gun, the list and the lock are cleared
 * around the update, so the gun hits where it points. */
extern void sub_000CE620_gen(void);

void sub_000CE620(void)
{
    const uint32_t aim = 0x23E1B0;
    int off = nf_enhanced() && s_mouse_leads && s_input_frame - s_gun_frame <= 3;

    if (off) {
        MEM32(aim + 0x28) = 0;
        MEM32(aim + 0x70) = 0;
    }
    sub_000CE620_gen();
    if (off) {
        MEM32(aim + 0x28) = 0;
        MEM32(aim + 0x70) = 0;
    }
}

/* The in-race menus' object (pause, mission end): sub_000E0140 updates it
 * every frame, sub_000DCC10 takes its FRONTENDACTIONs (0x41 up .. 0x49
 * invert): +0x470 the tab, 0 to 3, left and right turn it round; +0x474 the
 * entry on the first tab; +0x484 a question asked. */
extern void sub_000E0140_gen(void);
static uint32_t s_race_menu;

/* The mouse on that menu. It looks as the main game's pause menu does, 12
 * higher (clicks aimed at the tabs came at y 114 against the main game's
 * 128), and the click areas sit 4 above even that, which hit better in play;
 * the places measured there, in the menu's 640x480: tabs at y 120 to 136, x 84,
 * 199, 339 and 465 to 191, 331, 457 and 555; CONTINUE, RESTART and QUIT with
 * their feet at y 214, 245 and 277 around x 273 to 369; the question's YES
 * and NO 17 higher than measured there, at about y 210 to 222 and 241 to 254
 * (a click on NO's middle came at y 247; +0x484: 1 YES, 2 NO, NO first; up
 * and down swap them); the scheme's arrows at 84,152 24x34. A click becomes the D-pad
 * presses and the A that get there, one press every other poll through the
 * pad's channels at [dev+0x0C] (D-pad up +0x30, down +0x34, left +0x38,
 * right +0x3C, A +0x10), as the pad gives them. */
int xbox_FramebufferWindowPointer(int *x, int *y);   /* xboxrecomp video_player.h */
void mkb_pointer_show(void);                         /* xboxrecomp mkb_input.h */
int mkb_pointer_click(void);

static float race_squeeze(void)
{
    static float sq = -1.0f;
    if (sq < 0.0f) {
        const char *e = getenv("RECOMP_DISPLAY_ASPECT");
        float a = 0.0f, b = 0.0f;
        sq = 1.0f;
        if (e && sscanf(e, "%f:%f", &a, &b) == 2 && a > 0.0f && b > 0.0f && a / b > 4.0f / 3.0f + 0.01f)
            sq = (4.0f / 3.0f) / (a / b);
    }
    return sq;
}

void nf_backend_menu_box(int on, int x0, int y0, int x1, int y1);   /* nv2a_d3d11_backend.c */

/* Ultrawide (enhanced): the field of view. The driving image's cameras take
 * their angle times the display's field-of-view scale at [0x1EBFF4]+0x58
 * (sub_00096EB0 for the picture, sub_000CE2B0 for the aim), and widescreen
 * times 1.25 more with the picture's shape at 16/9 (0x19245C): the angle a
 * 60 degree 4:3 view has across 16:9 at the same height. main.c sets that
 * shape to the ultrawide one; alone, it took height off the picture -- the
 * world zoomed in. The scale grows the same way, 75 degrees across 16:9
 * to what the same height shows across the wider shape (1.22 for 3440x1440),
 * so the picture keeps 16:9's height and gains at the sides. The scale is
 * 1 unless a mission's tuning sets it (sub_00043670); race_fov_apply keeps
 * whatever the title set, times this. */
static float race_fov_widen(void)
{
    static float m = -1.0f;
    if (m < 0.0f) {
        const char *e = getenv("RECOMP_DISPLAY_ASPECT");
        float a = 0.0f, b = 0.0f;
        m = 1.0f;
        if (e && sscanf(e, "%f:%f", &a, &b) == 2 && a > 0.0f && b > 0.0f
                && a / b > 16.0f / 9.0f + 0.01f) {
            const float half = 37.5f * 3.14159265f / 180.0f;   /* half of 75 degrees */
            m = 2.0f * atanf(tanf(half) * (a / b) / (16.0f / 9.0f)) / (2.0f * half);
        }
    }
    return m;
}

/* Each frame: the scale the title set (what is there unless it is what was
 * written last), times race_fov_widen. */
static void race_fov_apply(void)
{
    static float base, written;
    uint32_t d = MEM32(0x1EBFF4);
    float v;

    if (race_fov_widen() == 1.0f || !d)
        return;
    v = MEMF(d + 0x58);
    if (v != written)
        base = v;
    written = base * race_fov_widen();
    MEMF(d + 0x58) = written;
}

static void race_menu_mouse(uint32_t pad)
{
    static int lx, ly, armed, on, was, vsteps, hsteps, accept, phase;
    static const int tab_l[4] = { 84, 199, 339, 465 }, tab_r[4] = { 191, 331, 457, 555 };
    static const int row_foot[3] = { 214, 245, 277 };
    uint32_t m = s_race_menu;
    int x, y, down, press, i;

    if (!m || !MEM8(m + 0x2B0) || MEM32(m + 0x478) != 1) {
        armed = on = vsteps = hsteps = accept = 0;
        nf_backend_menu_box(0, 0, 0, 0, 0);
        return;
    }
    /* Ultrawide: the menu squeezed as one picture about the centre, as
     * race_squeeze maps the pointer -- every draw while it is open (the
     * back end's hud_inputs, in the inputs' 640x480, past their edges). */
    nf_backend_menu_box(1, -200, -200, 840, 680);
    /* The left button is also the A in mkb.ini's driving layout: in this menu
     * a click means where it lands, not the chosen entry. */
    if (mkb_pointer_click())
        MEMF(pad + 0x10) = 0.0f;
    /* the queued presses: one every other poll, the A last */
    if ((phase ^= 1) != 0) {
        if (hsteps) {
            MEMF(pad + (hsteps > 0 ? 0x3C : 0x38)) = 1.0f;
            hsteps += hsteps > 0 ? -1 : 1;
        } else if (vsteps) {
            MEMF(pad + (vsteps > 0 ? 0x34 : 0x30)) = 1.0f;
            vsteps += vsteps > 0 ? -1 : 1;
        } else if (accept) {
            MEMF(pad + 0x10) = 1.0f;
            accept = 0;
        }
    }
    if (!xbox_FramebufferWindowPointer(&x, &y))
        return;
    if (race_squeeze() < 1.0f)
        x = (int)(320.0f + (x - 320) / race_squeeze());
    y += 13;                                 /* onto the main game's places */
    if (armed && (x != lx || y != ly))
        on = 1;
    lx = x;
    ly = y;
    armed = 1;
    if (!on)
        return;
    mkb_pointer_show();
    down = mkb_pointer_click();
    press = down && !was;
    was = down;
    if (!press || vsteps || hsteps || accept)
        return;
    if (y >= 112 && y <= 144) {                                  /* a tab */
        for (i = 0; i < 4; i++)
            if (x >= tab_l[i] && x <= tab_r[i])
                hsteps = i - (int)MEM32(m + 0x470);
        return;
    }
    if (MEM32(m + 0x470) == 0 && MEM32(m + 0x484)) {            /* YES / NO */
        if (x < 280 || x > 370)
            return;
        if (y >= 203 && y < 232)
            i = 1;
        else if (y >= 232 && y < 263)
            i = 2;
        else
            return;
        vsteps = i - (int)MEM32(m + 0x484);
        accept = 1;
        return;
    }
    if (MEM32(m + 0x470) == 0) {                                 /* the entries */
        if (x < 249 || x > 393)
            return;
        for (i = 0; i < 3; i++) {
            int top = i ? (row_foot[i - 1] + row_foot[i] - 16) / 2 : row_foot[0] - 20;
            int bottom = i < 2 ? (row_foot[i] + row_foot[i + 1] - 16) / 2 : row_foot[2] + 4;
            if (y >= top && y < bottom) {
                vsteps = i - (int)MEM32(m + 0x474);
                accept = 1;
            }
        }
        return;
    }
    if (x >= 64 && x <= 112 && y >= 148 && y <= 190)            /* the scheme's arrows */
        vsteps = y < 169 ? -1 : 1;
}

void sub_000E0140(void)
{
    uint32_t self = g_ecx;

    sub_000E0140_gen();
    if (!nf_enhanced())
        return;
    s_race_menu = self;
}

/* The controller's driving buttons (enhanced; pad.ini [driving], set in the
 * main game's Settings > Controls): each action's button, the one drivecfg
 * reads, pressed by the buttons named for it instead. On the real pad only,
 * before mkb.ini's driving keys are merged in as pad buttons (the toolkit's
 * pad filter), and not while the pause menu is up, so its A, B and D-pad
 * stay. Start and the sticks are not in it. */
static unsigned pad_btn(int b, unsigned short buttons, const unsigned char analog[8])
{
    unsigned bit = nf_pad_button(b)->bit;
    return bit < 16 ? (buttons >> bit & 1u ? 255u : 0u) : analog[bit - 16];
}

static void pad_btn_put(int b, unsigned v, unsigned short *buttons, unsigned char analog[8])
{
    unsigned bit = nf_pad_button(b)->bit;

    if (bit >= 16)
        analog[bit - 16] = (unsigned char)(v > analog[bit - 16] ? v : analog[bit - 16]);
    else if (v > 30)                        /* XBOX_ANALOG_BUTTON_THRESHOLD */
        *buttons |= (unsigned short)(1u << bit);
}

static void race_pad_layout(unsigned long port, unsigned short *buttons, unsigned char analog[8]);

/* The pad's layout, then what the pad pressed kept for race_gun_keys: the
 * filter runs on the real pad only, before the keys are merged in. */
static void race_pad_filter(unsigned long port, unsigned short *buttons, unsigned char analog[8])
{
    int i;

    race_pad_layout(port, buttons, analog);
    if (port != 0)
        return;
    s_real_buttons = *buttons;
    for (i = 0; i < 8; i++)
        s_real_analog[i] = analog[i];
    s_real_when = clock();
    if (!s_real_when)
        s_real_when = 1;
}

static void race_pad_layout(unsigned long port, unsigned short *buttons, unsigned char analog[8])
{
    unsigned v[NF_PB_COUNT];
    uint32_t m = s_race_menu;
    int a, b, s;

    (void)port;
    if (s_de_listen && s_de_pad)
        de_pad_listen(*buttons, analog);
    if (m && MEM8(m + 0x2B0))
        return;
    for (b = 0; b < NF_PB_COUNT; b++)
        v[b] = pad_btn(b, *buttons, analog);
    for (a = 0; a < NF_PD_COUNT; a++) {     /* the actions' buttons let go ... */
        unsigned bit = nf_pad_button(nf_pad_drive_target(a))->bit;
        if (bit < 16)
            *buttons &= (unsigned short)~(1u << bit);
        else
            analog[bit - 16] = 0;
    }
    for (a = 0; a < NF_PD_COUNT; a++)       /* ... and pressed by their own */
        for (s = 0; s < NF_PAD_SLOTS; s++)
            if ((b = nf_pad_pget(1, a, s)) >= 0)
                pad_btn_put(nf_pad_drive_target(a), v[b], buttons, analog);
}

/* PC prompts, as in the main game (manual_main.c): while the keyboard and
 * mouse were used last, a button picture in a prompt gives way to the key
 * mkb.ini's [nightfire_driving] binds to that button, "(ENTER) Select", and
 * comes back once a controller is used. Driving.xbe draws a prompt as a
 * picture -- an object 0x50 long, its sprite from +0x30, its width and
 * height at +0x40 and +0x44 -- beside a text, not as a code inside it. */
int mkb_in_use(void);                                       /* xboxrecomp mkb_input.h */
uint32_t xbox_ContiguousAlloc(uint32_t size, uint32_t alignment);
const char *nf_prompt_key(const char *name, int menu, const char *arrow);   /* main.c */
size_t nf_key_label(const char *k1, const char *k2, char *out, size_t cap);

#define PICTURE_SIZE 0x50
#define LABEL_SIZE   0x40

/* Guest memory for the prompts: n pictures, each with a label after it. */
static uint32_t prompt_slot(int i)
{
    static uint32_t mem;
    static int failed;

    if (!mem && !failed && !(mem = xbox_ContiguousAlloc(8 * (PICTURE_SIZE + LABEL_SIZE), 16)))
        failed = 1;
    return mem ? mem + (uint32_t)i * (PICTURE_SIZE + LABEL_SIZE) : 0;
}

/* A copy of a picture that draws nothing, `width` wide. */
static uint32_t prompt_blank(uint32_t slot, uint32_t picture, float width)
{
    uint32_t i;

    for (i = 0; i < PICTURE_SIZE; i += 4)
        MEM32(slot + i) = MEM32(picture + i);
    MEMF(slot + 0x40) = width;
    MEMF(slot + 0x44) = 0.0f;
    return slot;
}

static int prompts_keys(void)
{
    return nf_enhanced() && mkb_in_use();
}

/* The pause menu's legend: the function at 0xDEB20.. lists a picture
 * ([esp+0x58], one a slot, esi the slot) and a label ([esp+0x74]) for each
 * button the page has, the label from the string lookup sub_000E3AF0 (its
 * argument the string), called from the places below with the picture
 * already in its slot and the menu in ebp. The menu's pictures: +0x1F8 A,
 * +0x1F0 B, +0x1EC START, +0x1F4 X, +0x1E8 the D-pad up and down, +0x1FC
 * left and right. The label gets its key, the picture a blank: a slot is
 * the picture's width, 5, the label and 20 to the next, so the blank's
 * -18 keeps the labels, now longer, about as far apart. The D-pad's
 * pictures stay, as the arrow keys' shape: "(LEFT/RIGHT) Next (UP/DOWN)
 * Scroll" spelled out ran past the panel's sides. */
extern void sub_000E3AF0_gen(void);

void sub_000E3AF0(void)
{
    static const uint32_t legend[] = {
        0xDEBE6, 0xDEC16, 0xDEC42, 0xDEC6E, 0xDEC9A, 0xDECC6, 0xDECF2,
    };
    uint32_t sp = g_esp, ret = MEM32(sp), menu = g_ebp, slot_at, picture, text, out;
    const char *k1 = NULL;
    char label[48];
    size_t i, n;
    int slot;

    if (!nf_enhanced()) {
        sub_000E3AF0_gen();
        return;
    }
    sub_000E3AF0_gen();
    if (de_tab()) {                         /* the CONTROLS tab's legend: ours */
        const char *l = NULL;
        if (ret == 0xDEBE6)
            l = s_de_edit ? "Change" : "Edit";
        else if (s_de_edit && ret == 0xDEC42)
            l = "Remove";
        else if (s_de_edit && ret == 0xDEC6E)
            l = "Back";
        else if (s_de_edit && ret == 0xDEC9A)
            l = "Cancel";
        else if (s_de_edit && ret == 0xDECF2)
            l = "Scroll";
        if (l)
            g_eax = de_str(22 + (ret == 0xDEBE6 ? 0 : 1 + (int)((ret - 0xDEC42) / 0x2C)), l);
    }
    for (i = 0; i < sizeof legend / sizeof legend[0] && legend[i] != ret; i++)
        ;
    if (i == sizeof legend / sizeof legend[0] || !prompts_keys() || !menu || !(text = g_eax))
        return;
    slot = (int)g_esi;
    if (slot < 0 || slot >= 7)
        return;
    slot_at = sp + 8 + 0x58 + (uint32_t)slot * 4;
    picture = MEM32(slot_at);
    if (!picture)
        return;
    if (picture == MEM32(menu + 0x1F8))
        k1 = nf_prompt_key("a", 1, NULL);
    else if (picture == MEM32(menu + 0x1F0))
        k1 = nf_prompt_key("b", 1, NULL);
    else if (picture == MEM32(menu + 0x1EC))
        k1 = nf_prompt_key("start", 1, NULL);
    else if (picture == MEM32(menu + 0x1F4))
        k1 = nf_prompt_key("x", 1, NULL);
    if (!k1)
        return;
    if (!(out = prompt_slot(slot)) || (n = nf_key_label(k1, NULL, label, sizeof label)) == 0)
        return;
    label[n++] = ' ';
    for (i = 0; i < n; i++)
        MEM8(out + PICTURE_SIZE + i) = (uint8_t)label[i];
    for (; i < LABEL_SIZE - 1 && MEM8(text + i - n); i++)
        MEM8(out + PICTURE_SIZE + i) = MEM8(text + i - n);
    MEM8(out + PICTURE_SIZE + i) = 0;
    MEM32(slot_at) = prompt_blank(out, picture, -18.0f);
    g_eax = out + PICTURE_SIZE;
}

/* The tutorial lines while driving: sub_000DA1D0 (stdcall: the line, a
 * buffer for the text before the button, one for the text after; 0x40 each)
 * splits a line at its first "*A*", "*G*", "*P*" or "*D*" (the table at
 * 0x1A0048) and returns which, or -1; the caller then takes that button's
 * picture from the HUD object (ecx) and draws the two halves around it. The
 * buttons: gas (the right trigger), a gadget (X), fire and the gun's fire
 * (A). The key goes into the text, the whole line into the first half, and
 * the picture the caller reads next is a blank -- put in its place in the
 * object for that read and back at the draw that follows (sub_000D9AD0 or
 * sub_000D98D0, the callers' next calls), or at the next split. */
extern void sub_000DA1D0_gen(void);
extern void sub_000D9AD0_gen(void);
extern void sub_000D98D0_gen(void);

static uint32_t s_line_field, s_line_picture;   /* the picture to put back */

static void line_picture_back(void)
{
    if (s_line_field) {
        MEM32(s_line_field) = s_line_picture;
        s_line_field = 0;
    }
}

void sub_000DA1D0(void)
{
    static const char *const controls[4] = { "right_trigger", "x", "a", "a" };
    static const uint32_t near_pictures[4] = { 0xE0, 0x1F4, 0xD4, 0x1F8 };   /* called from 0xDDB97 */
    static const uint32_t far_pictures[4] = { 0xE0, 0xDC, 0xD4, 0xD8 };      /* from 0xDF0B6 */
    uint32_t sp = g_esp, ret = MEM32(sp), hud = g_ecx;
    uint32_t line = MEM32(sp + 4), before = MEM32(sp + 8), after = MEM32(sp + 12);
    uint32_t marker, at, field, slot;
    char text[0x40 + 40], key[40];
    size_t n = 0, k;
    uint32_t idx, i;

    if (!nf_enhanced()) {
        sub_000DA1D0_gen();
        return;
    }
    line_picture_back();
    sub_000DA1D0_gen();
    idx = g_eax;
    if (idx > 3 || !prompts_keys() || !hud || (ret != 0xDDB9C && ret != 0xDF0BB))
        return;
    if ((k = nf_key_label(nf_prompt_key(controls[idx], 0, NULL), NULL, key, sizeof key)) == 0)
        return;
    marker = 0x1A0048 + idx * 4;                 /* "*A*" ... as 4 bytes */
    for (at = line; MEM8(at); at++)
        if (MEM8(at) == MEM8(marker) && MEM8(at + 1) == MEM8(marker + 1) &&
                MEM8(at + 2) == MEM8(marker + 2))
            break;
    if (!MEM8(at) || !(slot = prompt_slot(7)))
        return;
    for (i = line; i < at && n < 0x3F; i++)
        text[n++] = (char)MEM8(i);
    for (i = 0; i < k && n < 0x3F; i++)
        text[n++] = key[i];
    for (i = at + 3; MEM8(i) && n < 0x3F; i++)
        text[n++] = (char)MEM8(i);
    for (i = 0; i < n; i++)
        MEM8(before + i) = (uint8_t)text[i];
    MEM8(before + n) = 0;
    MEM8(after) = 0;
    field = hud + (ret == 0xDDB9C ? near_pictures : far_pictures)[idx];
    if (!MEM32(field))
        return;
    s_line_field = field;
    s_line_picture = MEM32(field);
    MEM32(field) = prompt_blank(slot, s_line_picture, 0.0f);
}

static int de_drop(uint32_t ret, int legend);

/* Also the CONTROLS tab's texts: the first (0xDDFEB, its "Y-Axis") gives
 * our first line its height and the legend its first entry, A, labelled
 * Edit (sub_000E3AF0; the entry's flag at the drawing's [esp+0x3F]); all of
 * them dropped while ours show. */
void sub_000D9AD0(void)
{
    uint32_t ret = MEM32(g_esp);

    if (nf_enhanced()) {
        line_picture_back();
        if (ret == 0xDDFEB && de_tab()) {
            /* The legend's entries, flags in the drawing's frame: A 0x3F,
             * A again 0x2B, X 0x37, B 0x2A, Start 0x1A, left and right 0x19,
             * up and down 0x1B. */
            uint32_t f = g_esp + 4 + 0x18;
            if (!s_de_edit)
                s_de_hy = MEMF(g_esp + 12);
            if (!s_de_edit) {
                MEM8(f + 0x3F) = 1;         /* Edit */
            } else {                        /* Change, Remove, Back, Scroll; listening: Cancel */
                MEM8(f + 0x3F) = MEM8(f + 0x37) = MEM8(f + 0x2A) = MEM8(f + 0x1B) = (uint8_t)!s_de_listen;
                MEM8(f + 0x1A) = (uint8_t)(s_de_listen != 0);
                MEM8(f + 0x2B) = MEM8(f + 0x19) = 0;
            }
        }
        if (de_drop(ret, 0)) {
            g_esp += 4 + 0x18;
            return;
        }
    }
    sub_000D9AD0_gen();
}

void sub_000D98D0(void)
{
    if (nf_enhanced())
        line_picture_back();
    sub_000D98D0_gen();
}

/* ---- The pause menu's CONTROLS: the driving keys and buttons -------------
 * As on foot (manual_main.c, pause_frame), enhanced: on the CONTROLS tab
 * (+0x470 2, nothing asked, +0x454 clear) A -- the legend's first entry,
 * labelled Edit here -- shows the keys of mouse and keyboard or the
 * controller's buttons for driving (nf_keys / nf_pad page 1), edited in
 * the tab: up and down choose (scrolled, round at the ends), left and right
 * the binding in a row or, on the first line, which controls, A listens for
 * a new one, X (on the controller) or Delete takes it away, B or Start goes
 * back. Saved at once (mkb.ini read again, pad.ini, whose driving buttons
 * race_pad_filter reads each poll).
 *
 * The menu draws in the frame it runs (sub_000DD340, ecx the menu): a text
 * as font (sub_000D6EB0(menu+0x200)), size (sub_000D61E0, 0.9 the lines),
 * colour ([ctx+0x50], 0x23F4CC the lines, 0x23F4D8 the other) and
 * sub_000D6520(text, x, y) on the context at menu+0x18; the tab's pictures
 * by sub_000D5A00 / D6D70 / D5F50 (the band +0x13C..+0x144 first, the
 * scheme's arrows, the buttons' pictures +0x168..+0x194), its texts by
 * sub_000D9AD0 (obj, x, y, colour, size, text) and its twelve lines, two
 * columns 21 apart, by sub_000D6520 -- all called from 0xDDED6..0xDE426,
 * whose calls are dropped while ours show (the band stays), their places
 * kept for ours: the first line on the band (with the legend's left and
 * right picture, sub_000D69A0(x, y, picture, 0) after sub_000D5A00), then
 * six rows. The legend is the menu's own, its entries switched and named
 * for ours (sub_000D9AD0, sub_000E3AF0). Input
 * comes from the pad's channels at [dev+0x0C], where the keys of mkb.ini's
 * driving layout are buttons already: read, then cleared, so the menu sees
 * nothing while ours shows. */
#define DE_ROWS 6
#define DE_SLOTS 32
#define DE_SLOT_SIZE 112

extern void sub_000D6EB0(void);
extern void sub_000D61E0(void);
extern void sub_000D6520_gen(void);
extern void sub_000D5A00_gen(void);
extern void sub_000D69A0_gen(void);
void mkb_capture_start(int on);                     /* xboxrecomp mkb_input.h */
int mkb_capture_key(void);
void mkb_reload(void);
#define MKB_CAPTURE_WHEEL_UP   0x100
#define MKB_CAPTURE_WHEEL_DOWN 0x101

static int s_de_top, s_de_slot, s_de_quiet;
static long s_de_listen_tick;
static float s_de_lx, s_de_ly, s_de_rx;   /* the tab's places, this frame */
static int s_de_lines, s_de_have;

static uint32_t de_call(void (*fn)(void), uint32_t self, int n, const uint32_t *args)
{
    uint32_t sp = g_esp, eax = g_eax, ecx = g_ecx, edx = g_edx, r;
    int i;

    g_esp -= 4 * (uint32_t)(n + 1);
    for (i = 0; i < n; i++)
        MEM32(g_esp + 4 + 4 * i) = args[i];
    MEM32(g_esp) = 0x000DE9E0;              /* inside the menu's drawing, past the tab's */
    g_ecx = self;
    fn();
    r = g_eax;
    g_esp = sp;
    g_eax = eax;
    g_ecx = ecx;
    g_edx = edx;
    return r;
}

static uint32_t de_f(float f)
{
    union { float f; uint32_t u; } v;
    v.f = f;
    return v.u;
}

/* Our texts in guest memory, a slot each, kept while drawn. */
static uint32_t de_str(int slot, const char *t)
{
    static uint32_t mem;
    static int failed;
    uint32_t a;
    int k;

    if (!mem && !failed && !(mem = xbox_ContiguousAlloc(DE_SLOTS * DE_SLOT_SIZE, 16)))
        failed = 1;
    if (!mem || slot < 0 || slot >= DE_SLOTS)
        return 0;
    a = mem + (uint32_t)slot * DE_SLOT_SIZE;
    for (k = 0; k < DE_SLOT_SIZE - 1 && t[k]; k++)
        MEM8(a + (uint32_t)k) = (uint8_t)t[k];
    MEM8(a + (uint32_t)k) = 0;
    return a;
}

static const char *de_mkb_path(void)
{
    const char *p = getenv("RECOMP_MKB_INI");
    return p && *p ? p : "mkb.ini";
}

static int de_tab(void)
{
    uint32_t m = s_race_menu;
    return nf_enhanced() && m && MEM8(m + 0x2B0) && MEM32(m + 0x478) == 1 && MEM32(m + 0x470) == 2
           && !MEM32(m + 0x484) && !MEM8(m + 0x454);
}

static int de_items(void)
{
    return s_de_pad ? nf_pad_rows(1) : nf_keys_rows(1);
}

static int de_count(int i)
{
    int c = 0;
    if (!s_de_pad)
        return nf_keys_count(1, i);
    while (c < NF_PAD_SLOTS && nf_pad_pget(1, i, c) >= 0)
        c++;
    return c;
}

static const char *de_label(int row)
{
    int i = s_de_top + row - 1;
    if (row == 0)
        return s_de_pad ? "Controller" : "Mouse and keyboard";
    if (i >= de_items())
        return "";
    return s_de_pad ? nf_pad_label(1, i) : nf_keys_row(1, i)->label;
}

static const char *de_value(int row)
{
    static char t[DE_SLOT_SIZE];
    int i = s_de_top + row - 1, c, s, sel = row == s_de_focus;
    size_t at = 0;

    if (row == 0)
        return "Driving";
    if (i >= de_items())
        return "";
    if (s_de_listen && sel)
        return s_de_pad ? "Press a button" : "Press a key";
    c = de_count(i);
    t[0] = 0;
    for (s = 0; s < c || (sel && s == s_de_slot); s++) {
        char k[48];
        int on = sel && s == s_de_slot;
        if (s_de_pad) {
            const NfPadButton *b = nf_pad_button(nf_pad_pget(1, i, s));
            snprintf(k, sizeof k, "%s", b ? b->label : " ");
        } else {
            nf_keys_label(nf_keys_get(1, i, s), k, sizeof k);
        }
        at += (size_t)snprintf(t + at, sizeof t - at, "%s%s%s%s", s ? "  " : "", on ? "[" : "", k[0] ? k : " ",
                               on ? "]" : "");
        if (at >= sizeof t)
            break;
    }
    return t[0] ? t : "-";
}

static void de_keys_save(void)
{
    char *in = nf_keys_file_read(de_mkb_path()), *out;

    if (!in)
        return;
    out = nf_keys_merge(in);
    if (nf_keys_file_write(de_mkb_path(), out))
        mkb_reload();                       /* in use from the next poll */
    else
        fprintf(stderr, "  [NF] could not write %s\n", de_mkb_path());
    free(in);
    free(out);
}

static void de_edit(int on)
{
    if (on) {
        char *t = nf_keys_file_read(de_mkb_path());
        nf_keys_parse(t ? t : "", -1);
        free(t);
        nf_pad_load();
        s_de_top = s_de_slot = s_de_focus = 0;
        s_de_listen = 0;
        s_de_quiet = 1;                     /* the A that opened it, let go first */
        mkb_capture_start(1);
    } else {
        s_de_listen = 0;
        mkb_capture_start(0);
    }
    s_de_edit = on;
}

/* The binding chosen in a row taken away. */
static void de_remove(void)
{
    int i = s_de_top + s_de_focus - 1;

    if (s_de_focus < 1 || i >= de_items() || s_de_slot >= de_count(i))
        return;
    if (s_de_pad) {
        nf_pad_pset(1, i, s_de_slot, -1);
        nf_pad_save();
    } else {
        nf_keys_clear(1, i, s_de_slot);
        de_keys_save();
    }
}

static void de_move(int dir, int fresh)
{
    int n = de_items(), shown = n < DE_ROWS ? n : DE_ROWS, f = s_de_focus;

    if (dir < 0) {
        if (f == 0) {
            if (!fresh)
                return;
            s_de_top = n - shown;
            f = shown;
        } else if (f == 1 && s_de_top > 0) {
            s_de_top--;
        } else {
            f--;
        }
    } else {
        if (f == shown && s_de_top + shown < n) {
            s_de_top++;
        } else if (f == shown) {
            if (!fresh)
                return;
            s_de_top = 0;
            f = 0;
        } else {
            f++;
        }
    }
    s_de_focus = f;
    s_de_slot = 0;
}

static void de_accept(void)
{
    if (s_de_focus == 0) {
        s_de_pad ^= 1;
        s_de_top = s_de_slot = 0;
    } else if (s_de_top + s_de_focus - 1 < de_items()) {
        s_de_listen = 1;
        s_de_listen_tick = (long)(clock() * 1000 / CLOCKS_PER_SEC);
        s_de_pad_hit = -1;
        s_de_pad_prev = ~0u;                /* what is held now is no new button */
    }
}

/* The line under the mouse (the menu's 640x480), -1 for none. */
static int de_row_at(int x, int y)
{
    int n = de_items(), shown = n < DE_ROWS ? n : DE_ROWS, r;

    if (!s_de_have || x < (int)s_de_lx - 30 || x > 560)
        return -1;
    if (y >= (int)s_de_hy - 4 && y < (int)s_de_hy + 20)
        return 0;
    for (r = 1; r <= shown; r++) {
        float ry = s_de_ly + 21.0f * (float)(r - 1);
        if (y >= (int)ry - 3 && y < (int)ry + 18)
            return r;
    }
    return -1;
}

/* Each poll of pad 1 (sub_00051B40): 1 while ours takes the pad. */
static int de_input(uint32_t pad)
{
    static const uint32_t ch[8] = { 0x30, 0x34, 0x38, 0x3C, 0x10, 0x14, 0x18, 0x40 };
    static unsigned prev;
    static int was, lx, ly, armed, on_ptr;
    static long next;
    unsigned now = 0, edge;
    long t = (long)(clock() * 1000 / CLOCKS_PER_SEC);
    int i, k, x, y, click = 0, any = 0;

    if (!de_tab()) {
        if (s_de_edit)
            de_edit(0);
        prev = 0;
        return 0;
    }
    for (i = 0; i < 8; i++)
        if (MEMF(pad + ch[i]) > 0.5f)
            now |= 1u << i;
    /* the keyboard's left and right are the left stick in the driving layout */
    if (MEMF(pad + 0x00) < -0.5f)
        now |= 1u << 2;
    if (MEMF(pad + 0x00) > 0.5f)
        now |= 1u << 3;
    if (mkb_pointer_click())                /* the left button is A too: a click is where it lands */
        now &= ~(1u << 4);
    edge = now & ~prev;
    prev = now;
    if (!s_de_edit) {
        if (edge & (1u << 4)) {             /* A: Edit */
            MEMF(pad + 0x10) = 0.0f;
            de_edit(1);
            return 1;
        }
        return 0;
    }
    k = mkb_capture_key();
    for (i = 0; i < 0x50; i += 4) {          /* the menu sees nothing of it */
        any |= MEMF(pad + (uint32_t)i) > 0.5f || MEMF(pad + (uint32_t)i) < -0.5f;
        MEMF(pad + (uint32_t)i) = 0.0f;
    }
    /* the pointer: shown once moved, a click on a line */
    if (xbox_FramebufferWindowPointer(&x, &y)) {
        int down = mkb_pointer_click();
        if (race_squeeze() < 1.0f)
            x = (int)(320.0f + (x - 320) / race_squeeze());
        if (armed && (x != lx || y != ly))
            on_ptr = 1;
        lx = x;
        ly = y;
        armed = 1;
        if (on_ptr) {
            mkb_pointer_show();
            click = down && !was;
        }
        was = down;
    }
    if (s_de_listen) {
        int i2 = s_de_top + s_de_focus - 1, done = 0;
        if (s_de_pad) {
            if (s_de_pad_hit == -2 || (s_de_pad_hit == -1 && t - s_de_listen_tick > 8000))
                done = 1;
            else if (k == 0x2E)
                nf_pad_pset(1, i2, s_de_slot, -1), nf_pad_save(), done = 1;
            else if (s_de_pad_hit >= 0)
                nf_pad_pset(1, i2, s_de_slot, s_de_pad_hit), nf_pad_save(), done = 1;
        } else if (k == 0x1B || (!k && t - s_de_listen_tick > 8000)) {
            done = 1;
        } else if (k == 0x2E) {
            nf_keys_clear(1, i2, s_de_slot);
            de_keys_save();
            done = 1;
        } else if (k) {
            const char *tok = k == MKB_CAPTURE_WHEEL_UP ? "wheelup" : k == MKB_CAPTURE_WHEEL_DOWN ? "wheeldown"
                                                                                                  : nf_keys_vk_token((unsigned)k);
            if (tok && !nf_keys_reserved(tok)) {
                s_de_slot = nf_keys_take(1, i2, s_de_slot, tok);
                de_keys_save();
                done = 1;
            }
        }
        if (done) {
            s_de_listen = 0;
            s_de_quiet = 1;
        }
        return 1;
    }
    if (s_de_quiet) {                       /* until the key or button that ended it is let go */
        s_de_quiet = any || mkb_pointer_click();
        prev = now;
        return 1;
    }
    if (edge & ((1u << 5) | (1u << 7))) {   /* B, Start: back */
        de_edit(0);
        return 1;
    }
    if (edge & (1u << 6) || k == 0x2E)      /* X (the legend's), Delete */
        de_remove();
    if (now & 3u) {                         /* up, down: a press moves once, held it goes on */
        int dir = now & 2u ? 1 : -1;
        if (edge & 3u) {
            de_move(dir, 1);
            next = t + 400;
        } else if (t - next >= 0) {
            de_move(dir, 0);
            next = t + 70;
        }
    }
    if (edge & 0xCu) {                      /* left, right */
        int dir = edge & 8u ? 1 : -1, i3 = s_de_top + s_de_focus - 1;
        if (s_de_focus == 0) {
            s_de_pad ^= 1;
            s_de_top = s_de_slot = 0;
        } else if (i3 < de_items()) {
            int max = de_count(i3), lim = (s_de_pad ? NF_PAD_SLOTS : NF_KEY_SLOTS) - 1;
            if (max > lim)
                max = lim;
            s_de_slot += dir;
            if (s_de_slot < 0)
                s_de_slot = 0;
            if (s_de_slot > max)
                s_de_slot = max;
        }
    }
    if (edge & (1u << 4))                   /* A */
        de_accept();
    if (click) {                            /* a line: chosen; the chosen one, as A */
        int r = de_row_at(x, y);
        if (r >= 0 && r != s_de_focus) {
            s_de_focus = r;
            s_de_slot = 0;
        } else if (r >= 0) {
            de_accept();
        }
    }
    return 1;
}

/* Pad 1's buttons while a driving button is listened for (the real pad, in
 * the toolkit's filter): the first newly down, -2 for Start. */
static void de_pad_listen(unsigned short buttons, const unsigned char analog[8])
{
    unsigned held = 0;
    int b;

    for (b = 0; b < NF_PB_COUNT; b++)
        if (pad_btn(b, buttons, analog) > 30)
            held |= 1u << b;
    if (buttons & 0x10)
        held |= 1u << 31;
    if (s_de_pad_hit == -1) {
        unsigned fresh = held & ~s_de_pad_prev;
        if (fresh & (1u << 31))
            s_de_pad_hit = -2;
        else
            for (b = 0; b < NF_PB_COUNT; b++)
                if (fresh & (1u << b)) {
                    s_de_pad_hit = b;
                    break;
                }
    }
    s_de_pad_prev = held;
}

static void de_text(uint32_t ctx, uint32_t font, float size, uint32_t colour, int slot, const char *t, float x,
                    float y)
{
    uint32_t a[3], s = de_str(slot, t);

    if (!s)
        return;
    a[0] = font;
    de_call(sub_000D6EB0, ctx, 1, a);
    a[0] = a[1] = de_f(size);
    de_call(sub_000D61E0, ctx, 2, a);
    MEM32(ctx + 0x50) = colour;
    a[0] = s;
    a[1] = de_f(x);
    a[2] = de_f(y);
    de_call(sub_000D6520_gen, ctx, 3, a);
}

static void de_draw(uint32_t menu)
{
    uint32_t ctx = MEM32(menu + 0x18), font = MEM32(menu + 0x200), cream = MEM32(0x23F4CC),
             other = MEM32(0x23F4D8);
    float size = MEMF(0x19FF14);
    int r, n = de_items(), shown = n < DE_ROWS ? n : DE_ROWS;
    uint32_t pic = MEM32(menu + 0x1FC);

    if (!s_de_edit || !de_tab() || !ctx || !s_de_have)
        return;
    for (r = 0; r <= shown; r++) {
        float y = r ? s_de_ly + 21.0f * (float)(r - 1) : s_de_hy;
        uint32_t c = r == s_de_focus ? other : cream;
        de_text(ctx, font, size, c, 2 * r, de_label(r), s_de_lx, y);
        de_text(ctx, font, size, r ? c : cream, 2 * r + 1, de_value(r), s_de_rx, y);
    }
    if (pic) {                              /* left and right, as the legend draws it: which controls */
        uint32_t a[4];
        a[0] = pic;
        de_call(sub_000D5A00_gen, ctx, 1, a);
        a[0] = (uint32_t)(int)(s_de_lx - 28.0f);
        a[1] = (uint32_t)(int)(s_de_hy - 1.0f);
        a[2] = pic;
        a[3] = 0;
        de_call(sub_000D69A0_gen, ctx, 4, a);
    }
}

/* The menu's drawing: ours after it, the tab's places taken as it draws. */
extern void sub_000DD340_gen(void);

void sub_000DD340(void)
{
    uint32_t menu = g_ecx;

    if (!nf_enhanced()) {
        sub_000DD340_gen();
        return;
    }
    s_de_lines = 0;
    sub_000DD340_gen();
    de_draw(menu);
}

/* A call from the CONTROLS tab's drawing (or the legend's entries) dropped
 * while ours shows: the callee's own `ret n`. */
static int de_drop(uint32_t ret, int legend)
{
    if (!s_de_edit || !de_tab())
        return 0;
    (void)legend;
    if (ret == 0xDDEFD || ret == 0xDDF0C || ret == 0xDDF39 || ret == 0xDDF48)   /* the band's ends */
        return 1;
    return ret >= 0xDDF49 && ret < 0xDE426;   /* past the band */
}

#define DE_DROP(n) do { g_esp += 4 + (n); return; } while (0)

extern void sub_000D6D70_gen(void);
extern void sub_000D5F50_gen(void);

/* The band (drawn first: sub_000D5A00 then D6D70, each a picture: x +0x00,
 * y +0x04, width +0x40, height +0x44, 42 high at y 140): +0x13C its left
 * end (x 62, 9 wide), +0x140 its middle, +0x144 its round right end (x 551,
 * 29 wide). While ours show, a square box as the main game's: the ends left
 * out, the middle from the left end to the right one's edge, 27 high, for
 * that draw only; its middle is our first line's. */
#define DE_BAND_H 27.0f
static uint32_t s_de_band;
static float s_de_band_x, s_de_band_w, s_de_band_h;

void sub_000D5A00(void)
{
    uint32_t ret = MEM32(g_esp), pic = MEM32(g_esp + 4);

    if (!nf_enhanced()) {
        sub_000D5A00_gen();
        return;
    }
    if (de_drop(ret, 1))
        DE_DROP(4);
    if (s_de_edit && de_tab() && ret == 0xDDF1B && pic && !s_de_band && s_race_menu) {
        uint32_t l = MEM32(s_race_menu + 0x13C), r = MEM32(s_race_menu + 0x144);
        s_de_band = pic;
        s_de_band_x = MEMF(pic + 0);
        s_de_band_w = MEMF(pic + 0x40);
        s_de_band_h = MEMF(pic + 0x44);
        if (l && r) {
            MEMF(pic + 0) = MEMF(l + 0);
            MEMF(pic + 0x40) = MEMF(r + 0) + MEMF(r + 0x40) - MEMF(l + 0);
        }
        MEMF(pic + 0x44) = DE_BAND_H;
        s_de_hy = MEMF(pic + 4) + DE_BAND_H * 0.5f - 8.0f;
    }
    sub_000D5A00_gen();
}

void sub_000D6D70(void)
{
    if (!nf_enhanced()) {
        sub_000D6D70_gen();
        return;
    }
    if (de_drop(MEM32(g_esp), 0))
        DE_DROP(4);
    sub_000D6D70_gen();
    if (s_de_band) {                        /* its own size back */
        MEMF(s_de_band + 0) = s_de_band_x;
        MEMF(s_de_band + 0x40) = s_de_band_w;
        MEMF(s_de_band + 0x44) = s_de_band_h;
        s_de_band = 0;
    }
}

void sub_000D5F50(void)
{
    if (!nf_enhanced()) {
        sub_000D5F50_gen();
        return;
    }
    if (de_drop(MEM32(g_esp), 0))
        DE_DROP(4);
    sub_000D5F50_gen();
}

void sub_000D69A0(void)
{
    if (!nf_enhanced()) {
        sub_000D69A0_gen();
        return;
    }
    if (de_drop(MEM32(g_esp), 1))
        DE_DROP(16);
    sub_000D69A0_gen();
}

/* The tab's lines (0xDE338 the left column, 0xDE409 the right) and the
 * legend's labels (0xDEE2E): their places noted for ours. */
void sub_000D6520(void)
{
    uint32_t ret = MEM32(g_esp);
    float x = MEMF(g_esp + 8), y = MEMF(g_esp + 12);

    if (nf_enhanced()) {
        if (ret == 0xDE338 && s_de_lines++ == 0) {
            s_de_lx = x;
            s_de_ly = y;
            s_de_have = 1;
        }
        if (ret == 0xDE409 && (s_de_lines & 0x100) == 0) {
            s_de_rx = x;
            s_de_lines |= 0x100;
        }
        if (de_drop(ret, 1))
            DE_DROP(12);
    }
    sub_000D6520_gen();
}

/* The DAC's gamma ramp, as in the main game (manual_main.c, sub_001038F0):
 * D3D's SetGammaRamp (sub_00165DE0: flags, then the ramp, 256 red, 256
 * green, 256 blue); the window shows the frame through it for the next
 * frame, as the console's DAC at the next vblank. */
extern void sub_00165DE0_gen(void);
void xbox_FramebufferWindowSetGamma(const uint8_t ramp[768]);   /* xboxrecomp video_player.h */

void sub_00165DE0(void)
{
    uint32_t ramp = MEM32(g_esp + 8);
    uint8_t r[768];
    int i;

    /* both modes: the console's DAC does this in either */
    sub_00165DE0_gen();
    if (!ramp)
        return;
    for (i = 0; i < 768; i++)
        r[i] = MEM8(ramp + (uint32_t)i);
    xbox_FramebufferWindowSetGamma(r);
}

recomp_func_t recomp_lookup_manual(uint32_t xbox_va)
{
    (void)xbox_va;
    return (recomp_func_t)0;
}
