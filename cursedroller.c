#include <ncurses.h>
#include <menu.h>
#include <stdlib.h>
#include <time.h>
#include "dice.h"

#define ARRAY_SIZE(a) (sizeof(a) / sizeof(a[0]))
#define CTRLD	4

char *choices[] = {
										"d2",
										"d3",
										"d4",
										"d6",
										"d8",
										"d10",
										"d12",
										"d20",
										"d100",
										"custom",
									};

WINDOW *right_win;
WINDOW *right_sub;

void action(int n);



int main() {
	srand(time(NULL));
	//menu  initialization stuff
	ITEM **my_items;
	int c;
	MENU *my_menu;
	int n_choices, i;
	ITEM *cur_item;

	//curses initialization stuff
	initscr();
	cbreak();
	noecho();
	keypad(stdscr, TRUE);
	refresh();

	n_choices = ARRAY_SIZE(choices);
	my_items = (ITEM **)calloc(n_choices + 1, sizeof(ITEM *));

	for (i = 0; i < n_choices; ++i) {
		my_items[i] = new_item(choices[i], choices[i]);
		set_item_userptr(my_items[i], action);
		}
	my_items[n_choices] = (ITEM *)NULL;

	my_menu = new_menu((ITEM **)my_items);
	menu_opts_off(my_menu, O_SHOWDESC);

	int max_y, max_x;
	getmaxyx(stdscr, max_y, max_x);

	int split_width = max_x / 3;
	WINDOW *left_win = newwin(max_y, split_width, 0, 0);
	right_win = newwin(max_y, max_x -split_width, 0, split_width);
	right_sub = derwin(right_win, max_y - 2, (max_x - split_width - 2), 1, 1);
	
	keypad(left_win, TRUE);

	set_menu_win(my_menu, left_win);
  set_menu_sub(my_menu, derwin(left_win, max_y - 2, split_width - 2, 1, 1));

	refresh();
	box(left_win, 0, 0);

	box(right_win, 0, 0);
	mvwprintw(right_sub, 0, 1, "Result:");

	post_menu(my_menu);

	wrefresh(left_win);
	wrefresh(right_win);

	while ((c = wgetch(left_win)) != KEY_F(1)) {
		switch(c) {
			case KEY_DOWN:
				menu_driver(my_menu, REQ_DOWN_ITEM);
				break;
			case KEY_UP:
				menu_driver(my_menu, REQ_UP_ITEM);
				break;
			case 10: {
				ITEM *cur;
				void (*p)(int);

				cur = current_item(my_menu);
				p = item_userptr(cur);
				if (p != NULL) {
					p(item_index(cur));
				}
				pos_menu_cursor(my_menu);
				break;
			}
		}
		wrefresh(left_win);
	}

	delwin(left_win);
	delwin(right_win);
	endwin();

	return 0;
}

void action(int n) {
	int res = 0;
	werase(right_sub);
	mvwprintw(right_sub, 0, 1, "Result:");
	switch(n) {
		case 0:
			res = d2();
			break;
		case 1:
			res = d3();
			break;
		case 2:
			res = d4();
			break;
		case 3:
			res = d6();
			break;
		case 4:
			res = d8();
			break;
		case 5:
			res = d10();
			break;
		case 6:
			res = d12();
			break;
		case 7:
			res = d20();
			break;
		case 8:
			res = d100();
			break;
		case 9:
			res = 0; //custom not implemented yet
			break;
		}
	if (res == 0) {
		mvwprintw(right_sub, 1, 1, "Not implemented yet");
	}
	else {
		mvwprintw(right_sub, 1, 1, "%d", res);
	}
	wrefresh(right_sub);
}
