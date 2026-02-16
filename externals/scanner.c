// SPDX-FileCopyrightText: 2025 2025 Will Reed <wreed@disroot.org>
//
// SPDX-License-Identifier: LGPL-3.0-or-later

#include <tree_sitter/parser.h>
#include <wctype.h>
#include <string.h>
#include <stdio.h>

enum TokenType {
  HEREDOC_START,
  HEREDOC_CONTENT,
  HEREDOC_END
};

typedef struct {
  char delimiter[256];
  int delimiter_len;
  bool in_heredoc;
} Scanner;

void *tree_sitter_ucl_external_scanner_create() {
  Scanner *scanner = (Scanner *)calloc(1, sizeof(Scanner));
  scanner->in_heredoc = false;
  scanner->delimiter_len = 0;
  return scanner;
}

void tree_sitter_ucl_external_scanner_destroy(void *payload) {
  Scanner *scanner = (Scanner *)payload;
  free(scanner);
}

unsigned tree_sitter_ucl_external_scanner_serialize(
  void *payload,
  char *buffer
) {
  Scanner *scanner = (Scanner *)payload;
  buffer[0] = scanner->in_heredoc ? 1 : 0;
  buffer[1] = (char)scanner->delimiter_len;
  if (scanner->delimiter_len > 0 && scanner->delimiter_len < 254) {
    memcpy(&buffer[2], scanner->delimiter, scanner->delimiter_len);
    return scanner->delimiter_len + 2;
  }
  return 2;
}

void tree_sitter_ucl_external_scanner_deserialize(
  void *payload,
  const char *buffer,
  unsigned length
) {
  Scanner *scanner = (Scanner *)payload;
  scanner->in_heredoc = false;
  scanner->delimiter_len = 0;
  
  if (length >= 2) {
    scanner->in_heredoc = buffer[0] == 1;
    scanner->delimiter_len = (int)buffer[1];
    if (scanner->delimiter_len > 0 && scanner->delimiter_len < 254 && length >= 2 + scanner->delimiter_len) {
      memcpy(scanner->delimiter, &buffer[2], scanner->delimiter_len);
      scanner->delimiter[scanner->delimiter_len] = '\0';
    }
  }
}

static bool is_uppercase(int32_t c) {
  return c >= 'A' && c <= 'Z';
}

static void advance(TSLexer *lexer) {
  lexer->advance(lexer, false);
}

static bool check_delimiter_line(TSLexer *lexer, const char *delimiter, int delimiter_len) {
  // Check if current position matches the delimiter
  for (int i = 0; i < delimiter_len; i++) {
    if (lexer->lookahead != delimiter[i]) {
      return false;
    }
    advance(lexer);
  }
  
  // Check if delimiter is alone on the line
  while (lexer->lookahead == ' ' || lexer->lookahead == '\t') {
    advance(lexer);
  }
  
  return (lexer->lookahead == '\n' || lexer->lookahead == '\0' || lexer->lookahead == ';');
}

bool tree_sitter_ucl_external_scanner_scan(
  void *payload,
  TSLexer *lexer,
  const bool *valid_symbols
) {
  Scanner *scanner = (Scanner *)payload;

  // HEREDOC_START: <<DELIMITER
  if (valid_symbols[HEREDOC_START] && !scanner->in_heredoc) {
    // Skip leading whitespace
    while (lexer->lookahead == ' ' || lexer->lookahead == '\t') {
      lexer->advance(lexer, true);
    }
    
    if (lexer->lookahead != '<') return false;
    advance(lexer);
    if (lexer->lookahead != '<') return false;
    advance(lexer);
    
    // Read the delimiter (must be uppercase only)
    scanner->delimiter_len = 0;
    while (is_uppercase(lexer->lookahead) && scanner->delimiter_len < 255) {
      scanner->delimiter[scanner->delimiter_len++] = (char)lexer->lookahead;
      advance(lexer);
    }
    
    if (scanner->delimiter_len == 0) return false;
    scanner->delimiter[scanner->delimiter_len] = '\0';
    
    // Skip the rest of the line
    while (lexer->lookahead != '\n' && lexer->lookahead != '\0') {
      advance(lexer);
    }
    if (lexer->lookahead == '\n') {
      advance(lexer);
    }
    
    scanner->in_heredoc = true;
    lexer->mark_end(lexer);
    lexer->result_symbol = HEREDOC_START;
    return true;
  }

  // When in heredoc, check for END first, then CONTENT
  if (scanner->in_heredoc && scanner->delimiter_len > 0) {
    
    // HEREDOC_END: Check if we're at the closing delimiter
    if (valid_symbols[HEREDOC_END]) {
      if (check_delimiter_line(lexer, scanner->delimiter, scanner->delimiter_len)) {
        lexer->mark_end(lexer);
        lexer->result_symbol = HEREDOC_END;
        scanner->in_heredoc = false;
        scanner->delimiter_len = 0;
        return true;
      }
    }
    
    // HEREDOC_CONTENT: Collect lines until we hit the delimiter
    if (valid_symbols[HEREDOC_CONTENT]) {
      bool has_content = false;
      
      while (true) {
        // Check if we're at the start of the delimiter line
        if (lexer->lookahead == scanner->delimiter[0]) {
          // Mark end before checking delimiter
          if (has_content) {
            lexer->mark_end(lexer);
          }
          
          // Try to match delimiter
          bool matches = true;
          TSLexer saved_lexer = *lexer;
          
          for (int i = 0; i < scanner->delimiter_len; i++) {
            if (lexer->lookahead != scanner->delimiter[i]) {
              matches = false;
              break;
            }
            advance(lexer);
          }
          
          if (matches) {
            // Check if it's alone on the line
            while (lexer->lookahead == ' ' || lexer->lookahead == '\t') {
              advance(lexer);
            }
            
            if (lexer->lookahead == '\n' || lexer->lookahead == '\0' || lexer->lookahead == ';') {
              // This is the closing delimiter
              if (has_content) {
                lexer->result_symbol = HEREDOC_CONTENT;
                return true;
              }
              // No content before delimiter
              return false;
            }
          }
          
          // Not the delimiter, restore and continue
          *lexer = saved_lexer;
        }
        
        if (lexer->lookahead == '\0') {
          // EOF before closing delimiter
          if (has_content) {
            lexer->mark_end(lexer);
            lexer->result_symbol = HEREDOC_CONTENT;
            return true;
          }
          return false;
        }
        
        advance(lexer);
        has_content = true;
      }
    }
  }

  return false;
}
