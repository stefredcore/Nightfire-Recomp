/**
 * Manual function overrides for default.xbe (nightfire.exe)
 *
 * Addresses here are default.xbe's; Driving.xbe has its own file
 * (manual_driving.c), since the same sub_XXXXXXXX name is a different
 * function in each executable.
 *
 * scripts/recompile.ps1 passes this file to the lifter as --exclude-manual:
 * every `void sub_XXXXXXXX(void)` defined here is left out of the generated
 * code, and this definition is the one that links. An override that wraps
 * the generated body instead declares `extern void sub_XXXXXXXX_gen(void);`.
 *
 * recomp_lookup_manual() is consulted before the generated dispatch table on
 * every indirect call, for the functions that are only reached that way.
 *
 * Two kinds of override live here, and scripts/check_original.ps1 (run by
 * build.ps1) tells them apart. A fix that makes the game play as on the
 * console runs in both modes and says so in its body: a comment
 * "both modes: <why>". An enhancement asks nf_enhanced() (main.c) before it
 * writes anything, and in the original mode calls only the title's code.
 */

#include <ctype.h>
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include "recomp_types.h"
#include "recomp_funcs.h"
#include "nf_settings.h"
#include "nf_keys.h"
#include "nf_pad.h"

typedef void (*recomp_func_t)(void);

/* Reached only through the dispatch table: empty stubs, see
 * recomp_lookup_manual(). Direct calls still reach the generated sub_*, so
 * these carry names of their own (the same name as static was an error
 * outside MSVC, the generated one being declared in recomp_funcs.h). */
static void dispatch_0011A230(void)
{
    /* both modes: a hand translation the console needs, not an enhancement */
}

static void dispatch_0011A23B(void)
{
    /* both modes: a hand translation the console needs, not an enhancement */
}

static void dispatch_00114B94(void)
{
    /* both modes: a hand translation the console needs, not an enhancement */
    /* Original:
       MOV [0x0012FBC0], 0x0012F4EC
       RET
    */
}

static void dispatch_00114B9F(void)
{
    /* both modes: a hand translation the console needs, not an enhancement */
    /* Original:
       MOV [0x0012FBBC], 0x0012F4F0
       RET
    */
}

static float manual_i32_float(uint32_t state, uint32_t offset)
{
    int32_t value = (int32_t)MEM32(state + offset);
    float result = (float)value;

    if (value < 0)
        result += MEMF(0x0015D3F0);
    return result;
}

static void manual_00100610(uint32_t state, float *first, float *second)
{
    float x = manual_i32_float(state, 0xA90) * MEMF(state + 0x518)
            + MEMF(state + 0xAA8);
    float y = manual_i32_float(state, 0xA94) * MEMF(state + 0x51C)
            + MEMF(state + 0xAAC);
    float width = manual_i32_float(state, 0xA98) * MEMF(state + 0x518)
                * MEMF(0x0015D320);
    float height = manual_i32_float(state, 0xA9C) * MEMF(state + 0x51C)
                 * MEMF(0x0015D4F4);

    if ((MEM32(state + 8) & 0x8000) && MEM32(0x00111C30)) {
        x -= MEMF(0x0015D320);
        y -= MEMF(0x0015D320);
    }

    first[0] = width + x;
    first[1] = y - height;
    first[2] = MEMF(state + 0xAA0) * MEMF(state + 0x510);
    first[3] = 0.0f;
    second[0] = width;
    second[1] = height;
    second[2] = (MEMF(state + 0xAA4) - MEMF(state + 0xAA0))
              * MEMF(state + 0x510);
    second[3] = 0.0f;
}

static uint32_t manual_00101180(uint32_t state, uint32_t command)
{
    uint32_t flags = MEM32(MEM32(state + 0x380) + 4);
    uint32_t value1, value2;

    if ((flags & 0x12) == 0) {
        float x = manual_i32_float(state, 0xA90) * MEMF(state + 0x518)
                + MEMF(state + 0xAA8);
        float y = manual_i32_float(state, 0xA94) * MEMF(state + 0x51C)
                + MEMF(state + 0xAAC);

        if ((MEM32(state + 8) & 0x8000) && MEM32(0x00111C30)) {
            x -= MEMF(0x0015D320);
            y -= MEMF(0x0015D320);
        }

        MEM32(command) = 0x00100A20;
        MEMF(command + 4) = x;
        MEMF(command + 8) = y;
        MEM32(command + 12) = 0;
        MEM32(command + 16) = 0;
        command += 20;

        if ((MEM8(state + 0x23B8) & 1) == 0) {
            if (MEM32(0x00111C0C) == 2) {
                MEM32(state + 0x23AC) = MEM32(state + 0x510);
                MEMF(state + 0x23A8) = MEMF(state + 0x50C)
                    * MEMF(state + 0x504) * MEMF(state + 0x510);
            } else {
                MEMF(state + 0x23A8) = MEMF(state + 0xAA0)
                    * MEMF(state + 0x510);
                MEMF(state + 0x23AC) = MEMF(state + 0xAA4)
                    * MEMF(state + 0x510);
            }
        }
        value1 = MEM32(state + 0x23AC);
        value2 = MEM32(state + 0x23A8);
    } else {
        float first[4], second[4];

        manual_00100610(state, first, second);
        if ((MEM32(state + 8) & 0x200) == 0) {
            MEM32(command) = 0x00100A20;
            MEMF(command + 4) = first[0];
            MEMF(command + 8) = first[1];
            MEMF(command + 12) = first[2];
            MEMF(command + 16) = first[3];
            MEM32(command + 20) = 0x00100AF0;
            MEMF(command + 24) = second[0];
            MEMF(command + 28) = second[1];
            MEMF(command + 32) = second[2];
            MEMF(command + 36) = second[3];
            command += 40;
        }

        if ((MEM8(state + 0x23B8) & 2) == 0) {
            if (MEM32(0x00111C0C) == 2) {
                MEM32(state + 0x23B4) = MEM32(state + 0x510);
                MEMF(state + 0x23B0) = MEMF(state + 0x50C)
                    * MEMF(state + 0x504) * MEMF(state + 0x510);
            } else {
                MEM32(state + 0x23B0) = 0;
                MEM32(state + 0x23B4) = MEM32(state + 0x510);
            }
        }
        value1 = MEM32(state + 0x23B4);
        value2 = MEM32(state + 0x23B0);
    }

    MEM32(command) = 0x00080394;
    MEM32(command + 4) = value2;
    MEM32(command + 8) = value1;
    return command + 12;
}

void sub_00101180(void)
{
    /* both modes: a hand translation the console needs, not an enhancement */
    static int trace_enabled = -1;
    if (trace_enabled < 0)
        trace_enabled = getenv("RECOMP_TRACE_MANUAL") != NULL;
    if (trace_enabled)
        fprintf(stderr, "[MANUAL] 00101180 enter esp=%08X ecx=%08X edx=%08X\n",
                g_esp, g_ecx, g_edx);
    uint32_t command = manual_00101180(g_ecx, g_edx);
    g_eax = command;
    g_esp += 4;
    if (trace_enabled) {
        fprintf(stderr, "[MANUAL] 00101180 exit esp=%08X eax=%08X\n",
                g_esp, g_eax);
        fflush(stderr);
    }
}

void sub_001067C9(void)
{
    /* both modes: a hand translation the console needs, not an enhancement */
    g_edi = MEM32(g_esp);
    g_esp += 4;
    g_esi = MEM32(g_esp);
    g_esp += 4;
    g_esp += 8;
    g_esp += 12;
}

void sub_001019F0(void)
{
    /* both modes: a hand translation the console needs, not an enhancement */
    static int trace_enabled = -1;
    uint32_t entry_esp = g_esp;
    uint32_t param1 = MEM32(entry_esp + 4);
    uint32_t param2 = MEM32(entry_esp + 8);
    uint32_t param3 = MEM32(entry_esp + 12);
    uint32_t state = MEM32(0x001117C0);
    uint32_t command;

    if (trace_enabled < 0)
        trace_enabled = getenv("RECOMP_TRACE_MANUAL") != NULL;
    if (trace_enabled) {
        fprintf(stderr, "[MANUAL] 001019F0 enter esp=%08X args=%08X,%08X,%08X state=%08X\n",
                entry_esp, param1, param2, param3, state);
        fflush(stderr);
    }

    switch (param3) {
    case 1:
        MEM32(state + 0x8EC) = param1;
        MEM32(state + 0x8ED) = param2;
        MEM32(state + 0x8EE) |= 2;
        break;
    case 2:
        MEM32(state + 0x8EB) = param2;
        MEM32(state + 0x8EA) = param1;
        MEM32(state + 0x8EE) |= 1;
        break;
    case 3:
        MEM32(state + 0x8EE) &= ~2u;
        break;
    case 4:
        MEM32(state + 0x8EE) &= ~1u;
        break;
    default:
        break;
    }

    command = MEM32(state);
    if (MEM32(state + 4) <= command) {
        g_esp -= 4;
        MEM32(g_esp) = 0x00101A75;
        sub_00106910();
        command = g_eax;
    }

    g_ecx = state;
    g_edx = command;
    g_esp -= 4;
    MEM32(g_esp) = 0x00101A75;
    sub_00101180();
    MEM32(state) = g_eax;
    g_esp += 16;
    if (trace_enabled) {
        fprintf(stderr, "[MANUAL] 001019F0 exit esp=%08X eax=%08X\n",
                g_esp, g_eax);
        fflush(stderr);
    }
}

/* D3D device init (sub_00105AC0) allocates the fence semaphore, stores it at
 * device+0x34 and calls this function next (its only caller), with the device
 * in ecx, before it writes its first command. Registering the semaphore here
 * means the executor has the target before the first
 * BACK_END_WRITE_SEMAPHORE_RELEASE.
 *
 * main.c's watcher thread used to be the only registration, and it polls: in
 * about half the runs the first four releases came first and were dropped, the
 * word never got the values Present's frame wait (sub_00106650 from
 * sub_00103730) looks for, and the title spun there for good -- black screen,
 * 0 draws, during the second intro movie. The thread stays, for a device that
 * is created again. */
void sub_00106220_enter(void)
{
    /* both modes: the fence target D3D needs from the first command on */
    extern void nv2a_pb_set_semaphore_target(uint32_t guest_va);
    uint32_t sem = MEM32(g_ecx + 0x34);

    if (sem)
        nv2a_pb_set_semaphore_target(sem);
}

/* Present (sub_00103730, stdcall, one flags argument; 0 means 5) keeps two
 * frames in flight. After each swap sub_001036F0 inserts a fence and stores
 * it in a ring of two, [device+0x2124 + (count & 1) * 4], count being the
 * frame count [device+0x2C10] already bumped for that swap. Before the next
 * swap Present waits (sub_00106650, D3D's fence wait) on the other slot: the
 * fence after the swap two frames back. So the title builds a frame while
 * the two before it still wait for their vblanks, and what it reads from the
 * input reaches the screen two frames later -- ~47 ms from the look step to
 * the flip in The Exchange, against ~12 ms on the driving guns, where a
 * frame takes the whole 20 ms and nothing queues up.
 *
 * The enhanced mode keeps no frame in flight: after the swap it waits, the
 * same way, on the fence after that swap, so the next frame reads its input
 * once this one is on screen: ~16 ms to the flip at a steady 50 fps. Only in
 * the cases where Present waits at all (device flag 0x4000 with flags & 3,
 * else flags & 4). The original mode is the title's Present alone. */
extern void sub_00103730_gen(void);
extern void sub_00106650(void);
int nf_enhanced(void);  /* main.c */

void sub_00103730(void)
{
    uint32_t dev = 0, flags, fence, eax;
    int waits = 0;

    if (nf_enhanced() && (dev = MEM32(0x1117C0)) != 0) {
        flags = MEM32(g_esp + 4);
        if (!flags)
            flags = 5;
        waits = (MEM32(dev + 8) & 0x4000) ? (flags & 3) != 0 : (flags & 4) != 0;
    }
    sub_00103730_gen();
    if (waits) {
        fence = MEM32(dev + 0x2124 + (MEM32(dev + 0x2C10) & 1) * 4);
        if (fence) {
            eax = g_eax;
            g_esp -= 12;               /* sub_00106650(fence, 1), ret 8 */
            MEM32(g_esp + 8) = 1;
            MEM32(g_esp + 4) = fence;
            MEM32(g_esp) = 0x00103730;
            sub_00106650();
            g_eax = eax;               /* Present's own result */
        }
    }
}

/* Direct mouse look, the way the PC version turns: each frame the view turns
 * by the mouse counts since the last frame (sensitivity * 0.022 degrees per
 * count), with no stick, deadzone or smoothing in between. The pad keeps its
 * own path untouched.
 *
 * sub_000B7610 is the per-frame look step for the player entity in [esp+4];
 * its control block is [entity+0xBC]. In it the title's own manual aim moves
 * the view the same way this does: it subtracts from the frame's yaw step
 * [ctrl+0x28] (radians, positive turns left) and adds to the pitch
 * [ctrl+0x838] (+-1 for +-90 degrees, clamped by sub_000B7A50 right after),
 * both divided by the zoom [ctrl+0x860]. Movement modes 8-12 and 16 (no free
 * look) skip it, as the title does. Player 1 only: [ctrl+0x8DE] is the pad.
 *
 * The mouse owns the view from its last movement until pad 1's right stick
 * (0x2FF4C0/0x2FF4C4, as sub_000E76A0 scales it; the mouse no longer drives
 * it) moves again. */
extern void sub_000B7610_gen(void);
extern void sub_000AB180_gen(void);
int mkb_mouse_look(double *yaw_deg, double *pitch_deg);  /* xboxrecomp mkb_input.h */
void mkb_title_aiming(void);                               /* xboxrecomp mkb_input.h */
int nf_enhanced(void);  /* main.c: 0 in the original mode, where every
                         * enhancement below calls the title's code only */

static uint32_t s_mouse_look_ctrl;   /* control block the mouse owns, 0 none */

/* The mouse's look, its up and down turned round by the title's own Y axis
 * setting too: [0x1FE6D0] (player 1's input block, 0x158 bytes a player;
 * 1 inverted), what the pause menu's CONTROLS tab switches with X -- one
 * setting for the controller and the mouse. mkb.ini's invert_y turns it
 * round once more. */
static int mouse_look(double *yaw, double *pitch)
{
    if (!mkb_mouse_look(yaw, pitch))
        return 0;
    if (MEM8(0x1FE6D0) & 1)
        *pitch = -*pitch;
    return 1;
}
/* Whether player 1's right mouse button aims (weapon_scoped), read below while the title is using
 * the entity. The entity itself is not kept: it is freed when a level section
 * ends, and the input hook runs after that with nothing left to read. */
static int s_player_scoped;
static int s_player_missile;         /* player 1 steers a guided missile */

/* Weightless (Equinox): modes 8 and 9 (sub_000AA6F0) have no pitch -- it
 * zeroes [ctrl+0x838] -- and turn the whole body instead, by the yaw step
 * [ctrl+0x28] and a pitch step [ctrl+0x24] it sets each frame straight from
 * the look commands (sub_0006CA20 hands their raw values back): -k * command
 * 0 and 5, k = [0x17C104] * [0x15D3A8] * [0x15D590]; while aiming
 * ([weapon+0x50] bit 0) k * [0x15D4B8] / zoom * command 3 and 4. The title's
 * look skips these modes and the steps are spent before it runs, so the
 * mouse, gathered there, goes into the commands the next frame reads. */
static double s_space_yaw, s_space_pitch, s_space_zoom = 1.0;
static int s_space_aim;

static void space_command(int command, float v)
{
    MEMF(0x1FE6D0 + 0x14 + command * 4) += v;
    MEM8(0x1FE6D0 + 0x104 + command) |= 1;
}

static void space_look(void)
{
    double k = (double)MEMF(0x17C104) * MEMF(0x15D3A8) * MEMF(0x15D590);

    if ((s_space_yaw != 0.0 || s_space_pitch != 0.0) && k != 0.0) {
        if (s_space_aim) {
            k *= MEMF(0x15D4B8) / s_space_zoom;
            space_command(3, (float)(-s_space_yaw / k));
            space_command(4, (float)(-s_space_pitch / k));
        } else {
            space_command(0, (float)(s_space_yaw / k));
            space_command(5, (float)(s_space_pitch / k));
        }
    }
    s_space_yaw = s_space_pitch = 0.0;
}

/* The guided missile turns each frame by look command 0 across and 5 up and
 * down (raw, as sub_0006CA20 hands them back), times [0x17C100] (1.0) and
 * [0x15D46C] (pi/128 radians) -- a full stick about 1.4 degrees a frame.
 * The mouse turns it by its own angle instead, as it turns the view, through
 * the same commands, unclamped: a quick flick turns it further than the
 * stick could. The player's look step ignores mode 10, so the counts would
 * be lost otherwise. */
static void missile_look(void)
{
    double yaw, pitch, k = (double)MEMF(0x17C100) * MEMF(0x15D46C);

    if (!s_player_missile)
        return;
    s_player_missile = 0;           /* the look step sets it again */
    if (!mouse_look(&yaw, &pitch) || k <= 0.0)
        return;
    yaw *= 3.14159265358979 / 180.0;
    pitch *= 3.14159265358979 / 180.0;
    if (yaw != 0.0)
        space_command(0, (float)(yaw / k));
    if (pitch != 0.0)
        space_command(5, (float)(pitch / k));
}

/* Whether the right mouse button aims (0x13) rather than fires the other way
 * (0x0C) for the item in hand: a weapon with a scope (flags 0x40 at +0x68 of
 * its type's entry, 0x18CFA0 + type * 0x10C), or a gadget (types from 0x36
 * on: the camera lighter's second function is its manual aim, the other
 * gadgets have none, and the alternative fire would use them). */
static int weapon_scoped(uint32_t entity)
{
    uint32_t weapon = MEM32(entity + 0xB8);
    int type;

    if (!weapon)
        return 0;
    type = (int8_t)MEM8(weapon + 0x52);
    if (type >= 0x36)
        return 1;
    return type >= 0 && (MEM32(0x18CFA0 + type * 0x10C + 0x68) & 0x40) != 0;
}

void sub_000B7610(void)
{
    uint32_t entity = MEM32(g_esp + 4);
    uint32_t ctrl;
    int16_t mode;
    double yaw, pitch, zoom;
    float p;

    sub_000B7610_gen();
    if (!nf_enhanced())
        return;

    if (!entity || !(ctrl = MEM32(entity + 0xBC)) || (int8_t)MEM8(ctrl + 0x8DE) != 0)
        return;
    s_player_scoped = weapon_scoped(entity);
    mode = (int16_t)MEM16(entity + 0xD2);
    /* Flying a guided missile (the end of Exchange): mode 10 with
     * [entity+0xDB] 3, what the missile's flight (sub_00023670) asks of its
     * owner before it steers by the look commands. missile_look feeds it. */
    s_player_missile = mode == 10 && MEM8(entity + 0xDB) == 3;
    /* Aiming (the item's [+0x50] bit 0, set by the title's manual aim, the
     * scope and the lighter's camera too): the wheel zooms by itself. */
    if (MEM32(entity + 0xB8) && (MEM8(MEM32(entity + 0xB8) + 0x50) & 1))
        mkb_title_aiming();
    if (fabsf(MEMF(0x2FF4C0)) > 0.05f || fabsf(MEMF(0x2FF4C4)) > 0.05f)
        s_mouse_look_ctrl = 0;
    if (mode >= 10 && (mode <= 12 || mode == 16))
        return;
    if (!mouse_look(&yaw, &pitch)) {
        s_mouse_look_ctrl = 0;
        return;
    }
    if (yaw != 0.0 || pitch != 0.0)
        s_mouse_look_ctrl = ctrl;
    zoom = MEMF(ctrl + 0x860);
    if (!(zoom >= 1.0))
        zoom = 1.0;
    /* Weightless (Equinox): space_look below. */
    if (mode == 8 || mode == 9) {
        s_space_yaw += yaw * (3.14159265358979 / 180.0) / zoom;
        s_space_pitch += pitch * (3.14159265358979 / 180.0) / zoom;
        s_space_aim = MEM32(entity + 0xB8) && (MEM8(MEM32(entity + 0xB8) + 0x50) & 1);
        s_space_zoom = zoom;
        return;
    }
    /* Turning is the mode's own: of the handlers the player update calls by
     * mode (jump table 0xADCA4), only those of 0-4 (through sub_000A9CF0)
     * and 5 set the yaw
     * step from the turn command. The others -- hanging on a rope in Chain
     * Reaction among them -- ignore the stick, and a turn there would only
     * pull the player off the climb. */
    if (mode >= 0 && mode <= 5)
        MEMF(ctrl + 0x28) -= (float)(yaw * (3.14159265358979 / 180.0) / zoom);
    p = MEMF(ctrl + 0x838) + (float)(pitch / 90.0 / zoom);
    MEMF(ctrl + 0x838) = p > 1.0f ? 1.0f : p < -1.0f ? -1.0f : p;
}

/* Look spring: once the look input stops ([ctrl+0xF0] 2 or 3), this pulls
 * the pitch [ctrl+0x838] 7.5% a frame toward [ctrl+0x83C], the middle of the
 * screen. Right for a stick that springs back to centre, wrong for a mouse,
 * which stays where it was put: while the mouse owns the view the pitch keeps
 * its value, as with the PC version's lookspring off. */
