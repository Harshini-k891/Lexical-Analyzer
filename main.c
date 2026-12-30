#include<stdio.h>
#include<ctype.h>
#include<string.h>
#include "operators.h"
#include "keyword.h"
#include "char_constant.h"
#include "numeric.h"
int is_valid_escape(FILE *fp,int ch)
{
    if(ch == '\\' || ch == '\'' || ch == '"' || ch == '?' ||
       ch == 'a' || ch == 'b' || ch == 'f' || ch == 'n' ||
       ch == 'r' || ch == 't' || ch == 'v')
    {
        return 1;
    }
    if(ch >= '0' && ch <= '7')
    {
	    return 1;
    }
    if(ch == 'x')
    {
	    int next = fgetc(fp);
	    if(next != EOF)
	    {
		    ungetc(next,fp);
	    }
	    return next != EOF && isxdigit(next);
    }
    return 0;			     
}
int main()
{
    FILE *fp;
    int ch;
    int next;
    int line = 1;
    int flag = 0;
    int escaped = 0;
    int prev = 0;
  

    fp = fopen("test_input.c", "r");

    if(fp == NULL)
    {
        printf("File opening failed\n");
        return 1;
    }

    while((ch = fgetc(fp)) != EOF)
    {
        if(ch == '"')
        {
           int  string_closed = 0;
           int string_error = 0;
            int recover_string = 0;
	    char string[1000];
	    int string_count=0;
	    int string_long=0;

	    string[string_count++]='"';

            while((ch = fgetc(fp)) != EOF)
            {
                if(ch == '\\')
                {
                    next = fgetc(fp);

                    if(next == EOF)
                    {
                        string_error = 1;
                        break;
                    }

                    if(is_valid_escape(fp,next) == 0)
                    {
                        string_error = 1;
                        recover_string = 1;
                        break;
                    }
		    if(string_count < 998)
		    {
			    string[string_count++]=ch;
			    string[string_count++]=next;
		    }
		    else
		    {
			    string_long=1;
		    }
                }
                else if(ch == '"')
                {
                    if(string_count<998)
		    {
			    string[string_count++]=ch;
		    }
		    else
		    {
			    string_long=1;
		    }
                    string_closed = 1;
                    break;
                }
                else if(ch == '\n')
                {
                    line++;
                    string_error = 1;

                    printf("Lexical Error: Newline inside string at line %d\n", line - 1);
                    break;
                }
                else
                {
                    if(string_count<999)
		    {
			    string[string_count++]=ch;
		    }
		    else
		    {
			    string_long=1;
		    }
                }
            }
	    string[string_count]='\0';

            if(string_closed == 1 && string_error == 0 &&
			    string_long==0)
            {
                printf("%s[string constant]",string);
            }
	    else if(string_error==1 && recover_string==0)
	    {
		    if(ch==EOF)
			    printf("Lexical Error: Unterminated string at line %d\n",line);
	    }
	    else if(string_long == 1 && string_closed == 1)
	    {
		    printf("Lexical error: string too long at line %d\n",line);
	    }

            if(recover_string == 1)
            {
                escaped = 0;

                while((ch = fgetc(fp)) != EOF)
                {
                    if(ch == '\n')
                    {
                        line++;
                        break;
                    }

                    if(escaped == 1)
                    {
                        escaped = 0;
                    }
                    else if(ch == '\\')
                    {
                        escaped = 1;
                    }
                    else if(ch == '"')
                    {
                        break;
                    }
                }
		printf("Lexical Error: Invalid Escape sequence  at line %d\n",line);
            }
        }
	 else if(ch == '\'')
        {
            char character[100];
            int count = 0;
            int closed = 0;
            int escaped = 0;
            int too_long = 0;

            character[count++] = ch;

            while((ch = fgetc(fp)) != EOF)
            {
                if(ch == '\n')
                {
                    line++;
                    break;
                }

                if(count < 99)
                {
                    character[count++] = ch;
                }
                else
                {
                    too_long = 1;
                }

                if(escaped == 1)
                {
                    escaped = 0;
                }
                else if(ch == '\\')
                {
                    escaped = 1;
                }
                else if(ch == '\'')
                {
                    closed = 1;
                    break;
                }
            }

            character[count] = '\0';

            if(closed == 1 && too_long == 0 &&
               is_char_constant(character) == 1)
            {
                printf("%s[character constant]", character);
            }
            else
            {
                printf("Lexical Error: Invalid character constant at line %d\n", line);
            }
        }

        else if(ch == '/')
        {
            next = fgetc(fp);

            if(next == '/')
            {
                while((ch = fgetc(fp)) != EOF && ch != '\n')
                {
                    continue;
                }

                if(ch == '\n')
                {
                    printf("\n");
                    line++;
                }
            }
            else if(next == '*')
            {
                flag = 0;
                prev = 0;

                while((ch = fgetc(fp)) != EOF)
                {
                    if(ch == '\n')
                    {
                        line++;
                    }

                    if(prev == '*' && ch == '/')
                    {
                        flag = 1;
                        break;
                    }

                    prev = ch;
                }

                if(flag == 0)
                {
                    printf("Error: Closing comment not found\n");
                    break;
                }
            }
	    else  if(next == '=')
	    {
		    printf("/=[assignment]");
	    }
            else
            {
                printf("/[arthimetic]");

                if(next != EOF)
                {
                    ungetc(next, fp);
                }
            }
        }
	else if(isalpha(ch) || ch == '_')
	{
		char word[100];
		int count = 0;
		int overflow=0;

		while(isalpha(ch) || isdigit(ch) || ch == '_')
		{
			if(count<99)
			{

		        word[count++] = ch;
			}
			else
			{
				overflow=1;
			}
			
			ch = fgetc(fp);
		}
		word[count] = '\0';
		if(overflow==1)
		{
			printf("Lexical Error: Identifier too long");
		}
		else if(is_keyword(word) == 1)
		{ 
			printf("%s[keyword]",word);
		}
		else
		{
			printf("%s[identifier]",word);
		}
		if(ch != EOF)
		{
		  ungetc(ch,fp);
		}
	}
	else if(isdigit(ch))
	{
		char number[100];
		int digit = 0;
		int overflow=0;

		while(isalnum(ch) || ch =='.' || ch == '_' ||
		      ((ch == '+' || ch == '-') && digit>0 &&
		       (number[digit-1] == 'e' || number[digit-1] == 'E')))
		{
			if(digit<99)
			{
				number[digit++] = ch;
			}
			else
			{
				overflow=1;
			}
			ch=fgetc(fp);
		}
		number[digit] = '\0';
		if(overflow == 0 && is_numeric(number) == 1)
		{
			if(number[0] == '0' && (number[1] == 'x' || number[1] == 'X'))
			{
				printf("%s[integer]",number);
			}
			else if(strchr(number,'.') != NULL ||
			   strchr(number,'e') != NULL ||
			   strchr(number,'E') != NULL) 
			{
				printf("%s[float]",number);
			}
			else
			{
				printf("%s[integer]",number);
			}
		}
		else
		{
			printf("Lexical Error: Invalid numeric constant %s",number);
		}
		if(ch != EOF)
		{
			ungetc(ch,fp);
		}
	}
	else if(is_arithmetic_operator(ch) || ch == '=' ||
        ch == '<' || ch == '>' || ch == '!' ||
        ch == '&' || ch == '|'|| ch == '^' || ch == '~' ) 
       {
	       char character[4];
	       int count=0;

	       character[count++] = ch;
	       int next = fgetc(fp);
	       int third =  EOF;
	       if((ch=='<' && next=='<')||
		  (ch=='>' && next == '>'))
	       {
		       character[count++]=next;
		       third=fgetc(fp);
		       if(third=='=')
		       {
			       character[count++]=third;
		       }
		       else
		       {
			       if(third != EOF)
			       {
				       ungetc(third,fp);
			       }
		       }
	       }
	       else if((ch == '-' && next == '>') ||
                  (ch == '+' && next == '+') ||
		  (ch == '-' && next == '-') ||
		  (ch == '-' && next == '=') ||
	           (ch == '+' && next == '=') ||
	          (ch == '*' && next == '=') ||	 
		  (ch == '%' && next == '=') ||
		 (ch == '=' && next == '=') ||
	          (ch == '!' && next == '=') ||
                  (ch == '<' && next == '=') ||
                  (ch == '>' && next == '=') ||
                  (ch == '&' && next == '&') ||
                  (ch == '|' && next == '|')||
		  (ch == '^' && next == '=') ||
		  (ch== '&' && next == '=')||
		  (ch == '|' && next == '='))	
	       {
		      character[count++] = next;
	       }
	       else
	       {
		      if(next != EOF)
		      {
			     ungetc(next,fp);
		      }
	       }
	      character[count] = '\0';
	      if(strcmp(character,"->")==0)
	      {
		      printf("%s[member access]",character);
	      }

	      else if(is_increment_decrement(character))
		       {
			       printf("%s[increment/decrement]",character);
		       }
		       else if(is_assignment_operator(character))
		       {
			       printf("%s[assignment]",character);
		       }
		        else if(is_relational_operator(character))    	
                       {
                               printf("%s[relational]",character);
                       }
		       else if(is_logical_operator(character))
		       {
			       printf("%s[logical]",character);
		       }
		       else if(strlen(character) == 1 && 
			       is_arithmetic_operator(character[0]))
		       {
		          printf("%s[arthimetic]",character);
			}
	      else if(is_bitwise_operator(character))
	      {
		      printf("%s[bitwise]",character);
	      }
			else
			{
			   printf("%s[unknown operator]",character);
			}
	       
      
       }
	else if(ch == '#')
	{
		int next=fgetc(fp);
		if(next=='#')
		{
			printf("##[token pasting]");
		}
		else
		{
			printf("#[preprocessor]");
			if(next!=EOF)
			{
				ungetc(next,fp);
			}
		}
	}

       else if(ch == '.')
       {
	    int next=fgetc(fp);
	    if(isdigit(next))
	    {
		    char number[100];
		    int digit=0;
		    int overflow=0;
		    number[digit++]='.';
		    number[digit++]=next;

		    while(isalnum(ch=fgetc(fp)) || ch == '.' || ch == '_' ||
		          ((ch=='+' || ch == '-' ) && digit>0 &&
			   (number[digit-1]=='e' || number[digit-1] == 'E')))
		    {
			    if(digit<99)
			    {
				    number[digit++]=ch;
			    }
			    else
			    {
				    overflow=1;
			    }
		    }
		    number[digit]='\0';
		    if(overflow==0 && is_numeric(number) == 1)
		    {
			    printf("%s[float]",number);
		    }
		    else
		    {
			    printf("Lexical Error: Invalid numeric constant %s",number);
		    }
		    if(ch!=EOF)
		         ungetc(ch,fp);
	    }
	    else
	    {
		    int third=fgetc(fp);
		    if(next=='.' && third == '.')
		    {
			    printf("...[ellipsis]");
		    }
		    else
		    {
			    printf(".[special symbol]");
			    if(third != EOF)
				    ungetc(third,fp);
			    if(next != EOF)
				    ungetc(next,fp);
		    }
	    }
       }
	     
     else if(is_special_symbol(ch))
     {
            printf("%c[special symbol]",ch);
     }	    



        else
        {
            printf("%c", ch);

            if(ch == '\n')
            {
                line++;
            }
        }
    }

    fclose(fp);
    return 0;
}


