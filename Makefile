CXX := c++
CXXFLAGS := -O2 -Wall -Wextra -std=c++23
SRCS := main.cpp attacks.cpp utilities.cpp position.cpp
TARGET := main

$(TARGET): $(SRCS)
	$(CXX) $(CXXFLAGS) $(SRCS) -o $(TARGET)

debug:
	$(CXX) $(CXXFLAGS) -g -fsanitize=address,undefined -O0 $(SRCS) -o main_debug

clean:
	rm -f $(TARGET) main_debug

.PHONY: clean debug
