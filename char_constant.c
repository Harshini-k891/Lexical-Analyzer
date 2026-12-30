#include<stdio.h>
#include<string.h>
#include "char_constant.h"

static int is_valid_escape(char ch)
{
	if(ch=='\\' || ch == '\'' || ch == '\"' || ch== '?' || ch == 'a'||
          ch == 'b'|| ch == 'f'|| ch == 'n'|| ch == 'r' ||ch ==  't' || ch== 'v')
	{
		return 1;
	}
	else
	{
		return 0;
	}
}

int is_char_constant(char str[])
{
	int len = strlen(str);

       if(len==3 && str[0] == '\'' && str[1] != '\'' && str[2] == '\''&& str[1] != '\\')
	{
		return 1;
	}

	else if(len == 4 && str[0] == '\'' && str[1] =='\\' && str[3] == '\'')
	{
				
	return is_valid_escape(str[2]);
	}
	return 0;
}


