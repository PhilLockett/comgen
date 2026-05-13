# comgen
`comgen` is a multi command generator.

**THIS UTILITY CAN BE USED TO OVERWRITE EXISTING FILES.**

**USE AT OWN RISK.**

## Overview
`comgen` generates multiple command-line commands that only differ in a file
name. 
A directory is specified as the source of the file names. 
A regular expression can be used to filter out unwanted file names. 
A command pattern specifies the commands to be generated. 

To use `comgen` you will need a C++ compiler and 'make' utility installed. 

## Usage
With `comgen` installed the following command will display the help page:

    $ **comgen --help**
    Usage: comgen [Options]

      Generates a list commands based on a given directory and command pattern.

      Options:
        -h --help             This help page and nothing else.
        -v --version          Display version.

        -i --input <string>   Input directory containing files.
        -r --regex <string>   Regular expression for identifying files of interest.
        -c --command <string> Command pattern using the following format specifiers:
                                %% - percent sign
                                %F - file path
                                %P - parent directory
                                %N - file name
                                %S - file stem
                                %E - file extension
                                %1 - entry index
                                %2 - entry index, minimum of 2 digits with leading 0
                                %3 - entry index, minimum of 3 digits with leading 0
                                %4 - entry index, minimum of 4 digits with leading 0
        -s --start <int>      Value to start indexing from.

### Input directory
A directory is specified with the `-i` command (or `--input`) as the source of 
the file names. 
The default value is the current directory. 

### Regular expression filter
A regular expression can be used to file out unwanted file names. 
The regular expression is specified using the `-r` command (or `--regex`). 
This is only applied to the file name and not any part of the file path. 
The default is to allow all files. 

### Command pattern
The required commands are specified using the command pattern. 
The command pattern is specified using the `-c` command (or `--command`). 
Multiple format specifiers are available to make each generated command 
specific to a file. 
The default command pattern exercises multiple format specifiers. 

The format specifiers are:

#### %% - percent sign
A percentage sign needs to be escaped with "%%".

#### %F - file path
The full path of the file.

#### %P - parent directory
The parent directory, matches the input directory.

#### %N - file name
The file name including extension.

#### %S - file stem
The file name without extension.

#### %E - file extension
The file extension including the '.'.

#### %1 - entry index
The file entry index. 
This may be useful if files are to be renamed sequentially.
For example "face%1.png" ignores the actual (.png) file name and creates a new 
name instead based on the files position in the sequence of file names.

#### %2 - entry index, 2 digits
Same as above but uses a minimum of 2 digits with leading '0' as needed.

#### %3 - entry index, 3 digits
Same again but uses a minimum of 3 digits with leading '0's.

#### %4 - entry index, 4 digits
Same again but uses a minimum of 4 digits with leading '0's.

### Start index
If necessary the file entry index start point can be changed with `-s` (or 
`--start`). 
The default start index is 1. 

## Cloning and Installing
To clone, install and run this code, execute the following unix/linux commands:

    $ **git clone https://github.com/PhilLockett/comgen.git**
    $ **cd comgen/**
    $ **chmod +x fix.sh**
    $ **./fix.sh**
    $ **./configure**
    $ **make**
    $ **sudo make install**

Once installed, `comgen` can be run from any directory.

## Creating a tar file
Sometimes it is more convenient to use a tar file to share software than 
connect to GitHub. The following command will create a tar file called 
'comgen-1.0.tar.gz' from a cloned copy of the code:

    $ **cd comgen/**
    $ **make dist**

## Installing from tar file
The install process described in the INSTALL document is generic. For 
completeness the install process is also described here.

The following command will unpack the tar file.

    $ **tar zxf comgen-1.0.tar.gz**

After unpacking, issue the following shell commands:

    $ **cd comgen-1.0/**
    $ **./configure**
    $ **make**
    $ **sudo make install**

## Uninstalling and cleaning up
To uninstall `comgen`, run the following command from the directory used to run
'./configure', 'make' and 'make install':

    $ **sudo make uninstall**

Once uninstalled, delete the 'comgen' directory and all it's contents (it can easily
be cloned again).

## Examples
### Defaults only
To check a file:

    $ **comgen**
    1 01 % ./.gitignore . .gitignore .gitignore
    2 02 % ./aclocal.m4 . aclocal.m4 aclocal .m4
    3 03 % ./AUTHORS . AUTHORS AUTHORS
    .
    .
    .
    17 17 % ./NEWS . NEWS NEWS
    18 18 % ./README . README README
    19 19 % ./README.md . README.md README .md

### Modify All files
In this example we have a subdirectory called "1" that contains the following 
files:
    back.png
    front.jpg
    image1.jpg
    image2.png
    image3.gif

We have a target subdirectory called "2". 
We wish to use [ImageMagick](https://imagemagick.org) to convert all image 
files to the .jpg format. 
This is a trivial example, but in cases involving hundreds of files it would 
not be. 

The simple solution is:
    $ **comgen -i './1' -c "magick %F ./2/%S.jpg"**
    magick ./1/back.png ./2/back.jpg
    magick ./1/front.jpg ./2/front.jpg
    magick ./1/image1.jpg ./2/image1.jpg
    magick ./1/image2.png ./2/image2.jpg
    magick ./1/image3.gif ./2/image3.jpg

### Selectively modify files
Using the above scenario, a more elegant solution may be to use the following 
2 steps:
    $ **comgen -i './1' -r '.*\.jpg$' -c "cp %F ./2/%N"**
    cp ./1/front.jpg ./2/front.jpg
    cp ./1/image1.jpg ./2/image1.jpg

    $ **comgen -i './1' -r '.*(\.png$|\.gif$)' -c "magick %F ./2/%S.jpg"**
    magick ./1/back.png ./2/back.jpg
    magick ./1/image2.png ./2/image2.jpg
    magick ./1/image3.gif ./2/image3.jpg

### Renaming files
Using the above scenario, Alternatively the names may needs to be adjusted first:

    $ **comgen -i './1' -c "cp %F ./2/image%2%E"**
    cp ./1/back.png ./2/image01.png
    cp ./1/front.jpg ./2/image02.jpg
    cp ./1/image1.jpg ./2/image03.jpg
    cp ./1/image2.png ./2/image04.png
    cp ./1/image3.gif ./2/image05.gif

Of course none of these `comgen` examples actually execute these commands. 
The output must be captured and used in a script file.

## Points of interest
This code has the following points of interest:

  * Uses Opts to help handle command line parameters.
  * The command line parameters are stored in the Config class.
  * The Config class is implemented as a singleton.
  * The Config setters are private so only methods and friends can use them.
