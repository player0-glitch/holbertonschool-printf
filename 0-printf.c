#include "main.h"
#include <stdarg.h>
#include <unistd.h>

/**
 * print_number - Helper function to print an integer recursively
 * @n: The integer to print
 *
 * Return: The number of digits/characters printed
 */
int print_number(int n)
{
	unsigned int num;
	int count = 0;

	/* Handle negative numbers */
	if (n < 0)
		{
			count += _putchar('-');
			num = -n; /* Convert to unsigned to handle INT_MIN
				     safely */
		}
	else
		{
			num = n;
		}

	/* Recursively find digits */
	if (num / 10)
		{
			count += print_number(num / 10);
		}

	/* Print the last digit */
	count += _putchar((num % 10) + '0');

	return (count);
}

/**
 * _printf - write ouput to the stdout
 *@format: format to follow printing out to stdout
 * Return: the number of characters printed (excluding null byte)
 */
int _printf(const char *format, ...)
{
	va_list args;
	int i = 0, count = 0;
	char *str;
	char c;
	int d;

	if (!format)
		return (-1);

	va_start(args, format);

	while (format && format[i])
		{
			if (format[i] == '%')
				{
					i++; /* Move to the specifier */

					if (format[i] == '\0')
						return (-1);

					switch (format[i])
						{
							case 'c':
								c = va_arg(args,
									   int);
								count +=
								    _putchar(c);
								break;
							case 's':
								str = va_arg(
								    args,
								    char *);
								if (!str)
									str =
									    "(n"
									    "ul"
									    "l"
									    ")";
								while (*str)
									{
										count += _putchar(
										    *str);
										str++;
									}
								break;
							case '%':
								count +=
								    _putchar(
									'%');
								break;
							case 'd':
							case 'i':
								d = va_arg(args,
									   int);
								count +=
								    print_number(
									d);
								break;
							default:
								count +=
								    _putchar(
									'%');
								count +=
								    _putchar(
									format
									    [i]);
								break;
						}
				}
			else
				{
					count += _putchar(format[i]);
				}
			i++;
		}

	va_end(args);
	return (count);
}
