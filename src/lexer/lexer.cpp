
#include "src/lexer/lexer.h"

#include "absl/status/status.h"
#include <cctype>
#include <utility>

namespace minisql {

Lexer::Lexer(std::string input) : input_(std::move(input)) {}

absl::StatusOr<Token> Lexer::NextToken() {
  // 1. Skip whitespace.
  while (pos_ < input_.size() &&
         std::isspace(static_cast<unsigned char>(input_[pos_]))) {
    ++pos_;
  }

  // 2. End of input.
  if (pos_ == input_.size()) {
    return Token{TokenKind::kEnd, ""};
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
      return Token{TokenKind::kSelect, text};

    if (upper == "FROM")
      return Token{TokenKind::kFrom, text};

    if (upper == "WHERE")
      return Token{TokenKind::kWhere, text};

    return Token{TokenKind::kIdentifier, text};
  }

  // 4. Integer literals.
  if (std::isdigit(c)) {
    do {
      ++pos_;
    } while (pos_ < input_.size() &&
             std::isdigit(static_cast<unsigned char>(input_[pos_])));

    return Token{TokenKind::kNumber, input_.substr(start, pos_ - start)};
  }

  // 5. Single-character tokens.
  ++pos_;

  switch (c) {
  case '*':
    return Token{TokenKind::kStar, "*"};
  case '=':
    return Token{TokenKind::kEqual, "="};
  case ';':
    return Token{TokenKind::kSemicolon, ";"};
  default:
    return absl::InvalidArgumentError("Unexpected character at position " +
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
