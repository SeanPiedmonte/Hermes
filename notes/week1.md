• Q1. Convert 0x3E8, 0x278D and 0x5F5E100 to decimal, and convert 1,895,000 to hex. Show your working for one of them.
    - 0x3E8 -> 3 * 16^2 + 14 * 16 + 8 = 3 * 256 + 160 + 64 + 8 = 738 + 224 + 8 = 738 + 232 = 970 
    - 0x278D -> 2 * 16^3 + 7 * 16^2 + 8 * 16 + 14 = 4096 * 2 + 7 * 256 + 128 + 14 = 8192 + 1792 + 128 + 14 = 10126
    - 0x5F5E100 = 0 * 0 + 0 * 16 + 1 * 16^2 + 14 * 16^3 + 5 * 16^4 + 15 * 16^5 + 5 * 16^6 
                = 1 * 16^2 + 14 * 16^3 + 5 * 16^4 + 15 * 16^5 + 5 * 16^6 = 256 + 14 * 4096 + 5 * 65536 + 15 * 1048576 + 5 * 16777216
                = 100000000
• Q2. How many hex digits does a 6-byte field take? What is the largest value a 48-bit unsigned field can hold?
• Q3. A day has 86,400 seconds. How many nanoseconds is that, and does it fit in 48 bits? What is the smallest number of bits that would be enough?
• Q4. Write the bytes of 0x01234567, stored at address 0x100, in big-endian order and then in little-endian order.
• Q5. ITCH sends a share count of 300 as 4 bytes. Which 4 bytes? If you memcpy those bytes into a uint32_t on x86 without swapping, what value do you get, and why?
• Q6. Why does a wire protocol have to fix one byte order? When does byte order not matter to a program, according to the chapter?
