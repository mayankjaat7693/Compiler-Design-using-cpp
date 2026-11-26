#ifndef _COMMON_
#define _COMMON_
#include<string>
#include<vector>
#include<cstdint>
#include<iostream>
using namespace std;
#define CHUNK_SIZE 65355
#define false 0
#define true 1


class lexer_error_log
{
private:
vector<lexer_error_log>errors;
public :
string lexeme;
uint64_t line_number;
uint64_t column_number;
lexer_error_log();
lexer_error_log(string lexeme,uint64_t line_number,uint64_t column_number);
void add_error(const lexer_error_log &err_log);
void print_error();
int has_log();
};

typedef enum _token_type_enum_
{
NUMBER,
STRING,
IDENTIFIER,
OPEN_ROUND_BRACKET,
CLOSE_ROUND_BRACKET,
OPERATOR_ADD,
OPERATOR_SUBTRACT,
OPERATOR_MULTIPLY,
OPERATOR_DIVIDE,
OPERATOR_AND,
OPERATOR_OR,
OPERATOR_ASSIGNMENT,
OPERATOR_EQUAL_TO_EQUAL_TO,
OPERATOR_GREATER_THAN,
OPERATOR_GREATER_THAN_EQUAL_TO,
OPERATOR_LESS_THAN,
OPERATOR_LESS_THAN_EQUAL_TO,
OPERATOR_NOT_EQUAL_TO,
KEYWORD_PRINT,
KEYWORD_IF,
KEYWORD_ENDIF,
KEYWORD_ELIF,
KEYWORD_ELSE,
KEYWORD_DO,
KEYWORD_ENDDO,
KEYWORD_THEN,
KEYWORD_WHILE,
KEYWORD_BREAK,
KEYWORD_CONTINUE,
KEYWORD_RETURN
}token_type;

class token
{
public :
uint64_t line_number;
uint64_t column_number;
string lexeme;
string literal;
token_type type;
token(string lexeme,string literal,token_type type,uint64_t line_number,uint64_t column_number);
};

struct _bag
{
string file_name;
vector<uint64_t>line_starts_at_vector;
vector<token>tokens;
lexer_error_log err_log;
};

extern struct _bag bag;
#endif
