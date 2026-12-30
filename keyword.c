
#include<string.h>
#include "keyword.h"

	
	int is_keyword(char str[])
	{
		char *keyword[] = {"auto", "break", "case", "char",
        "const", "continue", "default", "do",
        "double", "else", "enum", "extern",
        "float", "for", "goto", "if",
        "int", "long", "register", "return",
        "short", "signed", "sizeof", "static",
        "struct", "switch", "typedef", "union",
        "unsigned", "void", "volatile", "while"};
	
	int j=0;

		while(j < 32)
		{
			if(strcmp(str, keyword[j]) == 0)
			{
				return 1;
			}
			j++;
		}
		return 0;
}


