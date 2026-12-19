# Systems Path

Small projects and reading that fill the gaps the Hermes plan leaves open. Hermes is the main project; everything here feeds it.

## How a block works

1. **Read** the chapters or watch the videos next to the projects, not before them.
2. **Small** projects each teach one idea the medium project needs.
3. **Medium** project puts them together.
4. **Hermes** issues use what you just learned.

The shape comes from Gabe Sampson's [master plan video](https://www.youtube.com/watch?v=Fyj0lZjMiVw): pick a medium project, build small ones that lead up to it, then do it.

## The path

| Block | Medium project | Run beside Hermes | Gap it fills |
|---|---|---|---|
| 1 CPU | 8086 simulator | Phase 0, weeks 3-5 | How a CPU executes instructions |
| 2 Processes | Shell | Phase 0, week 6 to Phase 1 | Processes, signals, Unix I/O |
| 3 Memory | malloc | Phase 2 | Virtual memory, general allocators |
| 4 Event I/O | Event-driven Howler | Phases 3-4 | TCP and many connections |
| 5 Measurement | Profiler | Phases 5-6 | How profilers work, memory bandwidth |
| None | Catch up, apply for jobs | Phase 7 | |
| 6 Threads | pzip | Phases 8-9 | Locks and OS scheduling |
| 7 Persistence | Crash-safe log | Phases 10-12 | File systems and crash recovery |

## Rules

- One block at a time, and at most two items in progress.
- Hermes comes first. An unfinished block never holds up a Hermes phase gate.
- Skip anything that stops being useful. Stretch items are optional.
- Write the code by hand, as in Hermes.
- The CS:APP labs need Linux/x86-64, so use the Linux box.

## Sources

