/**
 * @file    Configuration.cpp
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
 * 'TrackSort' is a command-line utility for splitting tracks across multiple
 * sides.
 *
 * Implementation of the track splitter command line configuration Singleton.
 */

#include <future>
#include <iostream>

#include "Opts.h"
#include "Configuration.h"


/**
 * @section Command line parameter initialisation.
 */

/**
 * Display version message.
 *
 * @param  name - of application.
 */
int Configuration::version(void) const
{
    std::cout << "Version 1.0 of " << name << '\n';

    return 2;
}

const Opts::OptsType optList
{
    { 'h', "help",      NULL,       "This help page and nothing else." },
    { 'v', "version",   NULL,       "Display version." },
    { 0,   NULL,        NULL,       "" },
    { 'i', "input",     "string",   "Input directory containing files." },
    { 'r', "regex",     "string",   "Regular expression for identifying files of interest." },
    { 'c', "command",   "string",   "Command pattern using the following format specifiers:" },
    { 0,   NULL,        NULL,       "  %% - percent sign" },
    { 0,   NULL,        NULL,       "  %F - file path" },
    { 0,   NULL,        NULL,       "  %P - parent directory" },
    { 0,   NULL,        NULL,       "  %N - file name" },
    { 0,   NULL,        NULL,       "  %S - file stem" },
    { 0,   NULL,        NULL,       "  %E - file extension" },
    { 0,   NULL,        NULL,       "  %1 - entry index" },
    { 0,   NULL,        NULL,       "  %2 - entry index, minimum of 2 digits with leading 0" },
    { 0,   NULL,        NULL,       "  %3 - entry index, minimum of 3 digits with leading 0" },
    { 0,   NULL,        NULL,       "  %4 - entry index, minimum of 4 digits with leading 0" },
    { 's', "start",     "int",      "Value to start indexing from." },

    // { 'c', "csv",       NULL,       "Generate output as comma separated variables." },
    // { 'a', "delimiter", "char",     "Character used to separate csv fields." },
    { 'x', NULL,        NULL,       "" },

};
Opts optSet{optList, "    "};

/**
 * @brief Display help message.
 * 
 * @param name of application.
 * @return auto indicate processing should be aborted.
 */
int Configuration::help(const std::string & error) const
{
    std::cout << "Usage: " << name << " [Options]\n";
    std::cout << '\n';
    std::cout << "  Generates a list commands based on a given directory and command pattern.\n";
    std::cout << '\n';
    std::cout << "  Options:\n";
    std::cout << optSet;

    if (error.empty())
        return 1;

    std::cerr << "\nError: " << error << "\n";

    if (optSet.isErrors())
    {
        std::cerr << "\n";
        optSet.streamErrors(std::cerr);
    }

    return -1;
}


/**
 * @brief Process command line parameters with help from getopt_long() and
 * update global variables.
 * 
 * @param argc command line argument count.
 * @param argv command line argument vector.
 * @return int error value or 0 if no errors.
 */
int Configuration::parseCommandLine(int argc, char *argv[])
{
    setName(argv[0]);

    optSet.process(argc, argv);
    if (optSet.isErrors())
        return help("valid arguments required.");

    for (const auto & option : optSet)
    {
        switch (option.getOpt())
        {
        case 'h': return help("");
        case 'v': return version();

        case 'i': setInputPath(option.getArg()); break;
        case 'r': setNameRegex(option.getArg()); break;
        case 'c': setCommand(option.getArg()); break;
        case 's': setStart(option.getArg()); break;

        case 'x': enableDebug(); break;

        default: return help("internal error.");
        }
    }

    return 0;
}


/**
 * @brief Initialise 'TrackSort' using command line input and ensure we only
 * do it once.
 * 
 * @param argc command line argument count.
 * @param argv command line argument vector.
 * @return int error value or 0 if no errors.
 */
int Configuration::initialise(int argc, char *argv[])
{
    static std::once_flag virgin;
    int ret = 0;

    std::call_once(virgin, [&](){ ret = parseCommandLine(argc, argv); });

    return ret;
}


/**
 * @section track splitter configuration data.
 */

/**
 * @brief Display the configuration defined by the command line parameters.
 * 
 * @param os output stream on which to display.
 */
void Configuration::display(std::ostream &os) const
{
    os << "Config is " << std::string{isValid() ? "" : "NOT "} << "valid\n";
    os << "Input path: " << getInputPath() << "\n";
    os << "Name Regex: \"" << getNameRegex() << "\"\n";
    os << "getCommand: \"" << getCommand() << "\"\n";
    os << "Start:      " << getStart() << "\n";
}

/**
 * @brief check the validity of the configuration defined by the command line
 * parameters.
 * 
 * @param showErrors if true, send error messages to standard error. 
 * @return true if the configuration is valid.
 * @return false otherwise.
 */
bool Configuration::isValid(bool showErrors)
{
    namespace fs = std::filesystem;

    const auto & inputFile{getInputPath()};

    if (inputFile.string().empty())
    {
        if (showErrors)
            std::cerr << "\nInput file must be specified.\n";

        return false;
    }

    if (!fs::exists(inputFile))
    {
        if (showErrors)
            std::cerr << "\nInput file " << inputFile << " does not exist.\n";

        return false;
    }

    return true;
}

