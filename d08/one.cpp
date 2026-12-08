#include <cstdint>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <string>

int main(int argc, char **argv)
{
	if (argc <= 1) {
		std::cerr << "Need input file" << std::endl;
		return 1;
	}
	std::ifstream f(argv[1]);
	std::string s;
	uint32_t start, len;
	char buf[50];

	std::getline(f, s);
	sscanf(s.data(), "Seed: %s", buf);
	std::string seed(buf);

	std::getline(f, s);
	sscanf(s.data(), "Password start: %u", &start);

	std::getline(f, s);
	sscanf(s.data(), "Password length: %u", &len);

	// std::cout << "Seed: " << seed << " Start: " << start << " Length: " << len << std::endl;

	std::string full(seed.begin(), seed.end());
	full.reserve(start * 2 + len);
	uint32_t i = 0, current_len = 1;
	while (full.size() < start + len) {
		std::string_view substr(full.data() + i, current_len);
		for (auto it = substr.rbegin(); it != substr.rend(); it++) {
			full.push_back(*it);
		}
		i++;
		current_len++;
	}

	std::cout << "Pass password word: " << full.substr(start - 1, len) << std::endl;


	return 0;
}