- **CS:APP**: *Computer Systems: A Programmer's Perspective*, 3rd edition, and its [labs](https://csapp.cs.cmu.edu/3e/labs.html)
- **PAP**: [Performance-Aware Programming](https://www.computerenhance.com/p/table-of-contents), Casey Muratori
- **OSTEP**: [Operating Systems: Three Easy Pieces](https://pages.cs.wisc.edu/~remzi/OSTEP/) (free online) and its [projects](https://github.com/remzi-arpacidusseau/ostep-projects)
- **Hermes**: the Low-Latency C++ Quant Trading Plan and [Hermes issues](https://github.com/SeanPiedmonte/Hermes/issues)

---


## Block 1 CPU

### [B1] Finish the Part 1 videos, plus CS:APP 3.10 and 4.4

**Block 1 CPU** · Read

Hermes week 5 already assigns CS:APP 3.4-3.7, so this only adds what it leaves out.

- [ ] [PAP Part 1](https://www.computerenhance.com/p/table-of-contents), from "Simulating Conditional Jumps" to "8086 Simulation Code Review" (8 videos, about 3h 10m). Watch each one next to its homework, not all at once.
- [ ] CS:APP 3.10.3-3.10.4: buffer overflows and how compilers defend against them
- [ ] CS:APP 4.4: pipelining principles. Skip the rest of chapter 4.

**Done when**
- You can explain in your own words why a mispredicted branch costs more on a pipelined CPU.

### [B1] sim86: ADD, SUB and CMP set the right flags

**Block 1 CPU** · Small

Already in progress in `CProgramming/performace-aware-programming/part1`.

Check the byte-width instructions: `op_add`, `op_sub` and `op_cmp` take `w` but always read the sign from bit 15.

**Done when**
- Final registers and flags match the .txt file for [listing 46](https://github.com/cmuratori/computer_enhance/tree/main/perfaware/part1).
- Listing 47 matches too (challenge).

### [B1] sim86: instruction pointer and conditional jumps

**Block 1 CPU** · Small

**Done when**
- IP is tracked and [listings 48 and 49](https://github.com/cmuratori/computer_enhance/tree/main/perfaware/part1) match their .txt files.
- Listing 50 matches too (challenge).

### [B1] sim86: memory operands

**Block 1 CPU** · Small

**Done when**
- Loads and stores work for every addressing mode, and [listings 51 and 52](https://github.com/cmuratori/computer_enhance/tree/main/perfaware/part1) match their .txt files.
- Listing 53 matches too (challenge).

### [B1] Bomb Lab: defuse it with a debugger

**Block 1 CPU** · Small

Practice at reading x86-64 you did not write. Use the [self-study handout](https://csapp.cs.cmu.edu/3e/labs.html) on the Linux box, because the bomb is a Linux/x86-64 binary.

**Done when**
- All 6 phases are defused without reading a solution.
- Your notes say what C construct each phase was (loop, switch, recursion, linked list...).

### [B1] sim86 runs a real program and estimates its cycles

**Block 1 CPU** · Medium

**Done when**
- [Listing 54](https://github.com/cmuratori/computer_enhance/tree/main/perfaware/part1) runs, and the memory dump shows the rectangle.
- Cycle estimates match listing 56.

**Then in Hermes**
- [Hermes #119](https://github.com/SeanPiedmonte/Hermes/issues/119), [Hermes #120](https://github.com/SeanPiedmonte/Hermes/issues/120), [Hermes #121](https://github.com/SeanPiedmonte/Hermes/issues/121): annotate one field read. You have now built a machine that runs instructions like these, so explain each line as what it does to registers, flags and memory.

**Linked Hermes issues:** [Hermes #119](https://github.com/SeanPiedmonte/Hermes/issues/119), [Hermes #120](https://github.com/SeanPiedmonte/Hermes/issues/120), [Hermes #121](https://github.com/SeanPiedmonte/Hermes/issues/121)


## Block 2 Processes

### [B2] Processes, signals and Unix I/O

**Block 2 Processes** · Read

None of this is in the Hermes plan before Phase 3.

- [ ] OSTEP [4 Processes](https://pages.cs.wisc.edu/~remzi/OSTEP/cpu-intro.pdf), [5 Process API](https://pages.cs.wisc.edu/~remzi/OSTEP/cpu-api.pdf), [6 Direct Execution](https://pages.cs.wisc.edu/~remzi/OSTEP/cpu-mechanisms.pdf)
- [ ] OSTEP [39 Files and Directories](https://pages.cs.wisc.edu/~remzi/OSTEP/file-intro.pdf)
- [ ] CS:APP 8.1-8.5: exceptions, processes and signals
- [ ] CS:APP chapter 10: Unix I/O, especially short counts

**Done when**
- You can whiteboard what happens from typing `ls` to seeing its output. The Hermes interview prep asks for syscalls by Phase 3.

### [B2] Write cat and grep by hand

**Block 2 Processes** · Small

[wcat and wgrep](https://github.com/remzi-arpacidusseau/ostep-projects/tree/master/initial-utilities) from the OSTEP projects. Write wcat with `open`/`read`/`write`, not `fgets`, and handle short writes.

**Done when**
- Both pass the OSTEP tests.
- You have timed wcat on a big ITCH file with a 1-byte, a 4 KB and a 64 KB buffer, and can explain the difference.

### [B2] Program launcher: fork, exec, wait

**Block 2 Processes** · Small

**Done when**
- `./launch ls -l` runs the command and prints its PID and exit status.
- It tells apart a normal exit, a death by signal and a command that does not exist.

### [B2] Pipe two programs together

**Block 2 Processes** · Small

**Done when**
- A C program does the same as `ls | wc -l` using `pipe`, `fork` and `dup2`.
- You can explain why it hangs if the parent leaves the write end open.

### [B2] Write a shell

**Block 2 Processes** · Medium

Start from the [OSTEP wish spec](https://github.com/remzi-arpacidusseau/ostep-projects/tree/master/processes-shell), then go past it.

**Done when**
- wish passes the OSTEP tests (built-ins, path, redirection, parallel commands).
- It runs pipelines of any length.
- Ctrl-C kills the running command, not the shell, and no zombies are left behind.

**Then in Hermes**
- [Hermes #136](https://github.com/SeanPiedmonte/Hermes/issues/136), [Hermes #137](https://github.com/SeanPiedmonte/Hermes/issues/137), [Hermes #138](https://github.com/SeanPiedmonte/Hermes/issues/138): make the CLI a good Unix citizen. Run `hermes dump <file> | head` from your own shell. It should stop promptly, send errors to stderr and return a nonzero exit status when it fails.

**Linked Hermes issues:** [Hermes #136](https://github.com/SeanPiedmonte/Hermes/issues/136), [Hermes #137](https://github.com/SeanPiedmonte/Hermes/issues/137), [Hermes #138](https://github.com/SeanPiedmonte/Hermes/issues/138)


## Block 3 Memory

### [B3] Virtual memory and allocators

**Block 3 Memory** · Read

Hermes does not read CS:APP chapter 9 until Phase 7. Reading it here means Phase 7 is only a review.

- [ ] OSTEP 13-20: address spaces through advanced page tables ([contents](https://pages.cs.wisc.edu/~remzi/OSTEP/))
- [ ] OSTEP [21](https://pages.cs.wisc.edu/~remzi/OSTEP/vm-beyondphys.pdf) and [22](https://pages.cs.wisc.edu/~remzi/OSTEP/vm-beyondphys-policy.pdf): swapping
- [ ] CS:APP 9.7-9.9: Linux virtual memory, `mmap`, dynamic allocation

**Done when**
- You can whiteboard a load that misses the TLB, from virtual address to data.

### [B3] Watch page faults happen

**Block 3 Memory** · Small

Goes with the "Page Faults" video in [PAP Part 3](https://www.computerenhance.com/p/table-of-contents).

**Done when**
- A program maps a large region, touches it one page at a time and counts faults with `getrusage`.
- You have run it on the Mac (16 KB pages) and Linux (4 KB pages) and explained where the count differs from your prediction.

### [B3] Arena allocator on top of mmap

**Block 3 Memory** · Small

Warm up with the [free-space simulator](https://github.com/remzi-arpacidusseau/ostep-homework/tree/master/vm-freespace).

**Done when**
- The arena does aligned allocation, reset and a clean out-of-memory failure, with tests.
- You have timed it against `malloc` for 1 million small allocations.

### [B3] Malloc Lab: write your own malloc

**Block 3 Memory** · Medium

[Self-study handout](https://csapp.cs.cmu.edu/3e/labs.html), on Linux. Build an implicit free list first, then replace it with explicit or segregated lists.

**Done when**
- Every trace passes, and a heap checker runs in debug builds.
- Throughput and utilization are recorded for both versions.

**Then in Hermes**
- [Hermes #153](https://github.com/SeanPiedmonte/Hermes/issues/153): list what `std::unordered_map` allocates per order, before you need to remove it.
- [Hermes #198](https://github.com/SeanPiedmonte/Hermes/issues/198) and [Hermes #201](https://github.com/SeanPiedmonte/Hermes/issues/201) (Phase 7): the order pool is a one-size allocator. Write down what it can skip compared with your malloc.

**Linked Hermes issues:** [Hermes #153](https://github.com/SeanPiedmonte/Hermes/issues/153), [Hermes #198](https://github.com/SeanPiedmonte/Hermes/issues/198), [Hermes #201](https://github.com/SeanPiedmonte/Hermes/issues/201)


## Block 4 Event I/O

### [B4] Network programming and event loops

**Block 4 Event I/O** · Read

Hermes covers UDP multicast with TLPI and Beej. This covers TCP and serving many connections at once.

- [ ] CS:APP chapter 11: network programming
- [ ] CS:APP 12.1-12.2: concurrency with processes and with I/O multiplexing
- [ ] OSTEP [33 Event-based Concurrency](https://pages.cs.wisc.edu/~remzi/OSTEP/threads-events.pdf)

**Done when**
- You can compare one thread per client with one event loop, and say where each breaks down.

### [B4] Echo server for many clients with poll

**Block 4 Event I/O** · Small

**Done when**
- One thread serves 10 clients at the same time.
- A client that connects and sends nothing does not block the others.

### [B4] Howler handles partial reads and writes

**Block 4 Event I/O** · Small

TCP is a byte stream, so a request can arrive one byte at a time. See CS:APP 10.5 on robust I/O.

**Done when**
- A test client sends a request one byte at a time and still gets the right response.
- A response larger than the socket buffer arrives complete.

### [B4] Turn Howler into an event-driven server

**Block 4 Event I/O** · Medium

Builds on your existing [Howler](https://github.com/SeanPiedmonte/Howler) repo. Use non-blocking sockets and `epoll`, on Linux.

**Done when**
- One thread holds 1,000 open connections and keeps answering requests.
- Slow and disconnecting clients do not stall or crash it.

**Then in Hermes**
- [Hermes #169](https://github.com/SeanPiedmonte/Hermes/issues/169): the UDP receiver. Note which TCP problems disappear with datagrams and which new ones appear.
- [Hermes #180](https://github.com/SeanPiedmonte/Hermes/issues/180): the retransmission server.
- [Hermes #226](https://github.com/SeanPiedmonte/Hermes/issues/226) (Phase 10): the TCP order gateway reuses this design directly.

**Linked Hermes issues:** [Hermes #169](https://github.com/SeanPiedmonte/Hermes/issues/169), [Hermes #180](https://github.com/SeanPiedmonte/Hermes/issues/180), [Hermes #226](https://github.com/SeanPiedmonte/Hermes/issues/226)


## Block 5 Measurement

### [B5] Watch Parts 2 and 3

**Block 5 Measurement** · Read

Hermes uses Google Benchmark and `perf`. This is how those tools work underneath.

- [ ] [PAP Part 2](https://www.computerenhance.com/p/table-of-contents): basic profiling (about 4 hours)
- [ ] [PAP Part 3](https://www.computerenhance.com/p/table-of-contents): moving data (about 13 hours; the 3 hours marked * are optional)

**Done when**
- You can explain latency against throughput using one dependency chain from the homework.

### [B5] Haversine generator and processor

**Block 5 Measurement** · Small

**Done when**
- A generator writes JSON coordinate pairs along with the expected answer.
- Your own JSON parser and processor reproduce that answer.

### [B5] Repetition tester: read against mmap

**Block 5 Measurement** · Small

**Done when**
- The tester repeats a test until the minimum time stops improving, and reports min, max and average.
- `fread`, `read` and `mmap` are compared on a slice of the ITCH file, in GB/s and page faults.

### [B5] Measure your cache sizes from bandwidth

**Block 5 Measurement** · Small

**Done when**
- A plot of bandwidth against working-set size shows the L1, L2 and L3 steps on the Linux box.
- You have compared it with the L1D/2 choice for `HOT_BUFFER_SIZE` in Hermes.

### [B5] Build an instrumentation profiler

**Block 5 Measurement** · Medium

Use `rdtsc` on Linux. arm64 has no `rdtsc`; on the Mac read `cntvct_el0`.

**Done when**
- It reports inclusive and exclusive time for nested and recursive blocks, plus bytes/second.
- It compiles to nothing when turned off, and its own overhead is measured.

**Then in Hermes**
- [Hermes #186](https://github.com/SeanPiedmonte/Hermes/issues/186) and [Hermes #193](https://github.com/SeanPiedmonte/Hermes/issues/193): run it on the decode and book stages, and check that it agrees with Google Benchmark ([Hermes #192](https://github.com/SeanPiedmonte/Hermes/issues/192)).
- [Hermes #187](https://github.com/SeanPiedmonte/Hermes/issues/187): use the cache plot to predict the gain from a new price-level layout before you build it.

### [B5] SIMD haversine

**Block 5 Measurement** · Stretch

[PAP Part 5](https://www.computerenhance.com/p/table-of-contents), which was still being released in December 2026. Skip this if Hermes is waiting.

**Done when**
- The SIMD version matches the scalar answer, and the speedup is recorded next to your prediction.

**Linked Hermes issues:** [Hermes #186](https://github.com/SeanPiedmonte/Hermes/issues/186), [Hermes #187](https://github.com/SeanPiedmonte/Hermes/issues/187), [Hermes #192](https://github.com/SeanPiedmonte/Hermes/issues/192), [Hermes #193](https://github.com/SeanPiedmonte/Hermes/issues/193)


## Block 6 Threads

### [B6] Locks, condition variables and scheduling

**Block 6 Threads** · Read

Hermes reads Williams for C++ atomics. OSTEP explains what the blocking primitives do underneath.

- [ ] OSTEP 26-32: threads through concurrency bugs ([contents](https://pages.cs.wisc.edu/~remzi/OSTEP/))
- [ ] OSTEP 7-10: CPU scheduling, ending with [multiprocessor scheduling](https://pages.cs.wisc.edu/~remzi/OSTEP/cpu-sched-multi.pdf)

**Done when**
- You can explain what a context switch costs and why Hermes pins its threads (Phase 9).

### [B6] Bounded buffer with a mutex and condition variables

**Block 6 Threads** · Small

**Done when**
- It works with several producers and consumers and is clean under ThreadSanitizer.
- You have broken it on purpose by using `if` instead of `while` around the wait, and can explain the failure.

### [B6] Build a spinlock and a ticket lock

**Block 6 Threads** · Small

**Done when**
- Both are written with C++ atomics and pass a shared-counter test.
- They are timed against `std::mutex` with 1, 2 and 8 threads, including more threads than cores.

### [B6] pzip: parallel compression

**Block 6 Threads** · Medium

[OSTEP pzip spec](https://github.com/remzi-arpacidusseau/ostep-projects/tree/master/concurrency-pzip). Write the single-threaded [wzip](https://github.com/remzi-arpacidusseau/ostep-projects/tree/master/initial-utilities) first, as the baseline.

**Done when**
- The output is identical to wzip's, and it passes the OSTEP tests.
- Speedup is plotted against thread count, with an explanation of where it flattens.

**Then in Hermes**
- [Hermes #212](https://github.com/SeanPiedmonte/Hermes/issues/212): your bounded buffer is the mutex queue to measure the SPSC ring against.
- [Hermes #209](https://github.com/SeanPiedmonte/Hermes/issues/209) and [Hermes #211](https://github.com/SeanPiedmonte/Hermes/issues/211): write the ring, and run it under ThreadSanitizer.
- [Hermes #216](https://github.com/SeanPiedmonte/Hermes/issues/216) (Phase 9): pin the threads and compare with what the scheduling chapters predict.

**Linked Hermes issues:** [Hermes #209](https://github.com/SeanPiedmonte/Hermes/issues/209), [Hermes #211](https://github.com/SeanPiedmonte/Hermes/issues/211), [Hermes #212](https://github.com/SeanPiedmonte/Hermes/issues/212), [Hermes #216](https://github.com/SeanPiedmonte/Hermes/issues/216)


## Block 7 Persistence

### [B7] File systems and crash consistency

**Block 7 Persistence** · Read

The Hermes plan has no reading on storage.

- [ ] OSTEP [36 I/O Devices](https://pages.cs.wisc.edu/~remzi/OSTEP/file-devices.pdf), [40 File System Implementation](https://pages.cs.wisc.edu/~remzi/OSTEP/file-implementation.pdf)
- [ ] OSTEP [42 Journaling](https://pages.cs.wisc.edu/~remzi/OSTEP/file-journaling.pdf), [43 LFS](https://pages.cs.wisc.edu/~remzi/OSTEP/file-lfs.pdf), [45 Data Integrity](https://pages.cs.wisc.edu/~remzi/OSTEP/file-integrity.pdf)
- [ ] Optional: [44 SSDs](https://pages.cs.wisc.edu/~remzi/OSTEP/file-ssd.pdf)

**Done when**
- You can explain what may be lost if power fails after `write` returns but before `fsync`.

### [B7] Measure what fsync costs

**Block 7 Persistence** · Small

**Done when**
- Append latency is recorded with no `fsync`, one per record and one per 100 records, as p50 and p99.
- On the Mac you have compared `fsync` with `fcntl(F_FULLFSYNC)`.

### [B7] Key-value store backed by a file

**Block 7 Persistence** · Small

[OSTEP initial-kv spec](https://github.com/remzi-arpacidusseau/ostep-projects/tree/master/initial-kv).

**Done when**
- Put, get, delete, clear and all work across separate runs.
- You have listed every point where a crash would corrupt the file.

### [B7] Crash-safe append-only log

**Block 7 Persistence** · Medium

Fix the problems you listed for the key-value store.

**Done when**
- Every record has a length and a checksum, and recovery cuts off a torn last record.
- A test truncates or corrupts the tail at every byte offset, and recovery always returns the records before it.
- A test kills the writer with `kill -9` at random times and loses no acknowledged record.

**Then in Hermes**
- [Hermes #228](https://github.com/SeanPiedmonte/Hermes/issues/228): log the simulator's input, so any failed stress run can be replayed.
- [Hermes #239](https://github.com/SeanPiedmonte/Hermes/issues/239): deterministic replay is this log read back through the pipeline.

**Linked Hermes issues:** [Hermes #228](https://github.com/SeanPiedmonte/Hermes/issues/228), [Hermes #239](https://github.com/SeanPiedmonte/Hermes/issues/239)
