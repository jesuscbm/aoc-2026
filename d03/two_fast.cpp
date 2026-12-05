#include <fstream>
#include <iostream>
#include <unordered_set>
#include <string>
#include <vector>

int main(int argc, char **argv) {
	if (argc <= 1) {
		std::cerr << "Need input file" << std::endl;
		return 1;
	}
	std::ifstream f(argv[1]);
	std::string s;
	std::vector<std::pair<int, int>> tree_coords;
	std::unordered_set<int> trees; // It should take pairs, but they don't have native hash, so we encode (r,c) as r*width+c

	int row = 0;
	int width = 0;
	while (std::getline(f, s)) {
		if (!width)
			width = s.size();
		for (int column = 0; column < width; column++) {
			if (s[column] == '#') {
				tree_coords.emplace_back(row, column);
				trees.insert(row * width + column);
			}
		}
		row++;
	}

	const int height = row;
	int count = 0;

	int n_trees = tree_coords.size();

	// Iterate over pairs of trees
	for (int i = 0; i + 1 < n_trees; i++) {
		for (int j = i + 1; j < n_trees; j++) {
			auto [r1, c1] = tree_coords[i];
			auto [r2, c2] = tree_coords[j];
			if (c2 > c1) continue; // only take the top-to-left edge
			// The side vector is (r2-r1, c2-c1). If we apply its perpendicular to the corners, we get the other 2 corners.
			int corner_r = r1 - c2 + c1;
			int corner_c = c1 - r1 + r2;
			if (corner_r >= height || corner_c < 0 || corner_c >= width)
				continue;
			if (!trees.count(corner_r * width + corner_c))
				continue;

			corner_r = r2 - c2 + c1;
			corner_c = c2 - r1 + r2;
			if (corner_r >= height || corner_c < 0 || corner_c >= width)
				continue;
			if (!trees.count(corner_r * width + corner_c))
				continue;
			count++;
		}
	}

	std::cout << "Count: " << count << std::endl;

	return 0;
}
