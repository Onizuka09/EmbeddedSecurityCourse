/*
 * aes_test.c
 *
 *  Created on: Dec 1, 2026
 *      Author: moktar
 */
#include "aes_test.h"
#include "main.h"

extern CRYP_HandleTypeDef hcryp;


__ALIGN_BEGIN static const uint32_t pKeyAES[4] __ALIGN_END = { 0x2B7E1516,
		0x28AED2A6, 0xABF71588, 0x09CF4F3C };

uint32_t input_data[4] = { 0x6bc1bee2, 0x2e409f96, 0xe93d7e11, 0x7393172a };
uint32_t nist_expected_output[4]={0x3AD77BB4     , 0xD7A3660       ,0xA89ECAF3      ,0x2466EF97};


uint32_t encrypted_data[4];
uint32_t decrypted_data[4];

__ALIGN_BEGIN static const uint32_t pKeyAES2[4] __ALIGN_END = { 0xdeadbeef,
		0xdeadbeef, 0xdeadbeef, 0xdeadbeef };

#define INPUT_DATA_2_SIZE 16
#define SECRET_MESSAGE "Hello World!"
#define SECRET_MESSAGE_LEN 12
uint8_t input_data2[INPUT_DATA_2_SIZE];
uint8_t encrypted_data2[INPUT_DATA_2_SIZE];
uint8_t decrypted_data2[INPUT_DATA_2_SIZE];
void Test_AES_ECB() {

	printf(
			"============= Test 1 AES-ECB-128-bit key NIST sample vector verification ================== \n\r");

	hcryp.Instance = AES;
	hcryp.Init.DataType = CRYP_NO_SWAP;
	hcryp.Init.KeySize = CRYP_KEYSIZE_128B;
	hcryp.Init.pKey = (uint32_t*) pKeyAES;
	hcryp.Init.Algorithm = CRYP_AES_ECB;
	hcryp.Init.DataWidthUnit = CRYP_DATAWIDTHUNIT_WORD;
	hcryp.Init.KeyMode = CRYP_KEYMODE_NORMAL;
	if (HAL_CRYP_Init(&hcryp) != HAL_OK) {
		Error_Handler();
	}

	if (HAL_CRYP_Encrypt(&hcryp, (uint32_t*) input_data, sizeof(input_data)/sizeof(uint32_t),(uint32_t*) encrypted_data, 1000) != HAL_OK) {
		Error_Handler();
	}
	printf("Encrypted data: \n\r");
	for (int i = 0; i < 4; i++) {
		printf("0x%X\t", encrypted_data[i]);
	}
	printf("\n\r");
	printf("comparing NIST test vector with AES-ECB cyphertext \n\r");
	if ( memcmp(nist_expected_output,encrypted_data, sizeof(nist_expected_output)) == 0 ) {
		printf("encryption succeeded \n\r");
	}else {
		printf("encryption failed \n\r");
	}


	if (HAL_CRYP_Decrypt(&hcryp, (uint32_t*) encrypted_data,
			sizeof(input_data)/sizeof(uint32_t), (uint32_t*) decrypted_data, 1000)
			!= HAL_OK) {
		Error_Handler();
	}
	printf("Decrypted data: \n\r");
	for (int i = 0; i < 4; i++) {
		printf("0x%X\t", decrypted_data[i]);
	}
	printf("\n\r");
	printf(
			"============= Test 2 AES-ECB-128-bit key Encryption/Decryption ================== \n\r");
	HAL_CRYP_DeInit(&hcryp);
	hcryp.Instance = AES;
	hcryp.Init.DataType = CRYP_BYTE_SWAP;
	hcryp.Init.KeySize = CRYP_KEYSIZE_128B;
	hcryp.Init.pKey = (uint32_t*) pKeyAES2;
	hcryp.Init.Algorithm = CRYP_AES_ECB;
	hcryp.Init.DataWidthUnit = CRYP_DATAWIDTHUNIT_BYTE;
	hcryp.Init.KeyMode = CRYP_KEYMODE_NORMAL;
	// PKCS#7 padding
	memset(input_data2, (INPUT_DATA_2_SIZE - SECRET_MESSAGE_LEN),INPUT_DATA_2_SIZE);
	memcpy(input_data2, SECRET_MESSAGE, SECRET_MESSAGE_LEN);
	if (HAL_CRYP_Init(&hcryp) != HAL_OK) {
		Error_Handler();
	}

	if (HAL_CRYP_Encrypt(&hcryp, (uint32_t*) input_data2, sizeof(input_data2),
			(uint32_t*) encrypted_data2, 1000) != HAL_OK) {
		Error_Handler();
	}
	printf("Encrypted data: \n\r");

	printf("0x");
	for (int i = 0; i < 16; i++) {
		printf("%02X", encrypted_data2[i]);
	}
	printf("\n\r");
	printf("messgae \n\r");
	 for (int i = 0 ; i<16 ; i++ ){
		 printf("%02X", input_data2[i]);
	 }
	printf("\n\r");
	if (HAL_CRYP_Decrypt(&hcryp, (uint32_t*) encrypted_data2,
			sizeof(encrypted_data2), (uint32_t*) decrypted_data2, 1000)
			!= HAL_OK) {
		Error_Handler();
	}


	printf("Decrypted data: \n\r");
	printf("0x");
	for (int i = 0; i < SECRET_MESSAGE_LEN; i++) {
		printf("%02X", decrypted_data2[i]);
	}
	printf("\n\r");
	for (int i = 0; i < SECRET_MESSAGE_LEN; i++) {
		printf("%c", decrypted_data2[i]);
	}
	printf("\n\r");

}
