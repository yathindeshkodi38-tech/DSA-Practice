#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX 100

struct Stack
{
    char arr[MAX];
    int top;
};

struct FStack
{
    int arr[MAX];
    int top;
};

void push(struct Stack *s, char x)
{
    s->arr[++s->top] = x;
}

char pop(struct Stack *s)
{
    return s->arr[s->top--];
}

char peek(struct Stack *s)
{
    return s->arr[s->top];
}

void pushf(struct FStack *s, int x)
{
    s->arr[++s->top] = x;
}

int popf(struct FStack *s)
{
    return s->arr[s->top--];
}

int precedence(char x)
{
    if(x == '+' || x == '-')
        return 1;

    if(x == '*' || x == '/')
        return 2;

    return 0;
}

void reverse(char str[])
{
    int i, j;
    char temp;

    for(i = 0, j = strlen(str) - 1; i < j; i++, j--)
    {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }
}

void infixtoprefix(char infix[], char prefix[])
{
    struct Stack s;
    char rev[MAX], postfix[MAX];
    int i, j = 0;

    s.top = -1;

    strcpy(rev, infix);
    reverse(rev);

    for(i = 0; rev[i] != '\0'; i++)
    {
        if(rev[i] == '(')
            rev[i] = ')';
        else if(rev[i] == ')')
            rev[i] = '(';
    }

    for(i = 0; rev[i] != '\0'; i++)
    {
        if(isdigit(rev[i]))
        {
            postfix[j++] = rev[i];
        }
        else if(rev[i] == '(')
        {
            push(&s, rev[i]);
        }
        else if(rev[i] == ')')
        {
            while(s.top != -1 && peek(&s) != '(')
            {
                postfix[j++] = pop(&s);
            }

            if(s.top != -1)
                pop(&s);
        }
        else
        {
            while(s.top != -1 &&
                  peek(&s) != '(' &&
                  precedence(peek(&s)) > precedence(rev[i]))
            {
                postfix[j++] = pop(&s);
            }

            push(&s, rev[i]);
        }
    }

    while(s.top != -1)
    {
        postfix[j++] = pop(&s);
    }

    postfix[j] = '\0';

    strcpy(prefix, postfix);
    reverse(prefix);
}

int evaluate(char prefix[])
{
    struct FStack s;
    int i, a, b, result;

    s.top = -1;

    for(i = strlen(prefix) - 1; i >= 0; i--)
    {
        if(isdigit(prefix[i]))
        {
            pushf(&s, prefix[i] - '0');
        }
        else
        {
            a = popf(&s);
            b = popf(&s);

            switch(prefix[i])
            {
                case '+':
                    result = a + b;
                    break;

                case '-':
                    result = a - b;
                    break;

                case '*':
                    result = a * b;
                    break;

                case '/':
                    if(b == 0)
                    {
                        printf("Division by zero\n");
                        return 0;
                    }
                    result = a / b;
                    break;
            }

            pushf(&s, result);
        }
    }

    return popf(&s);
}

int main()
{
    char infix[MAX], prefix[MAX];
    int result;

    printf("Enter infix expression: ");
    scanf("%99s", infix);

    infixtoprefix(infix, prefix);

    printf("Prefix expression: %s\n", prefix);

    result = evaluate(prefix);

    printf("Result: %d\n", result);

    return 0;
}
