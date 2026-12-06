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
