/* ------------------------------------------------------------------ */
/* pwd — print cwd                                                    */
/* ------------------------------------------------------------------ */

//builtin_pwd(sh)
  //getcwd, print, free. No options.
#include "builtin.h"

int builtin_pwd(void)
{
  char *cwd;

    cwd = getcwd(NULL,0);
    if (cwd == NULL)
        return (perror("malloc"),1); // error handling
    printf("%s\n", cwd);
    free(cwd);
    return (0);
}