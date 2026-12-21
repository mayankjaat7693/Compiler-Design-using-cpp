#include<common.h>
#include<lexer.h>
#include<iostream>
#include<vector>
#include<string>
#include<unordered_set>
#include<cstdint>
#include<string.h>
using namespace std;
struct assignment_production_rule_node
{
unordered_set<token_type>allowed_token_types;
int next;
int next_if_token_matches;
bool can_end_with_this;
bool is_optional;
};

struct assignment_production_rule
{
vector<assignment_production_rule_node>assignment_prule_vector;
};

struct assignment_production_rule prule;

void create_assignment_prule_vector()
{
auto &v=prule.assignment_prule_vector;
assignment_production_rule_node n1;
n1.allowed_token_types.insert(IDENTIFIER);
n1.next=1;
n1.is_optional=false;
n1.can_end_with_this=false;
v.push_back(n1);

assignment_production_rule_node n2;
n2.allowed_token_types.insert(OPERATOR_ASSIGNMENT);
n2.next=2;
n2.is_optional=false;
n2.can_end_with_this=false;
v.push_back(n2);

assignment_production_rule_node n3;
n3.allowed_token_types.insert(OPERATOR_ADD);
n3.allowed_token_types.insert(OPERATOR_SUBTRACT);
n3.allowed_token_types.insert(OPEN_ROUND_BRACKET);
n3.next=3;
n3.next_if_token_matches=4;
n3.is_optional=true;
n3.can_end_with_this=false;
v.push_back(n3);

assignment_production_rule_node n4;
n4.allowed_token_types.insert(IDENTIFIER);
n4.allowed_token_types.insert(STRING);
n4.allowed_token_types.insert(NUMBER);
n4.allowed_token_types.insert(OPEN_ROUND_BRACKET);
n4.allowed_token_types.insert(CLOSE_ROUND_BRACKET);
n4.next=5;
n4.can_end_with_this=true;
n4.is_optional=false;
v.push_back(n4);

assignment_production_rule_node n5;
n5.allowed_token_types.insert(IDENTIFIER);
n5.allowed_token_types.insert(NUMBER);
n5.allowed_token_types.insert(CLOSE_ROUND_BRACKET);
n5.allowed_token_types.insert(OPEN_ROUND_BRACKET);
n5.next=5;
n5.can_end_with_this=true;
n5.is_optional=false;
v.push_back(n5);

assignment_production_rule_node n6;
n6.allowed_token_types.insert(OPERATOR_AND);
n6.allowed_token_types.insert(OPERATOR_OR);
n6.allowed_token_types.insert(OPERATOR_ADD);
n6.allowed_token_types.insert(OPERATOR_SUBTRACT);
n6.allowed_token_types.insert(OPERATOR_MULTIPLY);
n6.allowed_token_types.insert(OPERATOR_DIVIDE);
n6.allowed_token_types.insert(OPERATOR_ASSIGNMENT);
n6.allowed_token_types.insert(CLOSE_ROUND_BRACKET);
n6.next=2;
n6.can_end_with_this=false;
n6.is_optional=false;
v.push_back(n6);
}

void create_prules()
{
create_assignment_prule_vector();
}

