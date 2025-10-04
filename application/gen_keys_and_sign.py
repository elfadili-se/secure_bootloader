from ecdsa import SigningKey, NIST192p

# 1. Générer la paire de clés ECC
sk = SigningKey.generate(curve=NIST192p)
vk = sk.verifying_key

# 2. Sauvegarder les clés dans des fichiers
with open("priv.pem", "wb") as f:
    f.write(sk.to_pem())

with open("pub.pem", "wb") as f:
    f.write(vk.to_pem())

# 3. Lire le firmware à signer (le vrai fichier .hex ou .bin)
with open("firmware.bin", "rb") as f:
    firmware = f.read()

# 4. Signer le firmware
signature = sk.sign(firmware)

# 5. Sauvegarder la signature
with open("firmware.sig", "wb") as f:
    f.write(signature)

# 6. Afficher la clé publique brute (pour copier dans C)
print("Clé publique à coller dans verifier.c :")
print(list(vk.to_string()))
