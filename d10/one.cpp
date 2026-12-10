#include <array>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <queue>
#include <vector>

enum Direction : uint8_t { U = 1, D = 2, L = 4, R = 8, VISITED = 16, SHELTER = 32 };

std::array<std::array<std::string, 200>, 32> raw_maps;
std::array<std::pair<uint16_t, uint16_t>, 32> h_w_maps;
std::array<std::array<std::array<uint8_t, 200>, 200>, 32> maps;
std::array<std::vector<std::pair<uint16_t, uint16_t>>, 32> robots;

int16_t dijkstra(uint16_t start_row, uint16_t start_col,
				 std::array<std::array<uint8_t, 200>, 200> &map)
{
	std::queue<std::tuple<uint16_t, uint16_t, uint16_t>> next;
	next.push({ start_row, start_col, 0 });

	while (!next.empty()) {
		auto [r, c, cost] = next.front();
		next.pop();
		uint8_t tile = map[r][c];
		if ((tile & VISITED) || tile == 0) continue;
		map[r][c] = map[r][c] | VISITED;
		if (tile & SHELTER) return cost;
		if (tile & R) next.push({ r, c + 1, cost + 1 });
		if (tile & L) next.push({ r, c - 1, cost + 1 });
		if (tile & U) next.push({ r - 1, c, cost + 1 });
		if (tile & D) next.push({ r + 1, c, cost + 1 });
	}
	return -1;
}

int main(int argc, char **argv)
{
	if (argc <= 1) {
		std::cerr << "Need input file" << std::endl;
		return 1;
	}
	std::ifstream f(argv[1]);
	std::string s;

	uint16_t n_maps = 0, height = 0;
	while (std::getline(f, s)) {
		if (s.empty()) {
			h_w_maps[n_maps] = { height, raw_maps[n_maps][0].size() };
			n_maps++;
			height = 0;
			continue;
		}
		raw_maps[n_maps][height] = s;
		height++;
	}
	if (height > 0) {
		h_w_maps[n_maps] = { height, raw_maps[n_maps][0].size() };
		n_maps++;
	}

	for (uint16_t i = 0; i < n_maps; i++) {
		auto [h, w] = h_w_maps[i];
		for (uint16_t row = 0; row < h; row++) {
			for (uint16_t col = 0; col < w; col++) {
				uint8_t tile = 0;
				if (raw_maps[i][row][col] == 'S') tile |= SHELTER;
				if (raw_maps[i][row][col] == '@') robots[i].emplace_back(row, col);
				if (col > 0 && raw_maps[i][row][col - 1] != '#') tile |= L;
				if (col < w - 1 && raw_maps[i][row][col + 1] != '#') tile |= R;
				if (row > 0 && raw_maps[i][row - 1][col] != '#') tile |= U;
				if (row < h - 1 && raw_maps[i][row + 1][col] != '#') tile |= D;
				maps[i][row][col] = tile;
			}
		}
	}

	unsigned long cost = 1;
	for (uint16_t i_map = 0; i_map < n_maps; i_map++) {
		auto &map = maps[i_map];
		unsigned long map_cost = 0;
		for (auto [rrow, rcol] : robots[i_map]) {
			int16_t ret = dijkstra(rrow, rcol, map);
			if (ret == -1)
				std::cerr << "Map " << i_map << " Robot " << rrow << "," << rcol << " failed."
						  << std::endl;
			map_cost += ret;
			std::cout << ret << std::endl;
		}
		cost *= map_cost;
	}

	std::cout << "Total: " << cost << std::endl;

	return 0;
}
