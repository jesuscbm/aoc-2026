CXXFLAGS = -std=c++20 -O2 -Wall -Wextra -g

SRCS := $(wildcard d*/*.cpp)
BINS := $(SRCS:.cpp=)

.PHONY: all clean bench

all: $(BINS)

%: %.cpp
	$(CXX) $(CXXFLAGS) -o $@ $<

bench: all
	./bench.sh $(RUNS)

clean:
	rm -f $(BINS)
