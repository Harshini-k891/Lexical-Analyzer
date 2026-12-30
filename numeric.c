#include<stdio.h>
#include<ctype.h>
#include<string.h>
#include "numeric.h"

	int is_numeric(char str[])
	{
		   int i=0;
		   
		   int digit = 0;

		if(str[i] == '\0')
                {
                        return 0;
                }
		if(str[i] == '0' && (str[i+1] == 'x' || str[i+1] == 'X'))
                {
                        i=i+2;
                        int hex_digit=0;
                        while(isxdigit((unsigned char) str[i]))
                        {
                                hex_digit=1;
                                i++;
                        }
                        if(hex_digit==0)
                        {
                                return 0;
                        }
			int has_u = 0;
			if(str[i] == 'u' || str[i] == 'U')
			{
				has_u=1;
				i++;
			}
			if(str[i] == 'l' || str[i] == 'L')
			{
				char first = str[i];
				i++;
				if(str[i] == 'l' || str[i] == 'L')
				{
					if(str[i] != first)
					{
						return 0;
					}
					i++;
				}
			}
			if(str[i] == 'u' || str[i] == 'U')
			{
				if(has_u == 1)
				{
					return 0;
				}
				i++;
			}
			return str[i] == '\0';
		
                }
		if(str[0]=='0' && str[1]!='\0' &&
		   str[1] != 'x' && str[1] != 'X' && 
		   strchr(str,'.') == NULL &&
		   strchr(str,'e')==NULL &&
		   strchr(str,'E') == NULL)
		{
			int octal_digit=0;

			while(str[i]>='0' && str[i] <='7')
			{
				octal_digit=1;
				i++;
			}
			if(str[i] >='8' && str[i] <= '9')
			{
				return 0;
			}
			digit=1;
			if(octal_digit==0)
			{
				return 0;
			}
		}

	
		while(isdigit((unsigned char) str[i]))
		{
			digit=1;
			i++;
		}
		if(str[i] == '.')
		{ 
			
			i++;
			while(isdigit((unsigned char) str[i]))
			{
				digit=1;
				i++;
			}
		}
		if(digit == 0)
		{
			return 0;
		}
		if(str[i] == 'e' || str[i] == 'E')
		{
			i++;

			if(str[i] == '+' || str[i] == '-')
			{
				i++;
			}

			int exponent_digit=0;

			while(isdigit((unsigned char)str[i]))
			{
				exponent_digit=1;
				i++;
			}
			if(exponent_digit==0)
			{
				return 0;
			}
		}
		
		  if(strchr(str,'.') != NULL ||
                  strchr(str,'e') != NULL ||
                  strchr(str,'E') != NULL)
                {
                        if(str[i] == 'f' || str[i] == 'F' ||
                           str[i] == 'l' || str[i] == 'L')
                        {
                                i++;
                        }
                }
		if(strchr(str,'.') == NULL &&
		   strchr(str,'e')==NULL &&
		   strchr(str, 'E') == NULL)
		{
		        int has_u=0;
		       	

			if(str[i] == 'u' || str[i] == 'U')
			{
				has_u=1;
				i++;
			}

			if(str[i] == 'l' || str[i] == 'L')
			{
				char first = str[i];
				
				i++;

				if(str[i] == 'l' || str[i] == 'L')
				{
					if(str[i] != first)
					{
						return 0;
					}
					i++;
				}
			}
		
		if(str[i] == 'u' || str[i] == 'U')
		{
			if(has_u == 1)
			{
				return 0;
			}
			has_u=1;
			i++;
		}
		}
	
		if(str[i] != '\0')
		{
			return 0;
		}
		return 1;
	}
	

		

