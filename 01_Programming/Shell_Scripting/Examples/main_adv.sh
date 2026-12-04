#!/bin/bash

# ═══════════════════════════════════════════════════════════
#  MISSING BASH TOPICS — with examples and crisp comments
# ═══════════════════════════════════════════════════════════


# ─────────────────────────────────────────────
#  1. STRING OPERATIONS
# ─────────────────────────────────────────────

name="Embedded_World_2024"

echo "--- String Length ---"
echo ${#name}                        # ${#var} → number of characters : 19

echo "--- Substring Slicing ---"
echo ${name:9:5}                     # ${var:start:length} → "World"
echo ${name:0:8}                     # From index 0, 8 chars → "Embedded"

echo "--- Find and Replace ---"
echo ${name/_/-}                     # Replace FIRST _ with - → "Embedded-World_2024"
echo ${name//_/-}                    # Replace ALL _ with -   → "Embedded-World-2024"

echo "--- Remove Pattern ---"
echo ${name%_*}                      # Remove shortest match from END  → "Embedded_World"
echo ${name%%_*}                     # Remove longest match from END   → "Embedded"
echo ${name#*_}                      # Remove shortest match from START → "World_2024"
echo ${name##*_}                     # Remove longest match from START  → "2024"

echo "--- Upper / Lower Case ---"
echo ${name^^}                       # ALL uppercase → "EMBEDDED_WORLD_2024"
echo ${name,,}                       # ALL lowercase → "embedded_world_2024"

echo "--- grep : search pattern in text ---"
echo "Zephyr RTOS is great" | grep "RTOS"         # Prints line if pattern matches
echo "Zephyr RTOS is great" | grep -o "RTOS"      # -o → print only matched part
ls /etc | grep "^host"                             # Files starting with "host"

echo "--- sed : stream editor for find/replace ---"
echo "Hello World" | sed 's/World/Bash/'           # Replace World → Bash
echo "line1\nline2\nline3" | sed '2d'              # Delete line 2
echo "Embedded C" | sed 's/[aeiou]//g'            # Remove all vowels

echo "--- awk : column/field processor ---"
echo "Aravinth 90 85 92" | awk '{print $1}'        # Print 1st field → "Aravinth"
echo "Aravinth 90 85 92" | awk '{print $1, ($2+$3+$4)/3}' # Name + average
echo "10 20 30"          | awk '{sum=0; for(i=1;i<=NF;i++) sum+=$i; print sum}' # Sum all


# ─────────────────────────────────────────────
#  2. ARRAYS
# ─────────────────────────────────────────────

echo "--- Indexed Array ---"
protocols=("CAN" "I2C" "SPI" "UART")              # Declare array
echo ${protocols[0]}                               # Access by index → "CAN"
echo ${protocols[-1]}                              # Last element    → "UART"
echo ${protocols[@]}                               # All elements
echo ${#protocols[@]}                              # Array length    → 4

protocols+=("MQTT")                                # Append element
echo ${protocols[@]}                               # Now 5 elements

unset protocols[1]                                 # Remove element at index 1 (I2C)
echo ${protocols[@]}                               # Gap remains at index 1

echo "--- Loop over array ---"
for proto in "${protocols[@]}";                    # Quote to handle spaces safely
do
    echo "Protocol: $proto"
done

echo "--- Loop with index ---"
for i in "${!protocols[@]}";                       # ${!arr[@]} → indices
do
    echo "Index $i : ${protocols[$i]}"
done

echo "--- Associative Array (key-value / hash map) ---"
declare -A baudrate                                # Must declare with -A
baudrate["CAN"]="1000000"
baudrate["I2C"]="400000"
baudrate["SPI"]="8000000"
baudrate["UART"]="115200"

echo ${baudrate["SPI"]}                            # Access by key → "8000000"
echo ${!baudrate[@]}                               # All keys
echo ${baudrate[@]}                                # All values

for key in "${!baudrate[@]}";                      # Iterate key-value pairs
do
    echo "$key → ${baudrate[$key]} bps"
done


# ─────────────────────────────────────────────
#  3. FILE OPERATIONS
# ─────────────────────────────────────────────

echo "--- File Test Operators ---"
FILE="/etc/hostname"
DIR="/etc"

if [ -e "$FILE" ]; then echo "$FILE exists";      fi   # -e → exists (file or dir)
if [ -f "$FILE" ]; then echo "$FILE is a file";   fi   # -f → regular file
if [ -d "$DIR"  ]; then echo "$DIR is a dir";     fi   # -d → directory
if [ -r "$FILE" ]; then echo "$FILE is readable"; fi   # -r → readable
if [ -w "$FILE" ]; then echo "$FILE is writable"; fi   # -w → writable
if [ -x "$FILE" ]; then echo "$FILE is executable"; fi # -x → executable
if [ -s "$FILE" ]; then echo "$FILE is non-empty"; fi  # -s → size > 0

echo "--- Read file line by line ---"
# IFS=  → don't strip leading/trailing spaces
# -r    → don't interpret backslashes
while IFS= read -r line;
do
    echo ">> $line"
done < /etc/hostname                               # Feed file as stdin

echo "--- Redirection ---"
echo "log entry" > /tmp/demo.log                  # > overwrite file
echo "another"  >> /tmp/demo.log                  # >> append to file
cat /tmp/demo.log

ls /nonexistent 2> /tmp/err.log                   # 2>  redirect stderr only
ls /nonexistent 2>> /tmp/err.log                  # 2>> append stderr
ls /tmp /nonexistent > /tmp/out.log 2>&1          # 2>&1 merge stderr into stdout
ls /nonexistent > /dev/null 2>&1                  # Suppress ALL output

echo "--- Pipes ---"
# Pipe | sends stdout of left command as stdin to right command
ls /etc | wc -l                                    # Count files in /etc
cat /etc/hostname | tr 'a-z' 'A-Z'               # Uppercase the hostname
ps aux | grep bash | awk '{print $2, $11}'        # PIDs of bash processes

echo "--- Process substitution ---"
diff <(ls /tmp) <(ls /var/tmp)                    # Compare two command outputs directly


# ─────────────────────────────────────────────
#  4. PROCESS CONTROL
# ─────────────────────────────────────────────

echo "--- Background jobs with & ---"
sleep 2 &                                          # Run in background; returns immediately
BG_PID=$!                                          # $! → PID of last background process
echo "Background PID: $BG_PID"
wait $BG_PID                                       # Wait for specific background job to finish
echo "Background job done"

echo "--- trap : catch signals for cleanup ---"
# Runs cleanup function when script exits or is interrupted
cleanup() {
    echo "Caught signal! Cleaning up..."
    rm -f /tmp/demo.log /tmp/err.log /tmp/out.log
    echo "Done."
}
trap cleanup EXIT                                  # Run on normal exit
trap cleanup INT                                   # Run on Ctrl+C (SIGINT)
trap cleanup TERM                                  # Run on kill (SIGTERM)

echo "--- set -e : exit on first error ---"
# Uncomment below to enable; script stops at first failed command
# set -e
# set -o pipefail   # Also catch errors inside pipes

echo "--- Exit codes ---"
ls /etc > /dev/null 2>&1
echo "ls exit code: $?"                            # 0 = success

ls /nonexistent > /dev/null 2>&1
echo "ls exit code: $?"                            # non-zero = failure

# Custom exit code from script
function check_file() {
    if [ -f "$1" ]; then
        return 0                                   # success
    else
        return 1                                   # failure
    fi
}
check_file "/etc/hostname"
echo "check_file exit: $?"

echo "--- Subshells with \$() ---"
# $() runs command in a subshell and captures its output
TODAY=$(date +%Y-%m-%d)                            # Capture date output
HOSTNAME=$(hostname)                               # Capture hostname
UPTIME=$(uptime -p)
echo "Date: $TODAY | Host: $HOSTNAME | $UPTIME"

FILES=$(ls /etc | wc -l)                           # Count and store
echo "Files in /etc: $FILES"

# Nested subshell
echo "Kernel: $(uname -r | cut -d'-' -f1)"        # Extract just the version number


# ─────────────────────────────────────────────
#  5. MODERN ARITHMETIC  $(( ))
# ─────────────────────────────────────────────

echo "--- $(( )) : preferred over expr ---"
a=10
b=3

echo $(( a + b ))                                  # Addition       : 13
echo $(( a - b ))                                  # Subtraction    : 7
echo $(( a * b ))                                  # Multiplication : 30  (no \ needed)
echo $(( a / b ))                                  # Division       : 3   (integer only)
echo $(( a % b ))                                  # Modulus        : 1
echo $(( a ** b ))                                 # Power          : 1000 (expr can't do this)

# Increment / decrement
count=5
(( count++ ))                                      # Post-increment : count = 6
(( count-- ))                                      # Post-decrement : count = 5
(( count += 10 ))                                  # Add 10         : count = 15
echo "count: $count"

# Use in conditions directly
if (( a > b )); then
    echo "$a is greater than $b"                   # Cleaner than [ $a -gt $b ]
fi

# Store result
result=$(( (a + b) * 2 ))
echo "Result: $result"                             # 26


# ─────────────────────────────────────────────
#  6. HERE-DOCUMENT  <<EOF
# ─────────────────────────────────────────────

echo "--- Here-doc : multi-line string block ---"
# Everything between <<EOF and EOF is treated as stdin
cat <<EOF
Device  : STM32F4
RTOS    : Zephyr
Protocol: CAN + SPI
Author  : Aravinth
EOF

# Write here-doc directly to a file
cat <<EOF > /tmp/config.txt
[device]
name=stm32f4
clock=168MHz
[comm]
protocol=CAN
baudrate=1000000
EOF
cat /tmp/config.txt

# <<'EOF' (quoted) → no variable expansion inside
NAME="Aravinth"
cat <<'EOF'
Hello $NAME                                        # Prints literally: $NAME (no expansion)
EOF

cat <<EOF
Hello $NAME                                        # Prints: Aravinth (expansion happens)
EOF


# ─────────────────────────────────────────────
#  7. getopts : parse command-line flags
# ─────────────────────────────────────────────

# Usage: ./missing_topics.sh -n Aravinth -b 115200 -v
# -n → name, -b → baudrate, -v → verbose (flag, no value)

VERBOSE=false
NAME_ARG=""
BAUD=""

while getopts "n:b:v" opt;                         # : after letter = expects an argument
do
    case $opt in
        n) NAME_ARG="$OPTARG";;                    # OPTARG holds the value after the flag
        b) BAUD="$OPTARG";;
        v) VERBOSE=true;;
        ?) echo "Usage: $0 -n <name> -b <baud> -v"; exit 1;;
    esac
done

echo "Name    : ${NAME_ARG:-"not set"}"
echo "Baudrate: ${BAUD:-"not set"}"
echo "Verbose : $VERBOSE"


# ─────────────────────────────────────────────
#  8. source / . : load another script
# ─────────────────────────────────────────────

# Create a config file with shared variables
cat <<EOF > /tmp/env_config.sh
PROJECT="DirectDrive"
VERSION="1.0.0"
BUILD_DIR="/tmp/build"
DEBUG=true
EOF

# source loads the file into the CURRENT shell (variables become available here)
source /tmp/env_config.sh                          # OR: . /tmp/env_config.sh (same thing)

echo "Project : $PROJECT"
echo "Version : $VERSION"
echo "Debug   : $DEBUG"

# Difference:
# source script.sh  → runs in current shell, variables persist after
# ./script.sh       → runs in child shell, variables are lost after


# ─────────────────────────────────────────────
#  CLEANUP
# ─────────────────────────────────────────────
rm -f /tmp/demo.log /tmp/err.log /tmp/out.log /tmp/config.txt /tmp/env_config.sh


# Output
# =======
# vboxuser@ubuntu:~/Desktop/Shell_Script$ ./main_adv.sh
# --- String Length ---
# 19
# --- Substring Slicing ---
# World
# Embedded
# --- Find and Replace ---
# Embedded-World_2024
# Embedded-World-2024
# --- Remove Pattern ---
# Embedded_World
# Embedded
# World_2024
# 2024
# --- Upper / Lower Case ---
# EMBEDDED_WORLD_2024
# embedded_world_2024
# --- grep : search pattern in text ---
# Zephyr RTOS is great
# RTOS
# host.conf
# hostname
# hosts
# hosts.allow
# hosts.deny
# --- sed : stream editor for find/replace ---
# Hello Bash
# line1\nline2\nline3
# Embddd C
# --- awk : column/field processor ---
# Aravinth
# Aravinth 89
# 60
# --- Indexed Array ---
# CAN
# UART
# CAN I2C SPI UART
# 4
# CAN I2C SPI UART MQTT
# CAN SPI UART MQTT
# --- Loop over array ---
# Protocol: CAN
# Protocol: SPI
# Protocol: UART
# Protocol: MQTT
# --- Loop with index ---
# Index 0 : CAN
# Index 2 : SPI
# Index 3 : UART
# Index 4 : MQTT
# --- Associative Array (key-value / hash map) ---
# 8000000
# SPI I2C UART CAN
# 8000000 400000 115200 1000000
# SPI → 8000000 bps
# I2C → 400000 bps
# UART → 115200 bps
# CAN → 1000000 bps
# --- File Test Operators ---
# /etc/hostname exists
# /etc/hostname is a file
# /etc is a dir
# /etc/hostname is readable
# /etc/hostname is non-empty
# --- Read file line by line ---
# >> ubuntu
# --- Redirection ---
# log entry
# another
# --- Pipes ---
# 234
# UBUNTU
# 3991 /bin/bash
# 13334 /bin/bash
# 13363 grep
# --- Process substitution ---
# 1,18c1,11
# < code-938be0d4-08b8-478e-a17d-7343d033dea0
# < demo.log
# < err.log
# < mcp-5bIZks
# < mcp-tfUv7P
# < out.log
# < snap-private-tmp
# < systemd-private-c3f0319bcb3b48de817efe9c5568b220-colord.service-cbyZ3W
# < systemd-private-c3f0319bcb3b48de817efe9c5568b220-fwupd.service-YheTtK
# < systemd-private-c3f0319bcb3b48de817efe9c5568b220-ModemManager.service-ESnGkC
# < systemd-private-c3f0319bcb3b48de817efe9c5568b220-polkit.service-3ltzEm
# < systemd-private-c3f0319bcb3b48de817efe9c5568b220-power-profiles-daemon.service-yTckOh
# < systemd-private-c3f0319bcb3b48de817efe9c5568b220-switcheroo-control.service-BAARr1
# < systemd-private-c3f0319bcb3b48de817efe9c5568b220-systemd-logind.service-MODJph
# < systemd-private-c3f0319bcb3b48de817efe9c5568b220-systemd-oomd.service-7EQto5
# < systemd-private-c3f0319bcb3b48de817efe9c5568b220-systemd-resolved.service-iskeus
# < systemd-private-c3f0319bcb3b48de817efe9c5568b220-systemd-timesyncd.service-YQpT2W
# < systemd-private-c3f0319bcb3b48de817efe9c5568b220-upower.service-glzFMO
# ---
# > systemd-private-c3f0319bcb3b48de817efe9c5568b220-colord.service-hEDo1x
# > systemd-private-c3f0319bcb3b48de817efe9c5568b220-fwupd.service-Pdv4bK
# > systemd-private-c3f0319bcb3b48de817efe9c5568b220-ModemManager.service-FiYP8X
# > systemd-private-c3f0319bcb3b48de817efe9c5568b220-polkit.service-cVWQqT
# > systemd-private-c3f0319bcb3b48de817efe9c5568b220-power-profiles-daemon.service-trkkJi
# > systemd-private-c3f0319bcb3b48de817efe9c5568b220-switcheroo-control.service-ufCfEH
# > systemd-private-c3f0319bcb3b48de817efe9c5568b220-systemd-logind.service-98lPnE
# > systemd-private-c3f0319bcb3b48de817efe9c5568b220-systemd-oomd.service-0POw6b
# > systemd-private-c3f0319bcb3b48de817efe9c5568b220-systemd-resolved.service-A6jwyu
# > systemd-private-c3f0319bcb3b48de817efe9c5568b220-systemd-timesyncd.service-dKuGJE
# > systemd-private-c3f0319bcb3b48de817efe9c5568b220-upower.service-uLFqAa
# --- Background jobs with & ---
# Background PID: 13368
# Background job done
# --- trap : catch signals for cleanup ---
# --- set -e : exit on first error ---
# --- Exit codes ---
# ls exit code: 0
# ls exit code: 2
# check_file exit: 0
# --- Subshells with $() ---
# Date: 2026-06-27 | Host: ubuntu | up 3 hours, 55 minutes
# Files in /etc: 234
# Kernel: 6.17.0
# --- 0 : preferred over expr ---
# 13
# 7
# 30
# 3
# 1
# 1000
# count: 15
# 10 is greater than 3
# Result: 26
# --- Here-doc : multi-line string block ---
# Device  : STM32F4
# RTOS    : Zephyr
# Protocol: CAN + SPI
# Author  : Aravinth
# [device]
# name=stm32f4
# clock=168MHz
# [comm]
# protocol=CAN
# baudrate=1000000
# Hello $NAME                                        # Prints literally: $NAME (no expansion)
# Hello Aravinth                                        # Prints: Aravinth (expansion happens)
# Name    : not set
# Baudrate: not set
# Verbose : false
# Project : DirectDrive
# Version : 1.0.0
# Debug   : true
# Caught signal! Cleaning up...
# Done.