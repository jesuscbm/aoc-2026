#include <charconv>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

// Things we know from the input:
// - Less than 3000 lights
// - No ID 0
// - Edges only appear once: either A-B or B-A

struct Light {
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

	void remove(long n)
	{
		for (int i = 0; i < 4; i++) {
			if (connections[i] == n) {
				n_connections--;
				connections[i] = connections[n_connections];
				connections[n_connections] = 0;
				return;
			}
		}
	}
};

Light lights[3000];
// Map ID -> connections

void delete_light(long n)
{
	Light &l = lights[n];
	for (int i = 0; i < 4; i++) {
		if (l.connections[i]) {
			Light &aux = lights[l.connections[i]];
			aux.remove(n);
		}
		l.connections[i] = 0;
	}
	l.n_connections = 0;
}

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


	std::vector<long> edges;
	while (true) {
		for (size_t i = 1; i < 3000; i++) {
			if (lights[i].n_connections < 4 && lights[i].n_connections > 0) edges.push_back(i);
		}

		if (edges.size() <= 8)	// 3x3 grid
			break;

		for (long e : edges) {
			delete_light(e);
		}
		edges.clear();
	}

	long center = 0;
	for (long e: edges) {
		for (int i = 0; i < 4; i++) {
			if (lights[lights[e].connections[i]].n_connections == 4) {
				center = lights[e].connections[i];
				break;
			}
		}
	}

	std::cout << "Center: " << center << std::endl;

	return 0;
}
