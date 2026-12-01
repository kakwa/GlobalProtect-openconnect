#!/bin/bash -e
# Check the lines a branch adds against .editorconfig: indentation with spaces in
# multiples of 4 (tabs in shell scripts) and no trailing whitespace. Only added
# lines are checked, since existing code keeps its own formatting.
#
# Usage: ./scripts/check-whitespace.sh [base]   (default base: origin/main)

cd "$(dirname "$0")/.."

base=${1:-origin/main}

git diff --unified=0 --no-color "$base"...HEAD -- \
    '*.cpp' '*.h' '*.sh' '*.cmake' '*CMakeLists.txt' |
awk '
    /^\+\+\+ / { file = substr($0, 7); next }
    /^@@/ {
        # @@ -a,b +c,d @@: added lines start at c
        split($3, range, ",")
        line = substr(range[1], 2)
        next
    }
    /^\+/ {
        text = substr($0, 2)
        problem = ""
        if (text ~ /[ \t]+$/) {
            problem = "trailing whitespace"
        } else if (file ~ /\.sh$/) {
            # shell scripts indent with tabs (see .editorconfig)
        } else if (text ~ /^ *\t/) {
            problem = "tab in indentation"
        } else if (match(text, /^ +/) && RLENGTH % 4 != 0) {
            problem = "indentation of " RLENGTH " spaces, not a multiple of 4"
        }
        if (problem != "") {
            print file ":" line ": " problem
            failed = 1
        }
        line++
    }
    END { exit failed }
'
