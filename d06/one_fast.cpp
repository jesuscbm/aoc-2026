#include <charconv>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <queue>
#include <string>

// Things we know from the input:
// - Less than 3000 lights
// - No ID 0
// - Edges only appear once: either A-B or B-A

struct Light {
	size_t distance{0};
	size_t n_connections{ 0 };
	uint32_t connections[4]{ 0 };

	void add(long n)
	{
		for (int i = 0; i < 4; i++) {
			if (!connections[i]) {
				connections[i] = n;
				n_connections++;
				return;
			}
		}
	}
};

Light lights[3000];
// Map ID -> connections

int main(int argc, char **argv)
{
	if (argc <= 1) {
		std::cerr << "Need input file" << std::endl;
		return 1;
	}
	std::ifstream f(argv[1]);
	std::string s;

	while (std::getline(f, s)) {
		long id;
		auto res = std::from_chars(s.data(), s.data() + s.size(), id);

		while (res.ec == std::errc{} && res.ptr != s.data() + s.size()) {
			long connection = 0;
			res = std::from_chars(res.ptr + 1, s.data() + s.size(), connection);
			if (connection) {
				lights[id].add(connection);
				lights[connection].add(id);
			}
		}
	}


	std::queue<long> next;
	// BFS from the edges. The maximum distance will be the center.
	for (size_t i = 1; i < 3000; i++) {
		if (lights[i].n_connections < 4 && lights[i].n_connections > 0) {
			lights[i].distance = 1;
			next.push(i);
		} 
	}

	size_t max_distance = 0;
	long center = 0;
	while (!next.empty()) {
		Light &l = lights[next.front()];

		if (l.distance > max_distance) {
			max_distance = l.distance;
			center = next.front();
		}

		next.pop();

		for (int i = 0; i < 4; i++) {
			Light &neigh = lights[l.connections[i]];
			if (neigh.distance || !neigh.n_connections) continue;
			neigh.distance = l.distance + 1;
			next.push(l.connections[i]);
		}
	}

	std::cout << "Center: " << center << std::endl;

	return 0;
}
