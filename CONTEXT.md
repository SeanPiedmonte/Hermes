# Working Context

Handoff notes for switching between the Mac and the Linux box. Update the
"Right now" and "Next steps" sections before you switch machines.

Last updated: 2026-12-20 (Mac)

## Right now

Phase 0, about week 3 of 8. The file loop and packetizer work: `main` reads
the file in `HOT_BUFFER_SIZE` chunks, carries partial messages over, cuts
1500-byte packets with `tools/packetizer.cpp`, and decodes each with
`process_pkt`. The packetizer is a test harness only; the real transport layer
(Phase 3/4) will hand the decoder buffers of whole ITCH messages, so a file
that ends in a truncated message is allowed to hang.

`parse_header` now checks that the header and the whole message fit in the
buffer before reading. `be64_extract` sign-extension bug is fixed (uncommitted
as of this update).

Last full check (Mac, UBSan): all 51 test-set and single-buffer files decode
with correct per-type counts. `A_10000` matches on every Add field. `F_10000`
fails only on side, which is the `print_message` bug below.

## Next steps

1. **Write tests for the Add decode and the byte extract functions.** Nothing
   in `test/` runs yet; `test/add_tests/single_pkt_test.cpp` is a stub and
   treats a successful read as an error (`read_to_memory_from_file` returns
   bytes read).
   - `be16_extract`, `be32_extract`, `be48_extract`, `be64_extract`: all-0x00,
     all-0xFF, a byte-position pattern (`01 23 45 67 89 ab cd ef` ->
     `0x0123456789abcdef`), and a high bit in each byte (e.g. `00 00 00 00 80
     00 00 01` -> `0x80000001`, the case that exposed the be64 bug).
   - `parse_add_message` / Add decode: golden tests from hand-checked bytes
     for both `A` and `F`, every field (ref, side, shares, stock, price,
     attribution for `F`). Use `data/fixtures/test_sets/by_type/A_add_order/`
     and `F_add_order_mpid/` for bulk checks; expected values come from
     `tools/compare_adds.py`'s independent decode.
   - Malformed input: length past the end of the buffer, header cut short,
     unknown type, side byte not `B`/`S`, price above 2,000,000,000.
2. Fix `print_message`:
   - `F` case prints `OrderReferenceNumber` under `#ifdef __APPLE__` and
     `BuySellIndicator` under `#else`, so each platform drops one field. Copy
     the `A` layout; label says "NO MPID" and should say "MPID".
   - Replace the `#ifdef __APPLE__` `%llu`/`%lu` pairs with `PRIu64`.
   - S through h fall through into the Add case; E through O fall into
     `default` and print "Error Not a Correct Message".
   - Print `Attribution` with `%.4s`; it is never null-terminated.
3. `parse_add_message` reads attribution bytes 25-28 for `A` too; an `A` body
   is only 25 bytes, so only read them for `F`.
4. Decode the other eight Phase 0 types (S, R, E, C, X, D, U, P), compare
   `Length` with the spec size for each type, skip unknown types by `Length`.
5. Run the full day and match 923,744,247 messages and the per-type counts in
   `data/fixtures/test_sets/MANIFEST.md`. ASan run on Linux.

## Roadmap and GitHub issues

Work is tracked as small GitHub issues, #65-#265, created 2026-12-05.

- Labels `phase-0` to `phase-13` mark each issue's phase. `message-type` marks
  the per-type decode and golden-test issues in Phase 0.
- Phase 0 issue titles start with the plan week (`[W1]` to `[W8]`). Later
  phases start with `[P1]` to `[P13]`.
- Every phase ends with an interview-story issue and a gate issue. Don't start
  the next phase until its gate issue is closed.
- Phase 0's 13 skip-only types (H, Y, L, V, W, K, J, h, Q, B, I, N, O) share
  one issue. The ten decoded types each have their own issue.

### Phase 13: desktop frontend (added 2026-12-05, not in the Nov 13 PDF)

A C++ desktop app that ties the whole system together in one window. Issues
#244-#265.

- **Stack:** Dear ImGui + ImPlot on GLFW and OpenGL 3 is the default, with Qt
  as the alternative. #244 records the final choice in `notes/phase13.md`.
