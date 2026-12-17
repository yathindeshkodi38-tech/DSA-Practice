#include <stdio.h>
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

void infixtopostfix(char infix[], char postfix[])
{
    struct Stack s;
    int i, j = 0;
    char x;

    s.top = -1;

    for(i = 0; infix[i] != '\0'; i++)
    {
        if(infix[i] == ' ')
            continue;

        if(isdigit(infix[i]))
        {
            postfix[j++] = infix[i];
        }
        else if(infix[i] == '(')
        {
            push(&s, infix[i]);
        }
        else if(infix[i] == ')')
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
                  precedence(peek(&s)) >= precedence(infix[i]))
            {
                postfix[j++] = pop(&s);
            }

            push(&s, infix[i]);
        }
    }

    while(s.top != -1)
    {
        postfix[j++] = pop(&s);
    }

    postfix[j] = '\0';
}

int evaluate(char postfix[])
{
    struct FStack s;
    int i, a, b, result;

    s.top = -1;

    for(i = 0; postfix[i] != '\0'; i++)
    {
        if(isdigit(postfix[i]))
        {
            pushf(&s, postfix[i] - '0');
        }
        else
        {
            b = popf(&s);
            a = popf(&s);

            switch(postfix[i])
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
    char infix[MAX], postfix[MAX];
    int result;

    printf("Enter infix expression: ");
    scanf("%99s", infix);

    infixtopostfix(infix, postfix);

    printf("Postfix expression: %s\n", postfix);

    result = evaluate(postfix);

    printf("Result: %d\n", result);

    return 0;
}