void sub_000AB180(void)
{
    uint32_t ctrl = g_ecx;
    float pitch;

    if (!nf_enhanced()) {
        sub_000AB180_gen();
        return;
    }
    pitch = MEMF(ctrl + 0x838);
    sub_000AB180_gen();
    if (ctrl && ctrl == s_mouse_look_ctrl)
        MEMF(ctrl + 0x838) = pitch;
}

/* Auto aim: sub_000B9950 picks the enemy nearest the crosshair inside a cone
 * and aims at it, when the profile's auto aim option is on (the player's
 * option byte at 0x1FE6D1, 0x1FE6D2 in multiplayer, [0x260018] set) and
 * manual aim is not held. A mouse aims by itself, as on the PC: while it
 * owns the view the option reads off for the call. Weapons that always lock
 * on (0x50, 0x51) do so regardless, as before. */
extern void sub_000B9950_gen(void);

void sub_000B9950(void)
{
    uint32_t entity = MEM32(g_esp + 4);
    uint32_t ctrl = entity ? MEM32(entity + 0xBC) : 0;
    uint32_t option;
    uint8_t keep;

    if (!nf_enhanced() || !ctrl || ctrl != s_mouse_look_ctrl) {
        sub_000B9950_gen();
        return;
    }
    option = 0x1FE6D0 + (int8_t)MEM8(ctrl + 0x8DE) * 0x158 + (MEM32(0x260018) ? 2 : 1);
    keep = MEM8(option);
    MEM8(option) = 0;
    sub_000B9950_gen();
    MEM8(option) = keep;
}

/* Keyboard movement as its own scheme. sub_0006CF50 fills the command table
 * every frame from the pads, through the player's control scheme: four
 * entries of 0x158 bytes from 0x1FE6D0, commands as floats from +0x14.
 * Command 0 turns (sub_000A9CF0 makes it the yaw step [ctrl+0x28]), 1
 * strafes (+ left, into [ctrl+0x0C]), 2 walks (+ forward, [ctrl+0x14]).
 * Which stick lands on which depends on the scheme -- in "Classic Bond" the
 * left stick turns -- so the PC's +forward/+back/+moveleft/+moveright
 * (mkb.ini) go straight to commands 2 and 1 of player 1's entry, the
 * first, on top of what the pad gave. A command also has a byte at
 * +0x104 + command whose bit 0 says it has input this frame; sub_0006CA20
 * reads 0 without it, so a key sets it as the pad's stick does. */
extern void sub_0006CF50_gen(void);
int mkb_action(const char *name);  /* xboxrecomp mkb_input.h */

static void mkb_command(int command, float keys)
{
    uint32_t va = 0x1FE6D0 + 0x14 + command * 4;
    float v = MEMF(va) + keys;
    MEMF(va) = v > 1.0f ? 1.0f : v < -1.0f ? -1.0f : v;
    MEM8(0x1FE6D0 + 0x104 + command) |= 1;
}

/* The keyboard's buttons as their own scheme. sub_000DE720 turns each pad
 * into commands through the player's control scheme, and after it
 * sub_0006CF50 makes the press edges, the gates and the menus' repeat from
 * the values. The keys write the values a pad button leaves there, after
 * sub_000DE720 and before all that, so a key behaves as its button does,
 * but each key gives one command: on the pad D-pad up is the menu's up
 * (0x1A), the next gadget (0x0B) and the zoom (0x15) at once.
 *
 * Who reads what: the menus 0x1A-0x1D up/down/left/right, the pause menu
 * 0x1E start, 0x1F accept, 0x22 back (sub_00072E20); 0x19 skips a movie
 * (Start, A or B; the fire button gives it too while no menu is open, so a
 * click skips as A does -- in a menu it cuts the menu's own animations
 * short, sub_00094370 -> sub_0007FEA0, and leaves a sliding pause menu half
 * way); 0x20/0x21 are the menus' Y and X.
 * In play: 0x07 jump,
 * 0x08 crouch, 0x09 fire, 0x0E use/reload (apart: sub_000B86B0), 0x0D vision (sub_000B4EC0), 0x0F
 * and 0x10 previous and next weapon, 0x0A and 0x0B previous and next gadget,
 * 0x0C alternative fire (sub_000BA9EC), 0x13 manual aim. sub_000DE720 makes
 * D-pad up and down (0x15, 0x14) the zoom axis 0x06 = 0x14 - 0x15 and
 * clears them, so the zoom keys write that axis. */
static const struct { const char *action; uint8_t cmd[2]; } k_mkb_cmds[] = {
    { "attack", { 0x09, 0xFF } }, { "aim", { 0x13, 0xFF } }, { "jump", { 0x07, 0xFF } },
    { "duck", { 0x08, 0xFF } }, { "use", { 0x0E, 0xFF } }, { "reload", { 0x0E, 0xFF } },
    { "vision", { 0x0D, 0xFF } },
    { "nextweapon", { 0x10, 0xFF } }, { "prevweapon", { 0x0F, 0xFF } },
    { "nextgadget", { 0x0B, 0xFF } }, { "prevgadget", { 0x0A, 0xFF } },
    { "pause", { 0x1E, 0x19 } }, { "menu_accept", { 0x1F, 0x19 } }, { "menu_back", { 0x22, 0x19 } },
    { "menu_up", { 0x1A, 0xFF } }, { "menu_down", { 0x1B, 0xFF } },
    { "menu_left", { 0x1C, 0xFF } }, { "menu_right", { 0x1D, 0xFF } },
    { "menu_y", { 0x20, 0xFF } }, { "menu_x", { 0x21, 0xFF } },
};

/* Use and reload apart. The pad has one button for both (command 0x0E).
 * sub_0006C9A0(player, command, flags) answers whether a command is down
 * (its flag byte at 0x1FE7D4 + player * 0x158 + command). The weapon's code
 * asks it for 0x0E from 0xBBB8C (sub_000BB300) and on a press first tries
 * to use what is near (sub_000B86B0, from 0xBBBAF only: AL set if it used
 * something); only if nothing was used it reloads (the weapon's state 6).
 * The other askers of 0x0E use things too. So with keys on +reload: the
 * weapon's press comes from either key; a +reload key alone skips the use
 * (nothing used, so a reload), a +use key alone reports a use (so never a
 * reload); every other asker answers the +use keys only. The pad's button,
 * down too, stays as it was. With no key on +reload, +use does both, as
 * before. Player 1 only: the keys are player 1's. */
extern void sub_0006C9A0_gen(void);
extern void sub_000B86B0_gen(void);
const char *mkb_bound_key(const char *name, int n);   /* xboxrecomp mkb_input.h */
static int s_use_key, s_reload_key = -1, s_use_pad;   /* -1: use and reload not apart */
/* Player 1's pad on the layout Custom (pad_custom_frame): its use and reload
 * buttons down, and whether they are two. */
static int s_pad_custom0, s_pad_use_btn, s_pad_reload_btn, s_pad_split;

/* Before the keys add theirs (sub_000DE720): whether the pad's button gives
 * 0x0E in one of the game's layouts, and what asks for use and for reload --
 * the keys (+use alone does both while +reload has no key) and Custom's
 * buttons. */
static void use_reload_frame(void)
{
    int kb_apart = mkb_bound_key("+reload", 0) != NULL, kb_use = mkb_action("use");

    s_use_pad = !s_pad_custom0 && MEMF(0x1FE6E4 + 0x0E * 4) != 0.0f;
    s_use_key = kb_use || s_pad_use_btn;
    s_reload_key = kb_apart || s_pad_split ? (kb_apart ? mkb_action("reload") : kb_use) || s_pad_reload_btn : -1;
}

static int use_reload_apart(void)
{
    return s_reload_key >= 0 && !s_use_pad;
}

void sub_0006C9A0(void)
{
    if (nf_enhanced() && use_reload_apart() && MEM16(g_esp + 4) == 0 && MEM32(g_esp + 8) == 0x0E
            && MEM32(g_esp) != 0x000BBB8C && !s_use_key) {
        g_eax = 0;                  /* not down; cdecl, ret */
        g_esp += 4;
        return;
    }
    sub_0006C9A0_gen();
}

void sub_000B86B0(void)
{
    if (nf_enhanced() && use_reload_apart() && MEM32(g_esp) == 0x000BBBAF) {
        if (s_reload_key && !s_use_key) {
            g_eax = 0;              /* nothing used: the reload; ret */
            g_esp += 4;
            return;
        }
        if (s_use_key && !s_reload_key) {
            sub_000B86B0_gen();
            g_eax = (g_eax & ~0xFFu) | 1;   /* as if used: no reload */
            return;
        }
    }
    sub_000B86B0_gen();
}

/* The menus with the mouse. The frontend runs up to five windows of 0x1D8
 * bytes from 0x25F1D0 (sub_00094370): +0x1B4 counts its use, +0x1D1 is set
 * while it is open, and a window takes input unless the one before it is
 * open too. Its menu at [+0x1BC] lists elements from [menu+0x94] less
 * [menu+0xA0] * 4, each linked by its first dword, with a rectangle at
 * +0x70..+0x76 (x, y, w, h, relative to the menu's own +0x70/+0x72), +0x7A
 * set and +0x7B 0x0D for one that cannot be chosen. The chosen element is
 * whichever holds a point, the window's pointer at [+0x94] +0x24/+0x26
 * (sub_00073370); the D-pad moves that point from element to element
 * (sub_000734D0). So the mouse sets the point when it moves over an element,
 * and a left click there is the accept (0x1F). */
#define MENU_WINDOW(i) (0x25F1D0 + (uint32_t)(i) * 0x1D8)
int xbox_FramebufferWindowPointer(int *x, int *y);   /* xboxrecomp video_player.h */
void mkb_pointer_show(void);                         /* xboxrecomp mkb_input.h */
int mkb_pointer_click(void);

static int menus_open(void)
{
    int i;

    for (i = 0; i < 5; i++)
        if (MEM32(MENU_WINDOW(i) + 0x1B4))
            return 1;
    return 0;
}

static uint32_t menu_element_at(uint32_t win, int x, int y)
{
    uint32_t menu = MEM32(win + 0x1BC), e;
    int rx, ry, n;

    if (!menu || !(e = MEM32(menu + 0x94)))
        return 0;
    e -= MEM32(menu + 0xA0) * 4;
    rx = x - (int16_t)MEM16(menu + 0x70);
    ry = y - (int16_t)MEM16(menu + 0x72);
    for (n = 0; e && n < 512; e = MEM32(e), n++) {
        int ex = (int16_t)MEM16(e + 0x70), ey = (int16_t)MEM16(e + 0x72);
        if (rx > ex && rx < ex + (int16_t)MEM16(e + 0x74) && ry > ey && ry < ey + (int16_t)MEM16(e + 0x76)
                && !MEM8(e + 0x7A) && MEM8(e + 0x7B) != 0x0D)
            return e;
    }
    return 0;
}

/* The windows that take input (sub_00094370): open, the one before them not. */
static int menu_takes_input(int i)
{
    uint32_t win = MENU_WINDOW(i);
    return MEM8(win + 0x1D1) && !(i && MEM8(win - 7));
}

/* 2: something to choose, or a page to read with a bar of prompts (the
 * driving controller's picture: nothing on it can be chosen, and its
 * "~B Back" is what leaves it -- a prompt's text begins with '~', in the
 * lower part); 1: only an element as large as the screen (the title
 * picture, any key to go on); 0: nothing (the logos, a loading screen). */
static int menu_choosable(int i)
{
    uint32_t menu = MEM32(MENU_WINDOW(i) + 0x1BC), e, s;
    int n, found = 0, prompts = 0;

    if (!menu || !(e = MEM32(menu + 0x94)))
        return 0;
    e -= MEM32(menu + 0xA0) * 4;
    for (n = 0; e && n < 512; e = MEM32(e), n++) {
        int w = (int16_t)MEM16(e + 0x74), h = (int16_t)MEM16(e + 0x76);
        if (MEM8(e + 0x7B) == 5 && (MEM8(e + 0x7A) == 0 || MEM8(e + 0x7A) == 2)
                && (int16_t)MEM16(e + 0x72) >= 300 && (s = MEM32(e + 0xBC)) != 0 && MEM8(s) == '~')
            prompts = 1;
        if (MEM8(e + 0x7A) || MEM8(e + 0x7B) == 0x0D || w <= 0 || h <= 0)
            continue;
        if (w < 600 || h < 440)
            return 2;
        found = 1;
    }
    return found ? found : prompts ? 2 : 0;
}

/* The pointer shows once the mouse moves over a menu that has something to
 * choose, and stays until the menus close: not over a loading screen or a
 * title card, and not while the mouse rests. */
static int s_menu_wx[5], s_menu_wy[5];   /* the mouse where it last set each pointer */

/* Menus of rows (the options): the rows are texts (type 5) that cannot be
 * chosen themselves; a value chooser (type 10, sub_00097BE0) steps through
 * them with up and down, and the row it stands on shows in its style word
 * at +0x94, 0x64FC03FF against 0x64FC02FF for the others. */
typedef struct { uint32_t e; int x, y, w, h; } MenuRow;

static int menu_rows(uint32_t win, MenuRow *row, int cap, int *sel)
{
    uint32_t menu = MEM32(win + 0x1BC), e;
    int n = 0, i, j, chosen = 0, mx, my;

    *sel = -1;
    if (!menu || !(e = MEM32(menu + 0x94)))
        return 0;
    e -= MEM32(menu + 0xA0) * 4;
    mx = (int16_t)MEM16(menu + 0x70);
    my = (int16_t)MEM16(menu + 0x72);
    for (i = 0; e && i < 512 && n < cap; e = MEM32(e), i++) {
        uint8_t b = MEM8(e + 0x95);
        int h = (int16_t)MEM16(e + 0x76);
        if (MEM8(e + 0x7B) != 5 || (MEM32(e + 0x94) & 0xFFFF00FFu) != 0x64FC00FFu || (b != 2 && b != 3)
                || h <= 0 || h > 40)
            continue;
        row[n].e = e;
        row[n].x = mx + (int16_t)MEM16(e + 0x70);
        row[n].y = my + (int16_t)MEM16(e + 0x72);
        row[n].w = (int16_t)MEM16(e + 0x74);
        row[n].h = h;
        chosen += b == 3;
        n++;
    }
    for (i = 1; i < n; i++)                       /* top to bottom */
        for (j = i; j > 0 && row[j].y < row[j - 1].y; j--) {
            MenuRow t = row[j];
            row[j] = row[j - 1];
            row[j - 1] = t;
        }
    for (i = 0; i < n && chosen == 1; i++)
        if (MEM8(row[i].e + 0x95) == 3)
            *sel = i;
    return n >= 2 && *sel >= 0 ? n : 0;
}

/* The row under the mouse: within the rows' left and right edges, and up to
 * half the gap to the row above and below. */
static int menu_row_at(const MenuRow *row, int n, int x, int y)
{
    int i, l = row[0].x, r = row[0].x + row[0].w;

    for (i = 1; i < n; i++) {
        if (row[i].x < l)
            l = row[i].x;
        if (row[i].x + row[i].w > r)
            r = row[i].x + row[i].w;
    }
    if (x < l - 24 || x > r + 24)
        return -1;
    for (i = 0; i < n; i++) {
        int top = i ? (row[i - 1].y + row[i - 1].h + row[i].y) / 2 : row[i].y - 4;
        int bottom = i + 1 < n ? (row[i].y + row[i].h + row[i + 1].y) / 2 : row[i].y + row[i].h + 4;
        if (y >= top && y < bottom)
            return i;
    }
    return -1;
}

/* The prompt bar ("~A Select  ~Y Create  ~V Scroll  ~B Back"): one text
 * element (type 5) in the lower part (the pause menu's sits at y 341), its
 * string at [+0xBC], "~" and a letter
 * for a pad button's picture, the line centred on the element. A click on a
 * button or its word gives that button's command. The game measures the line
 * with its font; these widths, in menu units, were measured off the codename
 * menu (a picture 17, a space 4, capitals 9, most small letters 8, the narrow
 * ones less) and put each part within a few units of where it is drawn; the
 * parts meet halfway across the gaps between them. */
static int prompt_char_width(char c)
{
    if (c == ' ')
        return 4;
    if (c == 'i' || c == 'l' || c == 'I' || c == 'j' || c == '.' || c == ',' || c == '\'' || c == '!' || c == ':')
        return 4;
    if (c == 'f' || c == 'r' || c == 't')
        return 6;
    if (c == 'm' || c == 'w' || c == 'M' || c == 'W')
        return 11;
    if (c >= 'A' && c <= 'Z')
        return 9;
    return 8;
}

static uint8_t prompt_command(char button)
{
    switch (button) {
    case 'A': return 0x1F;   /* accept */
    case 'B': return 0x22;   /* back */
    case 'Y': return 0x20;
    case 'X': return 0x21;
    case 'S': return 0x1E;   /* start: continue */
    }
    return 0;
}

/* The command of the prompt under (x, y) in a window's menu, 0 for none. */
static uint8_t menu_prompt_at(uint32_t win, int x, int y)
{
    uint32_t menu = MEM32(win + 0x1BC), e, s;
    int n;

    if (!menu || !(e = MEM32(menu + 0x94)))
        return 0;
    e -= MEM32(menu + 0xA0) * 4;
    for (n = 0; e && n < 512; e = MEM32(e), n++) {
        int ex = (int16_t)MEM16(menu + 0x70) + (int16_t)MEM16(e + 0x70);
        int ey = (int16_t)MEM16(menu + 0x72) + (int16_t)MEM16(e + 0x72);
        int ew = (int16_t)MEM16(e + 0x74), eh = (int16_t)MEM16(e + 0x76);
        char text[128], part_button[16];
        int part_left[16], part_right[16], parts = 0, len, i, width, left;
        if (MEM8(e + 0x7B) != 5 || ey < 300 || y < ey - 4 || y > ey + eh + 4)
            continue;
        s = MEM32(e + 0xBC);
        if (!s || MEM8(s) != '~')
            continue;
        for (len = 0; len + 1 < (int)sizeof text && MEM8(s + len) >= 0x20 && MEM8(s + len) < 0x7F; len++)
            text[len] = (char)MEM8(s + len);
        text[len] = 0;
        width = 0;
        for (i = 0; i < len; i++)
            width += text[i] == '~' && i + 1 < len ? (i++, 17) : prompt_char_width(text[i]);
        left = ex + (ew - width) / 2;
        for (i = 0; i < len && parts < 16; i++) {
            if (text[i] == '~' && i + 1 < len) {
                part_button[parts] = text[i + 1];
                part_left[parts] = left;
                part_right[parts] = left + 17;
                parts++;
                left += 17;
                i++;
                continue;
            }
            left += prompt_char_width(text[i]);
            if (parts && text[i] != ' ')
                part_right[parts - 1] = left;
        }
        for (i = 0; i < parts; i++) {
            int l = i ? (part_right[i - 1] + part_left[i]) / 2 : part_left[i] - 6;
            int r = i + 1 < parts ? (part_right[i] + part_left[i + 1]) / 2 : part_right[i] + 6;
            if (x >= l && x < r)
                return prompt_command(part_button[i]);
        }
    }
    return 0;
}

static int s_menu_accept;   /* a click that began on the chosen row, held */
static int s_pause_edit;    /* the pause menu's Controls edited (pause_frame) */
static int s_pclick, s_pclick_x, s_pclick_y;   /* there: a click, read by pause_frame */
static uint8_t s_pclick_prompt;                /* there: the prompt clicked */
static uint8_t s_menu_prompt;   /* the command of the prompt clicked, held */

/* Widescreen (enhanced, RECOMP_DISPLAY_ASPECT): the back end squeezes what is
 * drawn over the world to 4:3 widths by this factor. */
void nf_backend_menu_box(int on, int x0, int y0, int x1, int y1);   /* nv2a_d3d11_backend.c */

static float s_display_sq = -1.0f, s_display_as = -1.0f;   /* -1: from the variable again */

static float display_squeeze(void)
{
    float sq = s_display_sq;
    if (sq < 0.0f) {
        const char *e = getenv("RECOMP_DISPLAY_ASPECT");
        float a = 0.0f, b = 0.0f;
        sq = 1.0f;
        if (e && sscanf(e, "%f:%f", &a, &b) == 2 && a > 0.0f && b > 0.0f && a / b > 4.0f / 3.0f + 0.01f)
            sq = (4.0f / 3.0f) / (a / b);
        s_display_sq = sq;
    }
    return sq;
}

/* Ultrawide (enhanced, RECOMP_DISPLAY_ASPECT wider than 16:9): the shape of
 * the picture, else 0. */
static float display_ultrawide(void)
{
    float as = s_display_as;
    if (as < 0.0f) {
        const char *e = getenv("RECOMP_DISPLAY_ASPECT");
        float a = 0.0f, b = 0.0f;
        as = 0.0f;
        if (e && sscanf(e, "%f:%f", &a, &b) == 2 && a > 0.0f && b > 0.0f
                && a / b > 16.0f / 9.0f + 0.01f)
            as = a / b;
        s_display_as = as;
    }
    return as;
}

/* A camera's projection (index [esp+4], camera at [0x1F661C + 4 * index]):
 * the title sets its shape at +0x100 to 4/3, or 16/9 with the console's
 * widescreen setting -- halved or doubled for split-screen -- and divides
 * the horizontal scale at +0xEC by it. Nightfire on the Xbox has no wider
 * shape; ultrawide takes the 16:9 one that much wider, so the world fills a
 * 21:9 picture at the same height (more at the sides, as 16:9 shows more
 * than 4:3). A shape that is not one the title set -- the call returned
 * early, the shape is already widened -- is left alone. */
extern void sub_00025190_gen(void);

