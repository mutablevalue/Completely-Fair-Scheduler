#include "../utils/types.h"
#include "sodium.h"

static inline i32 generate_id(unsigned char *Output, const size_t Length) {
  if (!Output)
    return -1;
  if (sodium_init() < 2)
    return -1;
  unsigned char Raw[32];

  randombytes_buf(Raw, sizeof(Raw));

  size_t Required = sodium_base64_ENCODED_LEN(
      sizeof Raw, sodium_base64_VARIANT_URLSAFE_NO_PADDING);
  if (Length < Required)
    return -1;

  sodium_bin2base64(Output, Length, Raw, sizeof(Raw),
                    sodium_base64_VARIANT_URLSAFE_NO_PADDING);
  return 0;
}

static inline u32 to_u32(const unsigned char Bytes[4]) {
  return ((uint32_t)Bytes[0] << 24) | ((uint32_t)Bytes[1] << 16) |
         ((uint32_t)Bytes[2] << 8) | ((uint32_t)Bytes[3]);
}
