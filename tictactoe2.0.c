#include <stdbool.h>
#include <stdio.h>

struct Player {
	bool p1[3][3];
	bool p2[3][3];
	int currentplayer;
	int winningplayer;
};

int
map(int turn, int currentplayer, bool p1[3][3], bool p2[3][3]);
int
win(bool p1[3][3], bool p2[3][3]);
void
drawgrid(bool p1[3][3], bool p2[3][3]);

int
main(void)
{
	int turn;
	bool gameover = false;

	struct Player player = {0};
	player.currentplayer = 1;

	while (!gameover) {
		drawgrid(player.p1, player.p2);
		puts("");
		printf("Player %d's turn: ", player.currentplayer);

		while (1) {
			if (scanf("%d", &turn) != 1) {
				printf("Please enter a number from 1 to 9!\n");
				scanf("%*s");
				continue;
			}

			if (turn < 1 || turn > 9) {
				printf("Please enter a number from 1 to 9!\n");
				continue;
			}

			if (map(turn, player.currentplayer, player.p1,
			        player.p2) == 0) {
				break;
			}

			printf("Spot already selected. Please try again!\n");
		}

		player.winningplayer = win(player.p1, player.p2);
		if (player.winningplayer != 0) {
			gameover = true;
		} else {
			player.currentplayer =
			        player.currentplayer == 1 ? 2 : 1;
		}
	}

	printf("Player %d won!", player.winningplayer);
	return 0;
}

int
map(int turn, int currentplayer, bool p1[3][3], bool p2[3][3])
{
	bool (*player)[3] = currentplayer == 1 ? p1 : p2;

	switch (turn) {
	case 1:
		if (p1[0][0] == true) {
			return 1;
		} else if (p2[0][0] == true) {
			return 2;
		} else {
			player[0][0] = true;
			break;
		}
	case 2:
		if (p1[0][1] == true) {
			return 1;
		} else if (p2[0][1] == true) {
			return 2;
		} else {
			player[0][1] = true;
			break;
		}
	case 3:
		if (p1[0][2] == true) {
			return 1;
		} else if (p2[0][2] == true) {
			return 2;
		} else {
			player[0][2] = true;
			break;
		}
	case 4:
		if (p1[1][0] == true) {
			return 1;
		} else if (p2[1][0] == true) {
			return 2;
		} else {
			player[1][0] = true;
			break;
		}
	case 5:
		if (p1[1][1] == true) {
			return 1;
		} else if (p2[1][1] == true) {
			return 2;
		} else {
			player[1][1] = true;
			break;
		}
	case 6:
		if (p1[1][2] == true) {
			return 1;
		} else if (p2[1][2] == true) {
			return 2;
		} else {
			player[1][2] = true;
			break;
		}
	case 7:
		if (p1[2][0] == true) {
			return 1;
		} else if (p2[2][0] == true) {
			return 2;
		} else {
			player[2][0] = true;
			break;
		}
	case 8:
		if (p1[2][1] == true) {
			return 1;
		} else if (p2[2][1] == true) {
			return 2;
		} else {
			player[2][1] = true;
			break;
		}
	case 9:
		if (p1[2][2] == true) {
			return 1;
		} else if (p2[2][2] == true) {
			return 2;
		} else {
			player[2][2] = true;
			break;
		}
	default:
		return 0;
	}

	return 0;
}

int
win(bool p1[3][3], bool p2[3][3])
{
	if ((p1[0][0] && p1[0][1] && p1[0][2]) ||
	    (p1[1][0] && p1[1][1] && p1[1][2]) ||
	    (p1[2][0] && p1[2][1] && p1[2][2]) ||
	    (p1[0][0] && p1[1][0] && p1[2][0]) ||
	    (p1[0][1] && p1[1][1] && p1[2][1]) ||
	    (p1[0][2] && p1[1][2] && p1[2][2]) ||
	    (p1[0][0] && p1[1][1] && p1[2][2]) ||
	    (p1[0][2] && p1[1][1] && p1[2][0])) {
		return 1;
	}

	if ((p2[0][0] && p2[0][1] && p2[0][2]) ||
	    (p2[1][0] && p2[1][1] && p2[1][2]) ||
	    (p2[2][0] && p2[2][1] && p2[2][2]) ||
	    (p2[0][0] && p2[1][0] && p2[2][0]) ||
	    (p2[0][1] && p2[1][1] && p2[2][1]) ||
	    (p2[0][2] && p2[1][2] && p2[2][2]) ||
	    (p2[0][0] && p2[1][1] && p2[2][2]) ||
	    (p2[0][2] && p2[1][1] && p2[2][0])) {
		return 2;
	}

	return 0;
}

void
drawgrid(bool p1[3][3], bool p2[3][3])
{
	char grid[3][3];

	for (int g = 0; g < 3; g++) {

		for (int i = 0; i < 3; i++) {
			if (p1[i][g] == true) {
				grid[i][g] = 'X';
			} else if (p2[i][g] == true) {
				grid[i][g] = 'O';
			} else {
				grid[i][g] = ' ';
			}
		}
	}

	for (int g = 0; g < 3; g++) {

		puts("");

		for (int i = 0; i < 3; i++) {

			printf("%c", grid[i][g]);
		}
	}
}