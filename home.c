#include <curses.h>
#include "home.h"
#include <stdlib.h>
#include "templates_configurator.h"
#include "choice.h"
#include "lists_win/VLESS_temp.h"

int start_win(App *app) {
    app->state = MENU_MAIN;
    initscr();
    cbreak();
    noecho();
    curs_set(0);

    int height = 10;
    int width = 50;

    int rows, cols;
    getmaxyx(stdscr, rows, cols);
    int starty = (rows - height) / 2;
    int startx = (cols - width) / 2;

    app->win = newwin(height, width, starty, startx);

    //mvwprintw(win, 1, 1, "HELLO");
    keypad(app->win, true); 
    box(app->win, 0, 0);
    refresh();
    wrefresh(app->win);

    const char *main_choices[5] = {"Connect", "Edit config","Templates", "Settings", "Exit"};
    int choice;
    int highlight = 0;

while (1)
{
    switch (app->state)
    {
        case MENU_MAIN:
            choice_highlight(app->win, 5, main_choices, app->highlight);
            break;

        case MENU_TEMPLATES:
            temp_draw_win(app);
            break;

        case MENU_VLESS:
            vless_list(app);
            break;

        default:
            break;
    }

    int key = wgetch(app->win);

    switch (app->state)
    {
        case MENU_MAIN:

            switch (key)
            {
                case KEY_UP:
                    if (app->highlight > 0)
                        app->highlight--;
                    break;

                case KEY_DOWN:
                    if (app->highlight < 4)
                        app->highlight++;
                    break;

                case '\n':
                case KEY_ENTER:

                    switch (app->highlight)
                    {
                        case 0:
                            break;

                        case 1:
                            def_prog_mode();
                            endwin();

                            system("vim");

                            reset_prog_mode();
                            refresh();
                            touchwin(app->win);
                            wrefresh(app->win);
                            break;

                        case 2:
                            app->state = MENU_TEMPLATES;
                            app->highlight = 0;
                            break;

                        case 4:
                            delwin(app->win);
                            endwin();
                            return 0;
                    }
                    break;
            }
            break;

        case MENU_TEMPLATES:
            temp_handle_input(app, key);
            break;

        case MENU_VLESS:
            vless_handle_input(app, key);
            break;
    }
}


    getch();

    delwin(app->win);
    endwin();
    return 0;
}
