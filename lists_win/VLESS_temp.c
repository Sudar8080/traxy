#include "../home.h"
#include <curses.h>
#include "../choice.h"


void vless_list(App *app)
{
    static const char *vless_configs[] = {
	"TCP+REALITY", "XHTTP", "GRPC", "ShadowSocks", "Hysteria 2"
    };

    werase(app->win);
    box(app->win, 0, 0);

    choice_highlight(
	app->win,
	ARRAY_SIZE(vless_configs),
	vless_configs,
	app->highlight
    );

    wrefresh(app->win);
}
void vless_handle_input(App *app, int key)
{
    (void)app;
    (void)key;
}
