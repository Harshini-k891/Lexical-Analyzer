#include<stdio.h>
#include<string.h>
#include "operators.h"

int is_arithmetic_operator(char ch)
{
    if (ch == '+' || ch == '-' || ch == '*' || ch == '%' ||
         ch == '/')
    {
        return 1;
    }
    else
    {
        return 0;
    }
}
int is_relational_operator(char str[])
{
	if(strlen(str) == 1 && (str[0] == '<' || str[0] == '>'))
	{
		return 1;
	}

	if (strcmp(str, ">=") == 0 ||  
	    strcmp(str, "<=") == 0 ||
	    strcmp(str, "==") == 0 || 
	    strcmp(str, "!=") ==  0)
	{
		return 1;
	}
	else
	{
		return 0;
	}
}
int is_logical_operator(char str[])
{
	if(strlen(str) == 1 && str[0] == '!')
	{
		return 1;
	}
    if(strcmp(str,"&&") == 0 || strcmp(str,"||") == 0)
    {
	    return 1;
    }
     return 0;
}
int is_assignment_operator(char str[])
{
	if(strlen(str) == 1 && str[0] == '=')
	{
		return 1;
	}
	if(strcmp(str,"+=")==0 ||
	  strcmp(str,"-=")==0 ||
	  strcmp(str,"*=")==0 ||
	  strcmp(str,"/=") == 0 ||
	  strcmp(str, "%=") == 0)
	{
		return 1;
	}
	return 0;
	
}
int is_increment_decrement(char str[])
{
	if(strcmp(str,"++")==0 || strcmp(str,"--") == 0)
	{
		return 1;
	}
	return 0;
}
int is_special_symbol(char ch)
{
	if(ch == ';' || ch == ',' || ch == '(' || ch == ')'
	 ||  ch == '{' || ch == '}' || ch == '[' || ch == ']' 
	  || ch == ':' || ch == '.' || ch == '?')
	{
		return 1;
	}
	return 0;
}

int is_bitwise_operator(char str[])
{
	if(strcmp(str,"&")==0 ||
	   strcmp(str,"|") == 0 ||
	   strcmp(str,"~")==0 || 
	   strcmp(str,"^") == 0||
	   strcmp(str,"<<")==0||
	   strcmp(str,">>")==0||
	   strcmp(str,"&=")==0||
	   strcmp(str,"|=")==0||
	   strcmp(str,"^=")==0||
	   strcmp(str,"<<=")==0||
	   strcmp(str,">>=")==0)
	{
		return 1;
	}
	return 0;

}
