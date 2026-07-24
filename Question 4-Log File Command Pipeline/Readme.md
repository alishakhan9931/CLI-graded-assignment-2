Commands to Execute & Required Explanations:

Command: touch application.log && touch error_report.log

Explanation: I created empty dummy files to serve as the application log and the reporting destination.

Command: (Run the pipeline command shown above in one terminal, then open a second terminal and run:) echo "INFO: Started" >> application.log && echo "ERROR: Crash" >> application.log

Explanation: I executed the pipeline in one terminal and simulated application activity in another. I observed that standard output was suppressed in the first terminal, but the error_report.log successfully captured the injected error message.

Explanation of Pipeline Components :

tail -f: Opens the file and continuously "follows" it in real-time, streaming any newly appended lines into standard output.

| (Pipe): Takes the standard output of the command on its left (tail) and feeds it directly into the standard input of the command on its right (grep).

grep --line-buffered "ERROR": Filters the incoming stream in real-time, allowing only lines containing the string "ERROR" to pass through to the next stage.

tee -a: Takes the filtered input and simultaneously does two things: it appends (-a) the text to error_report.log, and it sends a copy to standard output.

> /dev/null: Redirects the final standard output into the Linux "black hole" (/dev/null), effectively suppressing the output from appearing on the system administrator's screen, fulfilling the requirement for a quiet, background monitoring tool.