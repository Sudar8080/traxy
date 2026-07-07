#ifndef WINDOW_H
#define WINDOW_H

#include <curses.h>
#define ARRAY_SIZE(x) (sizeof(x) / sizeof((x)[0]))
typedef enum {
    MENU_MAIN,
    MENU_TEMPLATES,
    MENU_VLESS,
    MENU_SETTINGS,
    MENU_EXIT
} MenuState;

typedef struct {
    WINDOW *win;
    MenuState state;
    int highlight;
} App;

int start_win(App *app);
#endif
