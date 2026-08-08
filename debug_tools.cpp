#include "debug_tools.hpp"


void print_moveTable(const MoveList& movelist) {
for(int i = 0; i < movelist.count; i++) {
    std::string from_s = algebraicNotation(movelist[i].from);
    std::string to_s = algebraicNotation(movelist[i].to);
    std::string type_s = stringifyLegend(movelist[i].legend);
    std::string s = std::format("from: {}, to: {}, type: {}", from_s, to_s, type_s);
    std::cout << s << '\n';
  }
}
