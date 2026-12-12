/* The PC settings the game shows itself (nf_settings.c). */
#ifndef NF_SETTINGS_H
#define NF_SETTINGS_H

int nf_settings_rows(void);
const char *nf_settings_label(int row);
const char *nf_settings_desc(int row);    /* the description line for a row */
const char *nf_settings_value(int row);   /* the value as shown, from nightfire.ini */
void nf_settings_step(int row, int dir);  /* -1 / +1, saved to nightfire.ini */
void nf_settings_apply(int row);          /* the saved value in use while running */

#endif
