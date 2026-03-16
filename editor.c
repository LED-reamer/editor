#include "editor.h"
#include "hstd/array.h"
#include "hstd/logger.h"
#include "window.h"

#include <ncurses.h>
#include <stdlib.h>
#define CTRL(x) ((x) & 0x1f)

MAKE_ARRAY(windows_t, window_t);
static windows_t wins;

void init(){
	initscr();
	noecho();
	raw();
	keypad(stdscr, TRUE);
	mousemask(ALL_MOUSE_EVENTS | REPORT_MOUSE_POSITION, NULL);
	new_window();
}

void quit(){
	for(size_t i = 0; i < wins.count; i++){
		delwin(wins.items[i].win);
	}
	endwin();
}

void new_window(){
	array_push(&wins, (window_t){.win = newwin(0, 0, 10, 10)});
}
bool running = true;
void handle_input(){
	int c = getch();
	switch(c){
		case 'q': running = false; break;
		//case CTRL('b'): running = false; break;
		case 'B': running = false; break;
	}
}

void loop(){
	buffer_t buf = {0};
	error_t err = buffer_from_file(&buf, (path_t){"test.txt"});
	if(err != NULL) {logger.warn("Exit early!"); return; }
	
	while(running){
		logger.info("string is %s", buf.data);
		refresh();
		handle_input();
		
	}
	buffer_destroy(&buf);
}