/* The angle the title gave each player's camera (sub_00025190's second
 * argument, vertical, in radians), 0 until it has: what Field of View widens,
 * and what the camera gets back where the setting does not apply. */
static float s_fov_game[4];

void sub_00025190(void)
{
    uint32_t index = (uint32_t)MEM16(g_esp + 4);
    uint32_t cam = MEM32(0x1F661C + index * 4);
    float angle = MEMF(g_esp + 8);
    float k, v;

    sub_00025190_gen();
    if (index < 4 && cam && MEMF(cam + 0x104) == angle)
        s_fov_game[index] = angle;
    if (!nf_enhanced() || !cam || !(display_ultrawide() > 0.0f))
        return;
    v = MEMF(cam + 0x100);
    if (fabsf(v - 16.0f / 9.0f) > 1e-4f && fabsf(v - 8.0f / 9.0f) > 1e-4f
            && fabsf(v - 32.0f / 9.0f) > 1e-4f)
        return;
    k = display_ultrawide() / (16.0f / 9.0f);
    MEMF(cam + 0x100) = v * k;
    MEMF(cam + 0xEC) = MEMF(cam + 0xEC) / k;
}

/* Aspect Ratio or Resolution changed on the settings page (enhanced), after
 * nf_settings_apply set the variables anew: the game's widescreen setting as
 * its own option sets it (sub_00081DD0: 0x1DF9E8 and 0x1F6610, then each
 * camera's projection again), each camera at the field of view it has
 * (+0x104, which sub_00025190 keeps); the back end makes its surfaces again
 * at its next flip. */
void nf_backend_display_changed(void);   /* nv2a_d3d11_backend.c */
static uint32_t guest_call(void (*fn)(void), int n, const uint32_t *args);

void xbox_FramebufferWindowShowOutline(float aspect, uint32_t ms);   /* xboxrecomp video_player.h */

static void display_changed(void)
{
    const char *e = getenv("RECOMP_DISPLAY_ASPECT");
    uint32_t i, cam, wide = e && *e ? 1 : 0;

    s_display_sq = s_display_as = -1.0f;
    MEM32(0x1DF9E8) = wide;
    MEM32(0x1F6610) = wide;
    for (i = 0; i < 9; i++)
        if ((cam = MEM32(0x1F661C + i * 4)) != 0 && MEM32(cam + 0x104)) {
            /* the title's angle, not one Field of View widened */
            uint32_t a[2] = { i, MEM32(cam + 0x104) };
            if (i < 4 && s_fov_game[i] != 0.0f)
                memcpy(&a[1], &s_fov_game[i], 4);
            guest_call(sub_00025190, 2, a);
        }
    nf_backend_display_changed();
}

/* Field of View (enhanced; nightfire.ini [Graphics] FieldOfView, which
 * src/main.c puts in NF_FOV): the horizontal angle of a 4:3 picture, in
 * degrees, while a player looks through the eyes of the character. The title's is 75 --
 * the 60 degrees vertical it gives its cameras, as horizontal degrees at
 * 4:3 -- and 75 changes nothing. Widescreen and ultrawide widen it from
 * there as they widen the title's. The zoom (+0xF4 not 1), cutscenes and
 * every other camera keep the title's angle. */
#define NF_GAME_FOV 75

int nf_fov(void)
{
    const char *e = getenv("NF_FOV");
    int v = e ? atoi(e) : NF_GAME_FOV;
    return v >= 60 && v <= 120 ? v : NF_GAME_FOV;
}

/* The camera's angle (+0x104) and the two scales the title made from it
 * (+0xEC, +0xF0: the cotangent of half the angle, as sub_00025190 sets
 * them, each times its own shape), from one angle to another. */
static void fov_set(uint32_t view, float angle)
{
    float now = MEMF(view + 0x104), k;

    if (now == angle || !(now > 0.0f) || !(angle > 0.0f))
        return;
    k = tanf(now * 0.5f) / tanf(angle * 0.5f);
    MEMF(view + 0xEC) *= k;
    MEMF(view + 0xF0) *= k;
    MEMF(view + 0x104) = angle;
}

/* A player's camera, each frame (sub_000A8A60, player): the controller at
 * +0xBC, its view index at +0x8DE, its camera at +0x8E0 -- 0 and 0xE are
 * the player's own eyes (the same case of the camera's switch). The angle is
 * set after the title has placed the camera; the projection is made from it
 * when the frame is drawn (sub_000DD950). */
extern void sub_000A8A60_gen(void);
static void fp_note(int idx, uint32_t player, uint32_t model, float scene, float game);

void sub_000A8A60(void)
{
    uint32_t player = MEM32(g_esp + 4), ctrl, view;
    int idx, fov;
    uint8_t mode;
    float want;

    sub_000A8A60_gen();
    if (!nf_enhanced() || !player || !(ctrl = MEM32(player + 0xBC)))
        return;
    idx = (int8_t)MEM8(ctrl + 0x8DE);
    if (idx < 0 || idx > 3 || !(view = MEM32(0x1F661C + (uint32_t)idx * 4))
            || !(s_fov_game[idx] > 0.0f))
        return;
    want = s_fov_game[idx];
    mode = MEM8(ctrl + 0x8E0);
    fov = nf_fov();
    if (fov != NF_GAME_FOV && (mode == 0 || mode == 0xE) && MEMF(view + 0xF4) == 1.0f) {
        const float half_game = (float)NF_GAME_FOV * 0.5f * 3.14159265f / 180.0f;
        float s = tanf((float)fov * 0.5f * 3.14159265f / 180.0f) / tanf(half_game);
        want = 2.0f * atanf(tanf(want * 0.5f) * s);
    }
    fov_set(view, want);
    fp_note(idx, want != s_fov_game[idx] ? player : 0, MEM32(ctrl + 0x778), want, s_fov_game[idx]);
}

/* The Field of View leaves the hands and the weapon as they are on the
 * console: the first-person model ([controller+0x778]) is drawn with the
 * title's own angle, the rest of the picture with the player's. What is placed
 * at the model's bones while the game plays -- shells, the muzzle flash,
 * tracers -- is drawn with the player's angle, so its place is moved to where
 * the weapon shows it. Only while a camera is widened (fp_note). */
static struct {
    uint32_t player, model;
    float scene, game;              /* vertical angles, radians */
} s_fp[4];
static int s_fp_drawing;

static void fp_note(int idx, uint32_t player, uint32_t model, float scene, float game)
{
    s_fp[idx].player = player;
    s_fp[idx].model = player ? model : 0;
    s_fp[idx].scene = scene;
    s_fp[idx].game = game;
}

/* Which view's first-person model an object is, or one of its parts
 * (the model's animation at +0xB8: its rig at +0x74 with the count of parts
 * at +0x29, the parts at +0xA0, as sub_00011920 reads them); -1 if none. */
static int fp_owner(uint32_t obj)
{
    int i;
    uint32_t j, n, anim, rig, parts;

    if (!obj)
        return -1;
    for (i = 0; i < 4; i++) {
        uint32_t model = s_fp[i].model;
        if (!model)
            continue;
        if (obj == model)
            return i;
        if (!(anim = MEM32(model + 0xB8)) || !(rig = MEM32(anim + 0x74))
                || !(parts = MEM32(anim + 0xA0)))
            continue;
        n = MEM8(rig + 0x29);
        for (j = 0; j < n; j++)
            if (MEM32(parts + j * 4) == obj)
                return i;
    }
    return -1;
}

static uint32_t f2u(float f)
{
    uint32_t u;
    memcpy(&u, &f, 4);
    return u;
}

/* The projection as sub_000DD950 makes it, here with another angle: the
 * matrix (sub_000E84A0: out, shape, 0, degrees, near 0.01, far 3000), set
 * (sub_000E3AA0) and put together with the camera again (sub_000E4E80 with
 * the camera's own matrix). Radians to degrees by the title's own factor. */
static void fp_projection(uint32_t view, float angle)
{
    uint32_t sp = g_esp, out, a[6];

    g_esp -= 0x80;
    out = g_esp + 0x20;
    a[0] = out;
    a[1] = MEM32(view + 0x100);
    a[2] = 0;
    a[3] = f2u(angle / MEMF(view + 0xF4) * MEMF(0x161D90));
    a[4] = 0x3C23D70A;
    a[5] = 0x453B8000;
    guest_call(sub_000E84A0, 6, a);
    guest_call(sub_000E3AA0, 1, &out);
    a[0] = 0x2FF16C;
    guest_call(sub_000E4E80, 1, a);
    g_esp = sp;
}

/* The three that draw a model (object, view): the first-person model with
 * the title's angle, then the projection of the frame as it was -- the
 * matrix sub_000E3AA0 was given (0x2FF0EC) set again, as the title sets it. */
static void fp_draw(void (*gen)(void))
{
    uint32_t obj = MEM32(g_esp + 4), view, sp, saved, k, keep[16];
    int i;

    if (s_fp_drawing || (i = fp_owner(obj)) < 0
            || !(view = MEM32(0x1F661C + (uint32_t)i * 4))
            || MEMF(view + 0x104) != s_fp[i].scene) {
        gen();
        return;
    }
    for (k = 0; k < 16; k++)
        keep[k] = MEM32(0x2FF0EC + 4 * k);
    fp_projection(view, s_fp[i].game);
    s_fp_drawing = 1;
    gen();
    s_fp_drawing = 0;
    /* Below the stack only now: what the model's drawing used is free. */
    sp = g_esp;
    g_esp -= 0x80;
    saved = g_esp + 0x20;
    for (k = 0; k < 16; k++)
        MEM32(saved + 4 * k) = keep[k];
    guest_call(sub_000E3AA0, 1, &saved);
    k = 0x2FF16C;
    guest_call(sub_000E4E80, 1, &k);
    g_esp = sp;
}

extern void sub_000DA750_gen(void);
extern void sub_00068930_gen(void);
extern void sub_00016C20_gen(void);
void sub_000DA750(void)
{
    if (nf_enhanced()) fp_draw(sub_000DA750_gen); else sub_000DA750_gen();
}
void sub_00068930(void)
{
    if (nf_enhanced()) fp_draw(sub_00068930_gen); else sub_00068930_gen();
}
void sub_00016C20(void)
{
    if (nf_enhanced()) fp_draw(sub_00016C20_gen); else sub_00016C20_gen();
}

/* A point moved, around the player's eyes, as far sideways and up as the
 * narrower angle shows it: k = tan(scene/2) / tan(game/2). */
static void fp_squash(const float eye[3], const float r[3], const float u[3],
                      float k, uint32_t v)
{
    float d[3], x, y;
    int c;

    for (c = 0; c < 3; c++)
        d[c] = MEMF(v + 4 * c) - eye[c];
    x = d[0] * r[0] + d[1] * r[1] + d[2] * r[2];
    y = d[0] * u[0] + d[1] * u[1] + d[2] * u[2];
    for (c = 0; c < 3; c++)
        MEMF(v + 4 * c) += (k - 1.0f) * (r[c] * x + u[c] * y);
}

/* A bone's place (object, bone, part, position out, matrix out; the matrix
 * 0x3C bytes, rows 16 apart, its place at +0x30). While the game plays, not
 * while the model is drawn. The eyes: their place by sub_000A89A0 (out,
 * player, 0); their axes the player's (+0x70) turned by the pitch
 * ([controller+0x838], quarter turns, upward negative), as sub_000D67B0
 * and sub_000D6D20 make them. */
extern void sub_00013070_gen(void);

void sub_00013070(void)
{
    uint32_t obj = MEM32(g_esp + 4), pos = MEM32(g_esp + 16), mat = MEM32(g_esp + 20);
    uint32_t player, ctrl, sp, out, m;
    float eye[3], r[3], u[3], k, a, ca, sa;
    int i, c;

    sub_00013070_gen();
    if (s_fp_drawing || !nf_enhanced() || (i = fp_owner(obj)) < 0
            || !(player = s_fp[i].player) || !(ctrl = MEM32(player + 0xBC)))
        return;
    k = tanf(s_fp[i].scene * 0.5f) / tanf(s_fp[i].game * 0.5f);
    if (!(k > 0.0f) || k == 1.0f)
        return;
    sp = g_esp;
    g_esp -= 0x40;
    out = g_esp + 0x20;
    {
        uint32_t a3[3] = { out, player, 0 };
        guest_call(sub_000A89A0, 3, a3);
    }
    for (c = 0; c < 3; c++)
        eye[c] = MEMF(out + 4 * c);
    g_esp = sp;
    a = -MEMF(ctrl + 0x838) * 1.5707964f;
    ca = cosf(a);
    sa = sinf(a);
    m = player + 0x70;
    for (c = 0; c < 3; c++) {
        r[c] = MEMF(m + 4 * c);
        u[c] = ca * MEMF(m + 0x10 + 4 * c) + sa * MEMF(m + 0x20 + 4 * c);
    }
    /* The place only: the axes stay the title's, as what flies off from
     * the bone (a shell) takes its way from them. */
    if (mat)
        fp_squash(eye, r, u, k, mat + 0x30);
    if (pos && pos != mat + 0x30)
        fp_squash(eye, r, u, k, pos);
}

/* A map loads (sub_00070A40): no first-person model is known any more. */
extern void sub_00070A40_gen(void);

void sub_00070A40(void)
{
    if (nf_enhanced())
        memset(s_fp, 0, sizeof s_fp);
    sub_00070A40_gen();
}

/* Refresh Rate changed on the settings page (enhanced, a European disc;
 * nf_settings_apply set NF_PAL60 anew): the game's rate as the game sets it
 * at the start (sub_000DD1D0: the standard's byte 0x2C5760, then
 * sub_0006B040 with 50 or 60) and the vblanks at that rate. Only while a
 * front-end menu is open: a mission may have worked things out from the rate
 * as it loaded, so one in play keeps its own until it is left. Each frame;
 * the movies' folder follows the byte by itself. */
extern void sub_0006B040(void);
void xbox_VblankSetHz(uint32_t hz);       /* xboxrecomp kernel.h */
static int s_refresh_pending;
static int menu_frontend_open(void);

static void refresh_frame(void)
{
    int hz;

    if (!s_refresh_pending || !menu_frontend_open())
        return;
    s_refresh_pending = 0;
    hz = getenv("NF_PAL60") ? 60 : 50;
    MEM8(0x2C5760) = hz == 60;
    {
        uint32_t a[2] = { (uint32_t)hz, (uint32_t)hz };
        guest_call(sub_0006B040, 2, a);
    }
    xbox_VblankSetHz((uint32_t)hz);
}

/* 60 Hz on a European disc (enhanced, nightfire.ini RefreshRate = 60:
 * NF_PAL60 from main.c). The video setup sets 0x2C5760 when the console's
 * video standard is NTSC, and two things follow from it: the game's rate,
 * 60 instead of 50 (sub_000DD1D0), and its movies' folder, eurocom\30_fps
 * instead of 25_fps (sub_000E8A90; main.c points that name at the European
 * disc's 25_fps, which holds the same movies). The North-American game runs
 * this way at 60 Hz; the European text and languages stay, as the standard
 * itself (0x2C5761) stays PAL. */
extern void sub_000E6E80_gen(void);

void sub_000E6E80(void)
{
    sub_000E6E80_gen();
    if (!nf_enhanced() || !getenv("NF_PAL60"))
        return;
    MEM8(0x2C5760) = 1;
}

/* A menu over the world (a window counting 3, the pause menu): its frame, for
 * the back end to squeeze the whole of it about the centre, and for the mouse
 * to undo that. */
static int s_menu_over_world;

static void menu_overlay(void)
{
    int i, n, x0 = 10000, y0 = 10000, x1 = -10000, y1 = -10000, found = 0;

    for (i = 0; i < 5; i++) {
        uint32_t win = MENU_WINDOW(i), menu = MEM32(win + 0x1BC), e;
        int mx, my;
        if (!MEM8(win + 0x1D1) || MEM32(win + 0x1B4) == 5 || !menu || !(e = MEM32(menu + 0x94)))
            continue;
        e -= MEM32(menu + 0xA0) * 4;
        mx = (int16_t)MEM16(menu + 0x70);
        my = (int16_t)MEM16(menu + 0x72);
        for (n = 0; e && n < 512; e = MEM32(e), n++) {
            int ex = mx + (int16_t)MEM16(e + 0x70), ey = my + (int16_t)MEM16(e + 0x72);
            int ew = (int16_t)MEM16(e + 0x74), eh = (int16_t)MEM16(e + 0x76);
            if (ew <= 0 || eh <= 0 || (ew >= 600 && eh >= 440))
                continue;
            if (ex < x0) x0 = ex;
            if (ey < y0) y0 = ey;
            if (ex + ew > x1) x1 = ex + ew;
            if (ey + eh > y1) y1 = ey + eh;
            found = 1;
        }
    }
    s_menu_over_world = found;
    nf_backend_menu_box(found, x0, y0, x1, y1);
}

