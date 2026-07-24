#!/bin/bash

SOURCE="submissions"
BACKUP="backup"
REPORT="report.txt"
ERRORS="errors.log"

mkdir -p "$BACKUP" 2>>"$ERRORS"

processed=0
duplicates=0
backedup=0

declare -A hashlist

for file in "$SOURCE"/*; do
    if [ -f "$file" ]; then
        ((processed++))

        hash=$(md5sum "$file" 2>>"$ERRORS" | awk '{print $1}')

        if [[ -z "${hashlist[$hash]}" ]]; then
            hashlist[$hash]=1
            cp "$file" "$BACKUP"/ 2>>"$ERRORS"
            ((backedup++))
        else
            ((duplicates++))
        fi
    fi
done

echo "Files Processed : $processed" > "$REPORT"
echo "Duplicate Files : $duplicates" >> "$REPORT"
echo "Files Backed Up : $backedup" >> "$REPORT"
