# Working Context

Handoff notes for switching between the Mac and the Linux box. Update the
"Right now" and "Next steps" sections before you switch machines.

Last updated: 2026-11-28 (Linux)

## Right now

Getting the decoder to handle input that spans more than one read buffer.
Single-buffer decoding is correct: `single_02` matches all 469 Add Orders on
every field. Multi-buffer files only decode the first chunk.

Decided direction: instead of finishing the `fread` carry-over logic, move to a
**MoldUDP64 packet replayer**, so the decoder only ever sees whole packets,
exactly like the live UDP feed.

```
file (mmap or fread)  ->  packetizer  ->  decode_packet(const u8* pkt, size_t len)
UDP socket (later)    ------------------>  decode_packet(const u8* pkt, size_t len)
```

Linux session (2026-11-28): no code written yet. Planned the MoldUDP64 side
and the output buffer design; see "MoldUDP64 design notes" below. Working
tree has uncommitted changes: `HOT_BUFFER_SIZE` parenthesized,
`MAX_ITCH50_MSG_SIZE 52` added, `truncated_buffer` resized to 52 bytes.

## Next steps

1. Write the packetizer: walk the 2-byte length-prefixed messages, group them
   into packets of at most 1472 bytes (1452 bytes of message blocks), always
   split on message boundaries, and prepend a 20-byte MoldUDP64 header.
   One fixed session ID per file (e.g. `"20251212  "`), `seq` starts at 1,
   `seq += count` per packet. Optionally emit heartbeats and a final
   `count = 0xFFFF` end-of-session packet.
2. Turn `process_message` into a block decoder with a caller-owned output
   buffer (see "Output buffer" below), no truncation/carry-over branch. Keep
   Mold header parsing in the replayer shim, not in the decode function.
3. Rerun the three multi-buffer fixtures through the packetizer and compare
   with `tools/compare_adds.py`.
4. Fix the `F` print bug in `print_message` (see Known bugs).

## Known bugs (as of commit 1bbc042)

- `src/Protocol.cpp` `main`:
  - `truncated_buffer` is `u8[sizeof(u16)]`, only 2 bytes. Copying a message
    tail into it overwrites `main`'s stack. This caused the SIGBUS at the
    `truncated_buffer[i++] = buffer[buf_pos++];` line and the exit code 48 on
    `multi_03`. Needs to be at least 52 bytes (64 is fine).
    (Resized to `MAX_ITCH50_MSG_SIZE` in the uncommitted Linux changes.)
  - `i` is used both as the loop counter (`i < 2`) and as the copy index, so
    at most 2 chunks are read.
  - Leftover bytes are never moved to the front of `buffer` before the next
    `fread`, so the second chunk starts mid-message and decodes garbage.
- `src/Protocol.cpp` `print_message`: the `ADD_ORDER_MPID_ATTRIBUTION_MESSAGE`
  (`F`) case prints OrderReferenceNumber where BuySellIndicator should be under
  `#ifdef __APPLE__`, and is labeled "ADD ORDER NO MPID". Causes 29 side
  mismatches in `multi_02`. Decoding itself is fine.
- `src/BigEndianConv.cpp` `be64_extract`: low 4 bytes still have the
  sign-extension bug (`buf[4] << 24` promotes to `int`). Cast each byte to
  `u64` before shifting, like `be48_extract` does.
- Debug `printf`s are still in `extract_stock`, `be48_extract`, and
  `process_message`. Filter them out before comparing output (see Testing).
- The truncation check in `process_message` is now correct:
  `msg->Length + 2 > len - offset`.

## Last test results (Mac, 32 KB buffer)

| Fixture | Adds in file | Adds printed | Fields correct |
|---|---|---|---|
| single_02 | 469 | 469 | all |
| multi_01_2.5_buffers_0400 | 1780 | 739 | all 739 |
| multi_02_10_buffers_0930 | 5432 | 373 | 344/373 (F print bug) |
| multi_03_100_buffers_1300 | 38051 | 272 | all 272, exits 48 |

The printed counts equal the number of Adds that fit fully in the first
chunk.

## Last test results (Linux, 16 KB buffer)

Full per-message check (type, length, all Add Order fields). Every message
before the first 16 KB boundary matches; everything after it fails.

| Fixture | Messages | Correct before desync |
|---|---:|---:|
| multi_01_2.5_buffers_0400 | 2,346 | 457 |
| multi_02_10_buffers_0930 | 9,961 | 530 (then exits 0 silently) |
| multi_03_100_buffers_1300 | 103,989 | 671 |

ASan (`-fsanitize=address,undefined`) confirmed the `truncated_buffer`
stack-buffer-overflow at `src/Parser.cpp:74`. The test harness
(`test_multi.py`) lived in the Linux scratchpad and is not in the repo.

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
