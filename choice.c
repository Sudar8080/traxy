#include <curses.h>
#include "choice.h"

void choice_highlight(WINDOW *window, int num_choices, const char *choices[], int highlight)
{
    for(int i = 0; i < num_choices; i++)
    {
	if(i == highlight)
	    wattron(window, A_REVERSE);
	mvwprintw(window, i+1, 1, "%s", choices[i]);
	wattroff(window, A_REVERSE);
    }
}
