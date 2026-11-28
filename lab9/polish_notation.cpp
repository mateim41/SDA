#include <string>
#include <string_view>
#include <cstring>
#include <stack>
#include "polish_notation.hpp"

bool is_operator(const char &c)
{
    return strchr("+-*/()", c) ? true : false;
}
int priority(const char &c)
{
    if (c == '(' || c == ')')
        return 0;
    if (c == '+' || c == '-')
        return 1;
    if (c == '*' || c == '/')
        return 2;
    return -1;
}

template <typename T>
void MakeOperation(const char &op, std::stack<T> &s) // 1 6
{
    T nr1, nr2;
    switch (op)
    {
    case '+':
        nr2 = s.top();
        s.pop();
        nr1 = s.top();
        s.pop();
        s.push(nr1 + nr2);
        break;

    case '-':
        nr2 = s.top();
        s.pop();
        nr1 = s.top();
        s.pop();
        s.push(nr1 - nr2);
        break;

    case '*':
        nr2 = s.top();
        s.pop();
        nr1 = s.top();
        s.pop();
        s.push(nr1 * nr2);
        break;

    case '/':
        nr2 = s.top();
        s.pop();
        nr1 = s.top();
        s.pop();
        s.push(nr1 / nr2);
        break;

    default:
        break;
    }
}

// 1 + (2 * 3 - 5 / 4 * 9) / 2 - 4 - 6
std::string ConvertToPostFixed(std::string_view expresie)
{
    std::string converted_expression;
    std::stack<char> s;

    for (auto &&c : expresie)
    {
        if (c != ' ')
        {
            if (c == '(')
            {
                s.push(c);
            }
            else if (!is_operator(c))
            {
                converted_expression.append(1, c);
                // append primeste un string
                // sau un numar de caractere
            }
            else
            {
                while (!s.empty() && priority(c) <= priority(s.top()))
                {
                    if (s.top() != '(')
                        converted_expression.append(1, s.top());
                    else // vreau sa pun doar ce-i intre paranteze si sa ies
                    {
                        s.pop();
                        break;
                    }
                    s.pop();
                }
                if (c != ')')
                    s.push(c);
            }
        }
    }
    while (!s.empty())
    {
        converted_expression.append(1, s.top());
        s.pop();
    }
    return converted_expression;
}

double EvaluatePostFixed(std::string_view post_fixed)
{
    std::stack<double> s;
    for (auto &&c : post_fixed)
    {
        if (!is_operator(c))
        {
            int nr = c - '0';
            s.push(nr);
        }
        else
            MakeOperation(c, s);
    }
    double result = s.top();
    s.pop();
    return result;
}

void MakeOperationPreFixed(const char &op, std::stack<double> &s)
{
    // -1-+-2/*3/*549246
    // 6 4 2 9 4 5 *

    double nr1, nr2;
    switch (op)
    {
    case '+':
        nr1 = s.top();
        s.pop();
        nr2 = s.top();
        s.pop();
        s.push(nr1 + nr2);
        break;

    case '-':
        nr1 = s.top();
        s.pop();
        nr2 = s.top();
        s.pop();
        s.push(nr1 - nr2);
        break;

    case '*':
        nr1 = s.top();
        s.pop();
        nr2 = s.top();
        s.pop();
        s.push(nr1 * nr2);
        break;

    case '/':
        nr1 = s.top();
        s.pop();
        nr2 = s.top();
        s.pop();
        s.push(nr1 / nr2);
        break;

    default:
        break;
    }
}

// 123*54/9*-2/+4-6-
std::string ConvertFromPostToPreFixed(std::string_view post_fixed)
{
    std::stack<std::string> s;
    for (auto &&c : post_fixed)
    {
        if (!is_operator(c))
        {
            s.emplace(1, c);
            // s.push inserts an already constructed object onto the stack
            // s.emplace creates the object on the stack without any copying / moving
        }
        else
        {
            std::string nr2 = std::move(s.top());
            s.pop();
            std::string nr1 = std::move(s.top()); // to avoid copies
            s.pop();
            s.push(c + nr1 + nr2);
        }
    }
    std::string result = std::move(s.top());
    s.pop();
    return result;
}

// -1-+-2/*3/*549246
double EvaluatePreFixed(std::string_view pre_fixed)
{
    std::stack<double> s;
    for (int i = pre_fixed.size() - 1; i >= 0; i--)
    {
        if (!is_operator(pre_fixed[i]))
        {
            double nr = static_cast<double>(pre_fixed[i] - '0');
            s.push(nr);
        }
        else
            MakeOperationPreFixed(pre_fixed[i], s);
    }
    double result = s.top();
    s.pop();
    return result;

    return 0.0;
}
