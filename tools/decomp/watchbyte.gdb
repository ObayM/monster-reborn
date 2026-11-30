set pagination off
handle SIGSEGV nostop noprint pass
handle SIGILL nostop noprint pass
handle SIGPROF nostop noprint pass
handle SIGUSR1 nostop noprint pass
break hooks_apply
run
watch *(unsigned char*)0x010100e0
commands
silent
printf "W pc=%08x val=%d esp=%08x\n", $pc, *(unsigned char*)0x010100e0, $esp
x/16wx $esp
continue
end
break det_trace_present if g_presents == 29
commands
printf "PRESENT 30\n"
kill
end
continue
