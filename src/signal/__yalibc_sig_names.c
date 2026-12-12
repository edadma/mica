/* __yalibc_sig_names: the names sig2str and str2sig share (docs/libc.md § Signals), each signal's
   macro without its "SIG", at the signal's number; "" where the number is no signal. The realtime
   signals' names are made by the two functions. */
#include "__signal.h"

const char __yalibc_sig_names[32][7] = {
    "", "HUP", "INT", "QUIT", "ILL", "TRAP", "ABRT", "BUS",
    "FPE", "KILL", "USR1", "SEGV", "USR2", "PIPE", "ALRM", "TERM",
    "", "CHLD", "CONT", "STOP", "TSTP", "TTIN", "TTOU", "URG",
    "XCPU", "XFSZ", "VTALRM", "", "WINCH", "", "", "SYS"
};
