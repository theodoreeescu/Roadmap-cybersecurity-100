# 6. Affine Cipher Project:
- The user selects the desired operation (Encrypt / Decrypt).
- The user enters the message they wish to encrypt or decrypt.
- The code identifies uppercase and lowercase letters using their ASCII values (A–Z = 65–90, a–z = 97–122).
- The code converts each letter into an index ranging from 0 to 25.
- The encryptor applies the following mathematical formula:
E(x) = (a * x + b) % 26
- The key a must be coprime with 26 to allow decryption.
- The decryptor applies the inverse mathematical formula:
D(x) = (a^(-1) * (x - b)) mod 26
- a^(-1) represents the modular multiplicative inverse of the key a.
- The code converts the resulting indices back into ASCII characters.
- The program displays the encrypted or decrypted message.