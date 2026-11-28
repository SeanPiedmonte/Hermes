# Working Context

Handoff notes for switching between the Mac and the Linux box. Update the
"Right now" and "Next steps" sections before you switch machines.

Last updated: 2026-11-28 (Mac)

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

## Next steps

1. Write the packetizer: walk the 2-byte length-prefixed messages, group them
   into packets of at most 1472 bytes (1452 bytes of message blocks), always
   split on message boundaries, and prepend a 20-byte MoldUDP64 header.
2. Turn `process_message` into `decode_packet`: parse the header, loop
   `count` times, no truncation/carry-over branch.
3. Rerun the three multi-buffer fixtures through the packetizer and compare
   with `tools/compare_adds.py`.
4. Fix the `F` print bug in `print_message` (see Known bugs).

## Known bugs (as of commit 1bbc042)

- `src/Protocol.cpp` `main`:
  - `truncated_buffer` is `u8[sizeof(u16)]`, only 2 bytes. Copying a message
    tail into it overwrites `main`'s stack. This caused the SIGBUS at the
    `truncated_buffer[i++] = buffer[buf_pos++];` line and the exit code 48 on
    `multi_03`. Needs to be at least 52 bytes (64 is fine).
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

## Mac vs Linux differences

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

## Decisions

- **Zero allocations** means no heap allocation on the per-message decode path
  in steady state. Setup-time buffers and `mmap` are allowed.
- **mmap for file replay** is fine; its cost is page-fault jitter, not
  allocation. Use `madvise(MADV_SEQUENTIAL)`.
- **The bounds check per message is cheap** (well predicted). If it is worth
  removing, use a fast region (`len - 52`) plus a checked tail, and measure.
- Other parts of the system (order book, transport, exchange, strategy) go
  in separate library repos. Hermes is decoding only.