static void menu_pointer(void)
{
    static int lx, ly, armed, on, was;
    int x, y, i, inside, any = 0, hit = 0, down, press;

    if (!menus_open()) {
        armed = on = 0;
        return;
    }
    for (i = 0; i < 5; i++)
        if (menu_takes_input(i) && menu_choosable(i) > any)
            any = menu_choosable(i);
    if (!any) {
        on = 0;
        return;
    }
    if (any == 1) {
        /* The title picture: no pointer, a click goes on. */
        on = 0;
        was = down = mkb_pointer_click();
        if (down)
            MEMF(0x1FE6E4 + 0x1F * 4) = 1.0f;
        return;
    }
    inside = xbox_FramebufferWindowPointer(&x, &y);
    if (inside && s_menu_over_world && display_squeeze() < 1.0f)
        x = (int)floorf(320.0f + (x - 320) / display_squeeze());
    if (inside) {
        if (armed && (x != lx || y != ly))
            on = 1;
        lx = x;
        ly = y;
        armed = 1;
    }
    if (!on)
        return;
    mkb_pointer_show();
    down = mkb_pointer_click();
    press = down && !was;
    was = down;
    if (!inside)
        return;
    if (s_pause_edit) {                     /* the pause menu's keys: its own rows, pause_frame */
        uint8_t p = menu_prompt_at(MENU_WINDOW(0), x, y);
        s_menu_accept = s_menu_prompt = 0;
        if (press && p) {
            s_pclick_prompt = p;
        } else if (press) {
            s_pclick = 1;
            s_pclick_x = x;
            s_pclick_y = y;
        }
        return;
    }
    for (i = 0; i < 5; i++) {
        uint32_t win = MENU_WINDOW(i), cur;
        MenuRow row[24];
        int n, sel, k;
        uint8_t prompt;
        if (!menu_takes_input(i))
            continue;
        if ((prompt = menu_prompt_at(win, x, y)) != 0) {
            if (press)
                s_menu_prompt = prompt;
            continue;
        }
        if ((n = menu_rows(win, row, 24, &sel)) != 0) {
            /* Rows move on a click, not under a passing mouse: a click on
             * another row presses down (or up) as many times as it is rows
             * away, one press every other frame so each is an edge; a click
             * on the chosen row accepts it. Counted, not chased: in a
             * carousel (the codenames) the chosen row stays in the middle and
             * the rows turn past it. */
            static int steps, phase;
            k = menu_row_at(row, n, x, y);
            if (press && k >= 0) {
                if (k == sel)
                    s_menu_accept = 1;
                else
                    steps = k - sel;
            }
            if (steps && (phase ^= 1)) {
                MEMF(0x1FE6E4 + (steps > 0 ? 0x1B : 0x1A) * 4) = 1.0f;
                steps += steps > 0 ? -1 : 1;
            }
            continue;
        }
        if (!(cur = MEM32(win + 0x94)))
            continue;
        if (MEM32(win + 0x1B4) != 5) {
            /* The menus in a mission (their window counts 3, the frontend's
             * 5): a row of tabs on top that slides as left and right turn it,
             * panes below that hold their own entries. A passing mouse
             * changes nothing; a click on a tab presses left or right as many
             * times as it is tabs away from the chosen one, the one holding
             * the window's pointer -- counted, as the row slides under the
             * mouse. */
            static int tab_steps, tab_phase, entry_steps, entry_phase, entry_goal = -1, entry_wait;
            static uint32_t entry_pane;
            uint32_t e = menu_element_at(win, x, y), menu = MEM32(win + 0x1BC), pane;
            int m;
            /* A pane's entries (CONTINUE / RESTART / QUIT): a pane (type 6)
             * is a value chooser, value at +0x258 from +0x250, +0x25C
             * entries, each at +0x280 + i * 0x14 with its text at +0x18, its
             * place at +0x24 (x, y) and its width at +0x2C. A click on an
             * entry walks the value there and then accepts it, as one click
             * on a tab turns to it (RESTART and QUIT ask again anyway). */
            pane = menu ? MEM32(menu + 0x94) - MEM32(menu + 0xA0) * 4 : 0;
            for (m = 0; pane && m < 512; pane = MEM32(pane), m++) {
                MenuRow ent[16];
                int c, j, k2, sel2;
                if (MEM8(pane + 0x7B) != 6 || MEM8(pane + 0x7A))
                    continue;
                c = (int)MEM32(pane + 0x25C);
                if (c < 2 || c > 16)
                    continue;
                for (j = 0; j < c; j++) {
                    uint32_t p = MEM32(pane + 0x280 + j * 0x14);
                    if (!p)
                        break;
                    ent[j].e = p;
                    /* +0x26 is the text's foot: measured on screen, CONTINUE
                     * at y 214 covers 199 to 212 */
                    ent[j].x = (int16_t)MEM16(p + 0x24);
                    ent[j].y = (int16_t)MEM16(p + 0x26) - 16;
                    ent[j].w = (int16_t)MEM16(p + 0x2C);
                    ent[j].h = 16;
                }
                if (j < c)
                    continue;
                sel2 = (int)(MEM32(pane + 0x258) - MEM32(pane + 0x250));
                if (press && sel2 >= 0 && sel2 < c && (k2 = menu_row_at(ent, c, x, y)) >= 0) {
                    entry_steps = k2 - sel2;
                    entry_goal = k2;
                    entry_pane = pane;
                    entry_wait = 2;
                }
            }
            /* The up/down arrows beside a value chooser (type 10, the control
             * scheme): a click on the upper half is one press of up, on the
             * lower half one of down. */
            pane = press && menu ? MEM32(menu + 0x94) - MEM32(menu + 0xA0) * 4 : 0;
            for (m = 0; pane && m < 512; pane = MEM32(pane), m++) {
                int ax = (int16_t)MEM16(menu + 0x70) + (int16_t)MEM16(pane + 0x70);
                int ay = (int16_t)MEM16(menu + 0x72) + (int16_t)MEM16(pane + 0x72);
                int ah = (int16_t)MEM16(pane + 0x76);
                if (MEM8(pane + 0x7B) != 10 || x < ax - 4 || x > ax + (int16_t)MEM16(pane + 0x74) + 4
                        || y < ay - 4 || y > ay + ah + 4)
                    continue;
                entry_steps = y < ay + ah / 2 ? -1 : 1;
                entry_goal = -1;
                break;
            }
            if (entry_steps && (entry_phase ^= 1)) {
                MEMF(0x1FE6E4 + (entry_steps > 0 ? 0x1B : 0x1A) * 4) = 1.0f;
                entry_steps += entry_steps > 0 ? -1 : 1;
            } else if (!entry_steps && entry_goal >= 0 && --entry_wait <= 0) {
                /* arrived: one press of accept, a frame after the last step */
                if ((int)(MEM32(entry_pane + 0x258) - MEM32(entry_pane + 0x250)) == entry_goal)
                    MEMF(0x1FE6E4 + 0x1F * 4) = 1.0f;
                entry_goal = -1;
            }
            uint32_t chosen = menu_element_at(win, (int16_t)MEM16(cur + 0x24), (int16_t)MEM16(cur + 0x26));
            if (press && e && chosen && e != chosen && MEM8(e + 0x7B) == 1 && MEM8(chosen + 0x7B) == 1
                    && abs((int16_t)MEM16(e + 0x72) - (int16_t)MEM16(chosen + 0x72)) <= 4) {
                uint32_t t;
                int ex = (int16_t)MEM16(e + 0x70), cx = (int16_t)MEM16(chosen + 0x70), between = 0;
                t = MEM32(menu + 0x94) - MEM32(menu + 0xA0) * 4;
                for (m = 0; t && m < 512; t = MEM32(t), m++) {   /* tabs strictly between */
                    int tx = (int16_t)MEM16(t + 0x70);
                    if (MEM8(t + 0x7B) == 1 && !MEM8(t + 0x7A)
                            && abs((int16_t)MEM16(t + 0x72) - (int16_t)MEM16(e + 0x72)) <= 4
                            && tx > (ex < cx ? ex : cx) && tx < (ex < cx ? cx : ex))
                        between++;
                }
                tab_steps = ex > cx ? between + 1 : -(between + 1);
            }
            if (tab_steps && (tab_phase ^= 1)) {
                MEMF(0x1FE6E4 + (tab_steps > 0 ? 0x1D : 0x1C) * 4) = 1.0f;
                tab_steps += tab_steps > 0 ? -1 : 1;
            }
            continue;
        }
        {
            /* A chooser of left and right (type 9: the control scheme when a
             * codename is made, its arrows at its two ends, measured at x 73
             * and 358 across 60 to 376): a click on an end is one press of
             * left or right, not the accept a click elsewhere on it gives. */
            uint32_t e = menu_element_at(win, x, y), menu = MEM32(win + 0x1BC);
            if (e && menu && MEM8(e + 0x7B) == 9) {
                int ex = (int16_t)MEM16(menu + 0x70) + (int16_t)MEM16(e + 0x70);
                int ew = (int16_t)MEM16(e + 0x74);
                if (ew > 96 && (x < ex + 32 || x > ex + ew - 32)) {
                    if (press)
                        MEMF(0x1FE6E4 + (x < ex + 32 ? 0x1C : 0x1D) * 4) = 1.0f;
                    continue;
                }
            }
            if (!e)
                continue;
        }
        hit = 1;
        /* Only when the mouse moved: the D-pad keeps the point it set. */
        if (x != s_menu_wx[i] || y != s_menu_wy[i]) {
            MEM16(cur + 0x24) = (uint16_t)x;
            MEM16(cur + 0x26) = (uint16_t)y;
            s_menu_wx[i] = x;
            s_menu_wy[i] = y;
        }
    }
    if (!down)
        s_menu_accept = s_menu_prompt = 0;
    if (down && s_menu_prompt)
        MEMF(0x1FE6E4 + s_menu_prompt * 4) = 1.0f;
    else if (down && (hit || s_menu_accept))
        MEMF(0x1FE6E4 + 0x1F * 4) = 1.0f;
}

extern void sub_000DE720_gen(void);

/* A front-end menu is open (the main menu, mission select, options: use count
 * 5; a mission's own windows count 3). */
static int menu_frontend_open(void)
{
    int k;
    for (k = 0; k < 5; k++)
        if (MEM8(MENU_WINDOW(k) + 0x1D1) && MEM32(MENU_WINDOW(k) + 0x1B4) == 5)
            return 1;
    return 0;
}

/* The main menu's own buttons for the PC (enhanced): the console's main menu
 * has NightFire, Multiplayer and Codenames; on a PC the settings are reached
 * and the game is left from it, so Settings and Quit follow Codenames. The
 * frontend builds each menu from its layout file (sub_00093960) by sending
 * its window message 0x42 with an element's definition (sub_00092C40; the
 * definition's +0x00 id, +0x14 class, +0x18..+0x1E x, y, w, h, +0x21 type,
 * 1 a button). The main menu's buttons are 0x10000002..0x10000004 at x 167,
 * y 262/294/326, 306 x 28; its description of the chosen button (type 200,
 * 0x10000225) sits below them at y 357. Two buttons more are made the same
 * way, from Codenames' definition with ids of their own; the five stand 25
 * apart from y 234, and the description stays above the menu's golden rim
 * (y about 409 in the middle) as the game has it. A button's label is the
 * text element inside it (+0x94). An id the title does not know reaches no
 * handler of its own (sub_0008E320), where these buttons' events are
 * answered below. */
#define MAIN_BTN_Y    234        /* the five buttons */
#define MAIN_BTN_STEP 25
#define MAIN_DESC_Y   359        /* their description, above the rim as the game's */
#define NF_SET_ID  0x1000F002u   /* Settings */
#define NF_QUIT_ID 0x1000F001u
#define NF_QUIT_STRING 0x391u     /* the game's own "Quit" */
#define NF_ROW_ID  0x1000F010u   /* the settings page's rows, + row */
#define NF_ROWS    10            /* the settings and Controls, or the keys' page and nine keys */
#define NF_ROW_Y(r) (104 + 25 * (r))   /* the last row where the ninth was at 28 apart */
#define NF_MAIN_MENU 0x40000002u
#define NF_AO_MENU   0x4000002Du /* Advanced Options */
#define NF_EDIT_BOND 0x4000001Du

extern void sub_00092C40_gen(void);
extern void sub_00090590(void);
extern void sub_00072A90(void);
extern void sub_00072820(void);
extern void sub_00072630(void);
uint32_t xbox_HeapAlloc(uint32_t size, uint32_t alignment);   /* kernel: guest memory */

/* A call into the title: cdecl, args[0] first; registers kept. */
static uint32_t guest_call(void (*fn)(void), int n, const uint32_t *args)
{
    uint32_t sp = g_esp, eax = g_eax, ecx = g_ecx, edx = g_edx, r;
    int i;

    g_esp -= 4 * (uint32_t)(n + 1);
    for (i = 0; i < n; i++)
        MEM32(g_esp + 4 + 4 * i) = args[i];
    MEM32(g_esp) = 0x00092C40;              /* a return address inside the frontend */
    fn();
    r = g_eax;
    g_esp = sp;
    g_eax = eax;
    g_ecx = ecx;
    g_edx = edx;
    return r;
}

/* Our texts in guest memory, one slot each (the title keeps the pointer of
 * a text it shows, so a slot is only rewritten with that text's new value). */
#define GSTR_SLOTS 72
#define GSTR_SIZE  160
static uint32_t gstr(int slot, const char *s)
{
    static uint32_t base;
    uint32_t a;
    int k;

    if (!base)
        base = xbox_HeapAlloc(GSTR_SLOTS * GSTR_SIZE, 16);
    if (!base || slot < 0 || slot >= GSTR_SLOTS)
        return 0x160D8C;                    /* the title's " " */
    a = base + (uint32_t)slot * GSTR_SIZE;
    for (k = 0; k < GSTR_SIZE - 1 && s[k]; k++)
        MEM8(a + k) = (uint8_t)s[k];
    MEM8(a + k) = 0;
    return a;
}
enum { GS_SETTINGS, GS_TITLE, GS_DESC, GS_LABEL0, GS_VALUE0 = GS_LABEL0 + 16, GS_PAD = GS_VALUE0 + 16,
       GS_PAD_ROW0, GS_PAD_DESC = GS_PAD_ROW0 + 16, GS_PROMPT, GS_PAUSE0, GS_PAUSE_PROMPT = GS_PAUSE0 + 16 };

/* A text element's text: its message 0x18 (sub_00090590(text, 0x18,
 * string, id): a string, else the id's), measured and laid out as the
 * game's own. */
static void set_text(uint32_t text, uint32_t str, uint32_t id)
{
    uint32_t a[4] = { text, 0x18, str, id };
    guest_call(sub_00090590, 4, a);
}

/* The description line of window 0's menu (sub_00072820(window index, id,
 * 0x18, text, 0), the call the title sets it with). */

static void set_desc(uint32_t str)
{
    uint32_t a[5] = { 0, 0x10000225, 0x18, str, 0 };

    if (s_pause_edit)                       /* the pause menu has no description line */
        return;
    guest_call(sub_00072820, 5, a);
}

static uint32_t menu_first(uint32_t menu)
{
    uint32_t e;

    if (!menu || !(e = MEM32(menu + 0x94)))
        return 0;
    return e - MEM32(menu + 0xA0) * 4;
}

static uint32_t menu_find(uint32_t menu, uint32_t id, unsigned type)
{
    uint32_t e;
    int k;

    for (e = menu_first(menu), k = 0; e && k < 512; e = MEM32(e), k++)
        if (MEM32(e + 0x18) == id && MEM8(e + 0x7B) == type)
            return e;
    return 0;
}

/* Sends a definition (a copy of def with its id and position changed) to the
 * window, which makes the element in the menu being built. */
static uint32_t make_element(uint32_t win, uint32_t def, uint32_t a3, uint32_t id, int x, int y)
{
    uint32_t sp = g_esp, d, args[4];
    int k;

    g_esp -= 0x40;
    d = g_esp;
    for (k = 0; k < 0x40; k += 4)
        MEM32(d + k) = MEM32(def + k);
    MEM32(d) = id;
    MEM16(d + 0x18) = (uint16_t)x;
    MEM16(d + 0x1A) = (uint16_t)y;
    args[0] = win;
    args[1] = 0x42;
    args[2] = d;
    args[3] = a3;
    guest_call(sub_00092C40_gen, 4, args);
    g_esp = sp;
    return menu_find(MEM32(win + 0x1BC), id, MEM8(def + 0x21));
}

/* ---- The main menu's Settings and Quit -------------------------------- */

static uint32_t s_main_menu;                /* the main menu (its element list) */
static uint32_t s_main_btn[2];              /* Settings, Quit */

/* A button's label: its text element's message 0x18, +0x7C..+0x93 cleared
 * as the other buttons have them, and the look of a button's label that is
 * not highlighted, which the title gives its own buttons once their menu is
 * up: style words at +0x128, colours at +0x148/+0x14C and +0x190/+0x194,
 * the font at +0x158 (the menu's large one, 9, against plain text's 0x1F),
 * +0x154 pointing at its own style. Run when the button is made and again
 * whenever its label is back to plain text (the title restyles it, as its
 * own, when it is chosen and left). Only a plain label is restyled: copying
 * while Codenames was highlighted gave the button the highlight too. */
static const int k_btn_look[] = { 0x128, 0x12C, 0x148, 0x14C, 0x158, 0x190, 0x194 };

static int same_look(uint32_t a, uint32_t b)
{
    size_t k;

    for (k = 0; k < sizeof k_btn_look / sizeof k_btn_look[0]; k++)
        if (MEM32(a + k_btn_look[k]) != MEM32(b + k_btn_look[k]))
            return 0;
    return 1;
}

/* The button whose look ours take: Codenames, unless it is the one
 * highlighted (its look differs from both others'), then Multiplayer -- of
 * the three at most one is highlighted. */
static uint32_t btn_model(void)
{
    uint32_t c = menu_find(s_main_menu, 0x10000004, 1), m = menu_find(s_main_menu, 0x10000003, 1),
             n = menu_find(s_main_menu, 0x10000002, 1);

    if (!c)
        return 0;
    if (m && n && !same_look(c, m) && !same_look(c, n))
        return m;
    return c;
}

static void btn_label(int i)
{
    uint32_t el = s_main_btn[i], model;
    size_t k;

    if (!el)
        return;
    for (k = 0x7C; k < 0x94; k += 4)
        MEM32(el + k) = 0;
    model = btn_model();
    if (model) {
        for (k = 0; k < sizeof k_btn_look / sizeof k_btn_look[0]; k++)
            MEM32(el + k_btn_look[k]) = MEM32(model + k_btn_look[k]);
        MEM32(el + 0x154) = el + 0x128;
    }
    if (i == 0)
        set_text(el + 0x94, gstr(GS_SETTINGS, "Settings"), 0);
    else
        set_text(el + 0x94, 0, NF_QUIT_STRING);
}

static void main_buttons_frame(void)
{
    uint32_t model;
    int i;

    for (i = 0; i < 2; i++) {
        uint32_t el = s_main_btn[i];
        if (!el || MEM32(el + 0x18) != (i ? NF_QUIT_ID : NF_SET_ID) || MEM32(el + 0x158) != 0x1F)
            continue;
        model = btn_model();
        if (model && MEM32(model + 0x158) != 0x1F)
            btn_label(i);
    }
}

/* ---- The settings page -------------------------------------------------
 * The layout file has no page of ours and menus come only from it, so the
 * settings use Advanced Options' page (0x4000002D: a title, rows of a name
 * at x 54 and a value chooser at x 348, 32 apart from y 104, a description,
 * the button bar). Its rows get ten more, 25 apart, made from its own
 * definitions, hidden (+0x7A 5, as the pause menu hides its other tabs'
 * panels). Opened from Settings, the page shows ours and hides its own and
 * its title says Settings; leaving it then goes back to the main menu. The
 * last row, Controls, gives the same rows the keys (Controls, back with Esc
 * or B). Opened from Edit
 * BOND it is the console's page. A value chooser turns by itself
 * (sub_00072630(el, 0x2E, index, 0) sets, 0x40 reads); ours have one value,
 * the text of which is the setting's (nf_settings.c), and a turn is read
 * from the menu commands left and right (0x1C, 0x1D) of that frame. */
static const uint32_t k_ao_rows[] = { 0x1000011A, 0x1000011B, 0x10000124, 0x10000125,
                                      0x10000126, 0x100001CB, 0x10000226, 0x1000023B };
static uint32_t s_ao_menu, s_ao_label_def[0x10], s_ao_chooser_def[0x10];
static uint32_t s_ao_title, s_ao_title_str, s_ao_title_id;
static uint32_t s_ao_prompt, s_ao_prompt_str, s_ao_prompt_id;   /* the bar of prompts */
static const char *s_prompt_now;    /* ours on it, NULL for the page's own */
static int s_settings_mode, s_settings_shown, s_focus_row = -1;   /* mode: 1 settings, 2 controls */
static int s_nav_hold;                  /* up or down held over a jump end to end, kept from the menu */

static int is_ao_row(uint32_t id)
{
    size_t k;

    for (k = 0; k < sizeof k_ao_rows / sizeof k_ao_rows[0]; k++)
        if (k_ao_rows[k] == id)
            return 1;
    return 0;
}

static int our_row(uint32_t id)
{
    return id >= NF_ROW_ID && id < NF_ROW_ID + NF_ROWS ? (int)(id - NF_ROW_ID) : -1;
}

/* ---- What the rows say --------------------------------------------------
 * Settings: nf_settings.c's rows, then Controls. Controls (the same rows):
 * which keys (on foot, driving), then eight of the page's actions, scrolled
 * through, each with its keys (nf_keys.c, mkb.ini) -- on foot then the
 * mouse's sensitivity and its Y axis ([*]). A row's keys show the one chosen
 * by left and right in brackets: Enter listens for a new key there (the
 * toolkit's mkb_capture_key, the first key pressed), Delete takes it away,
 * Esc stops listening. mkb.ini is written and read again at once
 * (mkb_reload), so a key works from the next poll on. */
void mkb_capture_start(int on);                     /* xboxrecomp mkb_input.h */
void mkb_reload(void);
int mkb_capture_key(void);
#define MKB_CAPTURE_WHEEL_UP   0x100
#define MKB_CAPTURE_WHEEL_DOWN 0x101
#define KEYS_SHOWN (NF_ROWS - 1)

static int s_key_page, s_key_top, s_key_slot, s_key_listen, s_key_quiet, s_sens = 20, s_invert;
static long s_key_listen_tick;
/* Controls of the controller instead (the Settings row's other value): the
 * layout Custom's buttons (nf_pad.c, pad.ini), its first row the sticks. */
static int s_controls_pad;

static int pad_page(void)
{
    return s_settings_mode == 2 && s_controls_pad;
}

/* A button newly down on any pad (sub_000E7F90(port): its bits), as a
 * button of nf_pad.c; -2 for Start (stops listening), -1 for none. With
 * start set it only notes what is held, so the A that opened it is no new
 * one. */
extern void sub_000E7F90(void);

static int pad_capture(int start)
{
    static unsigned prev[4];
    uint32_t port;
    int found = -1;

    for (port = 0; port < 4; port++) {
        uint32_t pt = port;
        unsigned bits = guest_call(sub_000E7F90, 1, &pt), now = bits & ~prev[port], b;
        prev[port] = bits;
        for (b = 0; b < 32 && !start && found == -1; b++)
            if (now & (1u << b))
                found = b == 4 ? -2 : nf_pad_button_of_bit(b);
    }
    return found;
}

static const char *mkb_path(void)
{
    const char *p = getenv("RECOMP_MKB_INI");
    return p && *p ? p : "mkb.ini";
}

static void keys_load(void)
{
    char *t = nf_keys_file_read(mkb_path()), v[32];

    nf_keys_parse(t ? t : "", -1);
    v[0] = 0;
    if (t)
        nf_keys_all_get(t, "sensitivity", v, sizeof v);
    s_sens = (int)(atof(v[0] ? v : "2") * 10.0 + 0.5);
    v[0] = 0;
    if (t)
        nf_keys_all_get(t, "invert_y", v, sizeof v);
    s_invert = atoi(v) != 0;
    free(t);
}

/* Keys: the page's lines merged in; else one [*] value. */
static void keys_save(const char *name, const char *val)
{
    char *in = nf_keys_file_read(mkb_path()), *out;

    if (!in)
        return;
    out = name ? nf_keys_all_put(in, name, val) : nf_keys_merge(in);
    if (!nf_keys_file_write(mkb_path(), out))
        fprintf(stderr, "  [NF] could not write %s\n", mkb_path());
    else
        mkb_reload();                       /* in use from the next poll */
    free(in);
    free(out);
}

static int key_items(void)
{
    if (pad_page())                         /* on foot the sticks first */
        return nf_pad_rows(s_key_page) + (s_key_page ? 0 : 1);
    return nf_keys_rows(s_key_page) + (s_key_page == 0 ? 2 : 0);
}

/* The page's action of a row, -1 for the first row (which keys). */
static int key_item(int row)
{
    return row >= 1 ? s_key_top + row - 1 : -1;
}

/* The controller page's action of a row: on foot -1 for the sticks; -2 for
 * the first row (which buttons). */
static int pad_act(int row)
{
    return row < 1 ? -2 : key_item(row) - (s_key_page ? 0 : 1);
}

static int is_key_row(int row)
{
    int i = key_item(row);
    if (s_settings_mode == 2 && s_controls_pad)
        return pad_act(row) >= 0 && pad_act(row) < nf_pad_rows(s_key_page);
    return s_settings_mode == 2 && i >= 0 && i < nf_keys_rows(s_key_page);
}

/* A row of the controller's buttons: its buttons, the chosen one in brackets. */
static const char *pad_value_text(int row)
{
    static char t[160];
    int i = pad_act(row), s, c;
    size_t at = 0;

    if (row == 0)
        return nf_keys_page_name(s_key_page);
    if (i == -1)
        return nf_pad_sticks_label(nf_pad_sticks());
    if (i < 0 || i >= nf_pad_rows(s_key_page))
        return " ";
    if (s_key_listen && row == s_focus_row)
        return "Press a button";
    for (c = 0; c < NF_PAD_SLOTS && nf_pad_pget(s_key_page, i, c) >= 0; c++)
        ;
    t[0] = 0;
    for (s = 0; s < c || (row == s_focus_row && s == s_key_slot); s++) {
        const NfPadButton *b = nf_pad_button(nf_pad_pget(s_key_page, i, s));
        int sel = row == s_focus_row && s == s_key_slot;
        at += (size_t)snprintf(t + at, sizeof t - at, "%s%s%s%s", s ? "  " : "", sel ? "[" : "",
                               b ? b->label : " ", sel ? "]" : "");
        if (at >= sizeof t)
            break;
    }
    return t[0] ? t : "-";
}

