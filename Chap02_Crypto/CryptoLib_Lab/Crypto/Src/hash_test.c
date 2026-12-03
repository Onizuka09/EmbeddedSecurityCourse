/*
 * hash_test.c
 *
 *  Created on: Dec 1, 2026
 *      Author: moktar
 */
#include "main.h"
#include "hash_test.h"
#include "cmox_crypto.h"


uint8_t msg_to_hash[] = "Hello World!";
#define HASH_LEN 32
uint8_t hash[HASH_LEN];

void sha256_test(){
	size_t msghash_len = 0 ;

	printf(
			"============= Testing SHA256 ================== \n\r");

	cmox_hash_retval_t hretval = cmox_hash_compute(CMOX_SHA256_ALGO, msg_to_hash, strlen(msg_to_hash), hash,
			CMOX_SHA256_SIZE, &msghash_len);
	 if (hretval != CMOX_HASH_SUCCESS)
	  {
	    Error_Handler();
	  }

	printf("Message HASH \n\r");
	for (int i = 0; i < HASH_LEN; i++) {
		printf("%02X", hash[i]);
	}
	printf("\n\r");
// HMAC Testing
}
