/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   RPN.hpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yadib <yadib@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/13 13:58:53 by yadib             #+#    #+#             */
/*   Updated: 2025/11/17 21:20:29 by yadib            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once
#ifndef ___RPN_HPP___
#define ___RPN_HPP___

#include <stack>
#include <iostream>
#include <sstream>
#include <climits>

class RPN
{
private:
    std::stack<double> Holder;
    int myReadNum(std::string strNum, int min, int max);
    void processSignleOperator(char op);

public:
    // 1. Default Constructor (Explicitly defined, but often compiler-generated)
    RPN();

    // 2. Destructor (~RPN)
    ~RPN();

    // 3. Copy Constructor (RPN(const RPN&))
    RPN(const RPN &other);

    // 4. Copy Assignment Operator (RPN& operator=)
    RPN &operator=(const RPN &other);

    void calculateOneLine(const std::string &line);
};

#endif