static const char *row_label_text(int row)
{
    int i = key_item(row), n = nf_keys_rows(s_key_page);

    if (s_settings_mode != 2)
        return row < nf_settings_rows() ? nf_settings_label(row) : "Controls";
    if (s_controls_pad) {
        const char *l = nf_pad_label(s_key_page, pad_act(row));
        return row == 0 ? "Buttons for" : pad_act(row) == -1 ? "Sticks" : l ? l : " ";
    }
    if (row == 0)
        return "Keys for";
    if (i < n)
        return nf_keys_row(s_key_page, i)->label;
    return i == n ? "Mouse sensitivity" : i == n + 1 ? "Invert mouse" : " ";
}

static const char *row_value_text(int row)
{
    static char t[160];
    int i = key_item(row), n = nf_keys_rows(s_key_page), s, c;
    size_t at = 0;

    if (s_settings_mode != 2)
        return row < nf_settings_rows() ? nf_settings_value(row) : s_controls_pad ? "Controller" : "Mouse and keyboard";
    if (s_controls_pad)
        return pad_value_text(row);
    if (row == 0)
        return nf_keys_page_name(s_key_page);
    if (i == n) {
        snprintf(t, sizeof t, "%d.%d", s_sens / 10, s_sens % 10);
        return t;
    }
    if (i == n + 1)
        return s_invert ? "On" : "Off";
    if (i > n)
        return " ";
    if (s_key_listen && row == s_focus_row)
        return "Press a key";
    c = nf_keys_count(s_key_page, i);
    t[0] = 0;
    for (s = 0; s < c || (row == s_focus_row && s == s_key_slot); s++) {
        char k[48];
        int sel = row == s_focus_row && s == s_key_slot;
        nf_keys_label(nf_keys_get(s_key_page, i, s), k, sizeof k);
        at += (size_t)snprintf(t + at, sizeof t - at, "%s%s%s%s", s ? "  " : "", sel ? "[" : "",
                               k[0] ? k : " ", sel ? "]" : "");
        if (at >= sizeof t)
            break;
    }
    return t[0] ? t : "-";
}

/* What a change of Aspect Ratio or Resolution did, in the row's description
 * for a few seconds (the menus stay 4:3, so the picture shows little of it). */
static char s_notice[96];
static int s_notice_row = -1;
static long s_notice_until;

static long now_ms(void)
{
    return (long)(clock() * 1000 / CLOCKS_PER_SEC);
}

static const char *row_desc_text(int row)
{
    int i = key_item(row), n = nf_keys_rows(s_key_page);

    if (s_settings_mode == 1 && row == s_notice_row && now_ms() - s_notice_until < 0)
        return s_notice;
    if (s_settings_mode != 2)
        return row < nf_settings_rows() ? nf_settings_desc(row)
               : s_controls_pad ? "Your own button layout. A change here makes it the layout in use."
                                : "Mouse and keyboard, on foot and driving.";
    if (s_controls_pad) {
        if (row == 0)
            return "Switch between on-foot and driving controls.";
        if (pad_act(row) == -1)
            return "Custom keeps the sticks of this layout.";
        return " ";                         /* a button's row: the bar of prompts says it */
    }
    if (row == 0)
        return "Switch between on-foot and driving controls.";
    if (i == n)
        return "How far the view turns with the mouse.";
    if (i == n + 1)
        return "Moving the mouse forward looks down.";
    return " ";                             /* a key's row: the bar of prompts says it */
}

/* A message to one element (sub_00072630(el, msg, a, b), by its type). */
static uint32_t el_msg(uint32_t el, uint32_t msg, uint32_t a, uint32_t b)
{
    uint32_t args[4] = { el, msg, a, b };
    return guest_call(sub_00072630, 4, args);
}

/* A row's chooser holds one value, the setting's: its list emptied (0x17),
 * the text added (0x10) and chosen (0x1E), as Advanced Options fills its
 * own (sub_0008D0F0, on the page's event 0x4C, its opening: the chooser has
 * no list before it, and reads garbage once chosen without one). */
static void row_value_el(uint32_t el, int row)
{
    el_msg(el, 0x17, 0, 0);
    el_msg(el, 0x10, gstr(GS_VALUE0 + row, row_value_text(row)), 0);
    el_msg(el, 0x1E, 0, 0);
}

static void pause_row_draw(int row);

static void row_value(int row)
{
    uint32_t el;

    if (s_pause_edit) {                     /* in a mission the title's menus are gone */
        pause_row_draw(row);
        return;
    }
    el = menu_find(s_ao_menu, NF_ROW_ID + (uint32_t)row, 9);
    if (el)
        row_value_el(el, row);
}

static void settings_rows_make(uint32_t win, uint32_t a3)
{
    uint32_t sp = g_esp, ld, cd, el;
    int r, k;

    g_esp -= 0x80;                          /* the two definitions on the guest stack */
    ld = g_esp;
    cd = g_esp + 0x40;
    for (k = 0; k < 0x10; k++) {
        MEM32(ld + 4 * k) = s_ao_label_def[k];
        MEM32(cd + 4 * k) = s_ao_chooser_def[k];
    }
    for (r = 0; r < NF_ROWS; r++) {
        el = make_element(win, ld, a3, NF_ROW_ID + (uint32_t)r, 54, NF_ROW_Y(r));
        if (el) {                           /* +0x7C..+0x93 cleared as the page's own names have them */
            for (k = 0x7C; k < 0x94; k += 4)
                MEM32(el + (uint32_t)k) = 0;
            set_text(el, gstr(GS_LABEL0 + r, row_label_text(r)), 0);
        }
        el = make_element(win, cd, a3, NF_ROW_ID + (uint32_t)r, 348, NF_ROW_Y(r));
        if (el)                             /* its value list (+0x7C...), empty as the page's own */
            for (k = 0x7C; k < 0x94; k += 4)
                MEM32(el + (uint32_t)k) = 0;
    }
    g_esp = sp;
}

/* Hides the rows the page does not show: the page's own in the settings
 * (ours 1), ours on Advanced Options (ours 0). +0x7A is an element's state
 * in the menus' transitions: 4 coming in, 0 or 2 shown (focusable or not),
 * 5 going out, 1 hidden, as the pause menu keeps its other tabs. The title
 * sets every element of a page coming in to 4 and those of a page going out
 * itself, so only a row coming in or shown is hidden here, and nothing is
 * shown again: the next opening does that. */
static void rows_hide(int ours)
{
    uint32_t e;
    int k;

    for (e = menu_first(s_ao_menu), k = 0; e && k < 512; e = MEM32(e), k++) {
        uint32_t id = MEM32(e + 0x18);
        uint8_t st = MEM8(e + 0x7A);
        if ((ours ? is_ao_row(id) : our_row(id) >= 0) && (st == 0 || st == 2 || st == 4))
            MEM8(e + 0x7A) = 1;
    }
}

/* The rows of the way the page opens, hidden by the other way: coming in
 * again (4), as the title brings in the page's elements. Its opening turns
 * 4 into shown (0, 2) and a hidden 1 into 5, hidden as well, and leaves 5 as
 * it is; with none of the page's rows to be chosen it would search for one
 * without end. */
static void rows_show(int ours)
{
    uint32_t e;
    int k;

    for (e = menu_first(s_ao_menu), k = 0; e && k < 512; e = MEM32(e), k++) {
        uint32_t id = MEM32(e + 0x18);
        uint8_t st = MEM8(e + 0x7A);
        if ((ours ? our_row(id) >= 0 : is_ao_row(id)) && (st == 1 || st == 5))
            MEM8(e + 0x7A) = 4;
    }
}

/* Our name's look: that of the page's own names (a text element: style
 * words +0x94/+0x98, colours +0xB4/+0xB8 and +0xFC/+0x100, the font +0xC4,
 * +0xC0 pointing at its own style, +0x7C..+0x93 cleared), then laid out
 * again. Made from a definition in the menu's file, a name gets it from the
 * title once the page is up; ours, made later, keep plain text (font 7). The
 * model is a name of the page whose look another shares (one may be
 * highlighted). */
static const int k_text_look[] = { 0x94, 0x98, 0xB4, 0xB8, 0xC4, 0xFC, 0x100 };

static int text_same_look(uint32_t a, uint32_t b)
{
    size_t k;

    for (k = 0; k < sizeof k_text_look / sizeof k_text_look[0]; k++)
        if (MEM32(a + k_text_look[k]) != MEM32(b + k_text_look[k]))
            return 0;
    return 1;
}

static void label_look(uint32_t el, int row)
{
    uint32_t a = menu_find(s_ao_menu, 0x1000011B, 5), b = menu_find(s_ao_menu, 0x10000124, 5),
             c = menu_find(s_ao_menu, 0x10000125, 5), model;
    size_t k;

    model = a && b && text_same_look(a, b) ? a : c ? c : a;
    if (!model)
        return;
    for (k = 0x7C; k < 0x94; k += 4)
        MEM32(el + k) = 0;
    for (k = 0; k < sizeof k_text_look / sizeof k_text_look[0]; k++)
        MEM32(el + k_text_look[k]) = MEM32(model + k_text_look[k]);
    MEM32(el + 0xC0) = el + 0x94;
    set_text(el, gstr(GS_LABEL0 + row, row_label_text(row)), 0);
}

/* The page's opening (its event 0x4C, after the page has filled its own):
 * the rows of the other way are blanked, as the menu draws every row of the
 * page whatever its state -- a name gets the title's blank (0x160D8C), a
 * chooser one blank value. The page's own names are given back their texts
 * when it opens as Advanced Options, by their string id (+0xF0): the game
 * loads its strings again, and the pointer (+0xF4) of the last time is then
 * somewhere in another one. Its choosers it fills itself each time. */
static uint32_t s_ao_name_str[8], s_ao_name_id[8];

/* A value's look: that of the page's own values (the chooser's text at
 * +0x94, as a button's: k_btn_look, +0x154 pointing at its own style), its
 * value then set again to be laid out in it. */
static void value_look(uint32_t el, int row)
{
    uint32_t a = menu_find(s_ao_menu, 0x1000011B, 9), b = menu_find(s_ao_menu, 0x10000124, 9),
             c = menu_find(s_ao_menu, 0x10000125, 9), model;
    size_t k;

    model = a && b && same_look(a, b) ? a : c ? c : a;
    if (!model)
        return;
    for (k = 0; k < sizeof k_btn_look / sizeof k_btn_look[0]; k++)
        MEM32(el + k_btn_look[k]) = MEM32(model + k_btn_look[k]);
    MEM32(el + 0x154) = el + 0x128;
    row_value_el(el, row);
}

static void page_fill(void)
{
    size_t i;
    int r;

    rows_show(s_settings_mode);             /* before the page gives its first row the focus */
    rows_hide(s_settings_mode);

    for (i = 0; i < sizeof k_ao_rows / sizeof k_ao_rows[0]; i++) {
        uint32_t name = menu_find(s_ao_menu, k_ao_rows[i], 5), ch = menu_find(s_ao_menu, k_ao_rows[i], 9);
        if (s_settings_mode) {
            if (name && !s_ao_name_str[i] && MEM32(name + 0xF4) != 0x160D8C) {
                s_ao_name_str[i] = MEM32(name + 0xF4);
                s_ao_name_id[i] = MEM32(name + 0xF0);
            }
            if (name)
                set_text(name, 0x160D8C, 0);
            if (ch) {
                el_msg(ch, 0x17, 0, 0);
                el_msg(ch, 0x10, 0x160D8C, 0);
                el_msg(ch, 0x1E, 0, 0);
            }
        } else if (name && s_ao_name_str[i]) {
            set_text(name, s_ao_name_id[i] ? 0 : s_ao_name_str[i], s_ao_name_id[i]);
        }
    }
    for (r = 0; r < NF_ROWS; r++) {
        uint32_t name = menu_find(s_ao_menu, NF_ROW_ID + (uint32_t)r, 5), ch = menu_find(s_ao_menu, NF_ROW_ID + (uint32_t)r, 9);
        if (s_settings_mode) {
            if (name)
                label_look(name, r);
            if (ch)
                value_look(ch, r);
        } else {
            if (name)
                set_text(name, 0x160D8C, 0);
            if (ch) {
                el_msg(ch, 0x17, 0, 0);
                el_msg(ch, 0x10, 0x160D8C, 0);
                el_msg(ch, 0x1E, 0, 0);
            }
        }
    }
}

/* Every row's name and value again, and the chosen row's description: the
 * page's other way, a turn of which keys, a scroll. */
static void rows_refresh(void)
{
    int r;

    if (s_pause_edit) {
        for (r = 0; r < 8; r++)
            pause_row_draw(r);
        return;
    }
    for (r = 0; r < NF_ROWS; r++) {
        uint32_t name = menu_find(s_ao_menu, NF_ROW_ID + (uint32_t)r, 5);
        if (name)
            set_text(name, gstr(GS_LABEL0 + r, row_label_text(r)), 0);
        row_value(r);
    }
    if (s_focus_row >= 0)
        set_desc(gstr(GS_DESC, row_desc_text(s_focus_row)));
}

static void title_text(void)
{
    if (s_ao_title)
        set_text(s_ao_title, gstr(GS_TITLE, s_settings_mode != 2 ? "Settings" : s_controls_pad ? "Controller"
                                                                                                : "Controls"), 0);
}

/* The chosen row: the window's pointer put in the middle of its value. */
static void row_focus(int row)
{
    uint32_t win = MENU_WINDOW(0), cur = MEM32(win + 0x94), el = menu_find(s_ao_menu, NF_ROW_ID + (uint32_t)row, 9);

    if (!cur || !el)
        return;
    MEM16(cur + 0x24) = (uint16_t)((int16_t)MEM16(s_ao_menu + 0x70) + (int16_t)MEM16(el + 0x70)
                                   + (int16_t)MEM16(el + 0x74) / 2);
    MEM16(cur + 0x26) = (uint16_t)((int16_t)MEM16(s_ao_menu + 0x72) + (int16_t)MEM16(el + 0x72)
                                   + (int16_t)MEM16(el + 0x76) / 2);
}

/* Settings <-> Controls, on the same rows: their texts change, the title
 * too, and the chosen row is the first of the keys or Controls. The toolkit
 * reports keys all the time Controls is up (Delete), and listens for a new
 * one after Enter. */
/* A change on the Controller page: kept, and on foot Custom made the layout
 * in use (sub_000DE720 puts every player on it from the next frame). */
static void pad_edited(void)
{
    if (!s_key_page)                        /* driving's buttons are always in use */
        nf_pad_set_active(1);
    nf_pad_save();
}

static void controls_mode(int on)
{
    s_settings_mode = on ? 2 : 1;
    s_key_listen = 0;
    s_key_slot = 0;
    if (on) {
        keys_load();
        s_key_page = s_key_top = 0;
        if (s_controls_pad)
            nf_pad_load();
    }
    mkb_capture_start(on);
    title_text();
    rows_refresh();
    row_focus(on ? 0 : nf_settings_rows());
}

static int menu_cmd(int c)
{
    return MEMF(0x1FE6E4 + c * 4) > 0.5f;
}

/* The menu commands of this frame taken away (0x19 to 0x22: accept, the
 * D-pad's, back, ...), so the page does not move under a key being bound. */
static int menu_cmds_quiet(void)
{
    int c, any = 0;

    for (c = 0x19; c <= 0x22; c++) {
        any |= menu_cmd(c);
        MEMF(0x1FE6E4 + c * 4) = 0.0f;
    }
    return any;
}

/* After a change of Aspect Ratio (row 0) or Resolution (row 1): what it is
 * now, in the row's description; for the shape also its outline in the
 * window, where the missions' picture reaches beside the 4:3 menus. */
static void display_notice(int row)
{
    const char *e = getenv("RECOMP_DISPLAY_ASPECT");
    float a = 0.0f, b = 0.0f;

    if (row == 0) {
        if (!(e && sscanf(e, "%f:%f", &a, &b) == 2 && a > 0.0f && b > 0.0f))
            a = 4.0f, b = 3.0f;
        xbox_FramebufferWindowShowOutline(a / b, 1500);
        if (a / b > 4.0f / 3.0f + 0.01f)
            snprintf(s_notice, sizeof s_notice, "Now %s. Menus stay 4:3, the missions fill the screen.",
                     nf_settings_value(0));
        else
            snprintf(s_notice, sizeof s_notice, "Now 4:3.");
    } else {
        snprintf(s_notice, sizeof s_notice, "Now drawn at %s.", nf_settings_value(1));
    }
    s_notice_row = row;
    s_notice_until = now_ms() + 3000;
    set_desc(gstr(GS_DESC, s_notice));
}

/* A step left or right on a row. */
static void row_step(int row, int dir)
{
    int i = key_item(row), n = nf_keys_rows(s_key_page);
    char v[16];

    if (s_settings_mode != 2) {
        if (row > nf_settings_rows())
            return;
        if (row == nf_settings_rows()) {    /* Controls: of the keys or of the controller */
            s_controls_pad ^= 1;
            row_value(row);
            set_desc(gstr(GS_DESC, row_desc_text(row)));
            return;
        }
        nf_settings_step(row, dir);
        nf_settings_apply(row);
        if (row <= 1) {                     /* Aspect Ratio, Resolution */
            display_changed();
            display_notice(row);
        }
        if (row == 4) {                     /* Refresh Rate (European disc) */
            const char *r = getenv("RECOMP_CONSOLE_REGION");
            s_refresh_pending = r && (r[0] == 'p' || r[0] == 'P');
            refresh_frame();
        }
        row_value(row);
        if (row == 0)                       /* a new shape picks its own resolution */
            row_value(1);
    } else if (s_controls_pad) {
        int a = pad_act(row);
        if (row == 0) {                     /* on foot or driving */
            s_key_page ^= 1;
            s_key_top = s_key_slot = 0;
            rows_refresh();
            return;
        } else if (a == -1) {
            nf_pad_set_sticks((nf_pad_sticks() + dir + NF_PAD_STICKS) % NF_PAD_STICKS);
            pad_edited();
        } else if (a >= 0 && a < nf_pad_rows(s_key_page)) {
            int last;
            for (last = 0; last < NF_PAD_SLOTS - 1 && nf_pad_pget(s_key_page, a, last) >= 0; last++)
                ;
            s_key_slot += dir;
            s_key_slot = s_key_slot < 0 ? 0 : s_key_slot > last ? last : s_key_slot;
        }
        row_value(row);
    } else if (row == 0) {
        s_key_page ^= 1;
        s_key_top = s_key_slot = 0;
        rows_refresh();
    } else if (i < n) {
        int last = nf_keys_count(s_key_page, i);
        s_key_slot += dir;
        if (last > NF_KEY_SLOTS - 1)
            last = NF_KEY_SLOTS - 1;
        s_key_slot = s_key_slot < 0 ? 0 : s_key_slot > last ? last : s_key_slot;
        row_value(row);
    } else if (i == n) {                    /* the launcher's slider: 0.5 to 10 */
        s_sens = (s_sens + 2) / 5 * 5 + 5 * dir;
        s_sens = s_sens < 5 ? 5 : s_sens > 100 ? 100 : s_sens;
        snprintf(v, sizeof v, "%d.%d", s_sens / 10, s_sens % 10);
        keys_save("sensitivity", v);
        row_value(row);
    } else if (i == n + 1) {
        s_invert = !s_invert;
        keys_save("invert_y", s_invert ? "1" : "0");
        row_value(row);
    }
}

/* Controls each frame: a key listened for, Delete, and the list scrolled
 * when up or down would leave the rows shown. */
/* A key or button listened for (k: the key mkb_capture_key gave): taken,
 * Delete, or given up. 1 while listening (this frame's commands taken). */
static int keys_listen_frame(int k)
{
    int i = key_item(s_focus_row);
    long now = (long)(clock() * 1000 / CLOCKS_PER_SEC);

    if (s_key_listen && s_controls_pad) {   /* a button for Custom */
        int b = pad_capture(0);
        menu_cmds_quiet();
        if (k == 0x1B || b == -2 || (b == -1 && now - s_key_listen_tick > 8000)) {
            s_key_listen = 0;
        } else if (k == 0x2E) {
            nf_pad_pset(s_key_page, pad_act(s_focus_row), s_key_slot, -1);
            pad_edited();
            s_key_listen = 0;
        } else if (b >= 0) {
            nf_pad_pset(s_key_page, pad_act(s_focus_row), s_key_slot, b);
            pad_edited();
            s_key_listen = 0;
        }
        if (!s_key_listen) {
            s_key_quiet = 1;
            row_value(s_focus_row);
            set_desc(gstr(GS_DESC, row_desc_text(s_focus_row)));
        }
        return 1;
    }
    if (s_key_listen) {
        menu_cmds_quiet();
        if (k == 0x1B || (!k && now - s_key_listen_tick > 8000)) {   /* Esc, or no keyboard */
            s_key_listen = 0;
        } else if (k == 0x2E) {             /* Delete */
            nf_keys_clear(s_key_page, i, s_key_slot);
            keys_save(NULL, NULL);
            s_key_listen = 0;
        } else if (k) {
            const char *tok = k == MKB_CAPTURE_WHEEL_UP ? "wheelup" : k == MKB_CAPTURE_WHEEL_DOWN ? "wheeldown"
                                                                                                  : nf_keys_vk_token((unsigned)k);
            if (tok && !nf_keys_reserved(tok)) {
                s_key_slot = nf_keys_take(s_key_page, i, s_key_slot, tok);
                keys_save(NULL, NULL);
                s_key_listen = 0;
            }
        }
        if (!s_key_listen) {
            s_key_quiet = 1;
            row_value(s_focus_row);
            set_desc(gstr(GS_DESC, row_desc_text(s_focus_row)));
        }
        return 1;
    }
    return 0;
}

