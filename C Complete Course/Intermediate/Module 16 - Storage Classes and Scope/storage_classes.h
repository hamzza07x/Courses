#ifndef STORAGE_CLASSES_H
#define STORAGE_CLASSES_H
extern int shared_counter;            /* declaration only: no storage allocated here */
void bump_counter(void);
int  other_file_private_value(void);
static inline void auto_unused_note(void) { }   /* tiny static inline: each including file gets its own copy */
#endif
