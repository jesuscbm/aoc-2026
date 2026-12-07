#include <array>
#include <cstdint>
#include <fstream>
#include <iostream>

#include <unordered_map>

uint64_t get_tag(std::string s)
{
	uint64_t ret = 0, i = 0;
	for (char c: s) {
		ret |= ((uint64_t)c << i);
		i += 8;
	}
	return ret;
}

struct Point {
	int x,y;

	Point(int xx, int yy): x(xx), y(yy) {}
	Point operator+(Point p2) { return {x+p2.x, y+p2.y}; }
	bool operator==(Point p2) { return x==p2.x && y==p2.y; }
	Point operator-(Point p2) { return {x-p2.x, y-p2.y}; }
	Point operator/(int k) { return {x/k, y/k}; }
};

struct Position {
	bool is_absolute;
	bool is_from;
	std::array<uint64_t, 2> references{ 0, 0 };
	Point reference{-1,-1}, coords{-1,-1};

	Position() = default;
	Position(bool abs, bool from) : is_absolute(abs), is_from(from) {}
	void add_tag(uint64_t t)
	{
		if (references[0] == 0) {
			references[0] = t;
			return;
		}
		if (references[1] == 0) references[1] = t;
	}
	void set_coords(int x, int y) {
		coords.x = x;
		coords.y = y;
	}
	void set_reference(int x, int y) {
		reference.x = x; 
		reference.y = y;
	}
};

std::unordered_map<uint64_t, Position> positions;

Point search(uint64_t tag) {
	if (tag == 0)
		return {0,0};
	Position &current = positions[tag];
	if (current.is_absolute) {
		return current.coords;
	}
	if (current.is_from) {
		Point n = search(current.references[0]) + current.reference;
		current.is_absolute = true;
		current.coords = n;
		return n;
	}
	Point n = (search(current.references[0]) + search(current.references[1]))/2;
	current.is_absolute = true;
	current.coords = n;
	return n;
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
		char x[8]{0}, y[8]{0}, z[8]{0};
		long a, b;
		if (sscanf(s.c_str(), "%7s is at %ld,%ld", x, &a, &b) == 3) {
			uint64_t tag_x = get_tag(x);
			Position p(true, false);
			p.set_coords(a, b);
			positions[tag_x] = p;
		} else if (sscanf(s.c_str(), "%7s is between %7s and %7s", x, y, z) == 3) {
			uint64_t tag_x = get_tag(x), tag_y = get_tag(y), tag_z = get_tag(z);
			Position p(false, false);
			p.add_tag(tag_y);
			p.add_tag(tag_z);
			positions[tag_x] = p;
		} else if (sscanf(s.c_str(), "%7s is %ld,%ld from %7s", x, &a, &b, y) == 4) {
			uint64_t tag_x = get_tag(x), tag_y = get_tag(y);
			Position p(false, true);
			p.set_reference(a, b);
			p.add_tag(tag_y);
			positions[tag_x] = p;
		}
	}

	uint64_t shovel_tag = get_tag("SHOVEL");

	Point p = search(shovel_tag);

	std::cout << p.x << "," << p.y << std::endl;

	return 0;
}