- **Rule:** the UI never touches the hot path. It runs on its own thread and
  reads snapshots the pipeline publishes (a seqlock or double buffer, with no
  locks and no allocation on the pipeline side). It samples the book at
  30-60 Hz, which is fine for display. Analytics stay in the pipeline.
- **Panels can start early.** Stats, message browser, hex view and symbol
  picker work once Phase 0/1 are done. The other panels follow the phase each
  one needs:

  | Panel | Needs |
  |---|---|
  | Depth ladder, best bid/ask chart, replay controls | Phase 2 |
  | Feed health | Phase 4 |
  | Latency | Phase 6 |
  | Order entry | Phase 10 |
  | Strategy, PnL, kill switch | Phase 11 |

- **Gate (#265):** one window replays a file or follows the live feed and
  shows the book, feed health, latency and PnL, with no measurable change in
  pipeline p99.9 while it runs.

## Phase 0: what is left

From the Nov 13 plan (`Low-Latency C++ Quant Trading Plan.pdf`). Phase 0 is
done when all six exit boxes are ticked.

### Exit boxes

- [ ] **A full sample day decodes end to end with zero sanitizer errors.**
  Full day decodes under UBSan with no errors (2026-12-20, see Full-day run).
  Left: ASan run on Linux (ASan hangs on this Mac).
- [x] **Per-type counts match an independent parser exactly.** Full day
  matches all 23 types and the 923,744,247 total (#79, 2026-12-20). A `stats`
  command (Weeks 7-8) will replace the end-of-run count table.
- [ ] **Counting-allocator test proves zero heap allocations** in steady-state
  decoding. Code uses only stack buffers, but there is no test.
- [ ] **Messages per second measured in a Release build and recorded.**
- [ ] **Explain each instruction of the assembly for one field read.** Save
  annotated `-O0`/`-O2`/`-O3` output in `notes/`.
- [ ] **Decoding and printing are separate layers** (bytes -> structs ->
  formatter). `main` now decodes into `msg[]` then prints, but
  `src/Parser.cpp` still has `printf`s and `print_message` only handles A/F.

### By week

- **Week 1 (bits, `read_be*`): mostly done.** Left: unit tests for
  `be16/32/48/64_extract` (see Next steps 1).
- **Week 2 (frame the file, per-type counts, clean error on truncation):
  done.** Full-day count matches (#79). File truncation is out of scope (the
  packetizer is a test harness); the decoder's length-past-buffer check covers
  the malformed-input case.
- **Week 3 (all ten types into structs, validation, golden tests): 2 of 10.**
  Left:
  - decode S, R, E, C, X, D, U, P into their structs
  - `static_assert`-checked table of expected lengths; reject a `Length` that
    does not match the type
  - skip unknown types by `Length` (the `default` case does not advance)
  - side must be `B` or `S`; price at most 2,000,000,000 raw ($200,000)
  - a golden test per type from hand-checked bytes
- **Week 4 (compile and link): not started.** CMake with a static library
  (`libitch`), test and app targets, a sanitizer build type; move the
  packetizer from `tools/` into `src/`/`include/`; inspect symbols with
  `nm -C`; explain how `main.cpp` and `decoder.cpp` become one binary.
- **Week 5 (x86-64): not started.** Compare decoder assembly at `-O0`, `-O2`,
  `-O3`; annotate one function in `notes/`.
- **Week 6 (performance): not started.** Remove every allocation from the
  decode path, add the counting-allocator test (10,000+ messages, assert 0),
  time a full day, record messages/sec.
- **Weeks 7-8 (hardening): partly started.** Test data exists
  (`data/fixtures/test_sets`, 108 files with expected counts). Left:
  - malformed-input tests
  - full-day sanitizer run and count cross-check
  - `dump <file> [--limit N] [--type A]` (prices in dollars, timestamps as
    `HH:MM:SS.nnnnnnnnn`), `stats <file>` (per-type counts, bytes, wall
    time, msgs/sec), `hex <file> --offset N`
  - README results table (msgs/sec with hardware listed)
  - one-page Phase 0 interview story
  - `notes/week1.md` written answers, if not done

### Smaller known issues

- `msg[103]` but a 1500-byte packet with no Mold header can hold 107 of the
  smallest messages; `process_pkt` would stop early. Use 1472-byte packets
  with the 20-byte header, or size the array to 107.
- Debug `printf`s in `extract_stock` and `process_message`. Filter them before
  comparing output (see Build and test).
- `tools/check_counts.py` lumps A and F together because the printed labels
  are the same; split it once `print_message` labels them apart.

## Full-day run (Mac, 2026-12-20, UBSan) - issue #79

Code at `827b602`, built with plain `./build.sh` (UBSan, no `-O` flag, so
`-O0`), run as `/usr/bin/time -l ./hermes data/S121225-v50.txt`. Output is
only the `print_message_counts` table (per-message printing is commented out).

- **Machine:** MacBook Air, Apple M2, 8 GB RAM, macOS 26.6.2, Apple clang 17.0.0.
- **Input:** `S121225-v50.txt`, 29,388,234,703 bytes, 923,744,247 messages.
- **Run time:** 125.44 s wall (117.43 s user, 5.74 s sys). About 7.36 M
  msgs/sec and 234 MB/s. This is an unoptimized UBSan build, not the Phase 0
  Release-build number.
- **Memory:** 3.4 MB max RSS, 2.8 MB peak footprint.
- **Result:** exit 0, no UBSan errors. All 23 per-type counts match
  `data/fixtures/test_sets/MANIFEST.md` exactly, and they sum to 923,744,247.

| Type | Hermes | Manifest |
|---|---|---|
| S | 6 | 6 |
| R | 12,137 | 12,137 |
| H | 12,344 | 12,344 |
| Y | 12,645 | 12,645 |
| L | 271,780 | 271,780 |
| V | 1 | 1 |
| W | 0 | 0 |
| K | 3 | 3 |
| J | 170 | 170 |
| h | 0 | 0 |
| A | 326,961,520 | 326,961,520 |
| F | 3,659,468 | 3,659,468 |
| E | 16,892,741 | 16,892,741 |
| C | 533,097 | 533,097 |
| X | 13,171,185 | 13,171,185 |
| D | 316,558,570 | 316,558,570 |
| U | 232,182,245 | 232,182,245 |
| P | 7,453,788 | 7,453,788 |
| Q | 24,364 | 24,364 |
| B | 0 | 0 |
| I | 5,998,183 | 5,998,183 |
| N | 0 | 0 |
| O | 0 | 0 |

## Last test results (Mac, 2026-12-01, UBSan)

Code at `3feb064` plus the uncommitted `be64_extract` fix, built with
`-Itools tools/packetizer.cpp -fsanitize=undefined`.

| Files | Count | Result |
|---|---|---|
| `test_sets/by_type/*/*_10000`, rare-type `_all`, `V_1` | 18 | all pass |
| `test_sets/mixed/*` (slices up to 100,000 msgs, every_type, random) | 29 | all pass |
| `single_buffer/*` | 4 | all pass |

"Pass" means per-type decoder counts match, exit 0, no UBSan errors.
`check_counts.py` alone still reports mismatches because `print_message`
mislabels most types; the check adjusted for that. `A_10000`: every Add field
matches. `F_10000`: side 0/10000 (print bug), everything else matches.
`be64_extract`: correct on all-0x00, all-0xFF, `0123456789abcdef`, and high
bits in bytes 4 and 6.

The multi-buffer results from 2026-11-28 (Mac and Linux) are obsolete: those
bugs were fixed by the packet loop rewrite.

## Mac vs Linux differences

- **Fixture path.** On Linux the fixtures are in `test-data/fixtures/`, not
  `data/fixtures/`.

- **Buffer size differs.** `HOT_BUFFER_SIZE` is L1D/2: 32 KB on Apple
  Silicon, 16 KB on x86-64 (`include/Protocol.h`). Chunk edges fall in
  different places, so the multi-buffer fixtures straddle at different
  offsets on Linux. Fixture names ("2.5 buffers") assume 32 KB.
- **`u64` typedef.** `uint64_t` is `unsigned long long` on macOS and
  `unsigned long` on Linux, so `%llu` warns on Linux. Use `PRIu64` from
  `<cinttypes>` to be portable.
- **Sanitizers.** ASan hangs at startup on this Mac; use UBSan
  (`-fsanitize=undefined`) there. ASan should work on Linux.
- **Debugger.** lldb on Mac, gdb or lldb on Linux. Do not redirect the
  debugger's stdout (`lldb ./hermes file > out.txt` sends lldb's own prompt
  into the file and looks like a hang). Redirect only the program:
  `process launch -o out.txt -- <file>` in lldb, or `run <file> > out.txt` in gdb.
- **`timeout`** exists on Linux but not macOS.
- **mmap:** `MAP_POPULATE` is Linux only. Page size is 16 KB on Apple
  Silicon, 4 KB on most x86-64.

## Data (gitignored, not synced)

`data/` is not in git. On a new machine:

1. Get `S121225-v50.txt.gz` (NASDAQ TotalView-ITCH 5.0, 2025-12-12) and
   decompress it: about 29.4 GB, 923,744,247 messages.
2. Regenerate the fixtures (about 8 minutes):

   ```bash
   python3 -I tools/split_itch.py data/S121225-v50.txt data/fixtures
   ```

3. Check them and write `data/fixtures/MANIFEST.md`:

   ```bash
   python3 -I tools/verify_fixtures.py data/fixtures
   ```

Fixture layout:

- `single_buffer/single_01..04`: mixed messages, under one 32 KB buffer.
- `category/{system_event,stock_related,add_order,modify_order,trade,noii}.itch`.
  This day has no N, O, W, h, or B messages, so there are no rpii or dlcr files.
- `multi_buffer/multi_01_2.5_buffers_0400`, `multi_02_10_buffers_0930`,
  `multi_03_100_buffers_1300`.
- `test_sets/`: per-type and mixed files, with expected counts in
  `test_sets/MANIFEST.md` (tables) and `test_sets/manifest.json`. Regenerate
  (about 17 minutes) and check:

  ```bash
  python3 -I tools/make_test_sets.py data/S121225-v50.txt data/fixtures/test_sets
  ```

  ```bash
  python3 -I tools/verify_test_sets.py data/fixtures/test_sets
  ```

  - `by_type/<T>_<name>/<T>_{1,10,100,1000,10000}.itch`: the first N
    messages of one type. Rare types stop early; `_all` holds every one.
  - `mixed/slice_<time>_{100,1000,10000,100000}.itch`: consecutive real
    stream at 00:00, 07:00, 09:30, 12:00, 15:59, 17:00.
  - `mixed/every_type_{1,10,100}.itch`: up to N of each of the 18 types
    present, round-robin.
  - `mixed/random_1000_seed1.itch`, `random_10000_seed2.itch`: random
    draw, equal weight per type.
  - Day total is 923,744,247 messages across 18 types, which is the number
    a full-day `stats` run must match.

Per-type counts for any fixture, against hermes output:

```bash
python3 -I tools/check_counts.py <fixture.itch> out.clean.txt
```

## Build and test

```bash
./build.sh debug
```

```bash
./hermes data/fixtures/multi_buffer/multi_01_2.5_buffers_0400.itch > out.txt
```

Strip debug lines, then compare Add Orders against an independent decode:

```bash
grep -av '^Buffer:\|^\([0-9a-f][0-9a-f] \)\+$\|^[0-9]\+\( [0-9]\+\)*$' out.txt > out.clean.txt
```

```bash
python3 -I tools/compare_adds.py data/fixtures/multi_buffer/multi_01_2.5_buffers_0400.itch out.clean.txt
```

## Format reminders

- **ITCH 5.0 header (11 bytes):** type(1), stock locate(2), tracking(2),
  timestamp(6, ns since midnight). All big-endian. Price is 4 bytes with 4
  implied decimals. Stock is 8 bytes, space-padded.
- **Add Order body** (offsets after the header): ref +0 (8), side +8 (1),
  shares +9 (4), stock +13 (8), price +21 (4), attribution +25 (4, `F` only).
- **BinaryFILE framing:** a 2-byte big-endian length before each message. Not
  part of ITCH; it is the same as a MoldUDP64 message block. Largest framed
  ITCH message is 52 bytes.
- **MoldUDP64 packet:** 20-byte header = session (10, alphanumeric, compare
  with `memcmp`), sequence number of the first message (8), message count (2).
  Then message blocks.
  - count 0 = heartbeat, 0xFFFF = end of session. Both carry the next expected
    sequence number.
  - Messages never span packets, including retransmissions.
  - Next expected sequence = `seq + count`. A jump means a gap.
  - A zero-length message block is legal at the MoldUDP64 level: skip it.
  - Message blocks must total exactly `packet_len - 20` bytes.
  - The spec sets no maximum packet size ("determined by the sender"). Plan:
    1472-byte packets in the replayer, 2048-byte receive slots, check
    `MSG_TRUNC` on live receive.

## MoldUDP64 design notes

- **Sessions.** The session ID plus sequence number identify one message
  exactly. A session is usually one trading day; numbering restarts at 1 per
  session. Its job on live UDP: gap detection (`seq > expected`), dropping
  duplicates (`seq < expected`), A/B feed arbitration, detecting a restart or
  failover (the ID changes), and retransmission requests.
- **Sessions barely matter for file replay** (one sender, no loss, no
  restarts). Still write a realistic header so the code carries over to the
  live feed unchanged, and so the replayer can later inject session changes,
  gaps and duplicates to test the transport layer.
- **Layering.** The README puts MoldUDP64 sequencing and gap recovery in the
  feed-transport library. Hermes should only walk the message blocks
  (`decode_blocks(blocks, len, ...)`) and never look at session or seq.
- **Packet kinds:** data (`count` 1..0xFFFE), heartbeat (`count == 0`),
  end of session (`count == 0xFFFF`). Retransmission requests use the same
  20-byte shape but go to the rewinder, so they are never received on
  multicast.
- **Messages per packet** (1500 MTU, IPv4: 1472 UDP payload, 1452 bytes of
  blocks; block = 2-byte length + message):
  - smallest ITCH message (`S`/`W`, 12 bytes): 1452 / 14 = **103 max**
  - all `D` (19): 69; all `A` (36): 38; all `I` (50): 27
  - zero-length blocks (legal Mold, no ITCH data): 726
  - IPv6 (1432 bytes of blocks): 102
  - The `u16` count never limits this. Loop on bytes
    (`offset + 2 + len <= packet_len`), never trust `count` alone.
- **Protocol identification.** MoldUDP64 carries any payload (other Nasdaq
  feeds, options, bonds, other exchanges' ITCH variants). Nothing in the packet
  says "ITCH 5.0". The protocol is decided by configuration (multicast group
  and port from the exchange spec) and by filtering on source IP and port.
  Hermes's type-byte and fixed-length checks are a safety net: count failures
  per type and treat a high rate as a config error.

## Output buffer

- **The caller owns the storage**; Hermes never allocates.

  ```cpp
  struct DecodeResult { size_t decoded; size_t consumed; int error; };
  DecodeResult decode_blocks(const u8* blocks, size_t len,
                             Message* out, size_t out_cap);  // or std::span<Message>
  ```

  When the buffer is full, return `BUFFER_FULL` plus `consumed` so the caller
  can drain it and resume. Never overflow.
- **Sizing helper for clients** (the Mold spec has no maximum packet size, so
  don't hard-code 103):

  ```cpp
  constexpr size_t max_msgs_for(size_t max_packet_bytes) {
      return (max_packet_bytes - 20) / 14;  // smallest ITCH msg 12 + 2-byte length
  }
  ```

  `sizeof(Message)` is 88 bytes (align 8) on Linux x86-64; check it on the
  Mac. 1472-byte packets: 103 slots, 9.1 KB. 2048-byte slots: 144, 12.7 KB.
  9000 jumbo: 641, 56 KB. Zero-length blocks produce no `Message`, so they
  use no slot.
- **Longer term:** the Phase 1 handler interface (`handler.on_add(msg)`,
  compile-time dispatch) removes the buffer entirely. Messages get used while
  hot, and "fill an array" becomes just one handler.

## Decisions

- **Zero allocations** means no heap allocation on the per-message decode path
  in steady state. Setup-time buffers and `mmap` are allowed.
- **mmap for file replay** is fine; its cost is page-fault jitter, not
  allocation. Use `madvise(MADV_SEQUENTIAL)`.
- **The bounds check per message is cheap** (well predicted). If it is worth
  removing, use a fast region (`len - 52`) plus a checked tail, and measure.
- Other parts of the system (order book, transport, exchange, strategy) go
  in separate library repos. Hermes is decoding only.
