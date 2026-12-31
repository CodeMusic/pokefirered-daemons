#ifndef GUARD_CONSTANTS_NOTEBOOK_H
#define GUARD_CONSTANTS_NOTEBOOK_H

// T-822: what the RESEARCH NOTEBOOK's lists hand back in VAR_RESULT besides a section or a page (src/notebook.c,
// data/scripts/notebook.inc). They sit far above any page's index: at 0x7F and 0x7E they were pages 127 and 126, so
// HER DREAMS (the Marsh badge's) opened the TOWN MAP and the mansion's dream went BACK. notebook.c asserts the table
// stays under them.
#define NOTEBOOK_CLOSE     0x3FF   // B, or CLOSE / BACK chosen
#define NOTEBOOK_SHOW_MAP  0x3FE   // T-403: R on a page -- the script opens the TOWN MAP where it was found

#endif // GUARD_CONSTANTS_NOTEBOOK_H
