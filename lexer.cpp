#include<iostream>
#include<lexer.h>
#include<common.h>
#include<unordered_map>
#include<sys/stat.h>
#include<string>
#include<vector>
using namespace std;

struct _bag bag;

lexer_error_log::lexer_error_log(){}

lexer_error_log::lexer_error_log(string lexeme,uint64_t line_number,uint64_t column_number)
{
this->lexeme=lexeme;
this->line_number=line_number;
this->column_number=column_number;
}

void lexer_error_log::add_error(lexer_error_log err)
{
errors.push_back(err);
}

void lexer_error_log::print_error()
{
for(auto err:errors)
{
string is_line_number_and_column_number_print=string("Line: ");
is_line_number_and_column_number_print+=to_string(err.line_number);
is_line_number_and_column_number_print+=string(": ");
is_line_number_and_column_number_print+=to_string(err.column_number+1);
is_line_number_and_column_number_print+=string(": ");
int len=is_line_number_and_column_number_print.length();
cerr<<is_line_number_and_column_number_print;
FILE *file;
file=fopen(bag.file_name.c_str(),"r");
fseek(file,bag.line_starts_at_vector[err.line_number-1],SEEK_SET);
char ch;
while(1)
{
ch=fgetc(file);
if(feof(file)||ch=='\n')break;
cerr<<ch;
}
fclose(file);
cerr<<endl;
for(int i=0;i<err.column_number+len;++i)cerr<<' ';
cerr<<"^ Error"<<endl<<endl;
}
}

int lexer_error_log::has_log()
{
return errors.size();
}

token::token(string lexeme,string literal,token_type type,uint64_t line_number,uint64_t column_number)
{
this->lexeme=lexeme;
this->literal=literal;
this->type=type;
this->line_number=line_number;
this->column_number=column_number;
}

bool is_alpha(char ptr)
{
return ((ptr>='a' && ptr<='z') || (ptr>='A' && ptr<='Z'));
}

bool is_and_operator(char *buf,uint64_t index)
{
return (buf[index+1]=='n' && buf[index+2]=='d' && !is_alpha(buf[index+3]) && buf[index+3]!='_');
}

bool is_or_operator(char *buf,uint64_t index)
{
return (buf[index+1]=='r' && !is_alpha(buf[index+2]) && buf[index+2]!='_');
}

