/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   RPN.cpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yadib <yadib@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/13 13:58:50 by yadib             #+#    #+#             */
/*   Updated: 2025/11/18 14:11:11 by yadib            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "RPN.hpp"

// 1. Default Constructor
RPN::RPN()
{
    // No explicit initialization needed for std::stack<double> Holder;
}

// 2. Destructor
RPN::~RPN()
{
    // std::stack's destructor is automatically called, cleaning up its contents.
    // No explicit code needed.
}

// 3. Copy Constructor
RPN::RPN(const RPN &other) : Holder(other.Holder)
{
    // The member initializer list handles the deep copy of the stack.
    // std::stack's copy constructor is safe and efficient.
}

// 4. Copy Assignment Operator
RPN &RPN::operator=(const RPN &other)
{
    if (this != &other)
    {                          // Self-assignment check
        Holder = other.Holder; // std::stack's assignment operator performs the copy
    }
    return *this;
}

int RPN::myReadNum(std::string strNum, int min = 0, int max = 9)
{
    if (strNum[0] == ' ') // so this check if there is an espace in the first becase stdstream skip spaces
        throw std::runtime_error("{" + strNum + "} accept only single space between operators or numbers .");

    int num;
    std::stringstream strSteram(strNum);

    strSteram >> num;

    if (strSteram.fail() || !strSteram.eof())
        throw std::runtime_error("{" + strNum + "} find overflow or not an integer number .");
    else if (num < min || num > max)
        throw std::runtime_error("{" + strNum + "} a negative number or a number larger or equal 10 .");

    return num;
}

void RPN::processSignleOperator(char op)
{
    if (Holder.size() < 2)
        throw std::runtime_error("Requires a minimum of 2 numbers for this operation (e.g., addition, subtraction, etc.");

    double second = Holder.top();
    Holder.pop();
    double first = Holder.top();
    Holder.pop();

    double result;
    switch (op)
    {
    case '+':
        result = first + second;
        break;
    case '-':
        result = first - second;
        break;
    case '*':
        result = first * second;
        break;
    case '/':
        if (second == 0)
            throw std::runtime_error("Division by zero is undefined.");
        result = first / second;
        break;
    }

    if (result > INT_MAX || result < INT_MIN)
        throw std::runtime_error("overflow, we accept only between MAX_INT and MIN_INT");

    Holder.push(result);
}

void RPN::calculateOneLine(const std::string &line)
{
    std::stringstream inp(line);
    std::string token = ""; // eiter a operator or a num

    while (std::getline(inp, token, ' '))
    {
        if (token.find_first_of("+-/*") != std::string::npos)
        {
            if (token.size() > 1)
                throw std::runtime_error("{" + token + "} problem near operator");
            this->processSignleOperator(token[0]); // here i will proces the operator and check errors
            continue;
        }
        Holder.push(myReadNum(token));
    }

    if (Holder.size() != 1)
        throw std::runtime_error("a lot of number or 0 number, number should equal (the size of {operators - 1})");

    std::cout << Holder.top() << std::endl;
}
