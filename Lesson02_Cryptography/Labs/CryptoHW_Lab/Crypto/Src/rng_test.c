/*
 * rng_test.c
 *
 *  Created on: Dec 15, 2026
 *      Author: moktar
 */


#include <main.h>
#include "rng_test.h"

extern RNG_HandleTypeDef hrng;


// Generates 128 bit random number
#define RAND_LEN 16
uint8_t random[RAND_LEN];
void Test_TRNG(){
	printf(
			"============= Test 3 True random number generation 128 bit  ================== \n\r");
	// we read 4 times the RNG data register (32 bits) to obtain 128 bit random number.
	for (int i = 0; i < 32; i += 4) {
			uint32_t r;
			if (HAL_RNG_GenerateRandomNumber(&hrng, &r) != HAL_OK) {
				printf("HAL RNG Error \n\r");
			}
			random[i + 0] = r >> 24;
			random[i + 1] = r >> 16;
			random[i + 2] = r >> 8;
			random[i + 3] = r;
		}
	printf("128-Bit random number:  \n\r");
	for (int i = 0; i < RAND_LEN; i++) {
		printf("%02X", random[i]);
	}
	printf("\n\r");
}

