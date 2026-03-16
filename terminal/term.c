#include "term.h"
#include "hstd/array.h"
#include "hstd/allocator.h"

#include <ncurses.h>

typedef struct{
	WINDOW* win;
}window_t;
MAKE_ARRAY(windows_t, window_t);

typedef struct{
	windows_t wins;
}context_t;
static context_t ctx = {0};

void term_init(){
	initscr();
}

void term_quit(){
	array_free(&ctx.wins);
	end
}
