*This project has been created as part of the 42 curriculum by vhedo-ga*

# Codexion

## Description
Codexion is a C and pthreads concurrency project inspired by the dining philosophers problem. A set of coder threads compete for shared USB dongles, and each coder must acquire two dongles before entering the compiling phase. After compiling, the coder moves through debugging and refactoring before trying again.

The goal is to coordinate resource access safely and fairly while preventing burnout, avoiding deadlocks, and keeping logs consistent under concurrent execution. The simulation ends either when one coder burns out or when every coder reaches the required number of compilations.

## Instructions
### Build
```bash
make
```

### Clean
```bash
make clean
make fclean
make re
```

### Run
```bash
./codexion number_of_coders time_to_burnout time_to_compile time_to_debug time_to_refactor number_of_compiles_required dongle_cooldown scheduler
```

`scheduler` must be exactly `fifo` or `edf`.

Example:
```bash
./codexion 4 800 200 200 200 3 50 fifo
```

## Blocking Cases Handled
The implementation addresses the main concurrency risks of the subject:

- Deadlock prevention by controlling dongle acquisition order and separating the request/serve flow.
- Starvation avoidance through fair arbitration of dongle requests.
- FIFO scheduling when requests must be served in arrival order.
- EDF scheduling when the coder with the earliest burnout deadline gets priority.
- Dongle cooldown handling so a released dongle cannot be reused until its cooldown expires.
- Precise burnout detection through a dedicated monitor thread that checks deadlines periodically.
- Serialized logging so state messages never interleave on the same line.
- Single-coder edge case, where the only available dongle is handled without duplicating resources.

## Thread Synchronization Mechanisms
Codexion uses `pthread_mutex_t`, `pthread_cond_t`, and a monitor thread to coordinate shared state safely.

- Each dongle has its own mutex to protect its queue and cooldown state.
- Each dongle also has a condition variable so waiting coders can sleep until the resource becomes available or the scheduler changes.
- A global log mutex serializes output, which prevents mixed or partial log lines.
- A global end mutex protects the simulation stop flag, so coders and the monitor can read and update termination state safely.
- Each coder has a mutex around `last_compile`, which prevents races between the coder thread updating its deadline reference and the monitor thread reading it.
- The monitor thread periodically scans coders for burnout and broadcasts condition variables when the simulation ends, waking any threads blocked on dongles.

This design keeps access to dongles deterministic while ensuring the monitor can observe deadlines without racing against the worker threads.

## Checking for Data Races

To verify the absence of data races, run the project with Valgrind's DRD tool:

```bash
valgrind --tool=drd ./codexion 5 2000 200 200 200 3 100 fifo
```

DRD should report 0 errors. Helgrind may report a false positive related to an internal broadcast inside `pthread_cond_timedwait` from glibc's implementation — this is not a bug in Codexion but a known artifact of how helgrind instruments the pthread internals.

To check for memory leaks:

```bash
valgrind --leak-check=full ./codexion 5 2000 200 200 200 3 100 fifo
```

Expected output: `All heap blocks were freed -- no leaks are possible` and `ERROR SUMMARY: 0 errors`.

## Resources
References used for the project topic and implementation choices:

- pthreads documentation: https://man7.org/linux/man-pages/man7/pthreads.7.html
- `pthread_mutex_t`, `pthread_cond_t`, and timed waits: https://man7.org/linux/man-pages/man3/pthread_cond_timedwait.3p.html
- Dining philosophers problem overview: https://en.wikipedia.org/wiki/Dining_philosophers_problem
- FIFO scheduling: https://en.wikipedia.org/wiki/FIFO_(computing_and_electronics)
- Earliest Deadline First scheduling: https://en.wikipedia.org/wiki/Earliest_deadline_first_scheduling

AI was used to help structure this README, identify the required subject sections, and summarize the concurrency mechanisms in clear English. The implementation details, validation of behavior, and final responsibility for the content remain with me.