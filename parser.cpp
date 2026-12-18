#include<vector>
#include<unordered_set>
#include<common.h>
#include<lexer.h>
#include<iostream>
#include<string>
using namespace std;

int round_bracket_counter;
struct assignment_production_rule_node
{
unordered_set<token_type>allowed_token_types;
bool is_end_with_this;
bool is_optional;
int next;
int next_if_token_matches;
};

struct production_rules
{
vector<assignment_production_rule_node>assignment_prules_vector;
};

struct production_rules prules;

void create_assignment_prule_vector()
{
vector<assignment_production_rule_node>&v=prules.assignment_prules_vector;
assignment_production_rule_node n1;
n1.allowed_token_types.insert(IDENTIFIER);
n1.next=1;
n1.is_end_with_this=false;
n1.is_optional=false;
v.push_back(n1);

assignment_production_rule_node n2;
n2.allowed_token_types.insert(OPERATOR_ASSIGNMENT);
n2.next=2;
n2.is_end_with_this=false;
n2.is_optional=false;
v.push_back(n2);

assignment_production_rule_node n3;
n3.allowed_token_types.insert(OPERATOR_ADD);
n3.allowed_token_types.insert(OPERATOR_SUBTRACT);
n3.allowed_token_types.insert(OPEN_ROUND_BRACKET);
n3.allowed_token_types.insert(CLOSE_ROUND_BRACKET);
n3.next=3;
n3.next_if_token_matches=4;
n3.is_optional=true;
n3.is_end_with_this=false;
v.push_back(n3);

assignment_production_rule_node n4;
n4.allowed_token_types.insert(NUMBER);
n4.allowed_token_types.insert(STRING);
n4.allowed_token_types.insert(IDENTIFIER);
n4.allowed_token_types.insert(OPEN_ROUND_BRACKET);
n4.allowed_token_types.insert(CLOSE_ROUND_BRACKET);
n4.next=5;
n4.is_optional=false;
n4.is_end_with_this=true;
v.push_back(n4);

assignment_production_rule_node n5;
n5.allowed_token_types.insert(NUMBER);
n5.allowed_token_types.insert(IDENTIFIER);
n5.allowed_token_types.insert(OPEN_ROUND_BRACKET);
n5.allowed_token_types.insert(CLOSE_ROUND_BRACKET);
n5.next=5;
n5.is_optional=false;
n5.is_end_with_this=true;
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
n6.is_optional=false;
n6.is_end_with_this=false;
v.push_back(n6);
round_bracket_counter=0;
}

void create_prules()
{
create_assignment_prule_vector();
}

