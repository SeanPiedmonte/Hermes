• Q1. Convert 0x3E8, 0x278D and 0x5F5E100 to decimal, and convert 1,895,000 to hex. Show your working for one of them.
    - 0x3E8 -> 3 * 16^2 + 14 * 16 + 8 = 3 * 256 + 160 + 64 + 8 = 768 + 224 + 8 = 768 + 232 = 1000 
    - 0x278D -> 2 * 16^3 + 7 * 16^2 + 8 * 16 + 13 = 4096 * 2 + 7 * 256 + 128 + 13 = 8192 + 1792 + 128 + 13 = 10125
    - 0x5F5E100 = 0 * 0 + 0 * 16 + 1 * 16^2 + 14 * 16^3 + 5 * 16^4 + 15 * 16^5 + 5 * 16^6 
                = 1 * 16^2 + 14 * 16^3 + 5 * 16^4 + 15 * 16^5 + 5 * 16^6 = 256 + 14 * 4096 + 5 * 65536 + 15 * 1048576 + 5 * 16777216
                = 100000000
    - 1895000 = 0x1CEA58
        - 1895000 / 16 = 118437 r 0x8
        - 118437  / 16 = 7402 r 0x5
        - 7402    / 16 = 462 r 0xA
        - 462     / 16 = 28 r 0xE
        - 28      / 16 = 1 r 0xC
        - 1       / 16 = 0 r 0x1
• Q2. How many hex digits does a 6-byte field take? What is the largest value a 48-bit unsigned field can hold?
    - 12 hex digits and the largest value is 2^48 - 1
• Q3. A day has 86,400 seconds. How many nanoseconds is that, and does it fit in 48 bits? What is the smallest number of bits that would be enough?
    - 86,400 * 10^9 = 86400000000000 and yes because 48 bits is a value about 2 x 10^14 and nanoseconds is about 8 x 10^13
    - 47 bits because at 46 bits we are at around 7 * 10^13 vs about 8 * 10^13 as the value of nanoseconds in a day. and 47 is 10^14.
• Q4. Write the bytes of 0x01234567, stored at address 0x100, in big-endian order and then in little-endian order.
    -               0x0100 0x0101 0x0102 0x0103
    - Big Endian   : 0x01   0x23   0x45   0x67
    - Little Endian: 0x67   0x45   0x23   0x01
• Q5. ITCH sends a share count of 300 as 4 bytes. Which 4 bytes? If you memcpy those bytes into a uint32_t on x86 without swapping, what value do you get, and why?
    - 0x00 00 01 2C
    - You would get 0 + 0 * 16 + 0 * 16^2 + 0 * 16^3 + 1 * 16^4 + 0 * 16^5 + 12 * 16^6 + 2 * 16^7 
      = 1 * 16^4 + 12 * 16^6 + 2 * 16^7 = 738263040 
    - this is because on CPU's they use little endian vs big endian for networking. So the bytes are read in reverse order depending
      if you are on a x86 or when dealing with network bytes
• Q6. Why does a wire protocol have to fix one byte order? When does byte order not matter to a program, according to the chapter?
    - The reason a wire protocol fixes the byte order is so that there is a standard for the receiver to know how to handle the
      incoming network traffic. If the byte order varied then the result would cause the receiver to get varying data depending on
      the cpu architecture's choice of byte ordering.
    - Byte order doesn't matter to the programmer themselves since the byte order is hidden behind constructs such as 
      integers or doubles. 
• Q7. Treating each as 8 bits, evaluate 0x69 & 0x55, 0x69 | 0x55, 0x69 ^ 0x55 and ~0x69.
    - 0x69 & 0x55 = 0110 1001 & 0101 0101 = 0100 0001
    - 0x69 | 0x55 = 0110 1001 | 0101 0101 = 0111 1101
    - 0x69 ^ 0x55 = 0110 1001 | 0101 0101 = 0011 1100
    - ~0x69 = ~ 0110 1001 = 1001 0110
