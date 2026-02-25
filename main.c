#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE 256

int loop_counter;
int loop_counter_for;
char reg[10] = "e";

void trim_leading_spaces(char *str)
{
	char *start = str;
	while (*start == ' ' || *start == '\t')
	{
		start++;
	}
	memmove(str, start, strlen(start) + 1);
}

void parse_line(char *line, FILE *fout)
{
	trim_leading_spaces(line);

	char var1, var2, var3, op;
	int num;
	int start, end;
	char shift[3];
	char condition[3];

	if (strncmp(line, "for", 3) == 0)
	{
		if (sscanf(line, "for (%c = %d; %c %s %d; %c = %c + 1) {",
				   &var1, &start, &var1, condition, &end, &var1, &var1) == 7)
		{
			fprintf(fout, "MOV e%cx, %d\n", var1, start);
			fprintf(fout, "start_loop:\n");
			strcpy(reg + 1, &var1);
			strcpy(reg + 2, "x");
			loop_counter_for++;

			fprintf(fout, "CMP e%cx, %d\n", var1, end);
			if (strcmp(condition, "==") == 0)
			{
				fprintf(fout, "JNE end_label\n");
			} else if (strcmp(condition, "!=") == 0)
			{
				fprintf(fout, "JE end_label\n");
			} else if (strcmp(condition, "<=") == 0)
			{
				fprintf(fout, "JG end_label\n");
			} else if (strcmp(condition, ">=") == 0)
			{
				fprintf(fout, "JL end_label\n");
			} else if (strcmp(condition, "<") == 0)
			{
				fprintf(fout, "JGE end_label\n");
			} else if (strcmp(condition, ">") == 0)
			{
				fprintf(fout, "JLE end_label\n");
			}

			return;
		}
	}

	char *token = strtok(line, ";\n");

	if (!token)
		return;

	// fprintf(fout, "%s\n", line);

	if (sscanf(token, "while (%c %s %d) {", &var1, condition, &num) == 3)
	{
		fprintf(fout, "start_loop:\n");
		loop_counter++;

		fprintf(fout, "CMP e%cx, %d\n", var1, num);
		if (strcmp(condition, "==") == 0)
		{
			fprintf(fout, "JNE end_label\n");
		} else if (strcmp(condition, "!=") == 0)
		{
			fprintf(fout, "JE end_label\n");
		} else if (strcmp(condition, "<=") == 0)
		{
			fprintf(fout, "JG end_label\n");
		} else if (strcmp(condition, ">=") == 0)
		{
			fprintf(fout, "JL end_label\n");
		} else if (strcmp(condition, "<") == 0)
		{
			fprintf(fout, "JGE end_label\n");
		} else if (strcmp(condition, ">") == 0)
		{
			fprintf(fout, "JLE end_label\n");
		}

		return;
	} else if (sscanf(token, "%c = %c %s %d", &var1, &var2, shift, &num) == 4)
	{
		if (strcmp(shift, "<<") == 0)
		{
			fprintf(fout, "SHL e%cx, %d\n", var2, num);
		} else if (strcmp(shift, ">>") == 0)
		{
			fprintf(fout, "SHR e%cx, %d\n", var2, num);
		} else if (strcmp(shift, "&") == 0)
		{
			fprintf(fout, "AND e%cx, %d\n", var2, num);
		} else if (strcmp(shift, "^") == 0)
		{
			fprintf(fout, "XOR e%cx, %d\n", var2, num);
		} else if (strcmp(shift, "|") == 0)
		{
			fprintf(fout, "OR e%cx, %d\n", var2, num);
		} else if (strcmp(shift, "+") == 0)
		{
			fprintf(fout, "ADD e%cx, %d\n", var2, num);
		} else if (strcmp(shift, "-") == 0)
		{
			fprintf(fout, "SUB e%cx, %d\n", var2, num);
		} else if (strcmp(shift, "*") == 0)
		{
			if (var2 == 'a')
			{
				fprintf(fout, "MUL %d\n", num);
			} else
			{
				fprintf(fout, "MOV eax, e%cx\n", var2);
				fprintf(fout, "MUL %d\n", num);
				fprintf(fout, "MOV e%cx, eax\n", var1);
			}
		} else if (strcmp(shift, "/") == 0)
		{
			if (num == 0)
			{
				fprintf(fout, "Error\n");
			} else
			{
				fprintf(fout, "MOV eax, e%cx\n", var2);
				fprintf(fout, "DIV %d\n", num);
				fprintf(fout, "MOV e%cx, eax\n", var1);
			}
		}
		return;
	} else if (sscanf(token, "if (%c %s %d) {", &var1, condition, &num) == 3)
	{
		if (strcmp(condition, "==") == 0)
		{
			fprintf(fout, "CMP e%cx, %d\n", var1, num);
			fprintf(fout, "JNE end_label\n");
		} else if (strcmp(condition, "!=") == 0)
		{
			fprintf(fout, "CMP e%cx, %d\n", var1, num);
			fprintf(fout, "JE end_label\n");
		} else if (strcmp(condition, "<=") == 0)
		{
			fprintf(fout, "CMP e%cx, %d\n", var1, num);
			fprintf(fout, "JG end_label\n");
		} else if (strcmp(condition, ">=") == 0)
		{
			fprintf(fout, "CMP e%cx, %d\n", var1, num);
			fprintf(fout, "JL end_label\n");
		} else if (strcmp(condition, "<") == 0)
		{
			fprintf(fout, "CMP e%cx, %d\n", var1, num);
			fprintf(fout, "JGE end_label\n");
		} else if (strcmp(condition, ">") == 0)
		{
			fprintf(fout, "CMP e%cx, %d\n", var1, num);
			fprintf(fout, "JLE end_label\n");
		}
		return;
	} else if (sscanf(token, " %c = %c %c %c", &var1, &var2, &op, &var3) == 4)
	{
		if (op == '&')
		{
			fprintf(fout, "AND e%cx, e%cx\n", var2, var3);
		} else if (op == '^')
		{
			fprintf(fout, "XOR e%cx, e%cx\n", var2, var3);
		} else if (op == '|')
		{
			fprintf(fout, "OR e%cx, e%cx\n", var2, var3);
		} else if (op == '+')
		{
			fprintf(fout, "ADD e%cx, e%cx\n", var2, var3);
		} else if (op == '-')
		{
			fprintf(fout, "SUB e%cx, e%cx\n", var2, var3);
		} else if (op == '*')
		{
			if (var2 == 'a')
			{
				fprintf(fout, "MUL e%cx\n", var3);
			} else
			{
				fprintf(fout, "MOV eax, e%cx\n", var2);
				fprintf(fout, "MUL e%cx\n", var3);
				fprintf(fout, "MOV e%cx, eax\n", var1);
			}
		} else if (op == '/')
		{
			fprintf(fout, "MOV eax, e%cx\n", var2);
			fprintf(fout, "DIV e%cx\n", var3);
			fprintf(fout, "MOV e%cx, eax\n", var1);
		}
		return;
	} else if (sscanf(token, " %c = %d;", &var1, &num) == 2)
	{
		fprintf(fout, "MOV e%cx, %d\n", var1, num);
		return;
	} else if (sscanf(token, " %c = %c;", &var1, &var2) == 2)
	{
		fprintf(fout, "MOV e%cx, e%cx\n", var1, var2);
		return;
	} else if (sscanf(token, "%c", &op) == 1)
	{
		if (loop_counter_for > 0)
		{
			fprintf(fout, "ADD %s, 1\n", reg);
			fprintf(fout, "JMP start_loop\n");
			fprintf(fout, "end_loop:\n");
			loop_counter_for--;
		} else if (loop_counter > 0)
		{
			fprintf(fout, "JMP start_loop\n");
			fprintf(fout, "end_label:\n");
			loop_counter--;
		} else
		{
			fprintf(fout, "end_label:\n");
		}
		return;
	}
}

void transpile_file(FILE *fin, FILE *fout)
{
	char line[MAX_LINE];

	while (fgets(line, sizeof(line), fin))
	{
		parse_line(line, fout);
	}

	fclose(fin);
	fclose(fout);
}

int main(void)
{
	transpile_file(stdin, stdout);

	return 0;
}
