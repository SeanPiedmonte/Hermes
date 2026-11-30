# ITCH 5.0 test fixtures

Cut from `S121225-v50.txt` (NASDAQ sample day, BinaryFILE framing).
Every file is whole `[2-byte BE length][message]` records: no partial
messages at the end. `Straddles` counts messages that cross a 32 KB
(32,768-byte) read boundary inside the file.

## single_buffer

| File | Bytes | Messages | Straddles | First ts | Last ts | Per-type counts |
|---|---:|---:|---:|---|---|---|
| `single_01_start_of_day.itch` | 32,734 | 824 | 0 | 03:01:29.228827478 | 03:05:01.757179922 | H:31 R:761 S:1 Y:31 |
| `single_02_premarket.itch` | 32,762 | 1,156 | 0 | 08:00:00.000017764 | 08:00:00.132199447 | A:469 D:641 E:13 P:1 U:17 X:15 |
| `single_03_market_open.itch` | 32,744 | 944 | 0 | 09:30:00.000000407 | 09:30:00.003272127 | A:455 D:198 E:9 F:55 I:11 P:43 Q:5 S:1 U:145 X:22 |
| `single_04_market_close.itch` | 32,735 | 1,024 | 0 | 16:00:00.000036585 | 16:00:00.005280481 | A:177 C:88 D:409 E:20 F:4 I:26 P:23 Q:168 S:1 U:89 X:19 |

## category

| File | Bytes | Messages | Straddles | First ts | Last ts | Per-type counts |
|---|---:|---:|---:|---|---|---|
| `add_order.itch` | 32,758 | 819 | 0 | 04:00:00.000416065 | 08:30:00.007645000 | A:410 F:409 |
| `modify_order.itch` | 32,765 | 1,064 | 0 | 04:00:00.001152164 | 09:30:00.240853707 | C:213 D:213 E:213 U:212 X:213 |
| `noii.itch` | 32,760 | 630 | 0 | 07:15:01.000114899 | 08:55:10.000001412 | I:630 |
| `stock_related.itch` | 32,758 | 1,067 | 0 | 03:05:01.745086899 | 15:37:47.365067194 | H:224 J:170 K:3 L:223 R:223 V:1 Y:223 |
| `system_event.itch` | 84 | 6 | 0 | 03:01:29.228827478 | 20:05:00.000021443 | S:6 |
| `trade.itch` | 32,736 | 744 | 0 | 04:00:00.022132165 | 09:30:00.050617994 | P:372 Q:372 |

## multi_buffer

| File | Bytes | Messages | Straddles | First ts | Last ts | Per-type counts |
|---|---:|---:|---:|---|---|---|
| `multi_01_2.5_buffers_0400.itch` | 81,919 | 2,346 | 2 | 04:00:00.000096775 | 04:00:00.043670242 | A:1780 D:373 E:18 H:3 P:2 S:1 U:120 X:49 |
| `multi_02_10_buffers_0930.itch` | 327,679 | 9,961 | 9 | 09:30:05.000024797 | 09:30:05.052506195 | A:5020 D:2953 E:179 F:412 P:86 U:1247 X:64 |
| `multi_03_100_buffers_1300.itch` | 3,276,798 | 103,989 | 92 | 13:00:00.000090363 | 13:00:01.562442702 | A:37566 C:36 D:37124 E:1682 F:485 I:10 P:644 U:25104 X:1338 |
