/**
 * @file    Configuration.h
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
 * Common interfaces for the track splitter.
 */

#if !defined _CONFIGURATION_H_INCLUDED_
#define _CONFIGURATION_H_INCLUDED_

#include <string>
#include <filesystem>

#include "Utils.h"

/**
 * @section track splitter configuration data.
 *
 * Implementation of the track splitter comand line configuration Singleton.
 */

class Configuration
{
private:
//- Hide the default constructor and destructor.
    Configuration(void) : 
        name{"comgem"}, inputPath{"."}, nameRegex{".*"}, command{"%% %F %P %N %S %E"},
        count{1}, csv{}, delimiter{','},
        debug{}
        {  }
    virtual ~Configuration(void) {}

    void display(std::ostream &os) const;

    std::string name;
    std::filesystem::path inputPath;
    std::string nameRegex;
    std::string command;

    size_t count;
    bool csv;
    char delimiter;

    bool debug;

    void setName(std::string value) { name = value; }
    void setInputPath(std::string name) { inputPath = name; }
    void setNameRegex(std::string value) { nameRegex = value; }
    void setCommand(std::string value) { command = value; }
    void setBoxes(std::string count) { count = std::stoi(count); }

    void enableCSV() { csv = true; }
    void setDivider(std::string div) { delimiter = div[0]; }

    void enableDebug(void) { debug = true; }

    int help(const std::string & error) const;
    int version(void) const;
    int parseCommandLine(int argc, char *argv[]);

public:
//- Delete the copy constructor and assignement operator.
    Configuration(const Configuration &) = delete;
    void operator=(const Configuration &) = delete;

    int initialise(int argc, char *argv[]);
    friend std::ostream & operator<<(std::ostream &os, const Configuration &A) { A.display(os); return os; }

    static Configuration & instance() { static Configuration neo; return neo; }

    static std::string & getName(void) { return instance().name; }
    static std::filesystem::path & getInputPath(void) { return instance().inputPath; }
    static std::string & getNameRegex(void) { return instance().nameRegex; }
    static std::string & getCommand(void) { return instance().command; }

    static size_t getBoxes(void) { return instance().count; }
    static bool isCSV(void) { return instance().csv; }
    static char getDelimiter(void) { return instance().delimiter; }

    static bool isDebug(void) { return instance().debug; }

    static bool isValid(bool showErrors = false);

};

#endif //!defined _CONFIGURATION_H_INCLUDED_
