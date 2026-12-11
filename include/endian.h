/* POSIX.1-2024's endian.h (docs/libc.md § Byte order): the target's byte order and conversions
   between it and big- and little-endian order. yalibc's core takes its target to be little-endian
   (docs/libc.md § Porting), so the le conversions are the value itself and the be ones swap its bytes,
   through a member for each width that reads its argument once. Each conversion is a macro. */
#ifndef _ENDIAN_H
#define _ENDIAN_H

#include <stdint.h>

#define LITTLE_ENDIAN 1234
#define BIG_ENDIAN 4321
#define BYTE_ORDER LITTLE_ENDIAN

/* x with its bytes in the other order. */
uint16_t __yalibc_bswap16(uint16_t x);
uint32_t __yalibc_bswap32(uint32_t x);
uint64_t __yalibc_bswap64(uint64_t x);

#define htobe16(x) __yalibc_bswap16(x)
#define htobe32(x) __yalibc_bswap32(x)
#define htobe64(x) __yalibc_bswap64(x)
#define be16toh(x) __yalibc_bswap16(x)
#define be32toh(x) __yalibc_bswap32(x)
#define be64toh(x) __yalibc_bswap64(x)
#define htole16(x) ((uint16_t)(x))
#define htole32(x) ((uint32_t)(x))
#define htole64(x) ((uint64_t)(x))
#define le16toh(x) ((uint16_t)(x))
#define le32toh(x) ((uint32_t)(x))
#define le64toh(x) ((uint64_t)(x))

#endif
