#include <algorithm>
#include <array>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <queue>
#include <utility>
#include <vector>

#include <unordered_map>

// VISITED is only used by fill_distances
enum Direction : uint8_t { U = 1, D = 2, L = 4, R = 8, VISITED = 16, SHELTER = 32 };

// Element in the priority queue, sorted by how close it is (current moves + max distance to
// shelter)
struct Node {
	uint16_t cost, max_distance;
	std::vector<std::pair<uint16_t, uint16_t>> robots;

	// Actually it is opposite, but it works with the heap
	bool operator<(const Node &n) const
	{
		if (cost + max_distance != n.cost + n.max_distance)
			return cost + max_distance > n.cost + n.max_distance;
		return cost < n.cost;
	}
};

struct RobotHash {
	size_t operator()(const std::vector<std::pair<uint16_t, uint16_t>> &robots) const
	{
		size_t h = 0;
		for (auto [r, c] : robots) h = h * 1000003u ^ (r * 256u + c);
		return h;
	}
};

std::array<std::array<std::string, 200>, 32> raw_maps;
std::array<std::pair<uint16_t, uint16_t>, 32> h_w_maps;
std::array<std::array<std::array<uint8_t, 200>, 200>, 32> maps;
std::array<std::array<std::array<uint16_t, 200>, 200>, 32> distances;
std::array<std::vector<std::pair<uint16_t, uint16_t>>, 32> robots;
std::array<std::vector<std::pair<uint16_t, uint16_t>>, 32> shelters;

// Fill every pathway with its distance to the shelter.
void fill_distances(uint16_t start_row, uint16_t start_col,
					std::array<std::array<uint8_t, 200>, 200> &map,
					std::array<std::array<uint16_t, 200>, 200> &distance)
{
	std::queue<std::tuple<uint16_t, uint16_t, uint16_t>> next;
	next.push({ start_row, start_col, 0 });

	while (!next.empty()) {
		auto [r, c, cost] = next.front();
		next.pop();
		uint8_t tile = map[r][c];
		if ((tile & VISITED) || tile == 0) continue;
		map[r][c] = map[r][c] | VISITED;
		distance[r][c] = cost;
		if (tile & R) next.push({ r, c + 1, cost + 1 });
		if (tile & L) next.push({ r, c - 1, cost + 1 });
		if (tile & U) next.push({ r - 1, c, cost + 1 });
		if (tile & D) next.push({ r + 1, c, cost + 1 });
	}
	return;
}

// Move the robots
int16_t a_star(std::array<std::array<uint8_t, 200>, 200> &map,
			   std::vector<std::pair<uint16_t, uint16_t>> &robots,
			   std::array<std::array<uint16_t, 200>, 200> &distance)
{
	std::unordered_map<std::vector<std::pair<uint16_t, uint16_t>>, uint16_t, RobotHash> min_costs;
	min_costs.reserve(1 << 18);
	std::priority_queue<Node> next;

	Node start;
	start.cost = 0;
	start.robots = robots;

	start.max_distance = 0;
	for (auto [r, c] : start.robots)
		start.max_distance = std::max(start.max_distance, distance[r][c]);

	min_costs[start.robots] = 0;
	next.push(start);

	while (!next.empty()) {
		Node n = next.top();
		next.pop();

		if (n.max_distance == 0)  // All in shelter!
			return n.cost;

		// Apply all moves to all robots
		auto apply_and_push = [&](enum Direction d, int delta_row, int delta_col) {
			Node nn;
			nn.cost = n.cost + 1;
			nn.robots.reserve(n.robots.size());

			uint16_t new_max = 0;
			bool anything_moved = false;

			for (size_t i = 0; i < n.robots.size(); i++) {
				auto r = n.robots[i].first, c = n.robots[i].second;
				uint8_t tile = map[r][c];

				if (!(tile & d)) {
					nn.robots.emplace_back(r, c);
					new_max = std::max(new_max, distance[r][c]);
					continue;
				}
				anything_moved = true;
				nn.robots.emplace_back(r + delta_row, c + delta_col);
				new_max = std::max(new_max, distance[r + delta_row][c + delta_col]);
			}

			if (!anything_moved) return;


			auto [it, inserted] = min_costs.try_emplace(nn.robots, nn.cost);
			if (!inserted) {
					if (it->second <= nn.cost) return;
					it->second = nn.cost;
			}

			nn.max_distance = new_max;
			next.push(nn);
		};

		apply_and_push(U, -1, 0);
		apply_and_push(D, 1, 0);
		apply_and_push(L, 0, -1);
		apply_and_push(R, 0, 1);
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
				if (raw_maps[i][row][col] == 'S') {
					tile |= SHELTER;
					shelters[i].emplace_back(row, col);
				}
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

		for (auto [r, c] : shelters[i_map]) fill_distances(r, c, map, distances[i_map]);

		int16_t map_cost = 0;
		map_cost = a_star(map, robots[i_map], distances[i_map]);
		if (map_cost == -1) std::cerr << "Map " << i_map << " failed." << std::endl;
		cost *= map_cost;
	}

	std::cout << "Total: " << cost << std::endl;

	return 0;
}
