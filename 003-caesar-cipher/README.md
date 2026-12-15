# 3. Caesar Cipher Project:
- The user enters the message they wish to encrypt.
- The code identifies uppercase and lowercase letters using their ASCII values (A-Z = 65-90, a-z = 97-122).
- The code converts each letter into an index ranging from 0 to 25.
- The encryptor applies the following mathematical formula:
  E = (ASCII - alphabet base ASCII value + shift) % 26 + alphabet base ASCII value
- The modulo 26 operation allows the calculation to wrap around to the beginning of the alphabet.
- The code converts the resulting ASCII values back into characters.
- The program displays the encrypted message.