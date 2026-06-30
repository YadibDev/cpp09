/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   BitcoinExchange.hpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yadib <yadib@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/13 11:39:19 by yadib             #+#    #+#             */
/*   Updated: 2025/11/16 20:59:41 by yadib            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once
#ifndef ___BitcoinExchange_hpp___
#define ___BitcoinExchange_hpp___

#include <map>
#include <iostream>
#include <fstream>
#include <sstream>

class BitcoinExchange
{
private:
    std::map<size_t, float> Database;
    const static std::string databaseFile;

    void parseLineCsv(std::string &line);
    void insertFullDatabase();
    void isValidCsvFile(const std::string &csvFileName);

    unsigned int myReadNum(std::string strNum, unsigned int max, std::string error);
    size_t DateToNum(std::string &dateStr);
    float ValueToFloat(std::string &value);

public:
    BitcoinExchange();
    void calculateProfitAtDate(const std::string &inputLine);
    BitcoinExchange(const BitcoinExchange &other);
    BitcoinExchange &operator=(const BitcoinExchange &other);
    ~BitcoinExchange();
};

#endif