# 9. HEX Encoder & Decoder Project:
- The user selects the desired operation (Encode / Decode).
- The user enters the input they wish to encode or decode.
- The encoder converts each character into its corresponding ASCII value.
- The code converts ASCII values from base 10 (decimal) to base 16 (hexadecimal).
- The program displays the hexadecimal values separated by spaces.
- The decoder removes spaces from the hexadecimal input.
- The code splits the hexadecimal string into pairs of two characters.
- Each pair is converted from base 16 to base 10 using stringstream.
- The code converts the resulting numeric values back into ASCII characters.
- The program displays the original (decoded) message.
!! Important: Hexadecimal encoding is not an encryption method, as it can be decoded without requiring a cryptographic key. !!