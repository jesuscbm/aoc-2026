#include <array>
#include <cstddef>
#include <cstring>
#include <fstream>
#include <iostream>
#include <queue>
#include <utility>

std::array<std::array<char, 200>, 200> map;
std::array<std::array<bool, 200>, 200> visited;

enum Pipes {
	NONE = '.',
	OBSTACLE = '#',
	VERT = '|',
	HOR = '-',
	UPRIGHT = 'F',
	UPLEFT = '7',
	DOWNRIGHT = 'L',
	DOWNLEFT = 'J'
};

enum Direction { UP = 0, DOWN = 1, LEFT = 2, RIGHT = 3 };

inline bool aims(char c, enum Direction d)
{
	if (d == RIGHT) return (c == HOR || c == UPRIGHT || c == DOWNRIGHT);
	if (d == LEFT) return (c == HOR || c == UPLEFT || c == DOWNLEFT);
	if (d == DOWN) return (c == VERT || c == UPRIGHT || c == UPLEFT);
	if (d == UP) return (c == VERT || c == DOWNLEFT || c == DOWNRIGHT);
	return false;
}

inline bool blocks(char c, enum Direction d)
{
	if (c == -1 || c == OBSTACLE) return true;
	if (c == NONE) return false;
	if (d == RIGHT) return !(c == HOR || c == UPRIGHT || c == DOWNRIGHT);
	if (d == LEFT) return !(c == HOR || c == UPLEFT || c == DOWNLEFT);
	if (d == DOWN) return !(c == VERT || c == UPRIGHT || c == UPLEFT);
	if (d == UP) return !(c == VERT || c == DOWNLEFT || c == DOWNRIGHT);
	return true;
}

constexpr auto price = []() {
	std::array<int, 256> price{};
	price[NONE] = 0;
	price[OBSTACLE] = 0;
	price[VERT] = 2;
	price[HOR] = 3;
	price[UPRIGHT] = 5;
	price[UPLEFT] = 7;
	price[DOWNRIGHT] = 11;
	price[DOWNLEFT] = 13;
	return price;
}();

int main(int argc, char **argv)
{
	if (argc <= 1) {
		std::cerr << "Need input file" << std::endl;
		return 1;
	}
	std::ifstream f(argv[1]);
	std::string s;

	size_t len = 0;
	while (std::getline(f, s)) {
		strcpy(map[len++].data(), s.data());
	}

	unsigned long cost = 0;
	std::queue<std::pair<size_t, size_t>> next;
	next.push({ 0, 0 });
	while (!next.empty()) {
		auto [row, col] = next.front();
		next.pop();

		// Maybe we were popped more than we should
		if (visited[row][col]) continue;

		char c = map[row][col];
		char neighbors[4];

		if (col > 0) {
			neighbors[LEFT] = map[row][col - 1];
		} else {
			neighbors[LEFT] = -1;
		}

		if (col < len - 1) {
			neighbors[RIGHT] = map[row][col + 1];
		} else {
			neighbors[RIGHT] = -1;
		}

		if (row > 0) {
			neighbors[UP] = map[row - 1][col];
		} else {
			neighbors[UP] = -1;
		}

		if (row < len - 1) {
			neighbors[DOWN] = map[row + 1][col];
		} else {
			neighbors[DOWN] = -1;
		}

		if (c != NONE) {
			cost += price[c] * (1 + row + 1000 * col);
			visited[row][col] = true;
			if (col > 0 && !visited[row][col - 1]) next.push({ row, col - 1 });
			if (col < len - 1 && !visited[row][col + 1]) next.push({ row, col + 1 });
			if (row > 0 && !visited[row - 1][col]) next.push({ row - 1, col });
			if (row < len - 1 && !visited[row + 1][col]) next.push({ row + 1, col });
			continue;
		}

		bool updated = false;

		if (blocks(neighbors[LEFT], RIGHT) && blocks(neighbors[UP], DOWN)) {
			map[row][col] = UPRIGHT;
			updated = true;
		} else if (blocks(neighbors[RIGHT], LEFT) && blocks(neighbors[UP], DOWN)) {
			map[row][col] = UPLEFT;
			updated = true;
		} else if (blocks(neighbors[LEFT], RIGHT) && blocks(neighbors[DOWN], UP)) {
			map[row][col] = DOWNRIGHT;
			updated = true;
		} else if (blocks(neighbors[RIGHT], LEFT) && blocks(neighbors[DOWN], UP)) {
			map[row][col] = DOWNLEFT;
			updated = true;
		} else if (blocks(neighbors[LEFT], RIGHT) && blocks(neighbors[RIGHT], LEFT)) {
			map[row][col] = VERT;
			updated = true;
		} else if (blocks(neighbors[UP], DOWN) && blocks(neighbors[DOWN], UP)) {
			map[row][col] = HOR;
			updated = true;
		} else if (aims(neighbors[LEFT], RIGHT) && aims(neighbors[RIGHT], LEFT)) {
			map[row][col] = HOR;
			updated = true;
		} else if (aims(neighbors[UP], DOWN) && aims(neighbors[DOWN], UP)) {
			map[row][col] = VERT;
			updated = true;
		} else if (aims(neighbors[DOWN], UP) && aims(neighbors[RIGHT], LEFT)) {
			map[row][col] = UPRIGHT;
			updated = true;
		} else if (aims(neighbors[DOWN], UP) && aims(neighbors[LEFT], RIGHT)) {
			map[row][col] = UPLEFT;
			updated = true;
		} else if (aims(neighbors[UP], DOWN) && aims(neighbors[RIGHT], LEFT)) {
			map[row][col] = DOWNRIGHT;
			updated = true;
		} else if (aims(neighbors[UP], DOWN) && aims(neighbors[LEFT], RIGHT)) {
			map[row][col] = DOWNLEFT;
			updated = true;
		}

		cost += price[map[row][col]] * (1 + row + 1000 * col);
		visited[row][col] = true;
		if (col > 0 && (!visited[row][col - 1] || (updated && map[row][col - 1] == NONE))) {
			visited[row][col - 1] = false;
			next.push({ row, col - 1 });
		}
		if (col < len - 1 && (!visited[row][col + 1] || (updated && map[row][col + 1] == NONE))) {
			visited[row][col + 1] = false;
			next.push({ row, col + 1 });
		}
		if (row > 0 && (!visited[row - 1][col] || (updated && map[row - 1][col] == NONE))) {
			visited[row - 1][col] = false;
			next.push({ row - 1, col });
		}
		if (row < len - 1 && (!visited[row + 1][col] || (updated && map[row + 1][col] == NONE))) {
			visited[row + 1][col] = false;
			next.push({ row + 1, col });
		}
	}

	std::cout << "Price: " << cost << std::endl;

	return 0;
}