/* Delete (k) or X on a row of keys or buttons: the chosen one taken away. */
static void keys_delete(int k, int x_new)
{
    int i = key_item(s_focus_row);

    if ((k == 0x2E || x_new) && is_key_row(s_focus_row) && s_controls_pad) {
        nf_pad_pset(s_key_page, pad_act(s_focus_row), s_key_slot, -1);
        pad_edited();
        row_value(s_focus_row);
    } else if ((k == 0x2E || x_new) && is_key_row(s_focus_row) && s_key_slot < nf_keys_count(s_key_page, i)) {
        nf_keys_clear(s_key_page, i, s_key_slot);
        keys_save(NULL, NULL);
        row_value(s_focus_row);
    }
}

static void keys_frame(void)
{
    static int held, prev;
    static long next;
    static int x_held;
    int k = mkb_capture_key(), dir, x_down, x_new;
    long now = (long)(clock() * 1000 / CLOCKS_PER_SEC);

    if (keys_listen_frame(k))
        return;
    x_down = menu_cmd(0x21);                /* X on the pad (or its prompt clicked): as Delete */
    x_new = x_down && !x_held;
    x_held = x_down;
    if (menu_cmd(0x22)) {                   /* back: to the settings, the page staying */
        menu_cmds_quiet();
        s_key_quiet = 1;
        controls_mode(0);
        return;
    }
    keys_delete(k, x_new);
    dir = menu_cmd(0x1B) ? 1 : menu_cmd(0x1A) ? -1 : 0;
    if (dir < 0 && s_focus_row == 0) {      /* the top: on a new press to the list's last row */
        MEMF(0x1FE6E4 + 0x1A * 4) = 0.0f;
        if (dir != prev) {
            int last = key_items() < KEYS_SHOWN ? key_items() : KEYS_SHOWN;
            s_nav_hold = 0x1A;
            s_key_top = key_items() - last;
            s_key_slot = 0;
            rows_refresh();
            row_focus(last);
        }
        prev = dir;
        return;
    }
    if (dir > 0 && (s_focus_row == NF_ROWS - 1 || s_focus_row == key_items())
            && s_key_top + KEYS_SHOWN >= key_items()) {   /* the end: on a new press to the top */
        MEMF(0x1FE6E4 + 0x1B * 4) = 0.0f;
        if (dir != prev) {
            s_nav_hold = 0x1B;
            s_key_top = s_key_slot = 0;
            rows_refresh();
            row_focus(0);
        }
        prev = dir;
        return;
    }
    if ((dir > 0 && s_focus_row == NF_ROWS - 1 && s_key_top + KEYS_SHOWN < key_items())
            || (dir < 0 && s_focus_row == 1 && s_key_top > 0)) {
        /* A press scrolls once, held it goes on after a moment (also when
         * the row was reached with it held). */
        MEMF(0x1FE6E4 + (dir > 0 ? 0x1B : 0x1A) * 4) = 0.0f;
        if (dir != prev || (held && now - next >= 0)) {
            s_key_top += dir;
            s_key_slot = 0;
            rows_refresh();
            next = now + (dir != prev ? 400 : 70);
        } else if (!held) {
            next = now + 300;
        }
        held = 1;
    } else {
        held = 0;
    }
    prev = dir;
}

/* Each frame: the page shows the rows of the way it was opened. */
/* The bar of prompts on a row of keys or buttons: what Enter (A), the
 * arrows, Delete (X) and Esc (B) do there, the page's own elsewhere. */
static void prompt_bar(int show)
{
    const char *want = NULL;

    if (!s_ao_prompt)
        return;
    if (show == 2 && is_key_row(s_focus_row))
        want = s_key_listen ? (s_controls_pad ? "~S Cancel" : "~B Cancel")
                            : "~A Change  ~V Scroll  ~H Select  ~X Remove  ~B Back";
    if (want == s_prompt_now)
        return;
    s_prompt_now = want;
    if (want)
        set_text(s_ao_prompt, gstr(GS_PROMPT, want), 0);
    else
        set_text(s_ao_prompt, s_ao_prompt_id ? 0 : s_ao_prompt_str, s_ao_prompt_id);
}

static void settings_frame(void)
{
    uint32_t cur = MEM32(MENU_WINDOW(0) + 0x1BC), e;
    int k, show;

    if (s_pause_edit)                       /* the pause menu's Controls use the page's state */
        return;

    if (!s_ao_menu)
        return;
    if (cur != s_ao_menu) {
        /* No menu, between two: the page is left only once another is up.
         * Forgetting it here kept Settings for the page's next opening --
         * the same menu comes up as a mission loads, and turned values. */
        if (!cur)
            return;
        if (s_settings_shown) {             /* left: the next opening is Edit BOND's unless Settings says */
            s_settings_mode = 0;
            s_key_listen = s_key_quiet = 0;
            mkb_capture_start(0);
        }
        s_settings_shown = 0;
        s_focus_row = -1;
        return;
    }
    show = s_settings_mode;
    if (show && !s_settings_shown) {
        s_ao_title = 0;
        for (e = menu_first(s_ao_menu), k = 0; e && k < 512; e = MEM32(e), k++)
            if (MEM32(e + 0x18) == 0x10000001 && MEM8(e + 0x7B) == 5 && (int16_t)MEM16(e + 0x72) == 40)
                s_ao_title = e;
        if (s_ao_title && !s_ao_title_str) {
            s_ao_title_str = MEM32(s_ao_title + 0xF4);
            s_ao_title_id = MEM32(s_ao_title + 0xF0);
        }
        s_ao_prompt = 0;
        for (e = menu_first(s_ao_menu), k = 0; e && k < 512; e = MEM32(e), k++)
            if (MEM8(e + 0x7B) == 5 && (int16_t)MEM16(e + 0x72) >= 380)
                s_ao_prompt = e;
        if (s_ao_prompt && !s_prompt_now) {
            s_ao_prompt_str = MEM32(s_ao_prompt + 0xF4);
            s_ao_prompt_id = MEM32(s_ao_prompt + 0xF0);
        }
        title_text();
    } else if (!show && s_ao_title && s_ao_title_str && MEM32(s_ao_title + 0xF4) == gstr(GS_TITLE, "Settings")) {
        set_text(s_ao_title, s_ao_title_id ? 0 : s_ao_title_str, s_ao_title_id);
    }
    if (!show)
        prompt_bar(0);
    if (s_notice_row >= 0 && now_ms() - s_notice_until >= 0) {   /* the notice is over */
        if (show == 1 && s_focus_row == s_notice_row)
            set_desc(gstr(GS_DESC, row_desc_text(s_focus_row)));
        s_notice_row = -1;
    }
    s_settings_shown = 1;
    /* After a jump from one end to the other: the press held is the menu's
     * no more (from the row jumped to it would step one further). */
    if (s_nav_hold && menu_cmd(s_nav_hold))
        MEMF(0x1FE6E4 + s_nav_hold * 4) = 0.0f;
    else
        s_nav_hold = 0;
    if (s_key_quiet && !s_key_listen)       /* until the key bound (or back) is let go */
        s_key_quiet = menu_cmds_quiet();
    else if (show == 2)
        keys_frame();
    if (show == 1) {                        /* up on the first row to Controls, down there to the first */
        static int prev;
        int dir = menu_cmd(0x1B) ? 1 : menu_cmd(0x1A) ? -1 : 0, to = -1;
        if (dir < 0 && s_focus_row == 0)
            to = nf_settings_rows();
        else if (dir > 0 && s_focus_row == nf_settings_rows())
            to = 0;
        if (to >= 0) {
            MEMF(0x1FE6E4 + (dir > 0 ? 0x1B : 0x1A) * 4) = 0.0f;
            if (dir != prev) {
                s_nav_hold = dir > 0 ? 0x1B : 0x1A;
                row_focus(to);
            }
        }
        prev = dir;
    }
    prompt_bar(show);
    /* A turn of the chosen row: the menu commands left and right of this
     * frame (keys, pad and the mouse on the arrows all give them), once per
     * press. */
    {
        static int held;
        int dir = menu_cmd(0x1D) ? 1 : menu_cmd(0x1C) ? -1 : 0;
        if (show && dir && !held && s_focus_row >= 0)
            row_step(s_focus_row, dir);
        held = dir != 0;
    }
    rows_hide(show);
    if (show) {                             /* our names keep the page's look */
        int r;
        for (r = 0; r < NF_ROWS; r++) {
            uint32_t el = menu_find(s_ao_menu, NF_ROW_ID + (uint32_t)r, 5);
            if (el && (MEM8(el + 0xC4) == 7 || MEM32(el + 0xC0) != el + 0x94))
                label_look(el, r);
            el = menu_find(s_ao_menu, NF_ROW_ID + (uint32_t)r, 9);
            if (el && (MEM8(el + 0x158) == 7 || MEM32(el + 0x154) != el + 0x128))
                value_look(el, r);
        }
    }
}

/* ---- The pause menu's Controls: the keys and buttons there -------------
 * In a mission on foot (enhanced) the pause menu's CONTROLS tab (its window
 * pointer on the tab, x 339..457) takes A (accept, or its prompt clicked;
 * as the driving missions' tab; X is the tab's own, the Y axis turned round):
 * the tab then shows the keys of the mouse and keyboard or the controller's
 * buttons for on foot, edited as on the settings page (the same state:
 * s_settings_mode 2, page 0, its rows, Enter/A, Delete/X, Esc/B). The rows
 * are texts made with the menu from the tab's own two -- "Y-Axis" (a name)
 * and "Normal" (a value), whose looks they take -- in the panel below the
 * tab's band: a first line (which controls), then seven rows 20 apart from
 * y 185, scrolled through. The tab's own elements are hidden meanwhile
 * (+0x7A 5, then drawn: pause_redraw) and given their states back
 * after; the band stays. The menu's commands are all taken while it shows,
 * and up, down, left, right, accept, X and back (Esc gives the pause
 * menu's Start in a mission) are read here. Driving missions have their own
 * pause menu in the other image. */
#define NF_PAUSE_MENU 0x40000001u
#define NF_PEL_ID     0x1000F040u        /* ours: + 2 * line, + 1 for the value */
#define PAUSE_LINES   8                  /* the first line, then the rows */
#define PAUSE_SHOWN   (PAUSE_LINES - 1)
#define PAUSE_ROW_Y(r) (r ? 185 + 20 * ((r) - 1) : 160)

static uint32_t s_pause_menu, s_pname_def[0x10], s_pvalue_def[0x10];
static uint32_t s_pel[PAUSE_LINES][2];   /* each line's name and value */
static uint32_t s_phid[64];              /* the tab's own, hidden while ours show */
static uint8_t s_phid_st[64];
static int16_t s_phid_x[64];             /* their places (the arrows are moved away) */
static int s_nphid;
static uint32_t s_pprompt_str, s_pprompt_id, s_pprompt_ours;   /* the bar's own text, while ours shows */
static const char *s_pprompt_now;

/* An element at a place of the pause menu (its own share one id). */
static uint32_t pause_find(unsigned type, int x, int y)
{
    uint32_t e;
    int k;

    for (e = menu_first(s_pause_menu), k = 0; e && k < 512; e = MEM32(e), k++)
        if (MEM8(e + 0x7B) == type && (int16_t)MEM16(e + 0x70) == x && (int16_t)MEM16(e + 0x72) == y)
            return e;
    return 0;
}

/* Built with the menu (sub_00092C40), after its last element (the layout's
 * chooser): ours from the two texts' definitions, hidden. */
static void pause_rows_make(uint32_t win, uint32_t a3)
{
    uint32_t sp = g_esp, d;
    int r, v, k;

    g_esp -= 0x40;
    d = g_esp;
    for (r = 0; r < PAUSE_LINES; r++)
        for (v = 0; v < 2; v++) {
            uint32_t el;
            for (k = 0; k < 0x10; k++)
                MEM32(d + 4 * k) = v ? s_pvalue_def[k] : s_pname_def[k];
            MEM16(d + 0x1C) = (uint16_t)(r ? (v ? 180 : 250) : (v ? 93 : 260));   /* widths */
            el = make_element(win, d, a3, NF_PEL_ID + 2 * (uint32_t)r + (uint32_t)v,
                              r ? (v ? 392 : 128) : (v ? 463 : 112), PAUSE_ROW_Y(r));   /* as the driving tab's lines */
            s_pel[r][v] = el;
            if (el) {
                for (k = 0x7C; k < 0x94; k += 4)
                    MEM32(el + (uint32_t)k) = 0;
                MEM8(el + 0x7A) = 5;
            }
        }
    g_esp = sp;
}

/* A text's look from another (k_text_look), laid out again with t. */
static void pause_text(uint32_t el, uint32_t model, uint32_t colour, int slot, const char *t)
{
    static const int cols[] = { 0xB4, 0xB8, 0xFC, 0x100 };
    size_t k;

    if (!el)
        return;
    if (model) {
        for (k = 0; k < sizeof k_text_look / sizeof k_text_look[0]; k++)
            MEM32(el + k_text_look[k]) = MEM32(model + k_text_look[k]);
        MEM32(el + 0xC0) = el + 0x94;
    }
    if (colour)                             /* only the colours: the place stays the model's */
        for (k = 0; k < sizeof cols / sizeof cols[0]; k++)
            MEM32(el + cols[k]) = MEM32(colour + cols[k]);
    set_text(el, gstr(slot, t), 0);
}

/* A line: the first says which controls, the rows a page row's name and
 * value (row r is the page's row r), all placed as the value ("Normal", from
 * the left); the chosen line in its colour, the others in the name's
 * ("Y-Axis"). */
static void pause_row_draw(int row)
{
    uint32_t name = pause_find(5, 400, 160), value = pause_find(5, 463, 160);
    int sel = row == s_focus_row;

    if (row < 0 || row >= PAUSE_LINES || !s_pel[row][0])
        return;
    if (row == 0) {
        pause_text(s_pel[0][0], value, sel ? value : name, GS_PAUSE0, s_controls_pad ? "~H Controller" : "~H Mouse and keyboard");
        pause_text(s_pel[0][1], name, name, GS_PAUSE0 + 1, "On foot");
        return;
    }
    pause_text(s_pel[row][0], value, sel ? value : name, GS_PAUSE0 + 2 * row, row_label_text(row));
    pause_text(s_pel[row][1], value, sel ? value : name, GS_PAUSE0 + 2 * row + 1, row_value_text(row));
}

/* The bar of prompts (0x1000006F): CONTROLS's own with Customize, or the
 * page's; NULL gives the bar its own text back. */
static void pause_prompt(const char *want)
{
    uint32_t bar = menu_find(s_pause_menu, 0x1000006F, 5);

    if (!bar || want == s_pprompt_now)
        return;
    if (want && !s_pprompt_now) {
        s_pprompt_str = MEM32(bar + 0xF4);
        s_pprompt_id = MEM32(bar + 0xF0);
    }
    s_pprompt_now = want;
    if (want) {
        s_pprompt_ours = gstr(GS_PAUSE_PROMPT, want);
        set_text(bar, s_pprompt_ours, 0);
    } else if (MEM32(bar + 0xF4) == s_pprompt_ours) {   /* not if another tab's is set meanwhile */
        set_text(bar, s_pprompt_id && s_pprompt_id != 0xFFFFFFFF ? 0 : s_pprompt_str,
                 s_pprompt_id == 0xFFFFFFFF ? 0 : s_pprompt_id);
    }
}

/* An element drawn again by its type's drawing (sub_00072A90(window,
 * menu, element), as the menu's update does): an element has its pictures
 * made once and kept, and a hidden one has them taken away there (its
 * parent or itself hidden, +0x7A & 1). A state alone changes nothing on the
 * screen until then. */
static void pause_redraw(uint32_t el)
{
    uint32_t a[3] = { MENU_WINDOW(0), s_pause_menu, el };

    guest_call(sub_00072A90, 3, a);
}

/* The tab's own hidden: gone out (5), and drawn so. */
static void pause_hide(void)
{
    int k;

    for (k = 0; k < s_nphid; k++)
        if (MEM8(s_phid[k] + 0x7A) != 5
            || (MEM8(s_phid[k] + 0x7B) == 10 && (int16_t)MEM16(s_phid[k] + 0x70) != -2000)) {
            MEM8(s_phid[k] + 0x7A) = 5;
            if (MEM8(s_phid[k] + 0x7B) == 10)   /* the up and down arrows: hidden, they still show */
                MEM16(s_phid[k] + 0x70) = (uint16_t)-2000;
            pause_redraw(s_phid[k]);
        }
}

static void pause_edit(int on)
{
    uint32_t e;
    int k, r, v, w;

    if (on) {
        s_nphid = 0;
        for (w = 0; w < 5; w++) {            /* each open window with a pause menu */
            uint32_t m = MEM32(MENU_WINDOW(w) + 0x1BC);
            int pause = 0;
            if (!MEM8(MENU_WINDOW(w) + 0x1D1) || !m)
                continue;
            for (e = menu_first(m), k = 0; e && k < 512; e = MEM32(e), k++)
                pause |= MEM8(e + 0x7B) == 5 && MEM32(e + 0x18) == 0x10000028 && MEM32(e + 0xF0) == 0x492
                         && (int16_t)MEM16(e + 0x70) == 400 && (int16_t)MEM16(e + 0x72) == 160;
            if (!pause)
                continue;
            for (e = menu_first(m), k = 0; e && k < 512; e = MEM32(e), k++) {
                uint8_t st = MEM8(e + 0x7A), t = MEM8(e + 0x7B);
                if (MEM32(e + 0x18) != 0x10000028 || t == 1 || s_nphid == 64)
                    continue;
                if (t == 5 && (int16_t)MEM16(e + 0x74) >= 400)   /* the band */
                    continue;
                s_phid[s_nphid] = e;
                s_phid_x[s_nphid] = (int16_t)MEM16(e + 0x70);
                s_phid_st[s_nphid++] = st;
            }
        }
        pause_hide();
        s_settings_mode = 2;
        s_pause_edit = 1;
        s_pclick = s_pclick_prompt = 0;
        s_key_page = s_key_top = s_key_slot = 0;
        s_key_listen = s_key_quiet = 0;
        s_focus_row = 0;
        keys_load();
        nf_pad_load();
        mkb_capture_start(1);
        for (r = 0; r < PAUSE_LINES; r++)
            for (v = 0; v < 2; v++)
                if (s_pel[r][v])
                    MEM8(s_pel[r][v] + 0x7A) = 2;
        rows_refresh();
    } else {
        for (k = 0; k < s_nphid; k++) {
            MEM8(s_phid[k] + 0x7A) = s_phid_st[k];
            MEM16(s_phid[k] + 0x70) = (uint16_t)s_phid_x[k];
            pause_redraw(s_phid[k]);
        }
        s_nphid = 0;
        for (r = 0; r < PAUSE_LINES; r++)
            for (v = 0; v < 2; v++)
                if (s_pel[r][v]) {
                    MEM8(s_pel[r][v] + 0x7A) = 5;
                    pause_redraw(s_pel[r][v]);
                }
        s_settings_mode = 0;
        s_pause_edit = 0;
        s_key_listen = 0;
        s_focus_row = -1;
        mkb_capture_start(0);
    }
}

/* The line under the mouse (the window's points): the first line on the
 * band, the rows 20 high from y 185; -1 for none. */
static int pause_row_at(int x, int y)
{
    uint32_t menu = s_pause_menu;
    int n = key_items(), shown = n < PAUSE_SHOWN ? n : PAUSE_SHOWN, r;

    x -= (int16_t)MEM16(menu + 0x70);
    y -= (int16_t)MEM16(menu + 0x72);
    if (x < 88 || x >= 553)
        return -1;
    if (y >= 156 && y < 183)
        return 0;
    for (r = 1; r <= shown; r++)
        if (y >= PAUSE_ROW_Y(r) - 2 && y < PAUSE_ROW_Y(r) + 18)
            return r;
    return -1;
}

static void pause_focus(int row)
{
    int was = s_focus_row;

    s_focus_row = row;
    s_key_slot = 0;
    pause_row_draw(was);
    pause_row_draw(row);
}

/* Up or down: the next line, the rows scrolled at their ends; from the first
 * line up to the last row and back round, on a new press only. */
static void pause_move(int dir, int fresh)
{
    int n = key_items(), shown = n < PAUSE_SHOWN ? n : PAUSE_SHOWN, f = s_focus_row, was = s_focus_row;
    int top = s_key_top;

    if (dir < 0) {
        if (f == 0) {
            if (!fresh)
                return;
            s_key_top = n - shown;
            f = shown;
        } else if (f == 1 && s_key_top > 0) {
            s_key_top--;
        } else {
            f--;
        }
    } else {
        if (f == shown && s_key_top + shown < n) {
            s_key_top++;
        } else if (f == shown) {
            if (!fresh)
                return;
            s_key_top = 0;
            f = 0;
        } else {
            f++;
        }
    }
    s_focus_row = f;
    s_key_slot = 0;
    if (s_key_top != top) {
        rows_refresh();
    } else {
        pause_row_draw(was);
        pause_row_draw(f);
    }
}

