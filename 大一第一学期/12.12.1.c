//#include <stdio.h>
//#include <stdlib.h>
//#include <time.h>
//
//#define SIZE 15
//#define EMPTY '.'
//#define HUMAN 'X'
//#define COMPUTER 'O'
//
//static char board[SIZE][SIZE];
//
//void init_board(void)
//{
//	int r, c;
//	for (r = 0; r < SIZE; ++r)
//		for (c = 0; c < SIZE; ++c)
//			board[r][c] = EMPTY;
//}
//
//void print_board(void)
//{
//	int r, c;
//	printf("\n     ");
//	for (c = 1; c <= SIZE; ++c)
//		printf("%2d ", c);
//	printf("\n");
//	for (r = 0; r < SIZE; ++r) {
//		printf("%3d  ", r + 1);
//		for (c = 0; c < SIZE; ++c)
//			printf(" %c  ", board[r][c]);
//		printf("\n");
//	}
//}
//
//int in_board(int r, int c)
//{
//	return r >= 0 && r < SIZE && c >= 0 && c < SIZE;
//}
//
//int has_five(int r, int c, char piece)
//{
//	static const int directions[4][2] = {{0, 1}, {1, 0}, {1, 1}, {1, -1}};
//	int d, count, nr, nc;
//	for (d = 0; d < 4; ++d) {
//		count = 1;
//		nr = r + directions[d][0];
//		nc = c + directions[d][1];
//		while (in_board(nr, nc) && board[nr][nc] == piece) {
//			++count;
//			nr += directions[d][0];
//			nc += directions[d][1];
//		}
//		nr = r - directions[d][0];
//		nc = c - directions[d][1];
//		while (in_board(nr, nc) && board[nr][nc] == piece) {
//			++count;
//			nr -= directions[d][0];
//			nc -= directions[d][1];
//		}
//		if (count >= 5)
//			return 1;
//	}
//	return 0;
//}
//
//int board_full(void)
//{
//	int r, c;
//	for (r = 0; r < SIZE; ++r)
//		for (c = 0; c < SIZE; ++c)
//			if (board[r][c] == EMPTY)
//				return 0;
//	return 1;
//}
//
//int put_piece(int r, int c, char piece)
//{
//	if (!in_board(r, c) || board[r][c] != EMPTY)
//		return 0;
//	board[r][c] = piece;
//	return 1;
//}
//
//int count_line(int r, int c, int dr, int dc, char piece)
//{
//	int count = 0;
//	while (in_board(r, c) && board[r][c] == piece) {
//		++count;
//		r += dr;
//		c += dc;
//	}
//	return count;
//}
//
//int local_score(int r, int c, char piece)
//{
//	static const int directions[4][2] = {{0, 1}, {1, 0}, {1, 1}, {1, -1}};
//	int d, total = 0, a, b;
//	for (d = 0; d < 4; ++d) {
//		a = count_line(r + directions[d][0], c + directions[d][1],
//					   directions[d][0], directions[d][1], piece);
//		b = count_line(r - directions[d][0], c - directions[d][1],
//					   -directions[d][0], -directions[d][1], piece);
//		total += a + b;
//		if (a + b >= 4) total += 100000;
//		else if (a + b == 3) total += 1000;
//		else if (a + b == 2) total += 100;
//		else if (a + b == 1) total += 10;
//	}
//	return total;
//}
//
//int computer_move(int difficulty)
//{
//    int r, c, best_r = SIZE / 2, best_c = SIZE / 2;
//    int score, best_score = -1, center = SIZE / 2;
//    if (difficulty == 1) {
//        do {
//            best_r = rand() % SIZE;
//            best_c = rand() % SIZE;
//        } while (board[best_r][best_c] != EMPTY);
//    } else {
//        for (r = 0; r < SIZE; ++r) {
//            for (c = 0; c < SIZE; ++c) {
//                if (board[r][c] != EMPTY)
//					continue;
//				board[r][c] = COMPUTER;
//				score = local_score(r, c, COMPUTER);
//				if (has_five(r, c, COMPUTER)) score += 10000000;
//				board[r][c] = EMPTY;
//				board[r][c] = HUMAN;
//				score += local_score(r, c, HUMAN) * (difficulty == 3 ? 2 : 1);
//				if (has_five(r, c, HUMAN)) score += 5000000;
//				board[r][c] = EMPTY;
//				score -= abs(r - center) + abs(c - center);
//				if (score > best_score || (score == best_score && rand() % 2 == 0)) {
//					best_score = score;
//					best_r = r;
//					best_c = c;
//				}
//            }
//        }
//    }
//    board[best_r][best_c] = COMPUTER;
//    printf("Computer moves: row %d, column %d\n", best_r + 1, best_c + 1);
//    return best_r * SIZE + best_c;
//}
//
//int read_number(const char *prompt, int min, int max)
//{
//	int value;
//	while (1) {
//		printf("%s", prompt);
//		if (scanf("%d", &value) == 1 && value >= min && value <= max)
//			return value;
//		printf("Invalid input. Please enter a number from %d to %d.\n", min, max);
//		while (getchar() != '\n' && !feof(stdin)) { }
//	}
//}
//
//void play_game(int mode, int difficulty)
//{
//	int turn = 0, r, c, move;
//	char piece;
//	init_board();
//	while (1) {
//		print_board();
//		if (mode == 2 && turn % 2 == 1) {
//			move = computer_move(difficulty);
//			r = move / SIZE;
//			c = move % SIZE;
//			piece = COMPUTER;
//		} else {
//			piece = (mode == 1 && turn % 2 == 1) ? COMPUTER : HUMAN;
//			printf("Player %c, enter row and column (1-%d): ", piece, SIZE);
//			if (scanf("%d%d", &r, &c) != 2) {
//				printf("Invalid input. Please try again.\n");
//				while (getchar() != '\n' && !feof(stdin)) { }
//				continue;
//			}
//			--r;
//			--c;
//			if (!put_piece(r, c, piece)) {
//				printf("That position is unavailable. Please try again.\n");
//				continue;
//			}
//		}
//		if (r >= 0 && has_five(r, c, piece)) {
//			print_board();
//			printf("Player %c wins!\n", piece);
//			return;
//		}
//		if (board_full()) {
//			print_board();
//			printf("Draw!\n");
//			return;
//		}
//		++turn;
//	}
//}
//
//int main(void)
//{
//	int mode, difficulty, again;
//	srand((unsigned int)time(NULL));
//	printf("================ Gomoku ================\n");
//	do {
//		mode = read_number("1. Human vs Human\n2. Human vs Computer\nChoose mode: ", 1, 2);
//		difficulty = 2;
//		if (mode == 2)
//			difficulty = read_number("1. Easy\n2. Medium\n3. Hard\nChoose difficulty: ", 1, 3);
//		play_game(mode, difficulty);
//		again = read_number("Play again? (1=Yes, 0=No): ", 0, 1);
//	} while (again == 1);
//	printf("Thanks for playing!\n");
//	return 0;
//}
