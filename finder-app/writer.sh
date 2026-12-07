# !bin/sh
# ECEA 5305
# Assignment 1 : Bash Scripting Basics
# David Santos
# December 7, 2026
# 
# The writer shell script is used to write a text string to a file
#
#  Arguments
#  writefile : full path to a file on the filesystem
#  writestr : text string to write within the file
#
#  Example invocation:
#  writer.sh /tmp/aesd/assignment1/sample.txt ios
#
#  Error Messages
#  "file path or string to write not specified"
#  "file could not be created"

# Creates a new file with name and path writefile with content writestr, overwriting any existing file and creating the path if it doesnt exist. 

#  Retrieve and validate input arguments
writefile=$1
writestr=$2

if [ $# -lt 2 ]
then
    echo "file path or string to write not specified"
    exit 1
fi

# Create the directory path if it doesn't exist
mkdir -p "$(dirname "$writefile")"

# Write the string to the file, overwriting any existing content
echo "$writestr" > "$writefile"

# Check if the file was created successfully
if [ ! -f "$writefile" ]
then
    echo "file could not be created"
    exit 1
fi

# Output the result
echo "File created: $writefile"
