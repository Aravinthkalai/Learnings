#! /bin/bash

# ─────────────────────────────────────────────
#  BASIC COMMANDS & VARIABLES
# ─────────────────────────────────────────────

pwd                          # Print current working directory
ls                           # List files in current directory
echo "Welcome"
echo "Hello World"

a=10
b=20
echo "Value of A : $a, value of b $b"

# ─────────────────────────────────────────────
#  ARITHMETIC using expr
# ─────────────────────────────────────────────

echo "add" `expr $a + $b`   # Addition       : 30
echo "sub" `expr $b - $a`          # Subtraction    : 10
echo "mul" `expr $b \* $a`         # Multiplication : 200 (escape * to avoid glob)
echo "div" `expr $b / $a`          # Division       : 2
echo "mod" `expr $b % $a`          # Modulus        : 0

# ─────────────────────────────────────────────
#  USER INPUT
# ─────────────────────────────────────────────

echo "enter your name"
read myname                          # Read input into variable
echo "Your name is $myname"

read -p "Enter the value ?" var      # -p shows inline prompt
echo "Your value $var"

# ─────────────────────────────────────────────
#  ENVIRONMENT VARIABLES
# ─────────────────────────────────────────────

export BK_VAR=30                     # Export makes variable available to child processes
echo "before running this script execute "source main.sh" comand to update env variable "
echo "after adding my variable to env "$BK_VAR

echo $HOME   # Home directory of current user
echo $PWD    # Current working directory
echo $USER   # Current logged-in username (fix: was $USR)

export BK_SR=300

# ─────────────────────────────────────────────
#  COMMAND LINE ARGUMENTS
#  Usage : ./main.sh Hello 12 30
#  $0 → script name, $1 $2 $3 → positional args
#  $# → total arg count
#  $* and $@ → all arguments
#  $? → exit status of last command (0=pass, non-zero=fail)
# ─────────────────────────────────────────────

echo "The args are $0 $1 $2 $3 and total arugs : $#"
echo "All args $*, $@"

# ─────────────────────────────────────────────
#  COMPARISON OPERATORS (inside $[ ] — arithmetic context)
#  Returns 1 for true, 0 for false
# ─────────────────────────────────────────────

echo "A and b are equal? "          $[$a == $b]   # 0 (false)
echo "A and b are not equal? "      $[$a != $b]   # 1 (true)
echo "A is less than B? "           $[$a < $b]    # 1 (true)
echo "A is greater than B "         $[$a > $b]    # 0 (false)
echo "A is greater than or equal to B " $[$a >= $b]  # 0 (false)
echo "A is less than or equal to B "    $[$a <= $b]  # 1 (true)

# ─────────────────────────────────────────────
#  IF / ELIF / ELSE
#  Syntax: if [ condition ]; then ... elif ... else ... fi
#  -gt : greater than | -lt : less than | -eq : equal
# ─────────────────────────────────────────────

read -p "Enter the number " number

if [ $number -gt 10 ]; then
    echo "The given number is greater than 10"
elif [ $number -eq 10 ]; then
    echo "The given number is equal to 10"
else
    echo "The given number is less than 10"
fi

# ─────────────────────────────────────────────
#  NESTED IF
# ─────────────────────────────────────────────

echo "nest if concept"
echo "==============="

if [ $number -gt 0 ]; then
    if [ $number -lt 10 ]; then
        echo "The given number is between 0 to 10"
    else
        echo "The given number is greater than 10 or equal to 10"
    fi
else
    if [ $number -lt 0 ]; then
        echo "The number is negative"
    else
        echo "The number is 0"
    fi
fi

# ─────────────────────────────────────────────
#  CASE STATEMENT (like switch-case in C)
#  Syntax:
#    case $var in
#      pattern) statements;;
#      *)       default;;
#    esac
# ─────────────────────────────────────────────

read -p "Enter case number between 1 to 3" casenum

case $casenum in
    1) echo "You entered 1";;
    2) echo "You entered 2";;
    3) echo "You entered 3";;
    *) echo "Invalid input exceeds 3 or wrong input";;   # Default case
esac

read -p "Enter case vehicle car, van, bike " vehicle

case $vehicle in
    "car")  echo "You entered car";;
    "van")  echo "You entered van";;
    "bike") echo "You entered bike";;
    *)
        echo "Invalid input exceeds 3 or wrong input"    # Multi-line default
        echo "Moving next concept";;
esac

