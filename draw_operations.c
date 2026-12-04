#include "headers.h"

void draw(int y, int x, chtype ch){ // draws 2 characters (ch) to the screen
	mvaddch(y + line_offset, x * 2 + col_offset, ch);
	mvaddch(y + line_offset, 2 * x + 1 + col_offset, ch);
}


void draw_piece(int tetrimino[][4], int y, int x, int current_piece){ // draws a piece to the screen

	for(int i = 0; i < 4; i++){
		for(int j = 0; j < 4; j++)
			if(tetrimino[i][j] == 1)
				draw(y + i, x + j, ' ' | A_REVERSE | COLOR_PAIR(current_piece));
	}
}

void draw_shadow(int y, int x, const char *ch, int current_piece){ // draws the shadow of a piece to the screen
	attron(COLOR_PAIR(current_piece));
	mvaddstr(y + line_offset, x * 2 + col_offset, ch);
	attroff(COLOR_PAIR(current_piece));
}

void cast_shadow(int board[][col_limit], int x, int y, int tetrimino[][4], int current_piece){ // decides where a shadow must be drawn,
	y = landing_row(board, y, x, tetrimino);												   // then draws it
	
	for(int i = 0; i < 4; i++){
		for(int j = 0; j < 4; j++)
			if(tetrimino[i][j] == 1)
				draw_shadow(y + i, x + j, "░░", current_piece);
	}
}

void draw_stats(const int total_lines, const int score, int level, const int highscore){
	level ++; // si=o you don't get level 0 displayed

	mvprintw(3, 40, "Lines: %d", total_lines); // outputs the amount of total cleared lines
	mvprintw(4, 40, "Score: %d", score); // outputs the score
	mvprintw(5, 40, "Level: %d", level); // outputs the level
	mvprintw(6, 40, "Highscore: %d", highscore); // outputs the higscore
}


void draws_random_shit(int board[][col_limit], int tetriminio[][4], const int x_piece, const int y_piece, const int current_piece, const int next_piece){
	make_board(board); // creates the board
	cast_shadow(board, x_piece, y_piece, tetriminio, current_piece + 1); // casts the shadow
	draw_piece(tetriminio, y_piece, x_piece, current_piece + 1); // draws the current piece
	draw_preview_of_next_piece(next_piece);
	
}

static void draw_external(int y, int x, chtype ch){
	mvaddch(y, x, ch);
	mvaddch(y, x + 1, ch);
}

void draw_preview_of_next_piece(const int next_piece){
	mvprintw(7, 40, "Next:");
	for(int i = 0; i < 4; i++){
		for(int j = 0; j < 4; j++)
			if(pieces[next_piece][i][j] == 1)
				draw_external(9 + i, 40 + j * 2, ' ' | A_REVERSE | COLOR_PAIR(next_piece + 1));
	}
}