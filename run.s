run(){ echo -n "$2 ... "; out=$(echo -e "$1" | ./forge 2>&1); [ "$out" = "$3" ] && echo PASS || { echo "FAIL: got [$out] want [$3]"; exit 1; }; }
run 'echo hello'                       "echo"        "hello"
run 'echo a | tr a-z A-Z'              "pipe+filter" "A"
run 'false; echo $?'                   "exit code"   "1"
run 'ls /nope 2>/dev/null; echo done'  "stderr redir" "done"
run 'cd /tmp; pwd'                     "builtin cd"  "/tmp"
run 'echo "a | b"'                     "quoted pipe" "a | b"
echo "ALL INTEGRATION TESTS PASSED"
