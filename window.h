#pragma once
#include <ncurses.h>
#include "buffer.h"

typedef struct{
	WINDOW* win;
	buffer_t buf;
	size_t line; //line index of buf to be displayed in the first row	
}window_t;
