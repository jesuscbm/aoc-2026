CXXFLAGS = -std=c++20 -O2 -Wall -Wextra -g

SRCS := $(wildcard d*/*.cpp)
BINS := $(SRCS:.cpp=)

.PHONY: all clean

all: $(BINS)

%: %.cpp
	$(CXX) $(CXXFLAGS) -o $@ $<

clean:
	rm -f $(BINS)
