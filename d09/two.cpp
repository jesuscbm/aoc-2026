#include <algorithm>
#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iostream>
#include <queue>
#include <utility>

std::array<std::array<uint8_t, 200>, 200> map;
std::array<std::array<uint8_t, 200>, 200> walls;
std::array<std::array<bool, 200>, 200> visited;

enum Direction : uint8_t { U = 1, D = 2, L = 4, R = 8, O = 64 };  // O indicates obstacle

enum Pipes : uint8_t {
	NONE = 0,
	OBSTACLE = O,
	VERT = U | D,
	HOR = L | R,
	UPRIGHT = D | R,
	UPLEFT = D | L,
	DOWNRIGHT = U | R,
	DOWNLEFT = U | L,
};

// Cell c connects in direction d
inline bool aims(uint8_t c, enum Direction d) { return c != O && (c & d); }

// Cell c can never connect in direction d: obstacle/edge, or a known shape pointing elsewhere
inline bool blocks(uint8_t c, enum Direction d)
{
	if (c == O) return true;
	if (c == NONE) return false;
	return !(c & d);
}

// ---- Early loop rule helpers ----
// Number of non-obstacle cells: only a loop through all of them is allowed to close
size_t cells = 0;

inline uint8_t opposite(uint8_t d)
{
	if (d == U) return D;
	if (d == D) return U;
	if (d == L) return R;
	return L;
}

struct End {
	size_t row, col;
	size_t steps;
	bool loop;
};

End walk(size_t row, size_t col, uint8_t dir)
{
	size_t r = row, c = col, steps = 0;
	uint8_t d = dir;
	while (true) {
		if (d == U) r--;
		if (d == D) r++;
		if (d == L) c--;
		if (d == R) c++;
		steps++;

		if (r == row && c == col) return { r, c, steps, true };

		uint8_t rest = map[r][c] & ~opposite(d);
		if (rest == 0) return { r, c, steps, false };
		d = rest;
	}
}

constexpr auto convert = []() {
	std::array<int, 256> convert{};
	convert['.'] = NONE;
	convert['#'] = OBSTACLE;
	convert['|'] = VERT;
	convert['-'] = HOR;
	convert['F'] = UPRIGHT;
	convert['7'] = UPLEFT;
	convert['L'] = DOWNRIGHT;
	convert['J'] = DOWNLEFT;
	return convert;
}();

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
		size_t i = 0;
		for (char c : s) {
			map[len][i] = convert[c];
			if (map[len][i] != OBSTACLE) cells++;
			i++;
		}
		len++;
	}

	// Fill up the walls
	for (size_t row = 0; row < len; row++) {
		for (size_t col = 0; col < len; col++) {
			uint8_t c = map[row][col];
			if (c == OBSTACLE)
				walls[row][col] = U | D | L | R;
			else if (c != NONE)
				walls[row][col] = (U | D | L | R) & ~c;

			// Edges
			if (row == 0) walls[row][col] |= U;
			if (row == len - 1) walls[row][col] |= D;
			if (col == 0) walls[row][col] |= L;
			if (col == len - 1) walls[row][col] |= R;
		}
	}

	// Reciprocal walls
	for (size_t row = 0; row < len; row++) {
		for (size_t col = 0; col < len; col++) {
			if (row > 0 && (walls[row - 1][col] & D)) walls[row][col] |= U;
			if (row < len - 1 && (walls[row + 1][col] & U)) walls[row][col] |= D;
			if (col > 0 && (walls[row][col - 1] & R)) walls[row][col] |= L;
			if (col < len - 1 && (walls[row][col + 1] & L)) walls[row][col] |= R;
		}
	}

	std::queue<std::pair<size_t, size_t>> next;
	next.push({ 0, 0 });
	while (!next.empty()) {
		auto [row, col] = next.front();
		next.pop();

		// Maybe we were popped more than we should
		if (visited[row][col]) continue;
		visited[row][col] = true;

		uint8_t open = map[row][col];
		uint8_t closed = walls[row][col];

		if (open != OBSTACLE) {
			// Two open means the other two are closed (and vice versa)
			if (std::popcount(open) == 2) closed = (U | D | L | R) & ~open;
			if (std::popcount(closed) == 2) open = (U | D | L | R) & ~closed;
		}

		map[row][col] = open;
		walls[row][col] = closed;

		if (col > 0) {
			bool updated = false;
			if ((open & L) && !(map[row][col - 1] & R)) {
				map[row][col - 1] |= R;
				updated = true;
			}
			if ((closed & L) && !(walls[row][col - 1] & R)) {
				walls[row][col - 1] |= R;
				updated = true;
			}
			if (updated) visited[row][col - 1] = false;
			if (!visited[row][col - 1]) next.push({ row, col - 1 });
		}
		if (col < len - 1) {
			bool updated = false;
			if ((open & R) && !(map[row][col + 1] & L)) {
				map[row][col + 1] |= L;
				updated = true;
			}
			if ((closed & R) && !(walls[row][col + 1] & L)) {
				walls[row][col + 1] |= L;
				updated = true;
			}
			if (updated) visited[row][col + 1] = false;
			if (!visited[row][col + 1]) next.push({ row, col + 1 });
		}
		if (row > 0) {
			bool updated = false;
			if ((open & U) && !(map[row - 1][col] & D)) {
				map[row - 1][col] |= D;
				updated = true;
			}
			if ((closed & U) && !(walls[row - 1][col] & D)) {
				walls[row - 1][col] |= D;
				updated = true;
			}
			if (updated) visited[row - 1][col] = false;
			if (!visited[row - 1][col]) next.push({ row - 1, col });
		}
		if (row < len - 1) {
			bool updated = false;
			if ((open & D) && !(map[row + 1][col] & U)) {
				map[row + 1][col] |= U;
				updated = true;
			}
			if ((closed & D) && !(walls[row + 1][col] & U)) {
				walls[row + 1][col] |= U;
				updated = true;
			}
			if (updated) visited[row + 1][col] = false;
			if (!visited[row + 1][col]) next.push({ row + 1, col });
		}

		// Walk the line to see if "mending the ends" would create a short loop
		if (open != OBSTACLE && open != NONE) {
			uint8_t first = open & -open;
			End e1 = walk(row, col, first);
			End e2 = { row, col, 0, false };
			if (std::popcount(open) == 2) e2 = walk(row, col, open & ~first);

			if (!e1.loop) {
				size_t size = e1.steps + e2.steps + 1;

				// Direction from e2 to e1, if they are neighbors
				uint8_t dir = 0;
				if (e1.col == e2.col && e1.row + 1 == e2.row) dir = U;
				if (e1.col == e2.col && e2.row + 1 == e1.row) dir = D;
				if (e1.row == e2.row && e1.col + 1 == e2.col) dir = L;
				if (e1.row == e2.row && e2.col + 1 == e1.col) dir = R;

				bool unknown
				  = dir && !(map[e2.row][e2.col] & dir) && !(walls[e2.row][e2.col] & dir);
				if (unknown && size < cells) {
					walls[e2.row][e2.col] |= dir;
					walls[e1.row][e1.col] |= opposite(dir);
					visited[e1.row][e1.col] = false;
					visited[e2.row][e2.col] = false;
					next.push({ e1.row, e1.col });
					next.push({ e2.row, e2.col });
				}
			}
		}
	}

	unsigned long cost = 0;
	for (size_t row = 0; row < len; row++) {
		for (size_t col = 0; col < len; col++) {
			char c = map[row][col];
			cost += price[c] * (1 + row + 1000 * col);
		}
	}

	std::cout << "Price: " << cost << std::endl;

	return 0;
}
