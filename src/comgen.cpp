/**
 * @file    comgen.cpp
 * @author  Phil Lockett <phillockett65@gmail.com>
 * @version 1.0
 *
 * @section LICENSE
 *
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License as
 * published by the Free Software Foundation; either version 2 of
 * the License, or (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but
 * WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU
 * General Public License for more details at
 * https://www.gnu.org/copyleft/gpl.html
 *
 * @section DESCRIPTION
 *
 * 'comgen' is a command-line utility for generating multiple commands.
 *
 * Implementation of 'comgen'.
 */

#include <iostream>
#include <string>
#include <string_view>
#include <cstring>
#include <list>
#include <algorithm>
#include <filesystem>
// #include <unordered_map>
#include <set>
#include <regex>

#include "Configuration.h"
#include "Utils.h"


const std::string DIGITS{"0123456789"};
namespace fs = std::filesystem;



///////////////////////////////////////////////////////////////////////////////

std::list<fs::directory_entry> files{};


///////////////////////////////////////////////////////////////////////////////

/**
 * @brief Identify if the directory entry indicates a target file.
 * 
 * @param entry in directory.
 * @return true if the directory entry has a target filename format, false otherwise.
 */
bool isTargetFile(const fs::directory_entry & entry)
{
    if (!entry.is_regular_file())
        return false;

   std::regex nameRegex(Configuration::getNameRegex());

   return std::regex_match(entry.path().filename().string(), nameRegex);
}

void readFiles(void)
{
    const auto path(Configuration::getInputPath());

    for (fs::directory_entry const& entry : fs::directory_iterator(path))
    {
        if (isTargetFile(entry))
        {
            files.emplace_back(entry);
        }
    }
}


///////////////////////////////////////////////////////////////////////////////

void parseCommand(int i, const fs::directory_entry & entry)
{
    bool formatting{};  // format specifier.
    std::string_view view{Configuration::getCommand()};
    for (auto ch : view)
    {
        if (formatting)
        {
            formatting = false;
            switch (ch)
            {
            case '%': std::cout << '%'; break;

            case 'F': std::cout << entry.path().string();   break;
            case 'P': std::cout << entry.path().parent_path().string(); break;
            case 'N': std::cout << entry.path().filename().string();    break;
            case 'S': std::cout << entry.path().stem().string();        break;
            case 'E': std::cout << entry.path().extension().string();   break;

            case '1': std::cout << i; break;
            case '2': std::cout << std::setfill('0') << std::setw(2) << i;  break;
            case '3': std::cout << std::setfill('0') << std::setw(3) << i;  break;
            case '4': std::cout << std::setfill('0') << std::setw(4) << i;  break;

            default: std::cout << "???";
            }
        }
        else if (ch == '%')
        {
            formatting = true;
        }
        else
        {
            std::cout << ch;
        }
    }
    std::cout << "\n";
}

void processFiles(void)
{
    int i{Configuration::getStart()};
    const auto path(Configuration::getInputPath());

    for (const auto & entry : files)
    {
        parseCommand(i, entry);
        // std::cout << "Current path is:\t" << entry.path() << '\n';
        // std::cout << "Current root name is:\t" << entry.path().root_name() << '\n';
        // std::cout << "Current root dir is:\t" << entry.path().root_directory() << '\n';
        // std::cout << "Current root path is:\t" << entry.path().root_path() << '\n';
        // std::cout << "Current relative is:\t" << entry.path().relative_path() << '\n';
        // std::cout << "Current parent path is:\t" << entry.path().parent_path() << '\n';
        // std::cout << "Current file name is:\t" << entry.path().filename() << '\n';
        // std::cout << "Current file stem is:\t" << entry.path().stem() << '\n';
        // std::cout << "Current extension is:\t" << entry.path().extension() << '\n';
        // std::cout << "\n";

        ++i;
    }
}


///////////////////////////////////////////////////////////////////////////////

/**
 * @section Process the command line parameters.
 *
 */

/**
 * @brief Process the command line parameters.
 * 
 * @param argc command line argument count.
 * @param argv command line argument vector.
 * @return int error value or 0 if no errors.
 */
int init(int argc, char *argv[])
{
    int i = Configuration::instance().initialise(argc, argv);
    if (i != 0)
    {
        return i;
    }

    if (Configuration::isDebug())
    {
        dumpArgs(argc, argv);

        std::cout << "\n" << Configuration::instance() << "\n";
    }

    if (!Configuration::isValid(true))
    {
        return -1;
    }

    return 0;
}

/**
 * @brief System entry point.
 * 
 * @param argc command line argument count.
 * @param argv command line argument vector.
 * @return int error value or 0 if no errors.
 */
int main(int argc, char *argv[])
{
    const int i{init(argc, argv)};
    if (i < 0)      return 1;    // Error.
    else if (i > 0) return 0;    // No further processing.

    readFiles();
    processFiles();

	return 0;
}