int validate_assignment_production_rule(uint64_t &index)
{
vector<token>&tokens=bag.tokens;
uint64_t idx=index;
uint64_t line_number=tokens[idx].line_number;
auto chain=prule.assignment_prule_vector;
auto size=tokens.size();
bool correct;
uint64_t i,last_i;
i=0;
bool is_first_time;
int bracket_counter=0;
bool is_bracket_counter_check;

while(idx<size && tokens[idx].line_number==line_number)
{
cout<<i<<endl;
correct=true;
is_bracket_counter_check=true;
if(idx+1==size && tokens[idx].lexeme!=")" && bracket_counter>0)
{
is_bracket_counter_check=false;
correct=false;
}
if(is_bracket_counter_check && chain[i].allowed_token_types.find(tokens[idx].type)==chain[i].allowed_token_types.end())
{
if(is_bracket_counter_check && chain[i].is_optional)
{
i=chain[i].next;
continue;
}
correct=false;
}
if(is_bracket_counter_check && tokens[idx].lexeme=="(")
{
if(bracket_counter>=0)
{
++bracket_counter;
++idx;
continue;
}
correct=false;
is_bracket_counter_check=false;
}

if(is_bracket_counter_check && tokens[idx].lexeme==")")
{
if(bracket_counter>0)
{
--bracket_counter;
++idx;
continue;
}
correct=false;
}

if(!correct)
{
string head=string("Line :");
head+=to_string(line_number);
head+=string(": ");
head+=to_string(tokens[idx].column_number);
head+=string(": ");
int len=head.length();
cerr<<head;
FILE *file=fopen(bag.file_name.c_str(),"rb");
fseek(file,bag.line_starts_at_vector[line_number-1],SEEK_SET);
char ch;
while(1)
{
ch=fgetc(file);
if(feof(file)||ch=='\n')break;
cerr<<ch;
}
cerr<<endl;
if(!is_bracket_counter_check)
{
len+=tokens[idx].lexeme.length();
for(int i=0;i<tokens[idx].column_number+len;++i)cerr<<' ';
cerr<<"^ expected )";
}
else
{
for(int i=0;i<tokens[idx].column_number+len;++i)cerr<<' ';
cerr<<"^ expected ";
is_first_time=false;
for(auto tk:chain[i].allowed_token_types)
{
if(is_first_time)cerr<<" or ";
if(tk==OPEN_ROUND_BRACKET)cerr<<"(";
if(tk==OPERATOR_ADD)cerr<<"+";
if(tk==OPERATOR_SUBTRACT)cerr<<"-";
if(tk==OPERATOR_MULTIPLY)cerr<<"*";
if(tk==OPERATOR_DIVIDE)cerr<<"/";
if(tk==OPERATOR_AND)cerr<<"[and]";
if(tk==OPERATOR_OR)cerr<<"[or]";
if(tk==IDENTIFIER)cerr<<"Identifier";
if(tk==STRING)cerr<<"string";
if(tk==NUMBER)cerr<<"Number";
if(tk==OPERATOR_ASSIGNMENT)cerr<<"=";
is_first_time=true;
}
}
cerr<<endl;
if(chain[i].is_optional)
{
i=chain[i].next;
continue;
}
return EXIT_FAILURE;
}
last_i=i;
if(chain[i].is_optional)
{
i=chain[i].next_if_token_matches;
}
else
{
i=chain[i].next;
}
++idx;
}
if(!chain[last_i].can_end_with_this)
{
cerr<<"Unexpected end of line"<<endl;
return EXIT_FAILURE;
}
index=idx;
return EXIT_SUCCESS;
}

uint64_t validate_expression(uint64_t index,bool *success)
{
auto &tokens=bag.tokens;
token_type tok_tp;
auto size=tokens.size();
auto line_number=tokens[index].line_number;
uint64_t idx=index;
bool operand_expected=true;
bool if_previous_was_sign=false;
bool is_valid=true;
int bracket_counter=0;

while(idx<size && tokens[idx].line_number==line_number)
{
tok_tp=tokens[idx].type;
if(operand_expected)
{
if(tok_tp==OPERATOR_ADD || tok_tp==OPERATOR_SUBTRACT)
{
if(if_previous_was_sign)
{
cerr<<"invalid use sign"<<endl;
is_valid=false;
break;
}
if_previous_was_sign=true;
++idx;
continue;
}
if(tok_tp==NUMBER || tok_tp==IDENTIFIER)
{
if_previous_was_sign=false;
operand_expected=false;
++idx;
continue;
}
if(tok_tp==STRING)
{
if(if_previous_was_sign)
{
cerr<<"not use sign with string"<<endl;
is_valid=false;
break;
}
operand_expected=false;
if_previous_was_sign=false;
++idx;
continue;
}
if(tok_tp==OPEN_ROUND_BRACKET)
{
++bracket_counter;
++idx;
continue;
}
cerr<<"Keyword|Number|string|Identifier"<<endl;
is_valid=false;
break;
}//operand_expected if end
else
{
if(tok_tp==OPERATOR_ADD || tok_tp==OPERATOR_SUBTRACT || tok_tp==OPERATOR_MULTIPLY || tok_tp==OPERATOR_DIVIDE || tok_tp==OPERATOR_EQUAL_TO || tok_tp==OPERATOR_GREATER_THAN || tok_tp==OPERATOR_GREATER_THAN_EQUAL_TO || tok_tp==OPERATOR_LESS_THAN || tok_tp==OPERATOR_LESS_THAN_EQUAL_TO || tok_tp==OPERATOR_NOT_EQUAL_TO )
{
operand_expected=true;
++idx;
continue;
}
if(tok_tp==CLOSE_ROUND_BRACKET)
{
if(bracket_counter==0)
{
cerr<<"ROUND braket expected"<<endl;
is_valid=false;
break;
}
--bracket_counter;
++idx;
continue;
}
if(tok_tp==OPEN_ROUND_BRACKET)
{
cerr<<"Invalid pos to round bracket"<<endl;
is_valid=false;
break;
}
if(bracket_counter!=0)
{
cerr<<"Close bracket pending"<<endl;
is_valid=false;
break;
}
break;
}
}// while loops end here
if(is_valid && operand_expected)
{
cerr<<"operator expected"<<endl;
}
if(!is_valid)
{
cerr<<"invalid"<<endl;
}
if(success)*success=is_valid;
return idx;
}

