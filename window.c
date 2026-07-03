#include <curses.h>
#include "window.h"
#include <stdlib.h>


int start_win(void) {
    initscr();
    cbreak();
    noecho();

    int height = 10;
    int width = 50;

    int rows, cols;
    getmaxyx(stdscr, rows, cols);
    int starty = (rows - height) / 2;
    int startx = (cols - width) / 2;

    WINDOW *win = newwin(height, width, starty, startx);

    //mvwprintw(win, 1, 1, "HELLO");
    keypad(win, true); 
    box(win, 0, 0);
    refresh();
    wrefresh(win);

    const char *choices[3] = {"Connect", "Edit config", "Exit"};
    int choice;
    int highlight = 0;

    while(1)
    {
	for(int i = 0; i < 3; i++)
	{
	    if(i == highlight)
		wattron(win, A_REVERSE);
	    mvwprintw(win, i+1, 1,"%s", choices[i]);
	    wattroff(win, A_REVERSE);
	}
	choice = wgetch(win);

    switch (choice)
    {
        case KEY_UP:
            if (highlight > 0)
                highlight--;
            break;

        case KEY_DOWN:
            if (highlight < 2)
                highlight++;
            break;

        case '\n':
        case KEY_ENTER:
            switch (highlight)
            {
                case 0:
                    // Connect
                    break;

                case 1:
                    def_prog_mode();
                    endwin();

                    system("vim");

                    reset_prog_mode();
                    refresh();
                    touchwin(win);
                    wrefresh(win);
                    break;

                case 2:
                    delwin(win);
                    endwin();
                    return 0;
            }
            break;

        default:
            break;
    }
    }


    getch();

    delwin(win);
    endwin();
    return 0;
}
