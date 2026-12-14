/**
 * The PC settings the game shows itself (enhanced): the launcher's
 * [Graphics] settings of nightfire.ini, as rows of a name and a value that
 * is turned left and right. The values and what is written are the
 * launcher's (launcher/nightfire_launcher.c), so either can change them and
 * the other shows the same. This file knows nothing of the game's menus;
 * manual_main.c puts the rows on a page.
 */

#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "nf_settings.h"

/* nightfire.ini: NF_INI, else in the working directory (as main.c reads it). */
static const char *ini_path(void)
{
    static char path[MAX_PATH];
    const char *ini = getenv("NF_INI");

    if (!path[0] && !_fullpath(path, ini && *ini ? ini : "nightfire.ini", sizeof path))
        strcpy(path, "nightfire.ini");
    return path;
}

static int ini_int(const char *key, int def)
{
    return (int)GetPrivateProfileIntA("Graphics", key, def, ini_path());
}

static void ini_set_int(const char *key, int v)
{
    char t[16];

    snprintf(t, sizeof t, "%d", v);
    WritePrivateProfileStringA("Graphics", key, t, ini_path());
}

/* ---- Resolution: the launcher's lists by the picture's shape ------------ */

typedef struct { int w, h; } Res;
static const Res k_res_43[] = { {640, 480}, {800, 600}, {1024, 768}, {1152, 864}, {1280, 960},
                                {1400, 1050}, {1600, 1200}, {1920, 1440} };
static const Res k_res_wide[] = { {1280, 720}, {1366, 768}, {1600, 900}, {1920, 1080},
                                  {2560, 1440}, {3200, 1800}, {3840, 2160} };
static const Res k_res_uw[] = { {2560, 1080}, {3440, 1440}, {3840, 1600} };
#define RES_MAX 48
static Res s_res[RES_MAX];
static int s_nres, s_res_shape = -1;

static int res_shape_of(int w, int h, int shape)
{
    if (shape == 2)
        return w * 100 >= h * 230 && w * 100 <= h * 245;
    return shape ? (w * 900 >= h * 1584 && w * 900 <= h * 1616) : w * 3 == h * 4;
}

static void res_add(int w, int h)
{
    int i, k;

    for (i = 0; i < s_nres; i++)
        if (s_res[i].w == w && s_res[i].h == h)
            return;
    if (s_nres == RES_MAX)
        return;
    for (i = 0; i < s_nres && (s_res[i].h < h || (s_res[i].h == h && s_res[i].w < w)); i++)
        ;
    for (k = s_nres; k > i; k--)
        s_res[k] = s_res[k - 1];
    s_res[i].w = w;
    s_res[i].h = h;
    s_nres++;
}

/* The list for a shape: the usual sizes and the monitor's own modes in it. */
static void res_fill(int shape)
{
    const Res *l = shape == 2 ? k_res_uw : shape ? k_res_wide : k_res_43;
    int n = shape == 2 ? (int)(sizeof k_res_uw / sizeof *l) : shape ? (int)(sizeof k_res_wide / sizeof *l)
                                                                     : (int)(sizeof k_res_43 / sizeof *l);
    DEVMODEA dm;
    DWORD i;
    int k;

    if (s_res_shape == shape)
        return;
    s_res_shape = shape;
    s_nres = 0;
    for (k = 0; k < n; k++)
        res_add(l[k].w, l[k].h);
    memset(&dm, 0, sizeof dm);
    dm.dmSize = sizeof dm;
    for (i = 0; EnumDisplaySettingsA(NULL, i, &dm); i++)
        if (res_shape_of((int)dm.dmPelsWidth, (int)dm.dmPelsHeight, shape) && dm.dmPelsHeight >= 480
                && dm.dmPelsWidth <= (DWORD)(shape == 2 ? 5120 : shape ? 3840 : 1920))
            res_add((int)dm.dmPelsWidth, (int)dm.dmPelsHeight);
}

/* The saved Resolution's height: <w>x<h>, or an older step n of 480 * n. */
static int res_saved_height(void)
{
    char t[32];
    int w = 0, h = 0;

    GetPrivateProfileStringA("Graphics", "Resolution", "", t, sizeof t, ini_path());
    if (sscanf(t, "%d x %d", &w, &h) == 2 && h >= 240)
        return h;
    w = atoi(t);
    return 480 * (w >= 1 && w <= 8 ? w : 1);
}

/* The entry nearest to height h in the current shape's list. */
static int res_nearest(int h)
{
    int k, best = 0;

    for (k = 0; k < s_nres; k++)
        if (abs(s_res[k].h - h) < abs(s_res[best].h - h))
            best = k;
    return best;
}

