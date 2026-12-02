
#include "src/lexer/lexer.h"

#include <cctype>
#include <stdexcept>
#include <utility>

namespace minisql {

Lexer::Lexer(std::string input) : input_(std::move(input)) {}

Token Lexer::NextToken() {
  // 1. Skip whitespace.
  while (pos_ < input_.size() &&
         std::isspace(static_cast<unsigned char>(input_[pos_]))) {
    ++pos_;
  }

  // 2. End of input.
  if (pos_ == input_.size()) {
    return {TokenKind::kEnd, ""};
  }

  const std::size_t start = pos_;
  const unsigned char c = static_cast<unsigned char>(input_[pos_]);

  // 3. Keywords and identifiers.
  if (std::isalpha(c) || c == '_') {
    ++pos_;

    while (pos_ < input_.size()) {
      const unsigned char ch = static_cast<unsigned char>(input_[pos_]);

      if (!std::isalnum(ch) && ch != '_') {
        break;
      }
      ++pos_;
    }

    std::string text = input_.substr(start, pos_ - start);

    std::string upper = text;
    for (char &ch : upper) {
      ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
    }

    if (upper == "SELECT")
      return {TokenKind::kSelect, text};

    if (upper == "FROM")
      return {TokenKind::kFrom, text};

    if (upper == "WHERE")
      return {TokenKind::kWhere, text};

    return {TokenKind::kIdentifier, text};
  }

  // 4. Integer literals.
  if (std::isdigit(c)) {
    do {
      ++pos_;
    } while (pos_ < input_.size() &&
             std::isdigit(static_cast<unsigned char>(input_[pos_])));

    return {TokenKind::kNumber, input_.substr(start, pos_ - start)};
  }

  // 5. Single-character tokens.
  ++pos_;

  switch (c) {
  case '*':
    return {TokenKind::kStar, "*"};
  case '=':
    return {TokenKind::kEqual, "="};
  case ';':
    return {TokenKind::kSemicolon, ";"};
  default:
    throw std::runtime_error("Unexpected character at position " +
                             std::to_string(start));
  }
}

const char *TokenKindName(TokenKind kind) {
  switch (kind) {
  case TokenKind::kSelect:
    return "SELECT";
  case TokenKind::kFrom:
    return "FROM";
  case TokenKind::kWhere:
    return "WHERE";
  case TokenKind::kIdentifier:
    return "IDENTIFIER";
  case TokenKind::kNumber:
    return "NUMBER";
  case TokenKind::kStar:
    return "STAR";
  case TokenKind::kEqual:
    return "EQUAL";
  case TokenKind::kSemicolon:
    return "SEMICOLON";
  case TokenKind::kEnd:
    return "EOF";
  }

  return "UNKNOWN";
}

} // namespace minisql
