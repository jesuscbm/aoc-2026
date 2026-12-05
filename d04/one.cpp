#include <fstream>
#include <iostream>
#include <string>

enum Color {
	RED = 'r',
	ORANGE = 'o',
	YELLOW = 'y',
	GREEN= 'g',
	BLUE = 'b',
	VIOLET = 'v',
	UNK = '?'
};

bool test_length(const std::string &s, unsigned int l) {
	size_t length = s.size();
	for (unsigned int i = 0; i < l; i++) {
		char current = s[i]; // Either '?' or every other char here has to be '?' or current
		for (unsigned int j = i + l; j < length; j += l) {
			char c = s[j];
			
			if (current == UNK)  {
				current = c;
				continue;
			}

			if (c != UNK && current != c)
				return false;
		}
	}

	return true;
}

int main(int argc, char **argv) {
	if (argc <= 1) {
		std::cerr << "Need input file" << std::endl;
		return 1;
	}
	std::ifstream f(argv[1]);
	std::string s;
	unsigned int count = 0;

	while (std::getline(f, s)) {
		size_t n_instructions = 1, len = s.size();

		for (; n_instructions < len; n_instructions ++) {
			if (test_length(s, n_instructions))
				break;
		}
		
		// std::cout << "Minimum instructions: " << n_instructions << " for string: " << s << std::endl;
		count += n_instructions;
	}

	std::cout << "Count: " << count << std::endl;

	return 0;
}