static void res_save(int k)
{
    char t[32];

    snprintf(t, sizeof t, "%dx%d", s_res[k].w, s_res[k].h);
    WritePrivateProfileStringA("Graphics", "Resolution", t, ini_path());
}

static int shape_get(void)
{
    int v = ini_int("Widescreen", 0);
    return v < 0 || v > 2 ? 0 : v;
}

/* ---- The rows --------------------------------------------------------- */

enum { R_PICTURE, R_RES, R_FULL, R_VSYNC, R_HZ, R_ANISO, R_FLICKER, R_DRVAA, R_FOV, R_COUNT };

static const struct { const char *label, *desc; } k_rows[R_COUNT] = {
    { "Aspect Ratio", "Original framing is 4:3." },
    { "Resolution", "Image quality and detail." },
    { "Display Mode", "Press F11 to switch ingame." },
    { "VSync", "Display synchronization." },
    { "Refresh Rate", "60 Hz for the PAL version." },
    { "Anisotropic Filtering", "Sharpens surfaces viewed at an angle." },
    { "Flicker Filter", "Softens the picture." },
    { "Driving Anti-Aliasing", "Original console anti-aliasing for driving missions." },
    { "Field of View", "From 60 to 120. Original is 75." },
};
static const int k_aniso[] = { 1, 2, 4, 8, 16 };

/* Field of View: first-person play in the main game, horizontal degrees of
 * a 4:3 picture (manual_main.c nf_fov), in steps of 5. 75 is the console's. */
#define FOV_MIN  60
#define FOV_MAX  120
#define FOV_GAME 75

static int fov_get(void)
{
    int v = ini_int("FieldOfView", FOV_GAME);
    return v >= FOV_MIN && v <= FOV_MAX ? v : FOV_GAME;
}

/* A European disc (src/main.c sets RECOMP_CONSOLE_REGION from it): only
 * there is Refresh Rate a choice. The North-American game runs at 60 Hz
 * always, as on its console, and its row shows that and stays put. */
static int pal_disc(void)
{
    const char *r = getenv("RECOMP_CONSOLE_REGION");
    return r && (r[0] == 'p' || r[0] == 'P');
}

int nf_settings_rows(void)
{
    return R_COUNT;
}

const char *nf_settings_label(int row)
{
    return row >= 0 && row < R_COUNT ? k_rows[row].label : "";
}

const char *nf_settings_desc(int row)
{
    return row >= 0 && row < R_COUNT ? k_rows[row].desc : " ";
}

const char *nf_settings_value(int row)
{
    static char t[48];
    int v, k;

    switch (row) {
    case R_PICTURE:
        v = shape_get();
        return v == 2 ? "21:9" : v ? "16:9" : "4:3";
    case R_RES:
        res_fill(shape_get());
        k = res_nearest(res_saved_height());
        snprintf(t, sizeof t, "%d x %d", s_res[k].w, s_res[k].h);
        return t;
    case R_FULL:
        return ini_int("Fullscreen", 0) ? "Fullscreen" : "Windowed";
    case R_VSYNC:
        return ini_int("VSync", 1) ? "On" : "Off";
    case R_HZ:
        return !pal_disc() || ini_int("RefreshRate", 50) == 60 ? "60 Hz" : "50 Hz";
    case R_ANISO:
        v = ini_int("Anisotropy", 1);
        if (v <= 1)
            return "Off";
        snprintf(t, sizeof t, "%dx", v);
        return t;
    case R_FLICKER:
        return ini_int("FlickerFilter", 0) ? "On" : "Off";
    case R_DRVAA:
        return ini_int("DrivingAA", 0) ? "On" : "Off";
    case R_FOV:
        v = fov_get();
        snprintf(t, sizeof t, v == FOV_GAME ? "%d (Original)" : "%d", v);
        return t;
    }
    return "";
}

/* Turns a row's value one step (dir -1 or +1, wrapping) and saves it. A new
 * picture shape keeps the resolution's height as near as the new list has
 * it, as the launcher does. */
