<a name="readme-top"></a>

# Program - Intro to Programming in Xv6


THIS IS AN XV6 ASSIGNMENT.

 

NOTE: You will not be able to use the standard C libraries,

DO NOT INCLUDE THEM IN YOUR PROGRAM.

 

Instructions and videos for getting you environment prepared are in the course page: Installing xv6-riscv on Linux Mint Debian Edition 6 (LMDE 6) and other recent Linux Distributions

I provide a lot of information in my assignments.  I recommend reading all of it, rather than just skimming the requirements part.  Videos you might watch:

How to start your first xv6-riscv program

Links to an external site. (20 min)

Searching for files with grep

Links to an external site.  (13 min)

 
Why are we doing this?:

Because we will be programming in a non-Linux environment, we need to get used to developing code, compiling, and running it there.  This program will expose you to several of the library and system calls available in the Xv6-riscv environment and teach you how to include those libraries and to search for information within the code base.  The purpose of the final part of this assignment is to give you a little experience with the Linux command line while researching what files are used to implement ALL system calls.  We will be adding system calls in our next Xv6 program and knowing what files to change ahead of time will simplify that process for you.

 

Objectives:

    Compile Xv6 (should have been done the first week)
    Run Xv6 (should have been done the first week)
    Gain basic understandings of how Xv6 works
    Create a user program that runs on Xv6 and calls system calls
    Document the files associated with system calls in Xv6

Overall assignment:

    Write a program that
        Prints your name to the console  (printing is a system call)
        Opens a file named bob.txt   (file access and writing is a system call)
        Asks the user to enter a string to save  (reading input from the keyboard is a system call)
        Saves the entered string to the file bob.txt  (also system call)
        Closes the file bob.txt and exits  (yes, this one too)
    Research the following system calls (or others of your choosing) in the Xv6-riscv environment by finding the source code files associated with them using the grep command as documented below.  You MUST look for common files listed for all the system calls you search for.  Your final listing should contain only files that need to be modified to create a new system call.  My suggested calls to search for are:
      - getpid
     - chdir
     - fork
     - open
    NOTE:  two are file system oriented and two are process oriented system calls. 

    Once you have identified all the files, you will need to determine which ones contain source code. You should compare the files listed for ALL of the system calls you search for and ONLY LIST THOSE THAT ARE COMMON TO TWO OR MORE OF THE SYSTEM CALLS.  For each of the common files (there should be no more than six), look at the contents and try to determine what you see inside.  How does this file help to implement a system call?  The goal is to determine what files we need to change if we are adding to the system calls available in the Xv6 system and to understand how the file is used to make system calls work.  Create a text file called System_Calls that lists each of the common files and contains a one line description of its action in implementing system calls (give your best guess answer, all reasonable answers will receive credit).  Save that file in the top level xv6-riscv folder.

Background information:

Searching with grep   "grep" is a program that performs searches for regular expressions.  To use this command, you should be in your Xv6 directory.  Open a console window and change to the Xv6 directory.  To reduce the number of files that return, perform a "make clean" to remove those files created during the compilation process, as they are not source files. 

The syntax for grep is:   grep [options] <search string> <search path>

For example, to search for getpid in the top and subdirectories type:  
             grep -nr getpid *

This will search all the files recursively the current directory for the string "getpid" and list the line numbers where "getpid" is found.  You should receive nine lines when executing this command in a clean Xv6 directory, with seven files listed.  Two files only contain calls to the function (one of them is usertests.c)  and should not be included, leaving five files with all the code necessary to implement getpid.

The other system calls occur more often and require some flags to reduce our search space.  We will do this using a command line pipe and the "-v" flag, which is the shorthand version of "-invert-match".  Basically we are removing lines that are calls to the system call by saying only include lines that don't have the strings.  Some of the strings you may want to remove are:

    =
    printf
     if
    //

For example, when searching for open, we would type:

     grep -nr open * | grep -v = | grep -v printf | grep -v " if" | grep -v "//"

Note that the if is preceded by a space and the slash is a special character, so they are put inside quotations.

We can also get a list of only the files that contain the strings using the "list" flag, "-l" which is a letter.  This will not help you determine which files contain the code, but will give you an idea of how many files you are searching. 

You can't combine the "-l" flag with the other flags.  Make sure you ignore places where the functions are called.  Look for where a function name is used for a declaration, as a string, or in a compiler directive (e.g., #define).  The function definition (or an extern statement) will look like a function prototype:

 <return-type>   <function-name>  ( <list-of-parameters> )

NOTE:  System calls will appear as <name>, sys_<name> , and SYS_<name> depending on what part of the implementation you are looking at (for example,  open,   sys_open,  and  SYS_open for the "open" system call). 

You can reduce this further by adding more "invert match" flags such as:

| grep -v "(open"  |  grep -v "= open" 

Look at the output you are getting and see what can help.  You ultimately should have five or six files (but two of them will serve the same purpose...  ).  Just give your best guess at what is happening in each file. 
Compiling for Xv6:

Including libraries in your Xv6 program:  Because we are programming in the Xv6 environment, the standard C libraries will not work. You need to look at the user.h file to see what functions are provided in the API for both the system calls and the libraries.  These commands also have a different interface (for example, printf needs to have the file descriptor provided).  DO NOT USE THE STANDARD C LIBRARY INCLUDE STATEMENTS!!!! Everything you include is in a directory relative to the Makefile, so you need to use quotation marks and indicate which subdirectory the file is in.  For this assignment you will need:

#include "kernel/types.h"
#include "user/user.h"
#include "kernel/fcntl.h"

