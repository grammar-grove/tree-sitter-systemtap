#include "tree_sitter/parser.h"

#include <wctype.h>

enum TokenType { DEFINE };

void *tree_sitter_systemtap_external_scanner_create(void) { return NULL; }

void tree_sitter_systemtap_external_scanner_destroy(void *payload) {}

unsigned tree_sitter_systemtap_external_scanner_serialize(void *payload, char *buffer) { return 0; }

void tree_sitter_systemtap_external_scanner_deserialize(void *payload, const char *buffer, unsigned length) {}

// `@define` needs a lookahead, which a token rule cannot express: `@defined` and `@define_x`
// are other words, and the character that ends the keyword is not part of it.
bool tree_sitter_systemtap_external_scanner_scan(void *payload, TSLexer *lexer, const bool *valid_symbols) {
  if (!valid_symbols[DEFINE]) {
    return false;
  }
  while (iswspace(lexer->lookahead)) {
    lexer->advance(lexer, true);
  }
  for (const char *c = "@define"; *c != '\0'; c++) {
    if (lexer->lookahead != *c) {
      return false;
    }
    lexer->advance(lexer, false);
  }
  if (iswalnum(lexer->lookahead) || lexer->lookahead == '_' || lexer->lookahead == '$') {
    return false;
  }
  lexer->result_symbol = DEFINE;
  return true;
}
