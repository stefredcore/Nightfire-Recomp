/* nf_keys -- mkb.ini's key bindings by what they do in the game, for the
 * launcher's controls dialog and the game's controls page alike.
 *
 * Two pages: on foot ([nightfire]) and the driving missions
 * ([nightfire_driving]). A row is an action with up to NF_KEY_SLOTS keys;
 * a row with key2 moves two controls with one set of keys (in the driving
 * missions Fire is the car's button A and the gun's +attack at once). The text
 * functions work on mkb.ini's contents; reading and writing the file is the
 * caller's. Merging keeps every line in its place and its comment in its
 * column, and an unchanged line as it is to the byte. */
#ifndef NF_KEYS_H
#define NF_KEYS_H

#include <stddef.h>

#define NF_KEY_PAGES 2
#define NF_KEY_SLOTS 4      /* mkb_input: bindings per control */
#define NF_KEY_NAME  24

typedef struct { const char *label, *key, *key2; } NfKeyRow;

int nf_keys_rows(int page);
const NfKeyRow *nf_keys_row(int page, int row);
const char *nf_keys_page_name(int page);         /* "On foot", "Driving" */

/* The bindings of one page out of mkb.ini's text, all of them for page -1. */
void nf_keys_parse(const char *txt, int page);
const char *nf_keys_get(int page, int row, int slot);   /* "" when empty */
int nf_keys_count(int page, int row);
/* A key for the row at slot (never past its first empty one): a key the row
 * has elsewhere moves here. Returns the slot it went to. "wheelup" on a
 * zoom row becomes "aim+wheelup", the wheel while aiming. */
int nf_keys_take(int page, int row, int slot, const char *tok);
void nf_keys_clear(int page, int row, int slot);
/* Another row of the page with this key, -1 for none. */
int nf_keys_also(int page, int row, const char *tok);

/* mkb.ini's text with the bindings in place (malloc'd). */
char *nf_keys_merge(const char *in);

/* A value of the [*] section (the mouse's settings), "" if missing, and the
 * text with one set (malloc'd): the line keeps its place and comment, a
 * missing one goes right under the heading. */
void nf_keys_all_get(const char *txt, const char *name, char *out, size_t cap);
char *nf_keys_all_put(const char *txt, const char *name, const char *val);

/* A whole file (malloc'd, NULL if it cannot be read), and one written
 * whole: to a .tmp beside it, then put in its place. */
char *nf_keys_file_read(const char *path);
int nf_keys_file_write(const char *path, const char *text);

/* A key's name for people ("Mouse L", the keyboard's own name for a letter)
 * and the token of a virtual key, NULL for one that cannot be bound. */
void nf_keys_label(const char *tok, char *out, size_t cap);
const char *nf_keys_vk_token(unsigned vk);
/* F9 and F11 belong to the game (mouse on and off, full screen). */
int nf_keys_reserved(const char *tok);

/* Typing, for a name keyboard on screen: the characters of the keys that
 * went down since the last call, in the keyboard's layout -- printable
 * ASCII, '\b' for Backspace, '\r' for Enter; Escape and Tab do not type --
 * while the game's window is in front. A call after a quarter second
 * without one starts afresh: keys already down do not type. Returns how many.
 * nf_keys_types: the key of that token is held and types. */
int nf_keys_type(char *out, int cap);
int nf_keys_types(const char *tok);
int nf_keys_typing_held(void);    /* any key that types is held */

#endif
