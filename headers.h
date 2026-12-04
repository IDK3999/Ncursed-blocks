#pragma once

#ifdef _WIN32
	#include <curses.h>
#else
	#include <ncurses.h>
#endif

#include <signal.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <locale.h>

///#define limit 10 // 10 by 10 grid
#define line_limit 21
#define col_limit 12
#define col_offset 4
#define line_offset 2

extern int sizes[7];
extern int pieces[7][4][4];

// draw_operations.c

void draw(int y, int x, chtype ch); // draws 2 characters (ch) to the screen

void draw_piece(int tetrimino[][4], int y, int x, int current_piece); // draws a piece to the screen

void draw_shadow(int y, int x, const char *ch, int current_piece); // draws the shadow of a piece to the screen

void cast_shadow(int board[][col_limit], int x, int y, int tetrimino[][4], int current_piece); // decides where a shadow must be drawn, then draws it

void draw_stats(const int total_lines, const int score, const int level, const int highscore);

void draws_random_shit(int board[][col_limit], int tetriminio[][4], const int x_piece, const int y_piece, const int current_piece, const int next_piece);

void draw_preview_of_next_piece(const int next_piece);

// board_operations.c

void make_board(int board[][col_limit]); // sets up each individual cell with required value

void write_to_board(int board[][col_limit], int tetrimino[][4], int x_piece, int y_piece, int current_piece); // locks the current piece to the board

void reset_played_pieces(int what_pieces[]); // self-explainatory

void remove_line(int board[][col_limit], int row); // lowers all lines above the filled line by one (1) line

int check_remove_line(int board[][col_limit]); // checks how many full lines were removed

void copy_tetrimino(int source[][4], int output[][4]); // copies the source tetrimino into the output tetrimino

void empty_tetrimino(int source[][4]); // sets all cells in a tetriminio to 0

void rotation(int tetrimino[][4], int tmp[][4], int n); // Code taken from https://pbinfo.ro

int pick_from_bag(int what_pieces[]);

void place_at_top(int copy_current_piece[][4], const int current_piece, int *x_piece, int *y_piece);

// checks.c

int it_fits(int board[][col_limit], int current_piece[][4], int y_piece, int x_piece); // checks if a piece fits

int all_played(int what_pieces[]); //checks if all 7 pieces have been played

int line_full(int line[]); // checks if the line is full

int player_lost(int board[][col_limit]); // checks if the player lost the game

int landing_row(int board[][col_limit], int y, int x, int tetrimino[][4]); // self-explainatory

int try_move(int board[][col_limit], int tetriminio[][4], int *y_piece, int *x_piece, int dy, int dx);

// init.c

void initialize_board(int board[][col_limit]);

void initialize_colours(void);

void initialize_pieces(void);