int mkb_in_use(void);                                /* xboxrecomp mkb_input.h */

static void pause_frame(void)
{
    static int prev_dir, prev_lr, acc_held, x_held, y_held, back_held;
    static long next;
    uint32_t win = MENU_WINDOW(0), cur = MEM32(win + 0x94);
    int controls, k, dir, lr, acc, x, y, back;
    long now = now_ms();

    controls = s_pause_menu && MEM32(win + 0x1BC) == s_pause_menu && MEM8(win + 0x1D1) && cur
               && (int16_t)MEM16(cur + 0x24) >= 339 && (int16_t)MEM16(cur + 0x24) <= 457
               && (int16_t)MEM16(cur + 0x26) < 145 && !menu_frontend_open();
    if (!controls) {
        if (s_pause_edit)
            pause_edit(0);
        if (s_pause_menu && MEM32(win + 0x1BC) == s_pause_menu)
            pause_prompt(NULL);
        else
            s_pprompt_now = NULL;           /* the menu gone: its bar is made again */
        return;
    }
    x = menu_cmd(0x21);
    y = menu_cmd(0x20);
    acc = menu_cmd(0x1F);
    if (!s_pause_edit) {                    /* A, as in the driving missions; X stays the Y axis turned round */
        pause_prompt("~A Edit ~X Invert ~V Scroll ~H Next ~S Continue");
        MEMF(0x1FE6E4 + 0x1F * 4) = 0.0f;
        MEMF(0x1FE6E4 + 0x19 * 4) = 0.0f;
        if (acc && !acc_held) {
            menu_cmds_quiet();
            pause_edit(1);
            acc_held = back_held = x_held = y_held = 1;   /* until let go */
            prev_dir = prev_lr = 0;
            return;
        }
        acc_held = acc;
        return;
    }
    pause_hide();
    k = mkb_capture_key();
    pause_prompt(s_key_listen ? (s_controls_pad ? "~S Cancel" : "~B Cancel")
                              : "~A Change ~V Scroll ~X Remove ~B Back");
    if (s_key_quiet && !s_key_listen) {     /* until the key bound is let go */
        s_key_quiet = menu_cmds_quiet();
        x_held = y_held = acc_held = back_held = 1;
        return;
    }
    if (keys_listen_frame(k)) {
        s_pclick = s_pclick_prompt = 0;     /* a click while listening is the key */
        return;
    }
    dir = menu_cmd(0x1B) ? 1 : menu_cmd(0x1A) ? -1 : 0;
    lr = menu_cmd(0x1D) ? 1 : menu_cmd(0x1C) ? -1 : 0;
    back = menu_cmd(0x22) || menu_cmd(0x1E);
    menu_cmds_quiet();
    if (s_pclick_prompt) {                  /* a prompt clicked: what its key does here */
        if (s_pclick_prompt == 0x1F)
            acc = 1, acc_held = 0;
        else if (s_pclick_prompt == 0x22 || s_pclick_prompt == 0x1E)
            back = 1, back_held = 0;
        else if (s_pclick_prompt == 0x21)
            keys_delete(0x2E, 0);
        s_pclick_prompt = 0;
    }
    if (s_pclick) {                         /* a row clicked: chosen; the chosen one, as accept */
        int r = pause_row_at(s_pclick_x, s_pclick_y);
        s_pclick = 0;
        if (r >= 0 && r != s_focus_row)
            pause_focus(r);
        else if (r >= 0)
            acc = 1, acc_held = 0;
    }
    if (back && !back_held) {
        pause_edit(0);
        back_held = x_held = y_held = 1;
        return;
    }
    keys_delete(k, x && !x_held && !mkb_in_use());
    if (dir) {                              /* a press moves once, held it goes on after a moment */
        if (dir != prev_dir) {
            pause_move(dir, 1);
            next = now + 400;
        } else if (now - next >= 0) {
            pause_move(dir, 0);
            next = now + 70;
        }
    }
    if (lr && lr != prev_lr) {
        if (s_focus_row == 0) {             /* which controls */
            s_controls_pad ^= 1;
            s_key_top = s_key_slot = 0;
            rows_refresh();
        } else {
            row_step(s_focus_row, lr);
        }
    }
    if (acc && !acc_held && s_focus_row >= 0) {
        if (s_focus_row == 0) {
            s_controls_pad ^= 1;
            s_key_top = s_key_slot = 0;
            rows_refresh();
        } else if (is_key_row(s_focus_row)) {
            s_key_listen = 1;
            s_key_listen_tick = now;
            mkb_capture_start(1);
            pad_capture(1);
            pause_row_draw(s_focus_row);
        } else {
            row_step(s_focus_row, 1);
        }
    }
    prev_dir = dir;
    prev_lr = lr;
    acc_held = acc;
    x_held = x;
    y_held = y;
    back_held = back;
}

/* The title's menu switch, sub_00073240(0x13, window, 0x44, menu id, 0):
 * leaving the settings page goes back to the main menu, not to Edit BOND.
 * (Back from Controls never gets here: keys_frame takes the command.) */
extern void sub_00073240_gen(void);

void sub_00073240(void)
{
    if (nf_enhanced() && s_settings_mode && s_ao_menu && MEM32(MENU_WINDOW(0) + 0x1BC) == s_ao_menu
            && MEM32(g_esp + 16) == NF_EDIT_BOND)
        MEM32(g_esp + 16) = NF_MAIN_MENU;
    sub_00073240_gen();
}

/* ---- Building ---------------------------------------------------------- */

void sub_00092C40(void)
{
    uint32_t win = MEM32(g_esp + 4), msg = MEM32(g_esp + 8), def = MEM32(g_esp + 12), a3 = MEM32(g_esp + 16);
    uint32_t id = 0, type = 0, menu = 0;
    int k, add_main = 0, add_rows = 0, add_pause = 0;

    if (nf_enhanced() && msg == 0x42 && def) {
        id = MEM32(def);
        type = MEM8(def + 0x21);
        menu = MEM32(win + 0x1BC);
        if (type == 13 && id == NF_MAIN_MENU)
            s_main_menu = menu;
        if (type == 13 && id == NF_AO_MENU)
            s_ao_menu = menu;
        if (type == 13 && id == NF_PAUSE_MENU) {
            s_pause_menu = menu;
            memset(s_pel, 0, sizeof s_pel);
            s_pname_def[0] = s_pvalue_def[0] = 0;
            s_pprompt_now = NULL;
        }
        if (type == 1 && id >= 0x10000002 && id <= 0x10000004 && menu == s_main_menu) {
            MEM16(def + 0x1A) = (uint16_t)(MAIN_BTN_Y + MAIN_BTN_STEP * (int)(id - 0x10000002));
            add_main = id == 0x10000004;
        } else if (type == 200 && id == 0x10000225 && menu == s_main_menu) {
            MEM16(def + 0x1A) = MAIN_DESC_Y;
        } else if (menu == s_pause_menu && s_pause_menu) {
            int dx = (int16_t)MEM16(def + 0x18), dy = (int16_t)MEM16(def + 0x1A);
            if (type == 5 && dx == 400 && dy == 160)
                for (k = 0; k < 0x10; k++)
                    s_pname_def[k] = MEM32(def + 4 * k);
            if (type == 5 && dx == 463 && dy == 160)
                for (k = 0; k < 0x10; k++)
                    s_pvalue_def[k] = MEM32(def + 4 * k);
            add_pause = type == 6 && dx == 113 && dy == 156 && s_pname_def[0] && s_pvalue_def[0];
        } else if (menu == s_ao_menu && s_ao_menu) {
            if (type == 5 && id == 0x10000124)
                for (k = 0; k < 0x10; k++)
                    s_ao_label_def[k] = MEM32(def + 4 * k);
            if (type == 9 && id == 0x10000124)
                for (k = 0; k < 0x10; k++)
                    s_ao_chooser_def[k] = MEM32(def + 4 * k);
            add_rows = type == 9 && id == 0x1000023B && s_ao_label_def[0] && s_ao_chooser_def[0];
        }
    }
    sub_00092C40_gen();
    if (add_main) {
        s_main_btn[0] = make_element(win, def, a3, NF_SET_ID, (int16_t)MEM16(def + 0x18), MAIN_BTN_Y + MAIN_BTN_STEP * 3);
        s_main_btn[1] = make_element(win, def, a3, NF_QUIT_ID, (int16_t)MEM16(def + 0x18), MAIN_BTN_Y + MAIN_BTN_STEP * 4);
        btn_label(0);
        btn_label(1);
        /* The five 25 apart, each 23 high: with the layout's 28 they
         * overlapped, and the menu's step up (sub_000734D0, by the rects)
         * went past one; touching ones (25) did the same. */
        {
            uint32_t e;
            for (e = menu_first(s_main_menu), k = 0; e && k < 512; e = MEM32(e), k++) {
                uint32_t eid = MEM32(e + 0x18);
                if (MEM8(e + 0x7B) == 1 && ((eid >= 0x10000002 && eid <= 0x10000004) || eid == NF_SET_ID || eid == NF_QUIT_ID)
                        && (int16_t)MEM16(e + 0x76) > MAIN_BTN_STEP - 2)
                    MEM16(e + 0x76) = MAIN_BTN_STEP - 2;
            }
        }
    }
    if (add_rows) {
        settings_rows_make(win, a3);
    }
    if (add_pause)
        pause_rows_make(win, a3);
}

/* ---- Events -------------------------------------------------------------
 * An element's event (sub_0008E320: [esp+8] the element, its id at +0x18,
 * [esp+12] the event; the title's handlers go by the id): 0x4E chosen, 0x4B
 * accepted. Settings opens the page (the switch Codenames makes,
 * sub_000859C0); Quit ends the run (nf_quit, main.c). Chosen, each sets the
 * description below the buttons (0x10000225): Quit has none, so it gets the
 * title's blank (0x160D8C). A row of the page shows its description and
 * turns its value. */
extern void sub_0008E320_gen(void);
void nf_quit(void);   /* main.c */

void sub_0008E320(void)
{
    uint32_t el = MEM32(g_esp + 8), ev = MEM32(g_esp + 12), id;
    int row;

    if (!nf_enhanced() || !el) {
        sub_0008E320_gen();
        return;
    }
    id = MEM32(el + 0x18);
    if (id == NF_QUIT_ID) {
        if (ev == 0x4B)
            nf_quit();
        if (ev == 0x4E)
            set_desc(0x160D8C);
    } else if (id == NF_SET_ID) {
        if (ev == 0x4E)
            set_desc(gstr(GS_DESC, "Graphics and controls."));
        if (ev == 0x4B) {
            uint32_t a[5] = { 0x13, MENU_WINDOW(0), 0x44, NF_AO_MENU, 0 };
            s_settings_mode = 1;
            guest_call(sub_00073240_gen, 5, a);
        }
    } else if (id == NF_AO_MENU && ev == 0x4C) {
        sub_0008E320_gen();                 /* the page fills its own first */
        page_fill();
        return;
    } else if (id == NF_AO_MENU && ev == 0x4B && s_settings_mode) {
        /* Confirm on the settings page: back to the main menu, on Controls
         * there. On Controls: a new key for the chosen row. The page's own
         * handler would save its blanked choosers to the profile. */
        static long last;
        long now = (long)(clock() * 1000 / CLOCKS_PER_SEC);
        int again = now - last < 100;

        /* Enter gives two accepts (0x1F and 0x19) at once, the second
         * while the first is still answered (a new page fills): one answer. */
        if (!again)
            last = now;
        if (again) {
        } else if (s_settings_mode == 1 && s_focus_row == nf_settings_rows()) {
            controls_mode(1);
        } else if (s_settings_mode == 2) {
            if (is_key_row(s_focus_row) && !s_key_quiet) {
                s_key_listen = 1;
                s_key_listen_tick = (long)(clock() * 1000 / CLOCKS_PER_SEC);
                mkb_capture_start(1);       /* from now: the key held for Enter is no new one */
                pad_capture(1);             /* and the button held for it */
                row_value(s_focus_row);
                set_desc(gstr(GS_DESC, row_desc_text(s_focus_row)));
            } else if (s_focus_row >= 0) {
                row_step(s_focus_row, 1);
            }
        } else {
            uint32_t a[5] = { 0x13, MENU_WINDOW(0), 0x44, NF_MAIN_MENU, 0 };
            guest_call(sub_00073240_gen, 5, a);
        }
        /* Answered here, the title's handler not run: its return (cdecl,
         * ret) taken off the stack as it would. Left there, the caller's
         * registers came back four bytes off -- the window loop
         * (sub_00094370) then went on with window 0x25F1D1 and crashed. */
        g_eax = 0;
        g_esp += 4;
        return;
    } else if ((row = our_row(id)) >= 0) {
        if (ev == 0x4E) {
            int was = s_focus_row;
            s_focus_row = row;
            if (was != row && s_settings_mode == 2) {   /* the brackets go with the row */
                s_key_slot = 0;
                if (was >= 0)
                    row_value(was);
                row_value(row);
            }
            set_desc(gstr(GS_DESC, row_desc_text(row)));
        }
    }
    sub_0008E320_gen();
}

/* ---- The controller's layout Custom (nf_pad.h) ---------------------------
 *
 * A codename's layout is the word at 0x1FE6DE + player * 0x158 (the player
 * tables of 0x1FE6D0; the profile keeps it in four bits, sub_0006ED30).
 * sub_000DE720 turns each pad into commands through it (eight branches,
 * 0xDF698); every other reader passes a value past 7 over: the controller
 * setup's labels (sub_00073D10), the pause menu's list (sub_000749C0). So
 * Custom is 8 there. While the frame's commands are made it reads as the
 * layout whose sticks Custom keeps, and then the buttons' commands are
 * Custom's: 0x07 jump, 0x08 crouch, 0x09 fire, 0x0A/0x0B previous and next
 * gadget, 0x0C alternate fire, 0x0D vision, 0x0E use, 0x0F/0x10 previous and
 * next weapon, 0x13 manual aim, 0x06 the zoom (D-pad down less up). The
 * menus' commands (0x19 on) are the layouts' common part and stay. */
extern void sub_00073D10_gen(void);
extern void sub_0008CE70_gen(void);
extern void sub_000749C0_gen(void);

#define PAD_PLAYER(p) (0x1FE6D0u + (uint32_t)(p) * 0x158u)
#define PAD_LAYOUT(p) (PAD_PLAYER(p) + 0x0E)

static const uint8_t k_pad_cmd[NF_PA_COUNT] = {
    0x09, 0x0C, 0x13, 0x07, 0x08, 0x0E, 0x0E, 0x0D, 0x10, 0x0F, 0x0B, 0x0A, 0xFF, 0xFF,
};

static void pad_custom_frame(const int custom[4])
{
    int p, a;

    s_pad_custom0 = s_pad_use_btn = s_pad_reload_btn = s_pad_split = 0;
    for (p = 0; p < 4; p++) {
        uint32_t cmds = PAD_PLAYER(p) + 0x14, port, bits;
        static const uint8_t made[] = { 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x13 };
        size_t i;

        if (!custom[p] || !MEM8(PAD_PLAYER(p) + 0x155))     /* its pad not there */
            continue;
        port = MEM8(PAD_PLAYER(p) + 0x156);
        bits = guest_call(sub_000E7F90, 1, &port);
        for (i = 0; i < sizeof made; i++)
            MEMF(cmds + made[i] * 4u) = 0.0f;
        for (a = 0; a < NF_PA_COUNT; a++)
            if (k_pad_cmd[a] != 0xFF && (bits & nf_pad_mask(a)))
                MEMF(cmds + k_pad_cmd[a] * 4u) = 1.0f;
        MEMF(cmds + 0x06 * 4u) = (float)(((bits & nf_pad_mask(NF_PA_ZOOMOUT)) != 0) - ((bits & nf_pad_mask(NF_PA_ZOOMIN)) != 0));
        if (p == 0) {
            s_pad_custom0 = 1;
            s_pad_use_btn = (bits & nf_pad_mask(NF_PA_USE)) != 0;
            s_pad_reload_btn = (bits & nf_pad_mask(NF_PA_RELOAD)) != 0;
            s_pad_split = nf_pad_mask(NF_PA_USE) != nf_pad_mask(NF_PA_RELOAD);
        }
    }
}

/* What a button of Custom does, in the setup's words: its actions, a pair
 * of next and previous as one ("Cycle Weapon"), "" for none. */
static void pad_row_text(unsigned mask, char *out, size_t cap)
{
    static const struct { int a, b; const char *both; } pairs[] = {
        { NF_PA_NEXTWPN, NF_PA_PREVWPN, "Cycle Weapon" }, { NF_PA_NEXTGAD, NF_PA_PREVGAD, "Cycle Gadget" },
        { NF_PA_ZOOMIN, NF_PA_ZOOMOUT, "Zoom" }, { NF_PA_USE, NF_PA_RELOAD, "Reload/Action" },
    };
    int a, done[NF_PA_COUNT] = { 0 };
    size_t i;

    out[0] = 0;
    for (a = 0; a < NF_PA_COUNT; a++) {
        const char *name = nf_pad_action(a)->short_label;
        if (done[a] || !(nf_pad_mask(a) & mask))
            continue;
        for (i = 0; i < sizeof pairs / sizeof pairs[0]; i++)
            if ((pairs[i].a == a || pairs[i].b == a) && (nf_pad_mask(pairs[i].a) & mask)
                    && (nf_pad_mask(pairs[i].b) & mask)) {
                name = pairs[i].both;
                done[pairs[i].a] = done[pairs[i].b] = 1;
            }
        snprintf(out + strlen(out), cap - strlen(out), "%s%s", out[0] ? "/" : "", name);
    }
}

/* The setup's labels by button (sub_00073D10: element ids of window w's
 * page): the sticks and Start keep the layout's own. */
static const struct { uint32_t id; unsigned mask; } k_pad_labels[] = {
    { 0x1000003F, 1u << 23 }, { 0x10000040, 1u << 21 }, { 0x10000041, 1u << 20 }, { 0x10000042, 1u << 19 },
    { 0x10000043, 1u << 17 }, { 0x10000045, 1u << 16 }, { 0x10000044, 1u << 18 }, { 0x10000047, 1u << 22 },
    { 0x10000049, (1u << 2) | (1u << 3) }, { 0x1000004A, (1u << 0) | (1u << 1) }, { 0x10000095, 1u << 5 },
    { 0x10000051, 1u << 6 },
};

static void pad_setup_labels(uint32_t win)
{
    size_t i;
    char t[64];

    for (i = 0; i < sizeof k_pad_labels / sizeof k_pad_labels[0]; i++) {
        uint32_t a[5] = { win, k_pad_labels[i].id, 0x18, 0, 0 };
        pad_row_text(k_pad_labels[i].mask, t, sizeof t);
        a[3] = gstr(GS_PAD_ROW0 + (int)i, t[0] ? t : " ");
        guest_call(sub_00072820, 5, a);
    }
    {
        uint32_t a[5] = { win, 0x10000050, 0x18, 0, 0 };
        a[3] = gstr(GS_PAD_DESC, "Your own button layout. Change it in Settings, Controls.");
        guest_call(sub_00072820, 5, a);
    }
}

/* both modes: a codename set to Custom in the enhanced mode reads as Classic
 * Bond (7) in the original one, whose readers have no layout 8. */
static int pad_layout_stand_in(void)
{
    return nf_enhanced() ? nf_pad_sticks_layout(nf_pad_sticks()) : 7;
}

/* The labels of a layout (window, layout): Custom's are the stick layout's
 * with the buttons' own. */
void sub_00073D10(void)
{
    uint32_t win = MEM32(g_esp + 4), arg = g_esp + 8;

    if (!nf_enhanced() || MEM32(arg) != NF_PAD_CUSTOM) {
        sub_00073D10_gen();
        return;
    }
    MEM32(arg) = (uint32_t)pad_layout_stand_in();
    sub_00073D10_gen();
    MEM32(arg) = NF_PAD_CUSTOM;
    pad_setup_labels(win);
}

/* The controller setup's page made (window, ..., event 0x4C): its chooser
 * (0x10000025, type 9: items from [+0x2F0], count [+0x2F8]; 0x10 adds one,
 * a text and the value it stands for) lists the eight
 * layouts and stands on the codename's; Custom is added as the ninth. */
void sub_0008CE70(void)
{
    uint32_t win = MEM32(g_esp + 4), ev = MEM32(g_esp + 16), ch;
    int layout = (int16_t)MEM16(PAD_LAYOUT(0)), custom = layout == NF_PAD_CUSTOM && ev == 0x4C;

    if (custom)                             /* both modes: see pad_layout_stand_in */
        MEM16(PAD_LAYOUT(0)) = (uint16_t)pad_layout_stand_in();
    sub_0008CE70_gen();
    if (custom)
        MEM16(PAD_LAYOUT(0)) = NF_PAD_CUSTOM;
    if (!nf_enhanced() || ev != 0x4C)
        return;
    ch = menu_find(MEM32(MENU_WINDOW(win) + 0x1BC), 0x10000025, 9);
    if (ch && MEM32(ch + 0x2F8) == 8)
        el_msg(ch, 0x10, gstr(GS_PAD, "Custom"), NF_PAD_CUSTOM);   /* its text and its value */
    if (ch && custom) {
        el_msg(ch, 0x1E, NF_PAD_CUSTOM, 0);
        pad_setup_labels(win);
    }
}

