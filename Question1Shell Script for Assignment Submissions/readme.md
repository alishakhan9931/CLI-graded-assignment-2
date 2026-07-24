Commands to Execute & Required Explanations:

Command: mkdir submissions && touch submissions/file1.txt submissions/file2.txt

Explanation: I created a test directory and populated it with dummy text files to simulate student submissions. I observed that the directory and files were successfully created in my workspace.

Command: chmod +x manage_submissions.sh

Explanation: I modified the permissions of the script file to make it executable. The system granted execute rights without outputting any errors.

Command: ./manage_submissions.sh

Explanation: I executed the script to process the submissions. It ran silently, redirecting standard output to the report file and standard error to the log file as intended.



Linux Commands: md5sum was used to generate a unique hash for each file's content, which is a highly reliable way to identify exact duplicate submissions regardless of the filename. awk was used to extract just the hash string from the md5sum output.

Redirection Operators: The >> operator was used to append data to the report.txt file without overwriting previous lines. The 2>> operator specifically targets standard error (file descriptor 2) and appends any system errors (like permission denials) to errors.log, keeping the main script output clean.