int validate_assignment_production_rule(uint64_t &index)
{
vector<token>&tokens=bag.tokens;
uint64_t idx;
idx=index;
auto chain=prules.assignment_prules_vector;
auto token_size=tokens.size();
auto line_number=tokens[idx].line_number;
uint64_t i,last_i;
i=0;
bool correct;
bool is_first_time;
int err_line_len,j;
bool is_round_bracket_counter_check;
while(idx<token_size && tokens[idx].line_number==line_number)
{
is_round_bracket_counter_check=true;
correct=true;
if(chain[i].allowed_token_types.find(tokens[idx].type)==chain[i].allowed_token_types.end())
{
if(chain[i].is_optional)
{
i=chain[i].next;
continue;
}
correct=false;
}

if(round_bracket_counter>1 && idx+1==token_size)
{
is_round_bracket_counter_check=false;
correct=false;
}
if(tokens[idx].lexeme=="(" && is_round_bracket_counter_check)
{
++round_bracket_counter;
if(chain[i].allowed_token_types.contains(tokens[idx].type))
{
++idx;
continue;
}
correct=false;
}

if(tokens[idx].lexeme==")" && is_round_bracket_counter_check)
{
--round_bracket_counter;
if(round_bracket_counter>=0 && chain[i].allowed_token_types.contains(tokens[idx].type))
{
++idx;
continue;
}
correct=false;
}

if(correct==false)
{
string print_line=string("Line ");
print_line+=to_string(tokens[idx].line_number);
print_line+=string(": ");
print_line+=to_string(tokens[idx].column_number);
print_line+=string(": ");
uint64_t line_len=print_line.length();
vector<uint64_t>&line_starts_at_vector=bag.line_starts_at_vector;
FILE *file=fopen(bag.file_name.c_str(),"rb");
fseek(file,line_starts_at_vector[tokens[idx].line_number-1],SEEK_SET);
char c;
cerr<<print_line;
while(true)
{
c=fgetc(file);
if(feof(file)||c=='\n')break;
cerr<<c;
}
fclose(file);
cerr<<endl;
for(j=0;j<tokens[idx].column_number+line_len;++j)cerr<<' ';
if(!is_round_bracket_counter_check)
{
cerr<<" ";
cerr<<"^ ";
cerr<<")";
}
else
{
cerr<<"^ ";
is_first_time=true;
cerr<<"expected ";
for(auto tk:chain[i].allowed_token_types)
{
if(tk==OPEN_ROUND_BRACKET || tk==CLOSE_ROUND_BRACKET)continue;
if(!is_first_time)cerr<<" or ";
if(tk==IDENTIFIER)cerr<<"identifier";
else if(tk==STRING)cerr<<"string";
else if(tk==NUMBER)cerr<<"number";
else if(tk==OPERATOR_ADD)cerr<<"+";
else if(tk==OPERATOR_SUBTRACT)cerr<<"-";
else if(tk==OPERATOR_MULTIPLY)cerr<<"*";
else if(tk==OPERATOR_DIVIDE)cerr<<"/";
else if(tk==OPERATOR_AND)cerr<<"[and]";
else if(tk==OPERATOR_OR)cerr<<"[or]";
else if(tk==OPEN_ROUND_BRACKET)cerr<<"(";
else if(tk==CLOSE_ROUND_BRACKET)cerr<<")";
else if(tk==OPERATOR_ASSIGNMENT)cerr<<"=";
is_first_time=false;
}
cerr<<endl;
if(chain[i].is_optional)
{
i=chain[i].next;
continue;
}
return EXIT_FAILURE;
}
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
if(!chain[last_i].is_end_with_this)
{
cerr<<"unexpected end of line"<<endl;
return EXIT_FAILURE;
}
cout<<round_bracket_counter<<endl;
return EXIT_SUCCESS;
}


int main(int argc,char *argv[])
{
if(argc<=1)
{
cout<<"Usage:[parser.out  sourcefilename]"<<endl;
return EXIT_FAILURE;
}
bag.file_name=string(argv[1]);
uint64_t exit_code;
exit_code=lex_it();
if(exit_code==EXIT_FAILURE)return EXIT_FAILURE;
vector<token>&tokens=bag.tokens;
lexer_error_log &err_log=bag.err_log;
if(err_log.has_log())
{
cout<<"=========="<<endl;
cout<<"ERROR"<<endl;
cout<<"---------"<<endl;
err_log.print_error();
cout<<"---------"<<endl;
return EXIT_FAILURE;
}
create_prules();
cout<<"========="<<endl;
cout<<"TOKEN"<<endl;
cout<<"-------"<<endl;
for(auto tk:tokens)
{
cout<<"Line "<<tk.line_number<<": ("<<tk.lexeme<<")"<<endl;
}
cout<<"-------"<<endl;
uint64_t index=0;
uint64_t line_number=1;
auto sz=tokens.size();
while(index<sz)
{
if(tokens[index].line_number!=line_number)
{
++line_number;
continue;
}
switch(tokens[index].type)
{
case IDENTIFIER :if(validate_assignment_production_rule(index)==EXIT_FAILURE)
                 {
                    exit(EXIT_FAILURE);
                 } 

default :
break;
}
while(index<sz && tokens[index].line_number==line_number)++index;
++line_number;
}
return EXIT_SUCCESS;
}


