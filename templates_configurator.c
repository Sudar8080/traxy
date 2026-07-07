#include <curses.h>
#include "choice.h"
#include "home.h"
#include "lists_win/VLESS_temp.h"

#define ARRAY_SIZE(x) (sizeof(x) / sizeof((x)[0]))

void temp_draw_win(App *app)
{
    static const char *items[] = {
        "VLESS",
        "VMESS",
        "WireGuard"
    };

    werase(app->win);
    box(app->win, 0, 0);

    choice_highlight(
        app->win,
        ARRAY_SIZE(items),
        items,
        app->highlight
    );

    wrefresh(app->win);
}

void temp_handle_input(App *app, int key)
{
    switch (key)
    {
        case KEY_UP:
            if (app->highlight > 0)
                app->highlight--;
            break;

        case KEY_DOWN:
            if (app->highlight < 2)
                app->highlight++;
            break;

        case '\n':
        case KEY_ENTER:
            switch (app->highlight)
            {
                case 0:
                    app->state = MENU_VLESS;
                    app->highlight = 0;
                    break;

                case 1:
                    /* VMESS */
                    break;

                case 2:
                    /* WireGuard */
                    break;
            }
            break;
    }
}
