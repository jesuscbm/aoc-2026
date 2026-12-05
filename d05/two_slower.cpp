#include <algorithm>
#include <charconv>
#include <fstream>
#include <iostream>
#include <set>
#include <string>
#include <vector>
#include <string_view>

struct Number {
	unsigned long number;

	Number(unsigned long n) : number(n) {};

	void append(unsigned long A)
	{
		unsigned long pow_of_ten = 10;
		while (pow_of_ten <= A) {
			pow_of_ten *= 10;
		}
		number = number * pow_of_ten + A;
	}

	void mult(unsigned long A) { number *= A; }

	void div(unsigned long A) { number /= A; }

	void replace(unsigned int A, unsigned int B)
	{
		if (A > 9 || B > 9) return;

		if (number == 0 && A == 0) {
			number = B;
			return;
		}

		unsigned long pow_of_ten = 1, curr = number;
		while (curr != 0) {
			unsigned int digit = curr % 10;
			if (digit == A) {
				number -= A * pow_of_ten;
				number += B * pow_of_ten;
			}
			pow_of_ten *= 10;
			curr /= 10;
		}
	}

	void oct()
	{
		unsigned long curr = number, pow_of_ten = 1;
		number = 0;
		while (curr != 0) {
			number += (curr % 8) * pow_of_ten;
			curr /= 8;
			pow_of_ten *= 10;
		}
	}

	void bksp() {
		number /= 10;
	}
};

struct Button {
	enum Type {
		APPEND,
		MUL,
		DIV,
		REPLACE,
		OCT,
		BKSP,
		NOOP
	} type;
	long n1, n2;

	Button(enum Type t, long n, long nn): type(t), n1(n), n2(nn) {}
};

void search(const std::vector<Button>& buttons, std::set<unsigned long> &numbers, Number &current) {
	if (numbers.find(current.number) != numbers.end()) { // We prune when we are at a point we checked already (prevent cycles)
		return;
	}
	numbers.insert(current.number);
	for (auto &b: buttons) {
		Number new_number(current);
		switch (b.type) {
			case Button::APPEND:
				new_number.append(b.n1);
				break;
			case Button::MUL:
				new_number.mult(b.n1);
				break;
			case Button::DIV:
				new_number.div(b.n1);
				break;
			case Button::REPLACE:
				new_number.replace(b.n1, b.n2);
				break;
			case Button::OCT:
				new_number.oct();
				break;
			case Button::BKSP:
				new_number.bksp();
				break;
			case Button::NOOP:
			default:
				continue;
		}
		if (new_number.number >= 10000) {	// Ignore big ass numbers
			continue;
		}
		search(buttons, numbers, new_number);
	}
}

int main(int argc, char **argv) {
	if (argc <= 1) {
		std::cerr << "Need input file" << std::endl;
		return 1;
	}
	std::ifstream f(argv[1]); 
	std::string s;
	std::vector<Button> buttons({{Button::NOOP, 0, 0}});

	bool have_oct = false, have_bksp = false;

	while (f >> s) {
		std::string_view word(s);
		std::string_view in_brackets = word.substr(1, word.size() - 2);
		
		if (!have_bksp && in_brackets[0] == 'b') {
			buttons.emplace_back(Button::BKSP, 0, 0);
			have_bksp = true;
			continue;
		}
		if (!have_oct && in_brackets[0] == 'o') {
			buttons.emplace_back(Button::OCT, 0, 0);
			have_oct = true;
			continue;
		}
		if (in_brackets[0] == '/') {
			long n;
			std::from_chars(in_brackets.data() + 1, in_brackets.data() + in_brackets.size(), n); // We don't bother checking errors
			buttons.emplace_back(Button::DIV, n, 0);
			continue;
		}
		if (in_brackets[0] == '*') {
			long n;
			std::from_chars(in_brackets.data() + 1, in_brackets.data() + in_brackets.size(), n); // We don't bother checking errors
			buttons.emplace_back(Button::MUL, n, 0);
			continue;
		}
		if (in_brackets[0] >= '0' && in_brackets[0] <= '9') {
			long n;
			const char *start = in_brackets.data(), *end = in_brackets.data() + in_brackets.size();
			auto [ptr, _] = std::from_chars(start, end, n); // We don't bother checking errors

			if (ptr < end) {
				// We must be in a A->B button
				long n2;
				std::from_chars(ptr + 2, end, n2); // We don't bother checking errors
				buttons.emplace_back(Button::REPLACE, n, n2);
				continue;
			}
			buttons.emplace_back(Button::APPEND, n, 0);
			continue;
		}
	}


	Number zero(0);
	std::set<unsigned long> numbers;
	search(buttons, numbers, zero);

	unsigned long ret = 0;
	std::for_each(numbers.begin(), numbers.end(), [&ret] (auto &n) { 
		ret += n;
	});

	std::cout << "Total: " << ret << std::endl;

	return 0;
}