/* The pause menu's controls (window, layout): lines "~<button> <what>" made
 * into 32-byte texts from 0x224D98 (count 0x2245F0) and listed in element
 * 0x10000028 (type 10). Custom's are the stick layout's lines with the
 * buttons' words: the glyph after '~' names the button (~C White, ~D Black,
 * ~H and ~V the D-pad's two axes, the triggers ~L ~M ~O ~K ~Q and ~R ~N ~P
 * by the pad's kind). */
static unsigned pad_glyph_mask(char g)
{
    switch (g) {
    case 'A': return 1u << 16;
    case 'B': return 1u << 17;
    case 'X': return 1u << 18;
    case 'Y': return 1u << 19;
    case 'C': return 1u << 21;
    case 'D': return 1u << 20;
    case 'H': return (1u << 2) | (1u << 3);
    case 'V': return (1u << 0) | (1u << 1);
    case 'L': case 'M': case 'O': case 'K': case 'Q': return 1u << 22;
    case 'R': case 'N': case 'P': return 1u << 23;
    }
    return 0;
}

void sub_000749C0(void)
{
    uint32_t arg = g_esp + 8;
    int custom = MEM32(arg) == NF_PAD_CUSTOM, n, k;

    if (custom)                             /* both modes: see pad_layout_stand_in */
        MEM32(arg) = (uint32_t)pad_layout_stand_in();
    sub_000749C0_gen();
    if (custom)
        MEM32(arg) = NF_PAD_CUSTOM;
    if (!custom || !nf_enhanced())
        return;
    for (n = MEM8(0x2245F0), k = 0; k < n && k < 32; k++) {
        uint32_t t = 0x224D98 + (uint32_t)k * 32;
        unsigned mask = MEM8(t) == '~' ? pad_glyph_mask((char)MEM8(t + 1)) : 0;
        char w[64];
        int i;
        if (!mask || MEM8(t + 2) != ' ')
            continue;
        pad_row_text(mask, w, sizeof w);
        for (i = 0; w[i] && i < 32 - 4; i++)
            MEM8(t + 3 + (uint32_t)i) = (uint8_t)w[i];
        MEM8(t + 3 + (uint32_t)i) = 0;
    }
}

/* The pause menu's chooser of layouts (0x10000028, type 9, made with the
 * eight in sub_00080030): Custom added once it shows, and stood on for a
 * codename set to it, the lines then made for it. */
static void pad_pause_frame(void)
{
    int w;

    for (w = 0; w < 5; w++) {
        uint32_t menu = MEM32(MENU_WINDOW(w) + 0x1BC), ch = menu ? menu_find(menu, 0x10000028, 9) : 0;
        if (!ch || MEM32(ch + 0x2F8) != 8)
            continue;
        el_msg(ch, 0x10, gstr(GS_PAD, "Custom"), NF_PAD_CUSTOM);   /* its text and its value */
        if ((int16_t)MEM16(PAD_LAYOUT(0)) == NF_PAD_CUSTOM) {
            uint32_t a[2] = { (uint32_t)w, NF_PAD_CUSTOM };
            el_msg(ch, 0x1E, NF_PAD_CUSTOM, 0);
            guest_call(sub_000749C0, 2, a);
        }
    }
}


/* A layout chosen in the game's menus (sub_00072F60(player or 0xFFFF,
 * layout): Controller Setup, the pause menu's Controls): Custom stays in use
 * only if it was the one chosen. */
extern void sub_00072F60_gen(void);
void sub_00072F60(void)
{
    if (nf_enhanced()) {
        int active = (int)MEM32(g_esp + 8) == NF_PAD_CUSTOM;
        nf_pad_load();
        if (active != nf_pad_active()) {
            nf_pad_set_active(active);
            nf_pad_save();
        }
    }
    sub_00072F60_gen();
}

/* Typing a name (enhanced): the name keyboard on screen (the codename's,
 * and wherever else the game shows it) takes the PC keyboard's letters. Its
 * keys are elements of id 0x10000074 (+0x18) whose handler sub_0008CC50
 * types into the name at 0x245200: a key's number (+0x20) 1000 deletes,
 * 0x3E9 is a space, 0x3EA is done, any other adds the first letter of the
 * key's label (message 0x2F to the key, sub_00072630). A typed character
 * presses the key it labels -- its own case first, else the other -- as the
 * pad's A does (sub_00070FE0): the press sound (sub_000730F0(0)), then
 * message 0x4B (the key) to its page (+0x0C); Backspace presses delete
 * (never on an empty name: there sub_0008CC50 writes before it), Enter done
 * (as the pad's A, below).
 * While the keyboard is up, a key that types gives no other command; the
 * mouse, the pad, Escape and the arrows stay as they are. */
#define NAME_KEY_ID 0x10000074u
static int s_typing;            /* the name keyboard took the keys this frame, or a
                                 * key held since then: see sub_000DE720 */

static uint32_t name_key_find(uint32_t menu, char c)
{
    uint32_t e = MEM32(menu + 0x94), other = 0, want = 0;
    int n;

    if (c == '\b')
        want = 1000;
    else if (c == ' ')
        want = 0x3E9;
    else if (c == '\r')
        want = 0x3EA;
    if (!e)
        return 0;
    e -= MEM32(menu + 0xA0) * 4;
    for (n = 0; e && n < 512; e = MEM32(e), n++) {
        uint32_t sub, label, a[4];
        char l;
        if (MEM32(e + 0x18) != NAME_KEY_ID)
            continue;
        sub = MEM32(e + 0x20);
        if (want || sub == 1000 || sub == 0x3E9 || sub == 0x3EA) {
            if (want && sub == want)
                return e;
            continue;
        }
        a[0] = e; a[1] = 0x2F; a[2] = 0; a[3] = 0;
        if (!(label = guest_call(sub_00072630, 4, a)) || !(l = (char)MEM8(label)))
            continue;
        if (l == c)
            return e;
        if (!other && toupper((unsigned char)l) == toupper((unsigned char)c))
            other = e;
    }
    return other;
}

static int name_keyboard_frame(void)
{
    static int done;            /* Enter: frames left of the press on done */
    uint32_t menu = 0, e, win = 0;
    char typed[16];
    int i, n, k;

    for (i = 0; i < 5 && !menu; i++) {
        uint32_t m = MEM32(MENU_WINDOW(i) + 0x1BC);
        if (!menu_takes_input(i) || !m || !(e = MEM32(m + 0x94)))
            continue;
        e -= MEM32(m + 0xA0) * 4;
        for (n = 0; e && n < 512; e = MEM32(e), n++)
            if (MEM32(e + 0x18) == NAME_KEY_ID) {
                menu = m;
                win = MENU_WINDOW(i);
                break;
            }
    }
    if (!menu) {
        done = 0;
        return 0;
    }
    /* Enter is done as the pad's A on it: the window's pointer (+0x94, its
     * place at +0x24/+0x26) on the key first, so the game chooses it, then
     * the accept (command 0x1F) a frame later -- the game's own press, which
     * leaves done chosen (a press sent by itself left a letter chosen, and
     * after the question the game went back to the keyboard). */
    if (done) {
        if (--done == 1)            /* one frame: each frame held is a press */
            MEMF(0x1FE6E4 + 0x1F * 4) = 1.0f;
        nf_keys_type(typed, (int)sizeof typed);
        return 1;
    }
    n = nf_keys_type(typed, (int)sizeof typed);
    for (k = 0; k < n; k++) {
        uint32_t key, a[4];
        if (typed[k] == '\b' && !MEM8(0x245200))
            continue;
        if (!(key = name_key_find(menu, typed[k])))
            continue;
        if (typed[k] == '\r') {
            uint32_t cur = MEM32(win + 0x94);
            if (!cur)
                continue;
            MEM16(cur + 0x24) = (uint16_t)((int16_t)MEM16(menu + 0x70) + (int16_t)MEM16(key + 0x70)
                                           + (int16_t)MEM16(key + 0x74) / 2);
            MEM16(cur + 0x26) = (uint16_t)((int16_t)MEM16(menu + 0x72) + (int16_t)MEM16(key + 0x72)
                                           + (int16_t)MEM16(key + 0x76) / 2);
            done = 3;
            break;
        }
        a[0] = 0;
        guest_call(sub_000730F0, 1, a);
        a[0] = MEM32(key + 0x0C); a[1] = 0x4B; a[2] = key; a[3] = 0;
        guest_call(sub_00072630, 4, a);
    }
    return 1;
}

/* An action with a key held that types. */
static int action_typed(const char *action)
{
    char name[32];
    const char *t;
    int n;

    snprintf(name, sizeof name, "+%s", action);
    for (n = 0; (t = mkb_bound_key(name, n)) != NULL; n++)
        if (nf_keys_types(t))
            return 1;
    return 0;
}

void sub_000DE720(void)
{
    static int pad_loaded;
    size_t i;
    int k, zoom, custom[4];
    const char *skip = NULL;

    if (!pad_loaded && nf_enhanced()) {
        nf_pad_load();
        pad_loaded = 1;
    }
    /* Custom in use (Settings changed it, no other layout chosen since): so
     * for every player, also over a codename loaded with another layout. */
    if (nf_enhanced() && nf_pad_active())
        for (k = 0; k < 4; k++)
            MEM16(PAD_LAYOUT(k)) = NF_PAD_CUSTOM;
    /* both modes: a player on Custom (8) plays the stick layout's commands,
     * Classic Bond's in the original mode (pad_layout_stand_in) */
    for (k = 0; k < 4; k++) {
        custom[k] = (int16_t)MEM16(PAD_LAYOUT(k)) == NF_PAD_CUSTOM;
        if (custom[k])
            MEM16(PAD_LAYOUT(k)) = (uint16_t)pad_layout_stand_in();
    }
    sub_000DE720_gen();
    for (k = 0; k < 4; k++)
        if (custom[k])
            MEM16(PAD_LAYOUT(k)) = NF_PAD_CUSTOM;
    if (!nf_enhanced())
        return;
    pad_custom_frame(custom);
    pad_pause_frame();
    refresh_frame();
    use_reload_frame();
    /* One key on both +pause and +menu_back (Esc in mkb.ini): back in the
     * front-end menus, as Esc goes back on a PC; in a mission it pauses and
     * in the pause menu continues, as the PC version's Esc. Pressed alone,
     * either does its own job everywhere. */
    if (mkb_action("pause") && mkb_action("menu_back"))
        skip = menu_frontend_open() ? "pause" : "menu_back";
    /* A movie playing with no menu over it (the game's XMV decoder at
     * 0x2FF75C, sub_000E8CF0; sub_000E8A00 clears it when it stops; the
     * title picture, one element, stays open behind the intro). On the PC a
     * movie is skipped with the left button or Enter: those give the
     * commands of Space (+jump 0x07, +menu_y 0x20) and of Enter (accept
     * 0x1F, 0x19), and no other key does anything while it plays. The
     * controller is untouched. */
    for (k = 0; k < 5 && !(menu_takes_input(k) && menu_choosable(k) > 1); k++)
        ;
    if (MEM32(0x2FF75C) && k == 5) {
        if (mkb_pointer_click() || mkb_action("menu_accept")) {
            MEMF(0x1FE6E4 + 0x07 * 4) = 1.0f;
            MEMF(0x1FE6E4 + 0x20 * 4) = 1.0f;
            MEMF(0x1FE6E4 + 0x1F * 4) = 1.0f;   /* Enter's own: accept */
            MEMF(0x1FE6E4 + 0x19 * 4) = 1.0f;
        }
        return;
    }
    /* A key the keyboard took stays its own until let go, the keyboard
     * gone or not: Enter held on as the question after done closes (the
     * game shows the keyboard again for a frame, then the codename's menu)
     * would come back as a new press there and choose the keyboard again. */
    if (name_keyboard_frame())
        s_typing = 1;
    else if (s_typing && !nf_keys_typing_held())
        s_typing = 0;
    for (i = 0; i < sizeof k_mkb_cmds / sizeof k_mkb_cmds[0]; i++)
        if ((!skip || strcmp(k_mkb_cmds[i].action, skip)) && mkb_action(k_mkb_cmds[i].action)
                && !(s_typing && action_typed(k_mkb_cmds[i].action)))
            for (k = 0; k < 2 && k_mkb_cmds[i].cmd[k] != 0xFF; k++)
                MEMF(0x1FE6E4 + k_mkb_cmds[i].cmd[k] * 4) = 1.0f;
    if (mkb_action("attack")) {
        for (k = 0; k < 5 && !MEM8(MENU_WINDOW(k) + 0x1D1); k++)
            ;
        if (k == 5)                       /* no window open */
            MEMF(0x1FE6E4 + 0x19 * 4) = 1.0f;
    }
    zoom = mkb_action("zoomout") - mkb_action("zoomin");
    if (zoom) {
        float z = MEMF(0x1FE6E4 + 0x06 * 4) + (float)zoom;
        MEMF(0x1FE6E4 + 0x06 * 4) = z > 1.0f ? 1.0f : z < -1.0f ? -1.0f : z;
    }
    /* The PC's second fire button (+attack2): the weapon's alternative fire
     * (0x0C: sub_000BA9EC switches to the weapon's partner type, the
     * pistol's silenced one) -- or, for a weapon with a scope (the title's
     * own manual aim zooms it) and a gadget (the camera lighter's second
     * function is its manual aim), manual aim: weapon_scoped. */
    if (mkb_action("attack2"))
        MEMF(0x1FE6E4 + (s_player_scoped ? 0x13 : 0x0C) * 4) = 1.0f;
    menu_overlay();
    menu_pointer();
    main_buttons_frame();
    settings_frame();
    pause_frame();
}

/* PC prompts: while the keyboard and mouse are what the player used last,
 * the menus' button legends name the keys mkb.ini binds, "(ENTER) Select",
 * and go back to the buttons once a controller is used. The game writes a
 * button into a text as '~' and a letter, which its text layout
 * (sub_00069C50: the text fifth on the stack, the characters to lay out
 * eighth, below 0 for all -- fewer while a text is typed in) draws from the
 * table at 0x17BDC0: A B X Y the face buttons, S Start, V the d-pad up and
 * down, H left and right, W all four, L R the triggers, E F the sticks,
 * C D T White, Black and a stick's click. Only legends change: "Press ~A
 * ...", several buttons two spaces apart, or a line led by a button and
 * more of them; one leading button alone ("~B Back") in the front end only,
 * since the controls page in the pause menu lists the controller's buttons
 * one a line. Not in a mission's own hints: a menu must be open. */
int mkb_in_use(void);                                /* xboxrecomp mkb_input.h */
const char *mkb_bound_key(const char *name, int n);
uint32_t xbox_ContiguousAlloc(uint32_t size, uint32_t alignment);
int nf_key_bound(const char *name, const char *key);                  /* main.c */
size_t nf_key_label(const char *k1, const char *k2, char *out, size_t cap);

/* The key doing the action here: its first key the other action does not
 * take (Esc is +pause and +menu_back: back in the front end, pause in a
 * mission, as sub_000DE720 settles it). */
static const char *prompt_key(const char *action, const char *other)
{
    const char *k;
    int n;

    for (n = 0; (k = mkb_bound_key(action, n)) != NULL; n++)
        if (!other || !nf_key_bound(other, k))
            return k;
    return NULL;
}

/* A button's key as "(ENTER)"; 0 keeps the button. */
static size_t prompt_text(char code, char *out, size_t cap)
{
    int front = menu_frontend_open();
    const char *k1 = NULL;

    switch (code) {
    case 'A': k1 = prompt_key("+menu_accept", NULL); break;
    case 'B': k1 = prompt_key("+menu_back", front || s_pause_edit ? NULL : "+pause"); break;
    case 'X': k1 = s_settings_mode == 2 ? "delete" : prompt_key("+menu_x", NULL); break;
    case 'Y': k1 = prompt_key("+menu_y", NULL); break;
    case 'S': k1 = prompt_key("+pause", front ? "+menu_back" : NULL); break;
    /* The D-pad's pictures (V, H, W) stay, as the arrow keys' shape and as
     * in the driving image's legend. */
    default: return 0;
    }
    return nf_key_label(k1, NULL, out, cap);
}

static int prompt_legend(const char *t, int codes)
{
    if (!strncmp(t, "Press ~", 7) || strstr(t, "  ~"))
        return 1;
    if (t[0] == '~' && t[1] && t[2] == ' ')
        return codes > 1 || menu_frontend_open() || (s_pause_edit && t[1] != 'H');   /* not the keys' first line */
    return 0;
}

extern void sub_00069C50_gen(void);

void sub_00069C50(void)
{
    enum { MAX = 512 };
    static uint32_t buf;              /* the rewritten text, guest memory */
    static int failed;
    uint32_t sp = g_esp, text = MEM32(sp + 0x14);
    int32_t count = (int32_t)MEM32(sp + 0x20), newcount = -1;
    char in[MAX], out[MAX + 64], key[40];
    int len = 0, codes = 0, i;
    size_t n = 0, k;

    if (!nf_enhanced() || !text || !mkb_in_use() || !menus_open()) {
        sub_00069C50_gen();
        return;
    }
    for (; len < MAX - 1 && MEM8(text + len); len++) {
        in[len] = (char)MEM8(text + len);
        if (in[len] == '~')
            codes++;
    }
    in[len] = 0;
    if (!codes || MEM8(text + len) || !prompt_legend(in, codes)) {
        sub_00069C50_gen();
        return;
    }
    if (!buf && !failed && !(buf = xbox_ContiguousAlloc(sizeof out, 16)))
        failed = 1;
    if (!buf) {
        sub_00069C50_gen();
        return;
    }
    for (i = 0; i < len && n + 40 < sizeof out; i++) {
        if (count >= 0 && i == count)
            newcount = (int)n;
        if (in[i] == '~' && i + 1 < len &&
                (k = prompt_text(in[i + 1], key, sizeof key)) != 0) {
            memcpy(out + n, key, k);
            n += k;
            i++;
            continue;
        }
        out[n++] = in[i];
    }
    if (count >= 0 && newcount < 0)
        newcount = (int)n;
    for (k = 0; k < n; k++)
        MEM8(buf + (uint32_t)k) = (uint8_t)out[k];
    MEM8(buf + (uint32_t)n) = 0;
    MEM32(sp + 0x14) = buf;
    if (count >= 0)
        MEM32(sp + 0x20) = (uint32_t)newcount;
    sub_00069C50_gen();
    MEM32(sp + 0x14) = text;
    MEM32(sp + 0x20) = (uint32_t)count;
}

void sub_0006CF50(void)
{
    int forward, left;
    float f, l;

    sub_0006CF50_gen();
    if (!nf_enhanced())
        return;

    forward = mkb_action("forward") * !(s_typing && action_typed("forward"))
            - mkb_action("back") * !(s_typing && action_typed("back"));
    left = mkb_action("moveleft") * !(s_typing && action_typed("moveleft"))
            - mkb_action("moveright") * !(s_typing && action_typed("moveright"));
    f = (float)forward;
    l = (float)left;
    /* sub_000A9CF0 limits each axis alone: forward speed 0.1 f^2 + 0.005
     * capped at 0.1, back 0.075 f^2 + 0.005, sideways 0.075 s. A stick cannot
     * hold 1 on both, two keys can, 25% over the straight speed (37% backward).
     * These values give 45 degrees at the straight speed. */
    if (forward && left) {
        f = forward > 0 ? 0.8106f : -0.8292f;
        l = (forward > 0 ? 0.9428f : 0.7543f) * left;
    }
    if (left)
        mkb_command(1, l);
    if (forward)
        mkb_command(2, f);
    space_look();
    missile_look();
}

/* The DAC's gamma ramp: D3D's SetGammaRamp (sub_001038F0: flags, then the
 * ramp, 256 red, 256 green, 256 blue) keeps a new ramp and, without the
 * immediate flag, has the flip at the next vblank (sub_0010B110) write it
 * into the palette registers (sub_0010AC42, PRMDIO 0x3C8/0x3C9), which the
 * console's DAC puts every shown pixel through. Flips are the toolkit's
 * here, so the ramp goes to the window as the title sets it, for the next
 * frame shown. Nightfire sets one for each
 * level (sub_000DCE50, from sub_000E4110's curve) when the console's AV
 * region is NTSC-M ([0x2C5762], sub_000E6E80): darker, harder levels than a
 * PAL console shows. The window shows the frame through the ramp too.
 * Both modes: the console's own picture. */
extern void sub_001038F0_gen(void);
void xbox_FramebufferWindowSetGamma(const uint8_t ramp[768]);   /* xboxrecomp video_player.h */

void sub_001038F0(void)
{
    uint32_t ramp = MEM32(g_esp + 8);
    uint8_t r[768];
    int i;

    /* both modes: the console's DAC does this in either */
    sub_001038F0_gen();
    if (!ramp)
        return;
    for (i = 0; i < 768; i++)
        r[i] = MEM8(ramp + (uint32_t)i);
    xbox_FramebufferWindowSetGamma(r);
}

/* Return an override for the given Xbox VA, or NULL to fall through to the
 * generated dispatch table. Called on every indirect call: keep it short. */
recomp_func_t recomp_lookup_manual(uint32_t xbox_va)
{
    if (xbox_va == 0x00114B94) return dispatch_00114B94;
    if (xbox_va == 0x00114B9F) return dispatch_00114B9F;
    if (xbox_va == 0x0011A230) return dispatch_0011A230;
    if (xbox_va == 0x0011A23B) return dispatch_0011A23B;
    if (xbox_va == 0x00101180) return sub_00101180;
    if (xbox_va == 0x001019F0) return sub_001019F0;
    if (xbox_va == 0x001067C9) return sub_001067C9;
    return (recomp_func_t)0;
}