uint64_t validate_if_statement(uint64_t &index)
{
auto &tokens=bag.tokens;
auto tokens_size=tokens.size();
if(index+1<tokens_size && tokens[index].line_number!=tokens[index+1].line_number || index+1==tokens_size)
{
cout<<"end of token after if"<<endl;
return EXIT_FAILURE;
}
bool success;
uint64_t stopped_at_last=validate_expression(index+1,&success);
if(!success)return EXIT_FAILURE;

if(stopped_at_last==tokens_size)
{
cout<<"then expected"<<endl;
return EXIT_FAILURE;
}
if(tokens[stopped_at_last].line_number!=tokens[index].line_number)
{
cout<<"line number changed"<<endl;
return EXIT_FAILURE;
}
if(tokens[stopped_at_last].type!=KEYWORD_THEN)
{
cout<<"Expected then"<<endl;
return EXIT_FAILURE;
}
if(tokens[stopped_at_last].line_number==tokens[stopped_at_last+1].line_number)
{
cout<<"after then more tocken on same line"<<endl;
return EXIT_FAILURE;
}
index=stopped_at_last+1;
return EXIT_SUCCESS;
}

uint64_t validate_one_word_line(uint64_t index)
{
auto &tokens=bag.tokens;
if(index+1==tokens.size())return EXIT_SUCCESS;
if(tokens[index].line_number==tokens[index+1].line_number)return EXIT_FAILURE;
++index;
return EXIT_SUCCESS;
}

uint64_t validate_do_statement(uint64_t &index)
{
auto &tokens=bag.tokens;
if(index+1==tokens.size()||(index+1<tokens.size() && tokens[index].line_number!=tokens[index+1].line_number))
{
return EXIT_FAILURE;
}
++index;
if(tokens[index].type!=KEYWORD_WHILE)
{
return EXIT_FAILURE;
}
if(index+1==tokens.size()||(index+1<tokens.size() && tokens[index].line_number!=tokens[index+1].line_number))
{
return EXIT_FAILURE;
}
++index;
bool success;
uint64_t stopped_at_last=validate_expression(index+1,&success);
if(!success)return EXIT_FAILURE;
if(stopped_at_last==tokens.size())return EXIT_FAILURE;
if(tokens[stopped_at_last].line_number==tokens[index].line_number)return EXIT_FAILURE;
index=stopped_at_last;
return EXIT_SUCCESS;
}

int main(int argc,char *argv[])
{
if(argc!=2)
{
cerr<<"Usage: [ parser.out  source_file ]"<<endl;
return EXIT_FAILURE; 
}
bag.file_name=argv[1];
int exit_code;
exit_code=lex_it();
if(exit_code==EXIT_FAILURE)return EXIT_FAILURE;
create_prules();
vector<token>&tokens=bag.tokens;
cout<<"=== TOKEN ==="<<endl;
for(auto tk:tokens)cout<<"Line: "<<tk.line_number<<": "<<tk.column_number<<": "<<"("<<tk.lexeme<<")"<<endl;
cout<<"======"<<endl;
uint64_t index=0;
uint64_t line_number=1;
uint64_t size=tokens.size();
while(index<size)
{
if(line_number!=tokens[index].line_number)
{
++line_number;
continue;
}
switch(tokens[index].type)
{
case IDENTIFIER : if(validate_assignment_production_rule(index)==EXIT_FAILURE)
                    {
                      exit(EXIT_FAILURE);
                    }
                    break;

case KEYWORD_IF : if(validate_if_statement(index)==EXIT_FAILURE)
                   {
                      exit(EXIT_FAILURE);
                   }
                    break;

case KEYWORD_DO : if(validate_do_statement(index)==EXIT_FAILURE);
                  {
                      exit(EXIT_FAILURE);
                  }
                   break;
case KEYWORD_ELIF :
case KEYWORD_ENDIF :
case KEYWORD_ENDDO :
case KEYWORD_BREAK :
case KEYWORD_CONTINUE :
                  if(validate_one_word_line(index)==EXIT_FAILURE)
                   {
                     exit(EXIT_FAILURE);
                   }
                  break;
default :
          break;
}
++line_number;
}

return EXIT_SUCCESS;
}
