# ft_otp

One-time password (OTP) generator based on the **HOTP** algorithm ([RFC 4226](https://datatracker.ietf.org/doc/html/rfc4226)), using a time-based counter (30-second steps, as in TOTP, [RFC 6238](https://datatracker.ietf.org/doc/html/rfc6238)).

The program stores a shared secret encrypted on disk and generates a new 6-digit password from it on each run. The HOTP logic (HMAC-SHA1 + dynamic truncation) is implemented by hand; no OTP library is used.

## Requirements

- Python >= 3.13
- [uv](https://docs.astral.sh/uv/): the script runs with `uv run --script` and installs its dependency (`cryptography`) automatically.
- `openssl` (only to generate keys with `hex_create.sh`)
- `oathtool` (optional, to check the results)

## Usage

```
./ft_otp (-g HEX_FILE | -k KEY_FILE)
```

| Option | Description |
|--------|-------------|
| `-g HEX_FILE` | Reads a hexadecimal secret of at least 64 characters, encrypts it and saves it to `ft_otp.key`. |
| `-k KEY_FILE` | Decrypts the key file and prints a 6-digit one-time password. |

### Example

```bash
# 1. Generate a random hexadecimal secret
$ ./hex_create.sh key.hex

# 2. Store it encrypted
$ ./ft_otp -g key.hex
Key was successfully saved in ft_otp.key.

# 3. Generate a temporary password
$ ./ft_otp -k ft_otp.key
836492
```

### Invalid key

```bash
$ echo -n 123 > short.hex
$ ./ft_otp -g short.hex
./ft_otp: error: key must be 64 hexadecimal characters.
```

## Checking with oathtool

The output must match `oathtool` in TOTP mode, run in the same 30-second window:

```bash
$ ./ft_otp -k ft_otp.key ; oathtool --totp $(cat key.hex)
602833
602833
```

## How it works

1. **Counter:** `T = floor(unix_time / 30)`, encoded as an 8-byte big-endian integer.
2. **HMAC:** `HMAC-SHA1(secret, T)` produces 20 bytes.
3. **Dynamic truncation:** the low 4 bits of the last byte give an `offset`. The program takes the 4 bytes starting at `offset` and clears the most significant bit (`& 0x7FFFFFFF`).
4. **Code:** `value % 10^6`, zero-padded to 6 digits.

## Encryption of the secret

- The secret is encrypted with **Fernet** (AES-128-CBC + HMAC-SHA256) from the `cryptography` library.
- The Fernet master key is created automatically the first time `-g` runs and is saved in `.ft_otp.master`.
- `ft_otp.key` and `.ft_otp.master` are needed to generate passwords. **Neither should be committed to the repository** (see `.gitignore`).

## Files

| File | Description |
|------|-------------|
| `ft_otp` | Main program (Python script run with uv). |
| `hex_create.sh` | Generates a random 128-character hexadecimal secret with `openssl rand`. |
| `pyproject.toml` / `uv.lock` | Project definition and dependencies. |