int lex_it()
{
const char *filename=bag.file_name.c_str();
if(!filename)return EXIT_FAILURE;
struct stat s;
if(stat(filename,&s)<0)
{
cerr<<filename<<" does not exists,cannot be lex it"<<endl;
return EXIT_FAILURE;
}
FILE *file=fopen(filename,"rb");
if(!file)
{
cerr<<"File cannot be opened,cannot lex it"<<endl;
return EXIT_FAILURE;
}

char *buffer;
buffer=(char*)malloc(sizeof(char)*(s.st_size+1));
if(!buffer)
{
fclose(file);
cerr<<"Low Memory,cannot be lex it"<<endl;
return EXIT_FAILURE;
}

buffer[s.st_size]='\0';

vector<token>&tokens=bag.tokens;
lexer_error_log &err_log=bag.err_log;
vector<uint64_t>&line_starts_at_vector=bag.line_starts_at_vector;

line_starts_at_vector.push_back(0);
uint64_t bytes_fetched;
uint64_t bytes_remmaining_to_read=s.st_size;
char *ptr;
ptr=buffer;
while(bytes_remmaining_to_read>0)
{
bytes_fetched=fread(ptr,sizeof(char),CHUNK_SIZE,file);
bytes_remmaining_to_read-=bytes_fetched;
ptr+=bytes_fetched;
}
fclose(file);

unordered_map<string,token_type>keywords;
keywords.insert({"if",KEYWORD_IF});
keywords.insert({"elif",KEYWORD_ELIF});
keywords.insert({"endif",KEYWORD_ENDIF});
keywords.insert({"else",KEYWORD_ELSE});
keywords.insert({"do",KEYWORD_DO});
keywords.insert({"enddo",KEYWORD_ENDDO});
keywords.insert({"print",KEYWORD_PRINT});
keywords.insert({"return",KEYWORD_RETURN});
keywords.insert({"break",KEYWORD_BREAK});
keywords.insert({"continue",KEYWORD_CONTINUE});
keywords.insert({"while",KEYWORD_WHILE});
keywords.insert({"then",KEYWORD_THEN});

uint64_t line_number=1;
uint64_t current=0;
uint64_t start=0;
uint64_t column_number=0;
char ch;
string word;
string literal;
string err_string;
uint64_t buffer_size=s.st_size;
bool analyzed_for_and_token;
while(current<buffer_size)
{
analyzed_for_and_token=false;
switch(buffer[current])
{
case '(' : tokens.push_back(token(string(buffer+start,current-start+1),"",OPEN_ROUND_BRACKET,line_number,column_number));
           start=++current;
           ++column_number;
           break;

case ')' : tokens.push_back(token(string(buffer+start,current-start+1),"",CLOSE_ROUND_BRACKET,line_number,column_number));
           start=++current;
           ++column_number;
           break;

case '+' : tokens.push_back(token(string(buffer+start,current-start+1),"",OPERATOR_ADD,line_number,column_number));
           start=++current;
           ++column_number;
           break;

case '-' : tokens.push_back(token(string(buffer+start,current-start+1),"",OPERATOR_SUBTRACT,line_number,column_number));
           start=++current;
           ++column_number;
           break;

case '*' : tokens.push_back(token(string(buffer+start,current-start+1),"",OPERATOR_MULTIPLY,line_number,column_number));
           start=++current;
           ++column_number;
           break;

case '/' : tokens.push_back(token(string(buffer+start,current-start+1),"",OPERATOR_DIVIDE,line_number,column_number));
           start=++current;
           ++column_number;
           break;

case '=' : if(current<buffer_size-1 && buffer[current+1]=='=')
           {
             tokens.push_back(token(string(buffer+start,current-start+2),"",OPERATOR_EQUAL_TO,line_number,column_number));       
             current+=2;
             start=current;
             column_number+=2;
             break;
           }
          tokens.push_back(token(string(buffer+start,current-start+1),"",OPERATOR_ASSIGNMENT,line_number,column_number));
          start=++current;
          ++column_number;
          break;

case '<' : if(current<buffer_size-1 && buffer[current+1]=='=')
           {
             tokens.push_back(token(string(buffer+start,current-start+2),"",OPERATOR_LESS_THAN_EQUAL_TO,line_number,column_number));
             current+=2;
             start=current;
             column_number+=2;
             break;
           }
          if(current<buffer_size-1 && buffer[current+1]=='>')
           {
             tokens.push_back(token(string(buffer+start,current-start+2),"",OPERATOR_NOT_EQUAL_TO,line_number,column_number));
           current+=2;
           start=current;
           column_number+=2;
           break;
           }
          tokens.push_back(token(string(buffer+start,current-start+1),"",OPERATOR_LESS_THAN,line_number,column_number));
          start=++current;
          ++column_number;
          break;

case '>' : if(current<buffer_size-1 && buffer[current+1]=='=')
            {
              tokens.push_back(token(string(buffer+start,current-start+2),"",OPERATOR_GREATER_THAN_EQUAL_TO,line_number,column_number));
            current+=2;
            start=current;
            column_number+=2;
            break;
            }
           tokens.push_back(token(string(buffer+start,current-start+1),"",OPERATOR_LESS_THAN,line_number,column_number)); 
           start=++current;
           ++column_number;
           break;

case '0' :
case '1' :
case '2' :
case '3' :
case '4' :
case '5' :
case '6' :
case '7' :
case '8' :
case '9' :
          for(++current;current<buffer_size && (buffer[current]>='0' && buffer[current]<='9');++current);
          if(buffer[current]=='.')
          {
           for(++current;current<buffer_size && (buffer[current]>='0' && buffer[current]<='9');++current);
          }
         literal=string(buffer+start,current-start);
         tokens.push_back(token(literal,literal,NUMBER,line_number,column_number));
         start=current;
         column_number+=literal.length();  
         break;

case '\r': 
           start=++current;
           break;

case ' ' : 
           start=++current;
           ++column_number;
           break;

case '\n' : 
            ++line_number;
            column_number=0;
            start=++current;     
            line_starts_at_vector.push_back(current);
            break;

case 'a' : if(is_and_operator(buffer,current))
           {
             tokens.push_back(token(string(buffer+start,current-start+3),"",OPERATOR_AND,line_number,column_number));
             current+=3;
             start=current;
             column_number+=3;
             break;
           }
           else
           {
            analyzed_for_and_token=true;
           }

case 'o' :if(!analyzed_for_and_token && is_or_operator(buffer,current))
           {
             tokens.push_back(token(string(buffer+start,current-start+2),"",OPERATOR_OR,line_number,column_number));
             current+=2;
             start=current;
             column_number+=2;
             break;
           }

default : ch=buffer[current];
          if((ch>='a' && ch<='z') || (ch>='A' && ch<='Z') || (ch=='_'))
            {   ++current;
               if(current<buffer_size)ch=buffer[current];
              for(++current;current<buffer_size && ((ch>='a' && ch<='z')||(ch>='A' && ch<='Z')||(ch=='_'));++current)
                {
                  if(current<buffer_size)ch=buffer[current];
                }
          --current;
          word=string(buffer+start,current-start);
          auto iter=keywords.find(word);
          if(iter==keywords.end())
            {
              tokens.push_back(token(word,word,IDENTIFIER,line_number,column_number));
            }
          else
            {
             tokens.push_back(token(word,"",iter->second,line_number,column_number));
            }
          start=current;
          column_number+=word.length();
          break;
            }
         
         if(ch=='"')
          {
            for(++current;current<buffer_size && buffer[current]!='"';++current);
            if(current==buffer_size)
              {
                   err_string=string("Line : ");
                   err_string+=to_string(line_number);
                   err_string+=string(" : ( unexpected end of line )");
                   cerr<<err_string<<endl;
              }
            else
              {
                tokens.push_back(token(string(buffer+start,current-start+1),"",STRING,line_number,column_number));
              }
             start=++current;
             column_number=current-start+1;
             break;
          }
        err_log.add_error(lexer_error_log(string(buffer+start,current+start+1),line_number,column_number));
        start=++current;
        ++column_number;
}
}
cout<<"=== Error ==="<<endl;
err_log.print_error();
free(buffer);
return EXIT_SUCCESS;
}
