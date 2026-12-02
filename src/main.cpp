
#include "src/lexer/lexer.h"

#include <iostream>
#include <string>

int main() {
  std::string sql;

  std::cout << "MiniSQL v0.2\n";

  while (true) {
    std::cout << "minisql> " << std::flush;

    if (!std::getline(std::cin, sql)) {
      break;
    }

    if (sql == ".exit") {
      break;
    }

    minisql::Lexer lexer(sql);

    while (true) {
      absl::StatusOr<minisql::Token> result = lexer.NextToken();

      if (!result.ok()) {
        std::cerr << "Lexer error: " << result.status().ToString() << '\n';
        break;
      }

      const minisql::Token &token = *result;

      std::cout << minisql::TokenKindName(token.kind) << "(" << token.text
                << ")\n";

      if (token.kind == minisql::TokenKind::kEnd) {
        break;
      }
    }
  }

  return 0;
}
