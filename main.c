#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 100

static bool isDelimiter(char chr) {
  return (chr == ' ' || chr == '+' || chr == '-' || chr == '*' || chr == '/' ||
          chr == ',' || chr == ';' || chr == '%' || chr == '>' || chr == '<' ||
          chr == '=' || chr == '(' || chr == ')' || chr == '[' || chr == ']' ||
          chr == '{' || chr == '}');
}

static bool isOperator(char chr) {
  return (chr == '+' || chr == '-' || chr == '*' || chr == '/' || chr == '>' ||
          chr == '<' || chr == '=');
}

static bool isValidIdentifier(const char *str) {
  return (str[0] != '0' && str[0] != '1' && str[0] != '2' && str[0] != '3' &&
          str[0] != '4' && str[0] != '5' && str[0] != '6' && str[0] != '7' &&
          str[0] != '8' && str[0] != '9' && !isDelimiter(str[0]));
}

static bool isKeyword(const char *str) {
  const char *keywords[] = {
      "auto",     "break",  "case",    "char",   "const",    "continue",
      "default",  "do",     "double",  "else",   "enum",     "extern",
      "float",    "for",    "goto",    "if",     "int",      "long",
      "register", "return", "short",   "signed", "sizeof",   "static",
      "struct",   "switch", "typedef", "union",  "unsigned", "void",
      "volatile", "while"};
  for (size_t i = 0; i < sizeof(keywords) / sizeof(keywords[0]); i++) {
    if (strcmp(str, keywords[i]) == 0) {
      return true;
    }
  }
  return false;
}

static bool isInteger(const char *str) {
  if (str == NULL || *str == '\0') {
    return false;
  }
  int i = 0;
  while (isdigit(str[i])) {
    i++;
  }
  return str[i] == '\0';
}

static char *getSubstring(const char *str, int start, int end) {
  int subLength = end - start + 1;
  char *subStr = malloc((size_t)(subLength + 1));
  if (subStr == NULL) {
    return NULL;
  }
  strncpy(subStr, str + start, subLength);
  subStr[subLength] = '\0';
  return subStr;
}

static int lexicalAnalyzer(const char *input) {
  int left = 0, right = 0;
  int len = strlen(input);

  while (right < len && left <= right) {
    if (!isDelimiter(input[right]))
      right++;

    if (isDelimiter(input[right]) && left == right) {
      if (isOperator(input[right]))
        printf("Token: Operator, Value: %c\n", input[right]);

      right++;
      left = right;
    } else if ((isDelimiter(input[right]) && left != right) ||
               (right == len && left != right)) {
      char *subStr = getSubstring(input, left, right - 1);
      if (subStr == NULL) {
        perror("malloc");
        return EXIT_FAILURE;
      }

      if (isKeyword(subStr))
        printf("Token: Keyword, Value: %s\n", subStr);

      else if (isInteger(subStr))
        printf("Token: Integer, Value: %s\n", subStr);

      else if (isValidIdentifier(subStr) && !isDelimiter(input[right - 1]))
        printf("Token: Identifier, Value: %s\n", subStr);

      else if (!isValidIdentifier(subStr) && !isDelimiter(input[right - 1]))
        printf("Token: Unidentified, Value: %s\n", subStr);
      left = right;
      free(subStr);
    }
  }
  return 0;
}

int main(void) {
  char lex_input[MAX_LENGTH];
  printf("Enter an expression (Ctrl+C to exit):\n");

  while (fgets(lex_input, sizeof(lex_input), stdin) != NULL) {
    size_t inputLength = strlen(lex_input);
    if (inputLength > 0 && lex_input[inputLength - 1] == '\n') {
      lex_input[--inputLength] = '\0';
    } else {
      int nextChar = getchar();
      if (nextChar != '\n' && nextChar != EOF) {
        while (nextChar != '\n' && nextChar != EOF) {
          nextChar = getchar();
        }
        fprintf(stderr, "Input exceeds the maximum length of %d characters.\n",
                MAX_LENGTH - 1);
        return EXIT_FAILURE;
      }
    }

    printf("For Expression \"%s\":\n", lex_input);
    if (lexicalAnalyzer(lex_input) != EXIT_SUCCESS) {
      return EXIT_FAILURE;
    }
    printf(" \n");
  }

  if (ferror(stdin)) {
    perror("fgets");
    return EXIT_FAILURE;
  }

  return EXIT_SUCCESS;
}