• Q8. What is the difference between & and &&? What is 0x69 && 0x55?
    - & checks individual bits wehre && checks all of the bits in the value being compared.
    - The return value of 0x69 && 0x55 is 1
• Q9. What is the difference between a logical and an arithmetic right shift? Which one does an unsigned type get? What happens in C++ if you shift by the type's full width or more?
    - A logical shift fills in 0 to the most significant bits of a value when it is shifted vs an arithmetic shift that fills in the value of the sign
      bit to the most significant bits of the value. So if the sign of the bit pattern is 1 then when you shift >> 2 the 2 most significant bits
      will be filled with 1 and the same occurs for 0. 
    - Unsigned is always a logical shift. 
    - When you shift by the full width of the value then what occurs is undefined behavior. 
• Q10. A 4-byte big-endian field has bytes b0 (most significant) to b3. Write the expression that combines them into one value, and say which shift each byte gets.
    - b0 << 24 | b1 << 16 | b2 << 8 | b3
• Q11. Give UMax, TMin and TMax for 16-bit and 32-bit integers.
    -         UMax     | TMin      | TMax
    - 16-bit: 2^16 - 1 | - 2^15    | 2^15 - 1
    - 32-bit: 2^32 - 1 | - 2^31    | 2^31 - 1 
• Q12. What is the bit pattern 0xFFFF as an unsigned 16-bit value, and as a two's-complement 16-bit value?
    - 2^16-1 is the value of 0xFFFF as an unsigned 16-bit value
    - -1 is the value of 0xFFFF as a signed 16-bit value. The formula for that is 2^16 - (value of unsigned so 0xFFFF would be 2^16-1).
• Q13. What do you get when you convert the signed value −1 to uint32_t? Explain why -1 < 0u evaluates to false.
    - -1 converts to the max value of an unsigned 32-bit integer: 0xFFFFFFFF = 2^32 - 1 = 4294967295
    - When C++ compares a signed int with an unsigned int it converts the signed one to unsigned first (usual arithmetic
      conversions). So -1 < 0u is really 4294967295u < 0u, which is false.
• Q14. Every ITCH numeric field is unsigned. What would go wrong if a decoder read the share count into a signed int32_t?
    - Any share count with the top bit set (2^31 = 2147483648 or more) would be read as a negative number.
    - Shares and prices can never be below zero, so a negative value would be catastrophic when building an order book
      (e.g. adding an order would subtract shares from a level, and comparisons against other sizes would go the wrong way).
• Q15. If b is a uint8_t, what is the type of b << 24? When b is 0x80 or larger and the result is assigned to a uint64_t, what value ends up in the top 32 bits, and why?
    - it would get promoted to a int.
    - 1000 0000 << 24 -> 1111 1111 1111 1111 1111 1111 1111 1111 1000 0000 0000 0000 0000 0000 0000 0000. 
    - This is because when we have 1 in the sign bit of an int and the promotion to a 64 bit integer a sign extension 
      is done. So the top 32 bits get filled with 1's. Now if the sign bit for a signed integer was 0 then the top 32
      would be 0.
• Q16. What does uint8_t x = 200 + 100; store? What rule decides that?
    - 300 in binary is 1 0010 1100. So 0010 1100 gets stored which evaluates to 44. What happens is the narrowing of the
      int type to an uint8_t . The rule is type downcasting or type narrowing. The actual math to get this is done as such
      a MOD 2^n = b. Where a is the value you start with, n is the bit width of the destination integer and b is the remainder from 
      the division done in the MOD. MOD is short for modulo. In our example this looks like 300 MOD 2^8 = 44
• Q17. What is the difference between uint32_t, uint_least32_t and uint_fast32_t? Are the exact-width types guaranteed to exist?
    - uint32_t is always a 32 bit integer
    - uint_least32_t is a the smallest defined integer type with at least 32 bits. If the uint32_t exists on that cpu architecture then
      that is the type uint_least32_t evaluates to
    - uint_fast32_t is the fastest integer type with the minimum size of 32 bits.
    - Exact widths are not guaranteed because it is dependent on cpu architecture.
