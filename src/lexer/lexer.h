
#pragma once

#include "absl/status/statusor.h"
#include <cstddef>
#include <string>

namespace minisql {

enum class TokenKind {
  kSelect,
  kFrom,
  kWhere,
  kIdentifier,
  kNumber,
  kStar,
  kEqual,
  kSemicolon,
  kEnd
};

struct Token {
  TokenKind kind;
  std::string text;
};

class Lexer {
public:
  explicit Lexer(std::string input);

  absl::StatusOr<Token> NextToken();

private:
  std::string input_;
  std::size_t pos_ = 0;
};

const char *TokenKindName(TokenKind kind);

} // namespace minisql
