#include <iostream>
#include <string>

int main() {
  std::string sql;

  std::cout << "MiniSQL v0.1\n";

  while (true) {
    std::cout << "minisql> " << std::flush;

    if (!std::getline(std::cin, sql)) {
      break;
    }

    if (sql == ".exit") {
      break;
    }

    std::cout << "SQL: " << sql << '\n';
  }

  return 0;
}
