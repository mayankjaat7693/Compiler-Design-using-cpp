#include<sys/stat.h>
#include<vector>
#include<unordered_map>
#include<string>
#include<iostream>
#include<common.h>
#include<lexer.h>
using namespace std;

void lexer_error_log::add_error(string err)
{
errors.push_back(err);
}
void lexer_error_log::print_error()
{
for(auto err:errors)
{
cout<<err<<endl;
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

struct _bag bag;

int lex_it()
{
const char *filename=bag.file_name.c_str();
vector<token>&tokens=bag.tokens;
lexer_error_log &err_log=bag.err_log;
vector<uint64_t>&line_starts_at_vector=bag.line_starts_at_vector;
if(filename==nullptr)return EXIT_FAILURE;
struct stat s;
if(stat(filename,&s)<0)
{
cout<<filename<<" does not exits,cannot lex it"<<endl;
return EXIT_FAILURE;
}
FILE *f;
f=fopen(filename,"rb");
if(!f)
{
cout<<"unable to open to file,cannot lex it"<<endl;
return EXIT_FAILURE;
}
char *buffer;
buffer=(char*)malloc(sizeof(char)*s.st_size);
if(!buffer)
{
cout<<"Low Memory"<<endl;
return EXIT_FAILURE;
}

char *ptr;
ptr=buffer;
uint64_t bytes_fetched;
uint64_t bytes_remaining_to_read=s.st_size;
uint64_t column_number=0;
line_starts_at_vector.push_back(0);
while(bytes_remaining_to_read>0)
{
bytes_fetched=fread(ptr,sizeof(char),CHUNK_SIZE,f);
bytes_remaining_to_read-=bytes_fetched;
ptr+=bytes_fetched;
}
unordered_map<string,token_type>keywords;
keywords.insert({"if",KEYWORD_IF});
keywords.insert({"elif",KEYWORD_ELIF});
keywords.insert({"endif",KEYWORD_ENDIF});
keywords.insert({"else",KEYWORD_ELSE});
keywords.insert({"return",KEYWORD_RETURN});
keywords.insert({"continue",KEYWORD_CONTINUE});
keywords.insert({"break",KEYWORD_BREAK});
keywords.insert({"then",KEYWORD_THEN});
keywords.insert({"do",KEYWORD_DO});
keywords.insert({"enddo",KEYWORD_ENDDO});
keywords.insert({"while",KEYWORD_WHILE});
keywords.insert({"print",KEYWORD_PRINT});
uint64_t line_number=1;
string literal;
string err_string;
string word;
bool or_flag;
char ch;
uint64_t current=0;
uint64_t start=0;
uint64_t buffer_size=s.st_size;

while(current<buffer_size)
{
or_flag=false;
switch(buffer[current])
{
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

case '=' : if(current<buffer_size-1 && (buffer[current+1]=='='))
            {  
              ++current;
              tokens.push_back(token(string(buffer+start,current-start+1),"",OPERATOR_EQUAL_TO_EQUAL_TO,line_number,column_number));
              start=++current;
              column_number+=current-start;
              break;        
            }
          tokens.push_back(token(string(buffer+start,current-start+1),"",OPERATOR_ASSIGNMENT,line_number,column_number));
            start=++current;
            ++column_number;
            break;
           
case '<' : if(current<buffer_size-1 && (buffer[current+1]=='='))
            {
              ++current;
              tokens.push_back(token(string(buffer+start,current-start+1),"",OPERATOR_LESS_THAN_EQUAL_TO,line_number,column_number));
             start=++current;
             column_number+=2;
             break;
            }
           if(current<buffer_size-1 && (buffer[current+1]=='>'))
             {
               ++current;
               tokens.push_back(token(string(buffer+start,current-start+1),"",OPERATOR_NOT_EQUAL_TO,line_number,column_number));
               start=++current;
               column_number+=2;
               break;
             }
           tokens.push_back(token(string(buffer+start,current-start+1),"",OPERATOR_LESS_THAN,line_number,column_number));
              start=++current;
              ++column_number;
              break;

case '>' : if(current<buffer_size-1 && (buffer[current+1]=='='))
            {
              ++current;
              tokens.push_back(token(string(buffer+start,current-start+1),"",OPERATOR_GREATER_THAN_EQUAL_TO,line_number,column_number));
              start=++current;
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
          for(++current;current<buffer_size && ( buffer[current]>='0' && buffer[current]<='9');++current);
          if(current<buffer_size && buffer[current]=='.')
            {
              for(++current;current<buffer_size && buffer[current]>='0' && buffer[current]<='9';++current);
            }
          literal=string(buffer+start,current-start);
          tokens.push_back(token(literal,literal,NUMBER,line_number,column_number));
           start=current;
           column_number+=literal.length();
           break;

case '\n' : column_number=0;
            start=++current;
            ++line_number;
            line_starts_at_vector.push_back(current);
            break;

case ' ' : start=++current;
           ++column_number;
           break;

case '\r' : start=++current;
            break;

case 'a' : if(current+1<buffer_size && buffer[current+1]=='n')
           {
             ++current;
             if(current+1<buffer_size && buffer[current+1]=='d')
               {
                 ++current;
                 if(current+1<buffer_size && buffer[current+1]==' ')
                   {
                      ++current; 
                     tokens.push_back(token(string(buffer+start,current-start),"",OPERATOR_AND,line_number,column_number)); 
                      start=current;
                      column_number+=3;
                      break;
                   }
                 else
                   {
                     or_flag=true;
                     current=start;
                   }
               }
              else
               { 
                 or_flag=true;
                 current=start;
               }
           }
          else
           {
              or_flag=true;
              current=start;
           }


case 'o' : if(or_flag==false)
           {
             if(current+1<buffer_size && buffer[current+1]=='r')
              {
                ++current;
                if(current+1<buffer_size && buffer[current+1]==' ')
                  {
                    ++current;
                    tokens.push_back(token(string(buffer+start,current-start),"",OPERATOR_OR,line_number,column_number));
                    start=current;
                    column_number+=2;
                    break;
                  }
                  else
                  {
                    current=start;
                  }
              }
             else
              {
                current=start;
              }
           }

default : ch=buffer[current];
	  if(current<buffer_size && (( ch>='a' && ch<='z') || (ch>='A' && ch<='Z') || (ch=='_')))
	  {
            ++current;
            if(current<buffer_size)ch=buffer[current];
            while(current<buffer_size && ((ch>='a' && ch<='z') || (ch>='A' && ch<='Z') || ch=='_'))
             {
              ++current;
              if(current<buffer_size)ch=buffer[current];
             }
         word=string(buffer+start,current-start);
         auto iter=keywords.find(word);
         if(iter==keywords.end())
         {
          tokens.push_back(token(word,word,IDENTIFIER,line_number,column_number));
  
         }
         else
         {
           tokens.push_back(token(word,word,iter->second,line_number,column_number));
         }
         column_number+=word.length();
         start=current;
         break;
        }
        if(ch=='"')
        {
          for(++current;current<buffer_size && buffer[current]!='"';++current);
           literal=string(buffer+start,current-start+1);
           if(current==buffer_size)
            {
              err_string=string("Line ");
              err_string+=to_string(line_number);
              err_string+=string(" : ( unterminated line )");
              err_string+=literal;
              err_log.add_error(err_string);
            }
          else
            {
             tokens.push_back(token(literal,literal,STRING,line_number,column_number));
            }
         start=++current;
         column_number+=literal.length();
         break;
        }
err_string=string("Line ");
err_string+=to_string(line_number);
err_string+=string(": ( ");
err_string+=buffer[current];
err_string+=string(" )");
err_log.add_error(err_string);
++column_number;
start=++current;
}
}
return EXIT_SUCCESS;
}

