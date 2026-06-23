#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX 100

int values[MAX], ops[MAX];
int topValues = -1, topOps = -1;

void push(int stack[], int *top, int value)
{
    stack[++(*top)] = value;
}

int pop(int stack[], int *top)
{
    return stack[(*top)--];
}

int precedence(char op)
{
    if (op == '+' || op == '-')
        return 1;

    if (op == '*' || op == '/')
        return 2;

    return 0;
}

int applyOp(int a, int b, char op)
{
    switch(op)
    {
        case '+':
            return a + b;

        case '-':
            return a - b;

        case '*':
            return a * b;

        case '/':
            return a / b;
    }

    return 0;
}

int evaluate(char *exp)
{
    for(int i = 0; exp[i] != '\0'; i++)
    {
        if(exp[i] == ' ')
            continue;

        if(isdigit(exp[i]))
        {
            int num = 0;

            while(isdigit(exp[i]))
            {
                num = num * 10 + (exp[i] - '0');
                i++;
            }

            i--;

            push(values, &topValues, num);
        }

        else if(exp[i] == '(')
        {
            push(ops, &topOps, exp[i]);
        }

        else if(exp[i] == ')')
        {
            while(topOps >= 0 && ops[topOps] != '(')
            {
                int b = pop(values, &topValues);
                int a = pop(values, &topValues);
                char op = pop(ops, &topOps);

                push(values, &topValues,
                     applyOp(a, b, op));
            }

            pop(ops, &topOps);
        }

        else if(exp[i] == '+' ||
                exp[i] == '-' ||
                exp[i] == '*' ||
                exp[i] == '/')
        {
            while(topOps >= 0 &&
                  precedence(ops[topOps]) >=
                  precedence(exp[i]))
            {
                int b = pop(values, &topValues);
                int a = pop(values, &topValues);
                char op = pop(ops, &topOps);

                push(values, &topValues,
                     applyOp(a, b, op));
            }

            push(ops, &topOps, exp[i]);
        }
    }

    while(topOps >= 0)
    {
        int b = pop(values, &topValues);
        int a = pop(values, &topValues);
        char op = pop(ops, &topOps);

        push(values, &topValues,
             applyOp(a, b, op));
    }

    return pop(values, &topValues);
}

int main()
{
    char expression[MAX];

    printf("Enter an arithmetic expression: ");
    fgets(expression, MAX, stdin);

    int result = evaluate(expression);

    printf("Result = %d\n", result);

    return 0;
}