/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yadib <yadib@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/13 13:59:00 by yadib             #+#    #+#             */
/*   Updated: 2025/11/18 14:10:41 by yadib            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <iostream>
#include <sstream>
#include "RPN.hpp"

#define RED "\033[31m"
#define RESET "\033[0m"

int main(int ac, char **argv)
{
    if (ac != 2)
    {
        std::clog << RED << "there is no input, or too many argument" << RESET << std::endl;
        return 1;
    }
    
    std::string line = argv[1];    
    try
    {

        RPN myCalcule;
        myCalcule.calculateOneLine(line);
        
    }
    catch (std::exception &e)
    {
        std::clog << RED << "Error: "  << e.what() << RESET << std::endl;
        std::clog << RED << "       "  << " ^" << RESET << std::endl;
        return 1;
    }
}