# ─────────────────────────────────────────────
#  WHILE LOOP — runs while condition is TRUE
# ─────────────────────────────────────────────

a=0
while [ $a -lt 5 ]
do
    echo $a
    a=`expr $a + 1`     # Increment manually no ++ in bash expr
done
echo "Loop ended"

# ─────────────────────────────────────────────
#  UNTIL LOOP — runs while condition is FALSE (opposite of while)
# ─────────────────────────────────────────────

a=0
until [ $a -gt 5 ]
do
    echo $a
    a=`expr $a + 1`
done
echo "Loop ended"

# ─────────────────────────────────────────────
#  FOR LOOP
#  Syntax: for var in list; do ... done
# ─────────────────────────────────────────────

echo "for loop 1 starting"
for number in 1 2 3;               # Explicit list
do
    echo "Iteration 1 no $number"
done
echo "for loop 1 ending"

echo "for loop 2 starting"
for number in {1..3};              # Brace expansion range
do
    echo "Iteration 2 no $number"
done
echo "for loop 2 ending"

# ─────────────────────────────────────────────
#  BREAK & CONTINUE
#  break    → exit the loop immediately
#  continue → skip current iteration, go to next
#  set -x   → enable debug trace (prints each command before executing)
#  set +x   → disable debug trace
# ─────────────────────────────────────────────

echo "for loop 3 starting"
set -x
for number in {1..5};
do
    if [ $number -eq 4 ]; then
        break                      # Stop loop at 4
    elif [ $number -eq 2 ]; then
        continue                   # Skip 2
    else
        echo "Iteration 3 no $number"
    fi
done
set +x
echo "for loop 3 ending"

# ─────────────────────────────────────────────
#  FUNCTIONS
#  Syntax:
#    function name() { statements; }
#  Call: name
# ─────────────────────────────────────────────

function myfun()
{
    echo "Inside function "
}
myfun                              # Function call

# ── Function with arguments ──────────────────
#  $1, $2, $3 inside function = positional args passed to it

function newfun()
{
    echo "1st argument is $1"
    echo "2nd argument is $2"
    echo "3rd argument is $3"
}
newfun "Embedded" "World" $number

# ── Checking if parameter is passed / empty ──
#  -z "$1" → true if $1 is empty or not passed
#  BUG NOTE: Original messages were swapped — fixed below

function newfun2()
{
    if [ -z "$1" ]; then
        echo "No parameter passed"              # -z is true when empty
    else
        echo "Parameter passed and it is not empty"
    fi
}

newfun2            # No arg → "No parameter passed"
newfun2 "Hello"   # With arg → "Parameter passed and it is not empty"

# ── Function redefinition ─────────────────────
#  Bash is an interpreter — redefining a function replaces the previous one

function newfun2()
{
    echo "Since it is a interpreter then last function will over write the prev function"
}
newfun2

# ─────────────────────────────────────────────
#  VARIABLE SCOPE
#  By default all variables in bash are GLOBAL
# ─────────────────────────────────────────────

function myfun()
{
    NAME=$1
    echo "Hello world $NAME"
}
NAME="Embedded"
myfun $NAME

# Without 'local', function modifies the global NAME

function myfun()
{
    NAME=$1               # Global — overwrites outer NAME
    echo "My fun hello $NAME"
}

NAME="abc"
echo "Before call name : $NAME"   # abc
myfun "xyz"
echo "after call name : $NAME"    # xyz (global was changed)

# ── Local variable — scoped inside function only ──

function myfun()
{
    NAME=$1
    echo "Hello world $NAME"
}
NAME="Embedded"
myfun $NAME

function myfun()
{
    local NAME=$1         # 'local' keyword — does NOT affect outer NAME
    echo "My fun hello $NAME"
}

NAME="abc"
echo "Before call name : $NAME"   # abc
myfun "xyz"
echo "after call name : $NAME"    # abc (global preserved)

# ─────────────────────────────────────────────
#  FUNCTION RETURN VALUE
#  return → only returns exit code (0–255), accessible via $?
#  echo   → preferred way to return actual values, capture with $()
# ─────────────────────────────────────────────

function greatest_of_two_numbers()
{
    if [ $1 -gt $2 ]; then
        return "$1"       # Returns as exit code (limited to 0-255)
    else
        return "$2"
    fi
}
NUM1=15
NUM2=20
greatest_of_two_numbers $NUM1 $NUM2
echo $?                   # Prints exit code — works here but not reliable for large numbers