• Q18. There is no uint48_t. Which type will you store the ITCH timestamp in, and what must be true of its top 16 bits?
    - it will have to be uint64_t and the top 16 bits will always be 0.
• Q19. List the fields every ITCH message starts with, including each one's byte offset and size.
    - Message type is 1 byte in byte 0.
    - Stock Locate is 2 bytes in bytes 1-2.
    - Tracking Number is 2 bytes in bytes 3-4.
    - Timestamp is 6 bytes in bytes 5-10.
• Q20. How many implied decimal places does Price(4) have? Encode $189.50 and $0.0001. What is the highest price Price(4) can represent?
    - It has 4 implied decimal places.
    - 189.50: 0000 0000 0001 1100 1110 1010 0101 1000 
    - 0.0001: 0000 0000 0000 0000 0000 0000 0000 0001
    - The itch5.0 spec says 200,000 but based on the fields the highest is 2^32 - 1 or 429496.7295 
• Q21. How does the spec pad an Alpha field? Write the 8 bytes of the Stock field for "AAPL" in hex.
    - The spec pads alpha fields with spaces on the right. So the stock ticker is left justified.
    -   b0   b1   b2   b3   b4   b5   b6   b7
         A    A    P    L  ' '  ' '  ' '  ' '
      0x41 0x41 0x50 0x4c 0x20 0x20 0x20 0x20
• Q22. What is the stock locate code? Why would a feed handler key its data on it rather than on the 8-byte symbol?
    - Stock locate is an integer assigned to a specific stock, etf, or other security. The idea
      is to allow for the receiver to build out a lookup table on the locate rather than using the 
      stock ticker. 
    - Integers are faster lookups for array indexing so the lookup table is much faster than trying to parse a 8 byte symbol.
      Think 1 comparison vs 8.
• Q23. Which wall-clock time is 34,200,000,000,000 ns after midnight, and why does that time matter on NASDAQ?
    - The wall clock time is: 34,200,000,000,000 / 1,000,000,000 = 34,200 / 60 / 60 = 9.5 
      thus wall clock is 09:30.
    - 9:30 is the official opening time of the NASDAQ. So regular market hours begin 
• W1. Hand Decode the add: 
    0x41 00 0D 00 00 1F 1A CE D9 F0 00 00 00 00 00 00 00 00 2A 42 00 00 01 2C 41 41 50 4C 20 20 20 20 00 1C EA 58
    - Add Order:
        - Message Type: 0x41 or 'A'
        - Stock Locate: 0x00 0D => 13
        - Tracking Number: 0x00 00 => 0
        - Timestamp: 0x1F 1A CE D9 F0 00 = 34,200,000,000,000 => 09:30:00
        - Order Reference Number: 0x00 00 00 00 00 00 00 2A = 42
        - Buy/Sell Indicator: 'B' or 0x42
        - Shares: 0x00 00 01 2C => 300
        - Stock: 0x41 41 50 4C 20 20 20 20 => 'AAPL    '
        - Price: 0x00 1C EA 58 => 1895000 => 189.5000

C4. Sign Extension bug. (See practice/binary_encoding.cpp)
    - Why does sign_conv_bug cause 0xFF to fill the top but the correct version does not?
        - What is occurring here is the fact that whenever a left shift (<<) occurs
          the promotion of type is to an int and since 0x80000000 has the two's complement
          sign bit set. The promotion then conversion to a uint64_t causes the two's complement to
          fill the upper 4 bytes of the now 8 byte integer. When we convert the 
          buffer byte to a uint64_t then left shift, the value is now treated as
          an unsigned integer which the two's complement bit does not cause the
          upper 4 bytes to be filled with the value of the two's complement bit.
    - The warning is the implicit conversion causes a change in the signedness. That comes from 
      -Wsign-conversion clang++ flag. The flags that didn't fire were -Wextra, -Wconversion
      -Wall.

C6. Signed and Unsigned Traps
- static_cast<uint32_t>(-1): The result will be UINT32_MAX
- -1 < 0u: result is 0 or false
- uint8_t(200 + 100): 44
- int32_t(UINT32_MAX): -1
