#ifndef __COMMON__
#define __COMMON__
#include<vector>
#include<cstdint>
#include<string>
#include<iostream>
#define CHUNK_SIZE 65355
#define true 1
#define false 0
using namespace std;

class lexer_error_log
{
private :
vector<lexer_error_log>errors;
public :
string lexeme;
uint64_t line_number;
uint64_t column_number;
lexer_error_log();
lexer_error_log(string lexeme,uint64_t line_number,uint64_t column_number);
void add_error(lexer_error_log err);
void print_error();
int has_log();
};

typedef enum lexer_token_type_enum
{
IDENTIFIER,
STRING,
NUMBER,
OPEN_ROUND_BRACKET,
CLOSE_ROUND_BRACKET,
OPERATOR_ADD,
OPERATOR_SUBTRACT,
OPERATOR_MULTIPLY,
OPERATOR_DIVIDE,
OPERATOR_ASSIGNMENT,
OPERATOR_EQUAL_TO,
OPERATOR_GREATER_THAN,
OPERATOR_LESS_THAN,
OPERATOR_GREATER_THAN_EQUAL_TO,
OPERATOR_LESS_THAN_EQUAL_TO,
OPERATOR_NOT_EQUAL_TO,
OPERATOR_AND,
OPERATOR_OR,
KEYWORD_IF,
KEYWORD_ELSE,
KEYWORD_ELIF,
KEYWORD_ENDIF,
KEYWORD_THEN,
KEYWORD_WHILE,
KEYWORD_DO,
KEYWORD_ENDDO,
KEYWORD_BREAK,
KEYWORD_RETURN,
KEYWORD_CONTINUE,
KEYWORD_PRINT
}token_type;

class token
{
public :
string lexeme;
string literal;
token_type type;
uint64_t line_number;
uint64_t column_number;
token(string lexeme,string literal,token_type type,uint64_t line_number,uint64_t column);
};

struct _bag
{
vector<token>tokens;
vector<uint64_t>line_starts_at_vector;
string file_name;
lexer_error_log err_log;
};

extern struct _bag bag;
#endif

