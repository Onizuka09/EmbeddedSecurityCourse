/*
 * hash_test.c
 *
 *  Created on: Dec 1, 2026
 *      Author: moktar
 */
#include "main.h"
#include "hash_test.h"

extern HASH_HandleTypeDef hhash;

extern uint8_t hal_hash_EndOfProcess;

uint8_t msg_to_hash[] = "Hello World!";
#define HASH_LEN 32
uint8_t hash[HASH_LEN];

void sha256_test(){
	printf(
			"============= Testing SHA256 ================== \n\r");
	if (HAL_HASHEx_SHA256_Start_IT(&hhash, (uint8_t*) msg_to_hash, strlen(msg_to_hash),
			hash) != HAL_OK) {
		printf("hash error \n\r");
	}
	while (hal_hash_EndOfProcess == 0) {
	}
	hal_hash_EndOfProcess =0  ;
	printf("Message HASH \n\r");
	for (int i = 0; i < HASH_LEN; i++) {
		printf("%02X", hash[i]);
	}
	printf("\n\r");
// HMAC Testing
}
