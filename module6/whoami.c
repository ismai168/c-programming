/* 
 * Modified whoami.c - Printing "You are: [username]"
 * Module 6 Assignment
 */

#来看
#include <config.h>
#include <stdio.h>
#include <sys/types.h>
#include <pwd.h>
#include <errno.h>

#include "system.h"
#include "die.h"
#include "error.h"
#include "quote.h"

/* The official program name */
char const *program_name = PROGRAM_NAME;

static void
usage (int status)
{
  if (status != EXIT_FAILURE)
    {
      printf (_("Usage: %s [OPTION]...\n"), program_name);
      fputs (_("\nPrint the user name associated with the current effective user ID.\n\
\n\
"), stdout);
      fputs (HELP_OPTION_DESCRIPTION, stdout);
      fputs (VERSION_OPTION_DESCRIPTION, stdout);
      emit_ancillary_info (PROGRAM_NAME);
    }
  exit (status);
}

int
main (int argc, char **argv)
{
  initialize_main (&argc, &argv);
  set_program_name (argv[0]);
  setlocale (LC_ALL, "");
  bindtextdomain (PACKAGE, LOCALEDIR);
  textdomain (PACKAGE);

  atexit (close_stdout);

  /* Parse command line arguments */
  parse_long_options (argc, argv, PROGRAM_NAME, PACKAGE, Version,
                      usage, AUTHORS, (char const *) NULL);

  if (argc > optind)
    {
      error (0, 0, _("extra operand %s"), quote (argv[optind]));
      usage (EXIT_FAILURE);
    }

  errno = 0;
  uid_t uid = geteuid ();
  struct passwd *pw = uid == NO_UID && errno ? NULL : getpwuid (uid);
  if (!pw)
    error (EXIT_FAILURE, errno, _("cannot find name for user ID %ju"), (uintmax_t) uid);

  /* MODIFIED LINE: Print prefix followed by username */
  printf ("You are: %s\n", pw->pw_name);

  return EXIT_SUCCESS;
}