How to compile your code:  The Xv6 environment uses a Makefile to compile and to start the Qemu emulator using the Xv6 system.  You will need to make only one addition to the Makefile to compile your code.  Programs that are visible to users are listed starting on line 118 of the Makefile.  You will need to add your file to this list.  NOTE:  you must include the name of the C file that you are compiling, without appending the  ".c" extension.  The last entry of the list is on line 134.  You can copy this line and change the name "zombie" to the name of your file.  For example, my solution file is named "first.c" and therefore I want the compiled executable to be "first".  You can see the executable listed in the sample output below.  The line I add will be:

$U/_first\

How to include your system call information:   Create a file  named System_Calls in your Xv6 folder.  The file should contain YOUR NAME, the date, and the list of files you identified along with the one line description of each file.  Because this file is in your xv6-riscv folder it will be submitted when you create and submit your zip file.  Please make the file a text document.

What to turn in:

    Your Xv6 folder compressed into a zip file into Canvas
        Type "make clean" to remove the compilation files and remove all git repository information from your directory before zipping (with the git files the zip will be about 13 MB, without them it will be about 350 KB).  
        Zip your file using either the command line or the GUI and archive tool (right click in the file browser)
        Upload your zip file directly from your virtual machine to Canvas

Sample Output:

xv6 kernel is booting

hart 1 starting
hart 2 starting
init: starting sh
$ ls
.              1 1 1024
..             1 1 1024
README         2 2 2305
cat            2 3 34320
echo           2 4 33184
forktest       2 5 17536
grep           2 6 37736
init           2 7 33648
kill           2 8 33112
ln             2 9 32936
ls             2 10 36240
mkdir          2 11 33176
rm             2 12 33168
sh             2 13 55744
stressfs       2 14 34032
usertests      2 15 181776
grind          2 16 48920
wc             2 17 35240
zombie         2 18 32536
first          2 19 33304
console        3 20 0
$ first 

Hello!  Welcome to Xv6-RISCV version
My name is Bob the Builder, and I, with Waldo Wildcat, 
will be your guide on this glorious journey ;-)

Please enter a string you'd like to save: Hello Dr. Falken! Would you like to play a nice game of chess?

That's all, thanks for taking part in this experiment.

$ ls 
.              1 1 1024
..             1 1 1024
README         2 2 2305
cat            2 3 34320
echo           2 4 33184
forktest       2 5 17536
grep           2 6 37736
init           2 7 33648
kill           2 8 33112
ln             2 9 32936
ls             2 10 36240
mkdir          2 11 33176
rm             2 12 33168
sh             2 13 55744
stressfs       2 14 34032
usertests      2 15 181776
grind          2 16 48920
wc             2 17 35240
zombie         2 18 32536
first          2 19 33304
console        3 20 0
bob.txt        2 21 64
$ cat bob.txt
Hello Dr. Falken! Would you like to play a nice game of chess?
$ QEMU: Terminated

 

 
Intro to Programming in Xv6		
Intro to Programming in Xv6
Criteria	Ratings	Pts
XV6 compiles
	
15 pts
Full Marks
7.5 pts
Minor errors prevent compilation
3 or fewer errors in program prevent compilaton
0 pts
No Marks
	
/ 15 pts
when "ls" is run from inside XV6 your program "prog02" is listed
	
10 pts
Full Marks
5 pts
Program compiles correctly but not added to Xv6 image
0 pts
No Marks
	
/ 10 pts
when "prog02" is run it prints out your name
	
10 pts
Full Marks
0 pts
No Marks
	
/ 10 pts
after "prog02" is run a file named "bob.txt" exits. It is checked by "ls" inside XV6. It did not exist before "prog02" was run and does exist afterwards.
	
15 pts
Full Marks
0 pts
No Marks
	
/ 15 pts
by typing "cat bob.txt" the string entered to prog02 is displayed
	
10 pts
Full Marks
0 pts
No Marks
	
/ 10 pts
"System_Calls" has your name
	
5 pts
Full Marks
0 pts
No Marks
	
/ 5 pts
"System_Calls" provides an accurate list files are associated with system calls in XV6
	
20 pts
Full Marks
15 pts
List contains few extra files, but is missing one important file
10 pts
List contains many extra files that only call the system calls
5 pts
List is simply the output of the grep command.
0 pts
No Marks
	
/ 20 pts
"System_Calls" contains a reasonable description of how each identified program is used to implement system calls
	
15 pts
Full Marks
10 pts
Valiant attempt
7.5 pts
Non-specific dexcription of the process, not tied to other questions.
0 pts
No Marks
	
/ 15 pts
Total Points: 0

--------------------------------------------------------------------------------------------------------------------------
== We're Using GitHub Under Protest ==

This project is currently hosted on GitHub.  This is not ideal; GitHub is a
proprietary, trade-secret system that is not Free and Open Souce Software
(FOSS).  We are deeply concerned about using a proprietary system like GitHub
to develop our FOSS project. I have a [website](https://bellKevin.me) where the
project contributors are actively discussing how we can move away from GitHub
in the long term.  We urge you to read about the [Give up GitHub](https://GiveUpGitHub.org) campaign 
from [the Software Freedom Conservancy](https://sfconservancy.org) to understand some of the reasons why GitHub is not 
a good place to host FOSS projects.

If you are a contributor who personally has already quit using GitHub, please
email me at **bellKevin@pm.me** for how to send us contributions without
using GitHub directly.

Any use of this project's code by GitHub Copilot, past or present, is done
without our permission.  We do not consent to GitHub's use of this project's
code in Copilot.

![Logo of the GiveUpGitHub campaign](https://sfconservancy.org/img/GiveUpGitHub.png)

<p align="right">(<a href="#readme-top">back to top</a>)</p>
