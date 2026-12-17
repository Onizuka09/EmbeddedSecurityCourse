/*  LAB 1 AES-ECB NIST TEST Vector */
#define INPUT_DATA_SIZE 4

__ALIGN_BEGIN static const uint32_t pKeyAES[INPUT_DATA_SIZE] __ALIGN_END = {
    0x2B7E1516,
    0x28AED2A6,
    0xABF71588,
    0x09CF4F3C
};

__ALIGN_BEGIN uint32_t input_data[INPUT_DATA_SIZE] __ALIGN_END = {
    0x6BC1BEE2,
    0x2E409F96,
    0xE93D7E11,
    0x7393172A
};

__ALIGN_BEGIN uint32_t nist_expected_output[INPUT_DATA_SIZE] __ALIGN_END = {
    0x3AD77BB4,
    0x0D7A3660,
    0xA89ECAF3,
    0x2466EF97
};
/*  LAB 2: AES-ECB Message Encryption*/

#define INPUT_DATA_SIZE 16
__ALIGN_BEGIN static const uint8_t pKeyAES2[INPUT_DATA_SIZE] __ALIGN_END =
{	0xde ,0xad ,0xbe ,0xef, 0xde ,0xad ,0xbe, 0xef , 0xde ,0xad ,0xbe, 0xef , 0xde ,0xad ,0xbe ,0xef};

#define SECRET_MESSAGE "Hello World!"
#define SECRET_MESSAGE_LEN 12


/*  LAB 3: SHA-256*/

#define HASH_LEN 32
uint8_t msg_to_hash[] = "Hello World!";


/*  LAB 4: DRB using CryptoLib*/
