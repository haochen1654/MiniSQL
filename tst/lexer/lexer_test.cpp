
#include "src/lexer/lexer.h"

#include <cstdlib>
#include <iostream>
#include <string>

using namespace minisql;

void Expect(Lexer &lexer, TokenKind kind, const std::string &text) {
  absl::StatusOr<Token> result = lexer.NextToken();

  if (!result.ok()) {
    std::cerr << result.status().ToString() << '\n';
    std::exit(1);
  }

  const Token &token = *result;
}

int main() {
  Lexer lexer("select name FROM users WHERE id = 10;");

  Expect(lexer, TokenKind::kSelect, "select");
  Expect(lexer, TokenKind::kIdentifier, "name");
  Expect(lexer, TokenKind::kFrom, "FROM");
  Expect(lexer, TokenKind::kIdentifier, "users");
  Expect(lexer, TokenKind::kWhere, "WHERE");
  Expect(lexer, TokenKind::kIdentifier, "id");
  Expect(lexer, TokenKind::kEqual, "=");
  Expect(lexer, TokenKind::kNumber, "10");
  Expect(lexer, TokenKind::kSemicolon, ";");
  Expect(lexer, TokenKind::kEnd, "");

  std::cout << "Lexer tests passed\n";
  return 0;
}
