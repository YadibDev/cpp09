/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   BitcoinExchange.cpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yadib <yadib@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/13 11:39:23 by yadib             #+#    #+#             */
/*   Updated: 2025/11/17 21:11:01 by yadib            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "BitcoinExchange.hpp"
#include <cmath>
const std::string BitcoinExchange::databaseFile = "data.csv";

// data base scope take it and parse it
void BitcoinExchange::isValidCsvFile(const std::string &csvFileName)
{
    if (csvFileName.size() < 4)
        throw std::runtime_error("extention file must be in .csv format");
    std::string extention = csvFileName.substr(csvFileName.size() - 4);
    if (extention != ".csv")
        throw std::runtime_error("extention file should be {.csv}");
}

void BitcoinExchange::parseLineCsv(std::string &line)
{
    std::stringstream fileAsStr(line);

    std::string date = "";
    size_t countDays;

    float price;

    std::getline(fileAsStr, date, ','); // take date

    date += ' ';
    countDays = this->DateToNum(date);

    fileAsStr >> price; // take price fileAsStr the input of it will convert it to float and put it in price variable

    if (fileAsStr.fail() || !fileAsStr.eof())
        throw std::runtime_error("while parsing in price");

    Database.insert(std::pair<size_t, float>(countDays, price));
}

void BitcoinExchange::insertFullDatabase()
{
    // check is valie file
    isValidCsvFile(databaseFile.c_str());

    std::ifstream input(databaseFile.c_str());
    std::string line = "";

    if (input.is_open() == false)
        throw std::runtime_error("bad database file does not exist");

    std::getline(input, line); // skip header;
    if (line != "date,exchange_rate")
        throw std::runtime_error("bad database header");

    while (std::getline(input, line))
        parseLineCsv(line);
    
    if (Database.size() == 0)
        throw std::runtime_error("emtpy input there is no Database");
}

// form canonical requirement
BitcoinExchange::BitcoinExchange()
{
    insertFullDatabase();
}

BitcoinExchange::BitcoinExchange(const BitcoinExchange &other)
{
    *this = other;
}

BitcoinExchange &BitcoinExchange::operator=(const BitcoinExchange &other)
{
    if (&other == this)
        return *this;
    this->Database = other.Database;
    return *this;
}

BitcoinExchange::~BitcoinExchange()
{
}

unsigned int BitcoinExchange::myReadNum(std::string strNum, unsigned int max, std::string error)
{
    if (strNum[0] == ' ') // so this check if there is an espace in the first becase stdstream skip spaces
        throw std::runtime_error(error);

    unsigned int num;
    std::stringstream strSteram(strNum);

    strSteram >> num; // this skip espaces

    if (strSteram.fail() || !strSteram.eof() || num == 0 || (num > max && max != 0))
        throw std::runtime_error(error);

    return num;
}

size_t BitcoinExchange::DateToNum(std::string &dateStr)
{
    int monthsDays[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int prefix[12] = {31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334, 365}; // improve the complexity speed

    std::stringstream strStream(dateStr);
    std::string dummy;

    std::getline(strStream, dummy, '-');
    unsigned int year = this->myReadNum(dummy, 0, std::string("invalid {date | value}, format yyyy-mm-dd (maybe the [--Year--] is wrong)"));

    std::getline(strStream, dummy, '-');
    unsigned int month = this->myReadNum(dummy, 12, std::string("invalid {date | value}, format yyyy-mm-dd (maybe the [--Month--] is wrong)"));

    monthsDays[1] += __isleap(year); // make february = 29 if it's a leeap year

    std::getline(strStream, dummy, ' ');
    unsigned int day = this->myReadNum(dummy, monthsDays[month - 1], std::string("invalid {date | value},  format yyyy-mm-dd (maybe the [--Day--] is wrong)"));

    long int sizeSt = dateStr.size();

    if (strStream.tellg() != sizeSt)
        throw std::runtime_error("invalid format must be 'date | value'");

    size_t totalDays = 0;
    if (month > 1)
        totalDays += prefix[month - 2];

    totalDays += day + (__isleap(year) && month >= 3);

    totalDays += ((year - 1) / 4) - ((year - 1) / 100) + ((year - 1) / 400) + ((year - 1) * 365); // a formula to calculate from beginer year to now how many days pass

    return totalDays;
}

float BitcoinExchange::ValueToFloat(std::string &value)
{
    if (value[0] != ' ')
        throw std::runtime_error("invalid format must be 'date | value'");

    value.erase(0, 1);
    
    if (value[0] == ' ')
        throw std::runtime_error("invalid format must be 'date | value'");
    
    std::stringstream strStream(value);

    float res;

    strStream >> res;

    if (strStream.fail() || res < 0.00 || res > 1000.0)
        throw std::runtime_error("too large a number. or a negative number, or an overflow who knows");
    else if (strStream.eof() == false)
        throw std::runtime_error("syntax error should be {date | value}");
    return res;
}

void BitcoinExchange::calculateProfitAtDate(const std::string &inputLine)
{
    std::string date;
    std::string countStr;
    size_t dateAsDays;
    std::stringstream inputStream(inputLine);


    double bitcoinCount;

    getline(inputStream, date, '|');

    dateAsDays = this->DateToNum(date);

    getline(inputStream, countStr);

    bitcoinCount = this->ValueToFloat(countStr);

    std::map<size_t, float>::iterator it = Database.lower_bound(dateAsDays);

    if (it == Database.begin() && dateAsDays < it->first)
        throw std::runtime_error("too low date , bitcoin does not exist in this time");
    
    if (it == Database.end() || it->first != dateAsDays)
        --it;

    std::cout << date << "==> " << bitcoinCount << " = " << bitcoinCount * it->second << std::endl;
}
