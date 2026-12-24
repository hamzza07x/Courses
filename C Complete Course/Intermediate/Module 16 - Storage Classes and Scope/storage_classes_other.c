/* Second translation unit for Module 16. */
#include "storage_classes.h"

static int file_private = 777;               /* internal linkage: a DIFFERENT object from the one in the other file */

void bump_counter(void) { shared_counter++; }          /* uses the external variable defined in the other file */
int  other_file_private_value(void) { return file_private; }
