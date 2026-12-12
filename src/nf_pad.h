/* nf_pad -- the controller's own layout "Custom" (enhanced), kept in pad.ini.
 *
 * The game's eight layouts are its codenames' controller setups; Custom is a
 * ninth, number 8 in the codename (the profile keeps the layout in four bits,
 * and every reader of it passes over a value past 7). Custom takes its sticks
 * from one of the game's layouts and gives every button the actions pad.ini
 * names, so a codename shows and plays what was chosen there. This file knows
 * the file and the names; manual_main.c puts them into the game. */
#ifndef NF_PAD_H
#define NF_PAD_H

#define NF_PAD_CUSTOM 8     /* the layout's number in the codename */
#define NF_PAD_SLOTS  2     /* buttons per action */

/* The buttons, as sub_000E7F90 gives them: XINPUT's wButtons in the low
 * word (D-pad, Back, the stick clicks), A B X Y Black White LT RT from 16. */
enum {
    NF_PB_UP, NF_PB_DOWN, NF_PB_LEFT, NF_PB_RIGHT, NF_PB_BACK, NF_PB_L3, NF_PB_R3,
    NF_PB_A, NF_PB_B, NF_PB_X, NF_PB_Y, NF_PB_BLACK, NF_PB_WHITE, NF_PB_LT, NF_PB_RT,
    NF_PB_COUNT
};

/* The actions, in the order of the settings page. */
enum {
    NF_PA_FIRE, NF_PA_ALTFIRE, NF_PA_AIM, NF_PA_JUMP, NF_PA_CROUCH, NF_PA_USE, NF_PA_RELOAD,
    NF_PA_VISION, NF_PA_NEXTWPN, NF_PA_PREVWPN, NF_PA_NEXTGAD, NF_PA_PREVGAD,
    NF_PA_ZOOMIN, NF_PA_ZOOMOUT, NF_PA_COUNT
};

typedef struct { const char *key, *label, *short_label; } NfPadAction;
typedef struct { const char *key, *label; unsigned bit; } NfPadButton;

const NfPadAction *nf_pad_action(int a);
const NfPadButton *nf_pad_button(int b);
int nf_pad_button_of_bit(unsigned bit);     /* -1 if none */

/* The sticks: one of the game's layouts (0..7) whose sticks Custom keeps. */
#define NF_PAD_STICKS 4
int nf_pad_sticks(void);                    /* index 0..NF_PAD_STICKS-1 */
int nf_pad_sticks_layout(int i);            /* the game's layout number */
const char *nf_pad_sticks_label(int i);
void nf_pad_set_sticks(int i);

/* Custom in use for every player: set by a change in Settings > Controls,
 * cleared when another layout is chosen in the game's menus. */
int nf_pad_active(void);
void nf_pad_set_active(int on);

/* An action's buttons: slot 0..NF_PAD_SLOTS-1, -1 for none. */
int nf_pad_get(int action, int slot);
void nf_pad_set(int action, int slot, int button);   /* button -1 clears */
unsigned nf_pad_mask(int action);           /* its buttons' bits */

/* The driving missions (the driving image's own layout, drivecfg): each
 * action is one of the pad's buttons there, its default; Custom names the
 * buttons that press it instead (manual_driving.c, on the real pad only).
 * The sticks (steering, looking back on the right one) and Start stay. */
enum {
    NF_PD_ACCEL, NF_PD_BRAKE, NF_PD_FIRE, NF_PD_HANDBRAKE, NF_PD_GADGET, NF_PD_CAMERA,
    NF_PD_PREVWPN, NF_PD_NEXTWPN, NF_PD_COUNT
};
int nf_pad_drive_target(int a);             /* the button the game reads for it */

/* Either page: 0 on foot (NF_PA_*), 1 driving (NF_PD_*). */
int nf_pad_rows(int page);
const char *nf_pad_label(int page, int a);
int nf_pad_pget(int page, int a, int slot);
void nf_pad_pset(int page, int a, int slot, int button);   /* button -1 clears */

void nf_pad_defaults(void);                 /* as Classic Bond, driving as the game */
void nf_pad_load(void);                     /* pad.ini, else the defaults */
int nf_pad_save(void);

#endif
