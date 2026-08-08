CXX := c++
CXXFLAGS := -O2 -Wall -Wextra -std=c++23

SRCS := $(filter-out read_config.cpp, $(wildcard *.cpp))
OBJS := $(SRCS:.cpp=.o)
DEPS := $(OBJS:.o=.d)
TARGET := main

$(TARGET): $(SRCS)
	$(CXX) $(CXXFLAGS) $^ -o $@

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

debug: clean
	$(MAKE) CXXFLAGS="-Wall -Wextra -std=c++23 -g -O0 -fsanitize=address,undefined -MMD -MP" TARGET=main_debug

clean:
	rm -f $(TARGET) main_debug *.o *.d

-include $(DEPS)

.PHONY: clean debug
