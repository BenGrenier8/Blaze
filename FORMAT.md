Here is a more complete description of the current Blaze v1 format.

### 1. Stream header

| Field | Encoding |
|---|---|
| Magic | 4 bytes: `42 4C 5A 45` (`BLZE`) |
| Version | 1 byte: `01` |
| Original size | Unsigned LEB128 varint |
| Payload | Byte-aligned LZ token stream |

### 2. Token layout

Each token begins with a single byte:

```text
Bit:   7 6 5 | 4 | 3 2 1 0
Field:  LLL  | R |  MMMM
```

- `LLL`: Literal count (upper 3 bits).
- `R`: Repeat-offset flag.
- `MMMM`: Match length code (lower 4 bits).

The fields are extracted as follows:

```c
literal_count = token >> 5;
repeat_offset = (token >> 4) & 1;
match_code    = token & 15;
```

There is no cross-byte bit packing.

### 3. Token field order

The exact byte order is:

```text
Token byte
[Literal count extension]
[Literal bytes]
[Offset varint, unless R = 1]
[Match length extension]
```

The extensions are present only when their respective fields reach their maximum encoded value.

### 4. Offset representation

The offset is stored immediately after the literal bytes as an unsigned varint, unless the repeat-offset flag is set.

It represents a backward distance from the current output position after copying the literals, rather than an absolute buffer index.

```c
source = output_position - offset;
```

- Offset `1` refers to the immediately preceding output byte.
- Offset `2` refers to two bytes before the current output position.
- Offset `0` is invalid.
- The encoder's maximum match distance is 2,097,151 bytes (`2^21 - 1`).

When `R = 1`, the previous explicitly encoded offset is reused and no offset bytes are present.

The previous offset is initially zero, so a repeat offset cannot be used before a valid explicit offset has been established.

Overlapping matches are supported and must be copied forwards, allowing newly decoded bytes to become part of the match source.

### 5. Bit order and varint format

All tokens are byte-aligned. The token's literal count occupies the most significant three bits, while the match length code occupies the least significant four bits.

Varints use unsigned LEB128 encoding:

- Bits 0–6 contain the value.
- Bit 7 is the continuation flag.
- The least significant seven-bit group is stored first.
- A continuation bit of zero terminates the varint.

Examples:

| Value | Hexadecimal bytes |
|---:|---|
| 0 | `00` |
| 1 | `01` |
| 127 | `7F` |
| 128 | `80 01` |
| 300 | `AC 02` |
| 16384 | `80 80 01` |

The current reference decoder accepts a maximum of nine bytes for a directly decoded varint.

### 6. Literal count and match length biases

The literal count has no bias.

```text
LLL < 7: literal_count = LLL
LLL = 7: literal_count = 7 + read_varint()
```

The match length has a bias of 4, meaning the minimum match length is four bytes.

```text
MMMM < 15: match_length = MMMM + 4
MMMM = 15: match_length = 19 + read_varint()
```

A zero-valued extension must still be encoded when the corresponding field reaches its maximum value.

### 7. End of stream

The original uncompressed size in the header determines when decoding is complete.

After copying a token's literals, if the original output size has been reached, the decoder stops without reading an offset or match length extension.

A stream can also finish immediately after a match.

There is no separate end-of-stream marker. Successful decoding requires both the expected output size and consumption of the entire compressed input.

### 8. Example

The following complete Blaze stream decodes to `ABCDABCD`:

```text
42 4C 5A 45 01 08 80 41 42 43 44 04
```

Breakdown:

- `42 4C 5A 45`: Magic.
- `01`: Version.
- `08`: Original size of eight bytes.
- `80`: Four literals, explicit offset, four-byte match.
- `41 42 43 44`: Literal bytes (`ABCD`).
- `04`: Backward match distance of four bytes.

The decoder copies the four literals and then copies four bytes from four positions back, producing `ABCDABCD`.
