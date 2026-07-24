#!/bin/bash

SUBMISSION_DIR="submissions"
BACKUP_DIR="backups"
REPORT_FILE="report.txt"
ERROR_FILE="errors.log"

# Create directories if they don't exist
mkdir -p "$BACKUP_DIR" 2>> "$ERROR_FILE"

processed=0
backed_up=0
duplicated=0

echo "Processing Submissions..." > "$REPORT_FILE"

# Array to keep track of file hashes (to detect duplicates)
declare -A file_hashes

for file in "$SUBMISSION_DIR"/*; do
    if [ -f "$file" ]; then
        ((processed++))
        
        # Calculate MD5 hash of the file to check its exact content
        hash=$(md5sum "$file" 2>> "$ERROR_FILE" | awk '{ print $1 }')
        
        if [[ -n "${file_hashes[$hash]}" ]]; then
            ((duplicated++))
            echo "Duplicate found: $file" >> "$REPORT_FILE"
        else
            # Mark hash as seen and backup the unique file
            file_hashes[$hash]=1
            cp "$file" "$BACKUP_DIR/" 2>> "$ERROR_FILE"
            ((backed_up++))
        fi
    fi
done

# Append final statistics to the report
echo "--- Final Report ---" >> "$REPORT_FILE"
echo "Total files processed: $processed" >> "$REPORT_FILE"
echo "Unique files backed up: $backed_up" >> "$REPORT_FILE"
echo "Duplicate files skipped: $duplicated" >> "$REPORT_FILE"