# Better approach: use echo + command substitution $()

function greatest_of_two_numbers()
{
    if [ $1 -gt $2 ]; then
        echo $1           # Echo the result
    else
        echo $2
    fi
}
NUM1=15
NUM2=20
RESULT=$(greatest_of_two_numbers $NUM1 $NUM2)   # Capture output
echo "Result : $RESULT"

# ─────────────────────────────────────────────
#  DEFAULT ARGUMENTS
#  ${var:-"default"} → use "default" if $var is empty/unset
# ─────────────────────────────────────────────

function myfun()
{
    echo "My first param default arg is ${1:-"Welcome"}"
    echo "My first param default arg is ${2:-"hello"}"
    echo "My first param default arg is ${3:-"world"}"
}

myfun                    # All defaults used
myfun "abc" "XYZ"        # $3 still uses default "world"

# ─────────────────────────────────────────────
#  READONLY VARIABLES (constants)
#  readonly → variable cannot be modified after declaration
# ─────────────────────────────────────────────

readonly VAR=20
echo "Before updateing VAR "$VAR
# VAR=10   ← Uncommenting this causes: ./main.sh: VAR: readonly variable
echo "After updateing VAR "$VAR

# ─────────────────────────────────────────────
#  DEBUGGING TIPS
#  bash -x main.sh      → trace entire script line by line
#  set -x / set +x      → trace only a specific block (see break/continue above)
# ─────────────────────────────────────────────



#  Output
#  =======
# vboxuser@ubuntu:~/Desktop/Shell_Script$ ./main.sh hello 12 30 20
# /home/vboxuser/Desktop/Shell_Script
#  invalid   Invalid  'main copy.sh'   main.sh
# Welcome
# Hello World
# Value of A : 10, value of b 20
# add 30
# sub 10
# mul 200
# div 2
# mod 0
# enter your name
# Aravinth
# Your name is Aravinth
# Enter the value ?20
# Your value 20
# before running this script execute source main.sh comand to update env variable 
# after adding my variable to env 30
# /home/vboxuser
# /home/vboxuser/Desktop/Shell_Script
# vboxuser
# The args are ./main.sh hello 12 30 and total arugs : 4
# All args hello 12 30 20, hello 12 30 20
# A and b are equal?  0
# A and b are not equal?  1
# A is less than B?  1
# A is greater than B  0
# A is greater than or equal to B  0
# A is less than or equal to B  1
# Enter the number 10
# The given number is equal to 10
# nest if concept
# ===============
# The given number is greater than 10 or equal to 10
# Enter case number between 1 to 32
# You entered 2
# Enter case vehicle car, van, bike car
# You entered car
# 0
# 1
# 2
# 3
# 4
# Loop ended
# 0
# 1
# 2
# 3
# 4
# 5
# Loop ended
# for loop 1 starting
# Iteration 1 no 1
# Iteration 1 no 2
# Iteration 1 no 3
# for loop 1 ending
# for loop 2 starting
# Iteration 2 no 1
# Iteration 2 no 2
# Iteration 2 no 3
# for loop 2 ending
# for loop 3 starting
# + for number in {1..5}
# + '[' 1 -eq 4 ']'
# + '[' 1 -eq 2 ']'
# + echo 'Iteration 3 no 1'
# Iteration 3 no 1
# + for number in {1..5}
# + '[' 2 -eq 4 ']'
# + '[' 2 -eq 2 ']'
# + continue
# + for number in {1..5}
# + '[' 3 -eq 4 ']'
# + '[' 3 -eq 2 ']'
# + echo 'Iteration 3 no 3'
# Iteration 3 no 3
# + for number in {1..5}
# + '[' 4 -eq 4 ']'
# + break
# + set +x
# for loop 3 ending
# Inside function 
# 1st argument is Embedded
# 2nd argument is World
# 3rd argument is 4
# No parameter passed
# Parameter passed and it is not empty
# Since it is a interpreter then last function will over write the prev function
# Hello world Embedded
# Before call name : abc
# My fun hello xyz
# after call name : xyz
# Hello world Embedded
# Before call name : abc
# My fun hello xyz
# after call name : abc
# 20
# Result : 20
# My first param default arg is Welcome
# My first param default arg is hello
# My first param default arg is world
# My first param default arg is abc
# My first param default arg is XYZ
# My first param default arg is world
# Before updateing VAR 20
# After updateing VAR 20
# vboxuser@ubuntu:~/Desktop/Shell_Script$ 