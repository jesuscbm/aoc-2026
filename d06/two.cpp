#include <charconv>
#include <climits>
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

struct Point {
	int x,y;

	Point(int rr, int yycc): x(rr), y(yycc) {}
	Point operator+(Point p2) { return {x+p2.x, y+p2.y}; }
	bool operator==(Point p2) { return x==p2.x && y==p2.y; }
	Point operator-(Point p2) { return {x-p2.x, y-p2.y}; }
	Point operator*(int k) { return {x*k, y*k}; }
	Point rotate(int width) { return {y, width - x}; }
	Point flip(int width) { return {width - x, y}; }
};

struct Light {
	int d1{0}, d2{0};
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

Point generate_point(int i, int width) {
	int c = ((lights[i].d1 + lights[i].d2 - 2) - width) / 2;
	int r = lights[i].d1 - 1 - c;
	return {r, c};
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


	std::queue<long> next;
	for (size_t i = 1; i < 3000; i++) {
		if (lights[i].n_connections == 2) {
			lights[i].d1 = 1;
			next.push(i);
			break;
		} 
	}

	int corner_distance = INT_MAX;
	long corner = 0; // Next corner (shares a side, so the closest one).
	while (!next.empty()) {
		Light &l = lights[next.front()];

		if (l.n_connections == 2 && l.d1 < corner_distance && l.d1 > 1) {
			corner_distance = l.d1;
			corner = next.front();
		}

		next.pop();

		for (int i = 0; i < 4; i++) {
			Light &neigh = lights[l.connections[i]];
			if (neigh.d1 || !neigh.n_connections) continue;
			neigh.d1 = l.d1 + 1;
			next.push(l.connections[i]);
		}
	}

	next.push(corner);
	lights[corner].d2 = 1;
	while (!next.empty()) {
		Light &l = lights[next.front()];

		next.pop();

		for (int i = 0; i < 4; i++) {
			Light &neigh = lights[l.connections[i]];
			if (neigh.d2 || !neigh.n_connections) continue;
			neigh.d2 = l.d2 + 1;
			next.push(l.connections[i]);
		}
	}

	int width = lights[corner].d1 - 1;

	Point p1 = generate_point(1, width);
	Point p2 = generate_point(2, width);
	Point p3 = generate_point(3, width);
	Point p2026 = generate_point(2026, width);

	Point t1 = {47, 30};
	Point t2 = {29, 59};
	Point t3 = {56, 35};

	int x{0}, y{0};
	for (int i = 0; i < 8; i++) {
		Point trasl = t1 - p1;
		Point aux2 = p2 + trasl;
		Point aux3 = p3 + trasl;

		if (aux2 == t2 && aux3 == t3) {
			Point sol = p2026 + trasl;
			x = sol.x;
			y = sol.y;
			break;
		}

		for (Point *p: {&p1, &p2, &p3, &p2026})
			*p = p->rotate(width);

		if (i == 3)
			for (Point *p: {&p1, &p2, &p3, &p2026})
				*p = p->flip(width);

	}

	std::cout << "(" << x << ", " << y << ")\n";

	return 0;
}

