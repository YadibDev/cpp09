/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yadib <yadib@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/13 11:39:13 by yadib             #+#    #+#             */
/*   Updated: 2025/12/16 15:41:51 by yadib            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <iostream>
#include <map>
#include "BitcoinExchange.hpp"
#include <iomanip>
#define RED "\033[31m"
#define RESET "\033[0m"


// test last time the program then go to the ex02
int main(int ac, char **argv)
{
    if (ac != 2)
    {
        std::cout << "Error: input file not found or more than one argument\n";
        return 1;
    }

    try
    {
        BitcoinExchange test;

        std::string line;
        std::ifstream inp(argv[1]);

        if (inp.is_open() == false)
            throw std::runtime_error("file not open");
        while (getline(inp, line))
        {
            if (line == "date | value")
                continue;
            try
            {
                test.calculateProfitAtDate(line);
            }
            catch (std::exception &e)
            {
                std::cout << RED;
                std::cout << "Error: " << e.what() << RESET << std::endl;
            }
        }
    }
    catch (std::exception &e)
    {
        std::cout << RED;
        std::cout << "Error: " << e.what() << RESET << std::endl;
        return 1;
    }

    return 0;
}