void nf_settings_step(int row, int dir)
{
    int v, k, h;

    switch (row) {
    case R_PICTURE:
        res_fill(shape_get());
        h = s_res[res_nearest(res_saved_height())].h;
        v = (shape_get() + dir + 3) % 3;
        ini_set_int("Widescreen", v);
        res_fill(v);
        res_save(res_nearest(h));
        break;
    case R_RES:
        res_fill(shape_get());
        k = res_nearest(res_saved_height());
        res_save((k + dir + s_nres) % s_nres);
        break;
    case R_FULL:
        ini_set_int("Fullscreen", !ini_int("Fullscreen", 0));
        break;
    case R_VSYNC:
        ini_set_int("VSync", !ini_int("VSync", 1));
        break;
    case R_HZ:
        if (pal_disc())
            ini_set_int("RefreshRate", ini_int("RefreshRate", 50) == 60 ? 50 : 60);
        break;
    case R_ANISO:
        v = ini_int("Anisotropy", 1);
        for (k = 0; k < 4 && k_aniso[k] < v; k++)
            ;
        ini_set_int("Anisotropy", k_aniso[(k + dir + 5) % 5]);
        break;
    case R_FLICKER:
        ini_set_int("FlickerFilter", !ini_int("FlickerFilter", 0));
        break;
    case R_DRVAA:
        ini_set_int("DrivingAA", !ini_int("DrivingAA", 0));
        break;
    case R_FOV:                         /* stops at either end */
        v = fov_get() + 5 * dir;
        ini_set_int("FieldOfView", v < FOV_MIN ? FOV_MIN : v > FOV_MAX ? FOV_MAX : v);
        break;
    }
}

/* ---- In use without a restart ----------------------------------------- */

void xbox_FramebufferWindowFlickerAgain(void);      /* xboxrecomp video_player.h */
void xbox_FramebufferWindowSetVsync(int on);
void xbox_FramebufferWindowSetFullscreen(int on);
void nf_backend_set_aniso(int n);                    /* nv2a_d3d11_backend.c */

/* name=value, or name removed with an empty value. */
static void env_put(const char *name, const char *value)
{
    char t[96];

    snprintf(t, sizeof t, "%s=%s", name, value);
    _putenv(t);
}

/* A row's value, just saved, put in use. src/main.c reads nightfire.ini into
 * the same variables at the start; the driving missions' program starts
 * with each mission and takes them as they are then. The window and the
 * filters change at once; Resolution, Aspect Ratio and Refresh Rate too, once
 * the caller has the game and the back end take the new variables
 * (manual_main.c display_changed, refresh_frame). */
void nf_settings_apply(int row)
{
    char t[48];
    unsigned w = 0, h = 0;
    int v;

    switch (row) {
    case R_PICTURE:
    case R_RES:
        GetPrivateProfileStringA("Graphics", "Resolution", "", t, sizeof t, ini_path());
        if (sscanf(t, "%u x %u", &w, &h) == 2 && w >= 320 && h >= 240 && w <= 7680 && h <= 4320) {
            snprintf(t, sizeof t, "%ux%u", w, h);
            env_put("RECOMP_GPUBE_SIZE", t);
            env_put("RECOMP_GPUBE_SCALE", "");
        }
        v = shape_get();
        env_put("RECOMP_VIDEO_FLAGS", v ? "0x10000" : "");   /* XC_VIDEO widescreen */
        if (v == 2 && h && (float)w / (float)h > 2.0f)
            snprintf(t, sizeof t, "%u:%u", w, h);
        else
            snprintf(t, sizeof t, "%s", v == 2 ? "21:9" : v ? "16:9" : "");
        env_put("RECOMP_DISPLAY_ASPECT", t);
        break;
    case R_FULL:
        v = ini_int("Fullscreen", 0);
        env_put("RECOMP_FULLSCREEN", v ? "1" : "");
        xbox_FramebufferWindowSetFullscreen(v);
        break;
    case R_VSYNC:
        v = ini_int("VSync", 1);
        env_put("RECOMP_PRESENT_VSYNC", v ? "" : "0");
        xbox_FramebufferWindowSetVsync(v);
        break;
    case R_ANISO:
        v = ini_int("Anisotropy", 1);
        snprintf(t, sizeof t, "%d", v);
        env_put("RECOMP_GPUBE_ANISO", t);
        nf_backend_set_aniso(v);
        break;
    case R_FLICKER:
        env_put("RECOMP_FLICKER_FILTER", ini_int("FlickerFilter", 0) ? "1" : "0");
        xbox_FramebufferWindowFlickerAgain();
        break;
    case R_DRVAA:
        env_put("RECOMP_GPUBE_NO_AA", ini_int("DrivingAA", 0) ? "" : "1");
        break;
    case R_FOV:                         /* the next frame's camera takes it */
        snprintf(t, sizeof t, "%d", fov_get());
        env_put("NF_FOV", t);
        break;
    case R_HZ:                          /* a European disc only, as src/main.c */
        if (pal_disc()) {
            v = ini_int("RefreshRate", 50) == 60;
            env_put("NF_PAL60", v ? "1" : "");
            env_put("RECOMP_VBLANK_HZ", v ? "60" : "");
        }
        break;
    }
}
